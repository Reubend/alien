% [Alien pure view (erlang) | 56 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1n_u64_bytes/3, xa_air_rt_w1n_u64s_bytes/2, xa_air_rt_w1n_ryu_bsp_list/0, xa_air_rt_w1n_ryu_binv_list/0, xa_air_rt_w1n_ryu_csp_list/0, xa_air_rt_w1n_ryu_cinv_list/0, xa_air_rt_w1n_p5_list_loop/3, xa_air_rt_w1n_ryu_hot/5, xa_air_rt_w1n_p5div_list/4, xa_air_rt_w1n_f64_pow10_list/0, xa_air_rt_w1n_pow10_u64_list/0, xa_air_rt_w1n_i100_strs_rev/2, xa_air_rt_w1n_data/0, xa_air_rt_w1n_parse_fixnum_fast_routine/0, xa_air_rt_w1n_scan_dec_exp_routine/0, xa_air_rt_w1n_swar8_binds/2, xa_air_rt_w1n_dlen8/1, xa_air_rt_w1n_put_d8/3, xa_air_rt_w1n_ryu_format_routines/0, xa_air_rt_w1n_ryu_emit_fast_routines/0, xa_air_rt_w1n_ryu_emit_long_routines/0, xa_air_rt_w1n_f64_binop/4, xa_air_rt_w1n_f64_binops/0, xa_air_rt_w1n_store_d8_stmt/4, xa_air_rt_w1n_store_d4_stmt/3, xa_air_rt_w1n_fmt_u64_d8_routine/0, xa_air_rt_w1n_fmt_u64_long_routine/0, xa_air_rt_w1n_fmt_u64_d16_routine/0, xa_air_rt_w1n_fmt_u64_d20_routine/0, xa_air_rt_w1n_fmt_d16_slow_routine/0, xa_air_rt_w1n_fmt_d20_slow_routine/0, xa_air_rt_w1n_f64v_red_routines/0, xa_air_rt_w1n_f64v_blas_routines/0, xa_air_rt_w1n_f64_ops/0, xa_air_rt_w1n_routines/0]).

%% Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer.
xa_air_rt_w1n_u64_bytes(V, K, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(Acc);
        false ->
            Q = al_div(V, 256),
            xa_air_rt_w1n_u64_bytes(Q, (K - 1), al_cons((V - (Q * 256)), Acc))
    end.

%% Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes.
xa_air_rt_w1n_u64s_bytes(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Bs = xa_air_rt_w1n_u64_bytes(al_car(Xs), 8, nil),
            xa_air_rt_w1n_u64s_bytes(al_cdr(Xs), xa_rev_prepend(Bs, Acc))
    end.

%% Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting.
xa_air_rt_w1n_ryu_bsp_list() ->
    [
        0,
        1152921504606846976,
        0,
        1490116119384765625,
        1032610780636961552,
        1925929944387235853,
        7910200175544436838,
        1244603055572228341,
        16941905809032713930,
        1608611746708759036,
        13024893955298202172,
        2079081953128979843,
        6607496772837067824,
        1343575221513417750,
        17332926989895652603,
        1736530273035216783,
        13037379183483547984,
        2244412773384604712,
        1605989338741628675,
        1450417759929778918,
        9630225068416591280,
        1874621017369538693,
        665883850346957067,
        1211445438634777304,
        14931890668723713708,
        1565756531257009982
    ].

%% Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting.
xa_air_rt_w1n_ryu_binv_list() ->
    [
        1,
        2305843009213693952,
        5955668970331000884,
        1784059615882449851,
        8982663654677661702,
        1380349269358112757,
        7286864317269821294,
        2135987035920910082,
        7005857020398200553,
        1652639921975621497,
        17965325103354776697,
        1278668206209430417,
        8928596168509315048,
        1978643211784836272,
        10075671573058298858,
        1530901034580419511,
        597001226353042382,
        1184477304306571148,
        1527430471115325346,
        1832889850782397517,
        12533209867169019542,
        1418129833677084982,
        5577825024675947042,
        2194449627517475473,
        11006974540203867551,
        1697873161311732311,
        10313493231639821582,
        1313665730009899186,
        12701016819766672773,
        2032799256770390445
    ].

%% Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors.
xa_air_rt_w1n_ryu_csp_list() ->
    [
        0,
        0,
        6442779239488946176,
        6220972010396472661,
        4635703820235900164,
        4922510535042617669,
        4611756388334785872,
        6149196236022088768,
        4617668810500292677,
        5854773340573897045,
        261
    ].

%% Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors.
xa_air_rt_w1n_ryu_cinv_list() ->
    [
        289731507291178324,
        18018882724040704,
        4689748411610628096,
        281767034487892,
        4899916674825715712,
        6148821228368249936,
        4611756388537161044,
        286972551626753,
        384307163839943697,
        4612811919680673024,
        84148496
    ].

%% Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing.
xa_air_rt_w1n_p5_list_loop(N, Cur, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_w1n_p5_list_loop((N - 1), (Cur * 5), al_cons(Cur, Acc))
    end.

%% Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
%% Larger exponents still use the compact tables; both paths return the same 125-bit factor.
xa_air_rt_w1n_ryu_hot(Q, P, E, Inv, Acc) ->
    case (Q >= 64) of
        true -> lists:reverse(Acc);
        false ->
            V = case al_truthy(Inv) of
                true -> (al_div((E * 42535295865117307932921825928971026432), P) + 1);
                false -> al_div((P * 21267647932558653966460912964485513216), E)
            end,
            U = 18446744073709551616,
            Next = (P * 5),
            E4 = (E * 4),
            xa_air_rt_w1n_ryu_hot(
                (Q + 1),
                Next,
                case (Next >= (E4 * 2)) of
                    true -> (E4 * 2);
                    false -> E4
                end,
                Inv,
                [al_div(V, U) | al_cons(al_mod(V, U), Acc)]
            )
    end.

%% Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
%% a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
xa_air_rt_w1n_p5div_list(P, Inv, P5, Acc) ->
    case (P > 23) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_w1n_p5div_list(
                (P + 1),
                al_mod((Inv * 14757395258967641293), 18446744073709551616),
                (P5 * 5),
                [al_div(18446744073709551615, P5) | al_cons(Inv, Acc)]
            )
    end.

%% Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion.
xa_air_rt_w1n_f64_pow10_list() ->
    [
        4607182418800017408,
        4621819117588971520,
        4636737291354636288,
        4652007308841189376,
        4666723172467343360,
        4681608360884174848,
        4696837146684686336,
        4711630319722168320,
        4726483295884279808,
        4741671816366391296,
        4756540486875873280,
        4771362005757984768,
        4786511204640096256,
        4801453603149578240,
        4816244402031689728,
        4831355200913801216,
        4846369599423283200,
        4861130398305394688,
        4876203697187506176,
        4891288408196988160,
        4906019910204099648,
        4921056587992461136,
        4936209963552724370
    ].

%% Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
%% fraction splits and the floor(log10) of any u64 interval width index it directly.
xa_air_rt_w1n_pow10_u64_list() ->
    [
        1,
        10,
        100,
        1000,
        10000,
        100000,
        1000000,
        10000000,
        100000000,
        1000000000,
        10000000000,
        100000000000,
        1000000000000,
        10000000000000,
        100000000000000,
        1000000000000000,
        10000000000000000,
        100000000000000000,
        1000000000000000000,
        10000000000000000000
    ].

%% Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
%% so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
xa_air_rt_w1n_i100_strs_rev(N, Acc) ->
    case (N < 0) of
        true -> Acc;
        false ->
            Two = (N >= 10),
            Q = case al_truthy(Two) of
                true -> al_div(N, 10);
                false -> 0
            end,
            B0 = (case al_truthy(Two) of
    true -> Q;
    false -> N
end + 48),
            B1 = case al_truthy(Two) of
                true -> ((N - (Q * 10)) + 48);
                false -> 0
            end,
            Slen = case al_truthy(Two) of
                true -> 2;
                false -> 1
            end,
            _Th1 = Acc,
            _Th2 = al_cons(0, _Th1),
            _Th3 = al_cons(0, _Th2),
            _Th4 = al_cons(0, _Th3),
            _Th5 = al_cons(0, _Th4),
            _Th6 = al_cons(0, _Th5),
            _Th7 = al_cons(0, _Th6),
            _Th8 = al_cons(B1, _Th7),
            _Th9 = al_cons(B0, _Th8),
            _Th10 = al_cons(0, _Th9),
            _Th11 = al_cons(0, _Th10),
            _Th12 = al_cons(0, _Th11),
            _Th13 = al_cons(0, _Th12),
            _Th14 = al_cons(0, _Th13),
            _Th15 = al_cons(0, _Th14),
            _Th16 = al_cons(0, _Th15),
            _Th17 = al_cons(Slen, _Th16),
            _Th18 = al_cons(0, _Th17),
            _Th19 = al_cons(0, _Th18),
            _Th20 = al_cons(0, _Th19),
            _Th21 = al_cons(0, _Th20),
            _Th22 = al_cons(0, _Th21),
            _Th23 = al_cons(0, _Th22),
            _Th24 = al_cons(24, _Th23),
            _Th25 = al_cons(16, _Th24),
            xa_air_rt_w1n_i100_strs_rev((N - 1), _Th25)
    end.

%% Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
%% cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
xa_air_rt_w1n_data() ->
    [
        [
            data,
            "rt_d_msg_f64_int",
            "string",
            "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
        ],
        [
            data,
            "rt_d_msg_bits_f64",
            "string",
            "bits->f64 expects an integer from 0 to 18446744073709551615\n"
        ],
        [data, "rt_d_nan", "string", "nan"],
        [data, "rt_d_inf", "string", "inf"],
        [data, "rt_d_neg_inf", "string", "-inf"],
        [data, "rt_d_pos_zero", "string", "0.0"],
        [data, "rt_d_neg_zero", "string", "-0.0"],
        [data, "rt_d_zero_str", "string", "0"],
        [data, "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
        [
            data,
            "rt_d_digits100",
            "string",
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        ],
        [data, "rt_d_w1n_i100_strs", "raw", xa_air_rt_w1n_i100_strs_rev(99, nil)],
        [data, "rt_d_f64_pow10", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), nil)],
        [
            data,
            "rt_d_w1n_ryu_hot_pos",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, nil, nil), nil)
        ],
        [
            data,
            "rt_d_w1n_ryu_hot_inv",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, true, nil), nil)
        ],
        [data, "rt_d_ryu_pow10_u64", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), nil)],
        [
            data,
            "rt_d_w1n_p5div",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, nil), nil)
        ],
        [data, "rt_d_ryu_p5", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, nil), nil)],
        [data, "rt_d_ryu_bsp", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), nil)],
        [data, "rt_d_ryu_binv", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), nil)],
        [data, "rt_d_ryu_csp", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), nil)],
        [data, "rt_d_ryu_cinv", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), nil)]
    ].

%% Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag.
xa_air_rt_w1n_parse_fixnum_fast_routine() ->
    [
        routine,
        "rt_w1n_parse_fixnum_fast",
        [[buf, i64], [n, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['<=', n, 0], [ret, 0]],
        [
            'let*',
            [
                ['end', i64, ['+', buf, n]],
                [p, i64, buf],
                [c, i64, [zext, i64, [load, i8, ['i64->ptr', p], 0]]],
                [mask, i64, 0]
            ],
            [
                'if',
                ['u<=', c, 32],
                [
                    while,
                    ['u<', p, 'end'],
                    ['set!', c, [zext, i64, [load, i8, ['i64->ptr', p], 0]]],
                    ['if', ['u>', c, 32], [break]],
                    ['if', ['and', ['!=', c, 32], ['!=', c, 10], ['!=', c, 9], ['!=', c, 13]], [break]],
                    ['set!', p, ['+', p, 1]]
                ]
            ],
            ['if', ['u>=', p, 'end'], [ret, 0]],
            [
                'if',
                ['==', c, 45],
                [progn, ['set!', mask, -1], ['set!', p, ['+', p, 1]]],
                ['if', ['==', c, 43], ['set!', p, ['+', p, 1]]]
            ],
            [
                'if',
                ['u>', ['-', 'end', p], 18],
                [ret, ['or', [shl, ['-', p, buf], 2], [select, ['==', mask, 0], 1, 3]]]
            ],
            [
                'let',
                [[acc, i64, 0]],
                [
                    while,
                    ['u<=', ['+', p, 8], 'end'],
                    [
                        'let',
                        [[v0, i64, ['xor', [load, i64, ['i64->ptr', p], 0], 3472328296227680304]]],
                        ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]],
                        [
                            'let*',
                            [
                                [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]],
                                [d8, i64, [shr, ['*', v2, 42949672960001], 32]]
                            ],
                            ['set!', acc, ['+', ['*', acc, 100000000], d8]],
                            ['set!', p, ['+', p, 8]]
                        ]
                    ]
                ],
                [
                    while,
                    ['u<', p, 'end'],
                    [
                        'let',
                        [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', p], 0]], 48]]],
                        ['if', ['u>', d, 9], [break]],
                        ['set!', acc, ['+', ['*', acc, 10], d]],
                        ['set!', p, ['+', p, 1]]
                    ]
                ],
                [ret, [shl, ['-', ['xor', acc, mask], mask], 3]]
            ]
        ]
    ].

%% Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
%% Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
xa_air_rt_w1n_scan_dec_exp_routine() ->
    xa_air_rt_s_expand(
        [
            def,
            rt_w1n_scan_dec_exp,
            [[s, [slice, u8]], [pos, i64]],
            '->',
            i64,
            [
                'let*',
                [[n, i64, [len, s]], [i, i64, pos], [e_val, i64, 0], [e_neg, i64, 0]],
                ['if', ['or', ['<', i, 0], ['>=', i, n]], [return, 0]],
                [
                    'let*',
                    [[ce, i64, [at, s, i]]],
                    ['if', ['and', ['!=', ce, 101], ['!=', ce, 69]], [return, 0]],
                    ['set!', i, ['+', i, 1]],
                    [
                        'if',
                        ['<', i, n],
                        [
                            'let*',
                            [[ce1, i64, [at, s, i]]],
                            [
                                'if',
                                ['=', ce1, 45],
                                [progn, ['set!', e_neg, 1], ['set!', i, ['+', i, 1]]],
                                ['if', ['=', ce1, 43], ['set!', i, ['+', i, 1]]]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [[d, i64, ['-', [at, s, i], 48]]],
                            ['if', ['u>', d, 9], [return, ['if', ['!=', e_neg, 0], ['-', 0, e_val], e_val]]],
                            ['if', ['<=', e_val, 100000000000000], ['set!', e_val, ['+', ['*', e_val, 10], d]]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [return, ['if', ['!=', e_neg, 0], ['-', 0, e_val], e_val]]
                ]
            ]
        ]
    ).

%% Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
%% with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
%% products stay below their lane width, so no carry crosses lanes.
xa_air_rt_w1n_swar8_binds(R, Out) ->
    [
        [sw_h, i64, [shr, ['*', R, 109951163], 40]],
        [sw_v, i64, ['or', sw_h, [shl, ['-', R, ['*', sw_h, 10000]], 32]]],
        [sw_t, i64, ['and', [shr, ['*', sw_v, 10486], 20], 545460846719]],
        [sw_w, i64, ['+', [shl, sw_v, 16], ['*', sw_t, -6553599]]],
        [sw_d, i64, ['and', [shr, ['*', sw_w, 103], 10], 4222189076152335]],
        [Out, i64, ['+', ['+', [shl, sw_w, 8], ['*', sw_d, -2559]], 3472328296227680304]]
    ].

%% Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons.
xa_air_rt_w1n_dlen8(X) ->
    [
        'if',
        ['u<', X, 10000],
        ['if', ['u<', X, 100], ['if', ['u<', X, 10], 1, 2], ['if', ['u<', X, 1000], 3, 4]],
        ['if', ['u<', X, 1000000], ['if', ['u<', X, 100000], 5, 6], ['if', ['u<', X, 10000000], 7, 8]]
    ].

%% Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8.
xa_air_rt_w1n_put_d8(Dst, X, D) ->
    [
        'if',
        ['==', D, 1],
        [store, i8, Dst, 0, [trunc, i8, ['+', X, 48]]],
        [
            'let*',
            (xa_air_rt_w1n_swar8_binds(X, sw_o) ++ [[sw_r, i64, [shr, sw_o, [shl, ['-', 8, D], 3]]]]),
            [
                'if',
                ['==', D, 8],
                [store, i64, Dst, 0, sw_r],
                [
                    'if',
                    ['u>=', D, 4],
                    [
                        'let',
                        [[sh4, i64, [shl, ['-', D, 4], 3]]],
                        [store, i32, Dst, 0, [trunc, i32, sw_r]],
                        [store, i32, Dst, ['-', D, 4], [trunc, i32, [shr, sw_r, sh4]]]
                    ],
                    [
                        'let',
                        [[sh2, i64, [shl, ['-', D, 2], 3]]],
                        [store, i16, Dst, 0, [trunc, i16, sw_r]],
                        [store, i16, Dst, ['-', D, 2], [trunc, i16, [shr, sw_r, sh2]]]
                    ]
                ]
            ]
        ]
    ].

%% Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
%% and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
xa_air_rt_w1n_ryu_format_routines() ->
    [
        [
            routine,
            "rt_ryu_format",
            [[abs_bits, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ieee_exp, i64, [shr, abs_bits, 52]]],
                ['if', ['u>=', ['-', ieee_exp, 872], 421], [tailcall, "rt_ryu", abs_bits, sign, buf]],
                [
                    'let*',
                    [
                        [ieee_mant, i64, ['and', abs_bits, 4503599627370495]],
                        [m2, i64, ['or', ieee_mant, 4503599627370496]],
                        [e2, i64, ['-', ieee_exp, 1077]],
                        [mm_shift, i64, [select, ['!=', ieee_mant, 0], 1, 0]],
                        [even, i64, ['xor', ['and', ieee_mant, 1], 1]],
                        [mv, i64, [shl, m2, 2]],
                        [ix, i64, 0],
                        [tbl, i64, 0],
                        [jf, i64, ['or', [shl, sign, 8], ['or', [shl, even, 9], [shl, mm_shift, 13]]]]
                    ],
                    [
                        'if',
                        ['>=', e2, 0],
                        [
                            'let',
                            [[q, i64, ['-', [shr, ['*', e2, 78913], 18], [select, ['>', e2, 3], 1, 0]]]],
                            ['set!', ix, q],
                            ['set!', tbl, ['val->i64', [data, "rt_d_w1n_ryu_hot_inv"]]],
                            [
                                'set!',
                                jf,
                                ['or', jf, ['or', ['+', ['-', ['+', [shr, ['*', q, 1217359], 19], q], e2], 61], [shl, q, 16]]]
                            ],
                            [
                                'if',
                                ['<=', q, 21],
                                [
                                    'let*',
                                    [
                                        [dp, ptr, ['ptr+', ['i64->ptr', ['val->i64', [data, "rt_d_w1n_p5div"]]], [shl, q, 4]]],
                                        [inv, i64, [load, i64, dp, 0]],
                                        [lim, i64, [load, i64, dp, 8]]
                                    ],
                                    [
                                        'if',
                                        ['u<=', ['*', mv, -3689348814741910323], 3689348814741910323],
                                        ['if', ['u<=', ['*', mv, inv], lim], ['set!', jf, ['or', jf, 1024]]],
                                        [
                                            'if',
                                            ['!=', even, 0],
                                            ['if', ['u<=', ['*', ['-', mv, ['+', 1, mm_shift]], inv], lim], ['set!', jf, ['or', jf, 2048]]],
                                            ['if', ['u<=', ['*', ['+', mv, 2], inv], lim], ['set!', jf, ['or', jf, 4096]]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [ae2, i64, ['-', 0, e2]],
                                [q, i64, ['-', [shr, ['*', ae2, 732923], 20], [select, ['>', ae2, 1], 1, 0]]],
                                [ii, i64, ['-', ae2, q]]
                            ],
                            ['set!', ix, ii],
                            ['set!', tbl, ['val->i64', [data, "rt_d_w1n_ryu_hot_pos"]]],
                            [
                                'set!',
                                jf,
                                ['or', jf, ['or', ['+', ['-', q, [shr, ['*', ii, 1217359], 19]], 60], [shl, ['+', q, e2], 16]]]
                            ],
                            [
                                'if',
                                ['<=', q, 1],
                                ['set!', jf, ['or', jf, [select, ['!=', even, 0], 3072, 5120]]],
                                [
                                    'if',
                                    ['<', q, 63],
                                    ['if', ['==', ['and', mv, ['-', [shl, 1, q], 1]], 0], ['set!', jf, ['or', jf, 1024]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [ep, ptr, ['ptr+', ['i64->ptr', tbl], [shl, ix, 4]]],
                            [elo, i64, [load, i64, ep, 0]],
                            [ehi, i64, [load, i64, ep, 8]],
                            [jj, i64, ['and', jf, 63]],
                            [sh, i64, ['-', 64, jj]],
                            [rl, i64, ['*', mv, ehi]],
                            [rh, i64, [umulh, mv, ehi]],
                            [rm, i64, ['+', rl, [umulh, mv, elo]]],
                            [vr, i64, ['or', [shr, rm, jj], [shl, ['+', rh, [select, ['u<', rm, rl], 1, 0]], sh]]],
                            [mp, i64, ['+', mv, 2]],
                            [pl, i64, ['*', mp, ehi]],
                            [ph, i64, [umulh, mp, ehi]],
                            [pm, i64, ['+', pl, [umulh, mp, elo]]],
                            [
                                vp,
                                i64,
                                [
                                    '-',
                                    ['or', [shr, pm, jj], [shl, ['+', ph, [select, ['u<', pm, pl], 1, 0]], sh]],
                                    ['and', [shr, jf, 12], 1]
                                ]
                            ],
                            [mn, i64, ['-', mv, ['+', 1, ['and', [shr, jf, 13], 1]]]],
                            [nl, i64, ['*', mn, ehi]],
                            [nh, i64, [umulh, mn, ehi]],
                            [nm, i64, ['+', nl, [umulh, mn, elo]]]
                        ],
                        [
                            tailcall,
                            "rt_w1n_ryu_shorten",
                            vr,
                            vp,
                            ['or', [shr, nm, jj], [shl, ['+', nh, [select, ['u<', nm, nl], 1, 0]], sh]],
                            jf,
                            buf
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ryu",
            [[abs_bits, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ieee_exp, i64, [shr, abs_bits, 52]],
                    [ieee_mant, i64, ['and', abs_bits, 4503599627370495]],
                    [m2, i64, [select, ['==', ieee_exp, 0], ieee_mant, ['or', ieee_mant, 4503599627370496]]],
                    [e2, i64, ['-', [select, ['==', ieee_exp, 0], 1, ieee_exp], 1077]],
                    [mm_shift, i64, [select, ['or', ['!=', ieee_mant, 0], ['u<=', ieee_exp, 1]], 1, 0]],
                    [even, i64, ['xor', ['and', ieee_mant, 1], 1]],
                    [mv, i64, [shl, m2, 2]],
                    [ix, i64, 0],
                    [jf, i64, ['or', [shl, sign, 8], ['or', [shl, even, 9], [shl, mm_shift, 13]]]]
                ],
                [
                    'if',
                    ['>=', e2, 0],
                    [
                        'let',
                        [[q, i64, ['-', [shr, ['*', e2, 78913], 18], [select, ['>', e2, 3], 1, 0]]]],
                        ['set!', ix, q],
                        [
                            'set!',
                            jf,
                            ['or', jf, ['or', ['+', ['-', ['+', [shr, ['*', q, 1217359], 19], q], e2], 61], [shl, q, 16]]]
                        ],
                        [
                            'if',
                            ['<=', q, 21],
                            [
                                'let*',
                                [
                                    [dp, ptr, ['ptr+', ['i64->ptr', ['val->i64', [data, "rt_d_w1n_p5div"]]], [shl, q, 4]]],
                                    [inv, i64, [load, i64, dp, 0]],
                                    [lim, i64, [load, i64, dp, 8]]
                                ],
                                [
                                    'if',
                                    ['u<=', ['*', mv, -3689348814741910323], 3689348814741910323],
                                    ['if', ['u<=', ['*', mv, inv], lim], ['set!', jf, ['or', jf, 1024]]],
                                    [
                                        'if',
                                        ['!=', even, 0],
                                        ['if', ['u<=', ['*', ['-', mv, ['+', 1, mm_shift]], inv], lim], ['set!', jf, ['or', jf, 2048]]],
                                        ['if', ['u<=', ['*', ['+', mv, 2], inv], lim], ['set!', jf, ['or', jf, 4096]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [ae2, i64, ['-', 0, e2]],
                            [q, i64, ['-', [shr, ['*', ae2, 732923], 20], [select, ['>', ae2, 1], 1, 0]]],
                            [ii, i64, ['-', ae2, q]]
                        ],
                        ['set!', ix, ii],
                        [
                            'set!',
                            jf,
                            ['or', jf, ['or', ['+', ['-', q, [shr, ['*', ii, 1217359], 19]], 60], [shl, ['+', q, e2], 16]]]
                        ],
                        [
                            'if',
                            ['<=', q, 1],
                            ['set!', jf, ['or', jf, [select, ['!=', even, 0], 3072, 5120]]],
                            [
                                'if',
                                ['<', q, 63],
                                ['if', ['==', ['and', mv, ['-', [shl, 1, q], 1]], 0], ['set!', jf, ['or', jf, 1024]]]
                            ]
                        ]
                    ]
                ],
                [
                    'let-mv',
                    [[elo, i64], [ehi, i64]],
                    [call, "rt_ryu_ent_mv", ix, [select, ['>=', e2, 0], 1, 0]],
                    [
                        'let*',
                        [
                            [jj, i64, ['and', jf, 63]],
                            [sh, i64, ['-', 64, jj]],
                            [rl, i64, ['*', mv, ehi]],
                            [rh, i64, [umulh, mv, ehi]],
                            [rm, i64, ['+', rl, [umulh, mv, elo]]],
                            [vr, i64, ['or', [shr, rm, jj], [shl, ['+', rh, [select, ['u<', rm, rl], 1, 0]], sh]]],
                            [mp, i64, ['+', mv, 2]],
                            [pl, i64, ['*', mp, ehi]],
                            [ph, i64, [umulh, mp, ehi]],
                            [pm, i64, ['+', pl, [umulh, mp, elo]]],
                            [
                                vp,
                                i64,
                                [
                                    '-',
                                    ['or', [shr, pm, jj], [shl, ['+', ph, [select, ['u<', pm, pl], 1, 0]], sh]],
                                    ['and', [shr, jf, 12], 1]
                                ]
                            ],
                            [mn, i64, ['-', mv, ['+', 1, ['and', [shr, jf, 13], 1]]]],
                            [nl, i64, ['*', mn, ehi]],
                            [nh, i64, [umulh, mn, ehi]],
                            [nm, i64, ['+', nl, [umulh, mn, elo]]]
                        ],
                        [
                            tailcall,
                            "rt_w1n_ryu_shorten",
                            vr,
                            vp,
                            ['or', [shr, nm, jj], [shl, ['+', nh, [select, ['u<', nm, nl], 1, 0]], sh]],
                            jf,
                            buf
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
%% Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
xa_air_rt_w1n_ryu_emit_fast_routines() ->
    [
        [
            routine,
            "rt_ryu_emit_digits",
            [[vr, i64], [e10_tot, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>=', vr, 100000000], [tailcall, "rt_w1n_ryu_emit_long", vr, e10_tot, sign, buf]],
            [
                'let*',
                [
                    [
                        olen,
                        i64,
                        [
                            'if',
                            ['u<', vr, 10000],
                            ['if', ['u<', vr, 100], [select, ['u<', vr, 10], 1, 2], [select, ['u<', vr, 1000], 3, 4]],
                            [
                                'if',
                                ['u<', vr, 1000000],
                                [select, ['u<', vr, 100000], 5, 6],
                                [select, ['u<', vr, 10000000], 7, 8]
                            ]
                        ]
                    ],
                    [exp, i64, ['-', ['+', e10_tot, olen], 1]]
                ],
                ['if', ['u>=', ['+', exp, 4], 19], [tailcall, "rt_w1n_ryu_emit_sci", vr, olen, exp, sign, buf]],
                [
                    'let*',
                    [
                        [p, ptr, ['ptr+', buf, sign]],
                        [sw_h, i64, [shr, ['*', vr, 109951163], 40]],
                        [sw_v, i64, ['or', sw_h, [shl, ['-', vr, ['*', sw_h, 10000]], 32]]],
                        [sw_t, i64, ['and', [shr, ['*', sw_v, 10486], 20], 545460846719]],
                        [sw_w, i64, ['+', [shl, sw_v, 16], ['*', sw_t, -6553599]]],
                        [sw_d, i64, ['and', [shr, ['*', sw_w, 103], 10], 4222189076152335]],
                        [sw_o, i64, ['+', ['+', [shl, sw_w, 8], ['*', sw_d, -2559]], 3472328296227680304]]
                    ],
                    [
                        'if',
                        ['u<', exp, 15],
                        [
                            'let',
                            [[int_d, i64, ['+', exp, 1]]],
                            [
                                'if',
                                ['u<=', olen, int_d],
                                [
                                    progn,
                                    [store, i64, p, ['-', olen, 8], sw_o],
                                    [store, i64, p, olen, 3472328296227680304],
                                    [store, i64, p, ['+', olen, 8], 3472328296227680304],
                                    [store, i16, p, int_d, [trunc, i16, 12334]],
                                    ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                                    [ret, ['+', ['+', sign, int_d], 2]]
                                ],
                                [
                                    'let',
                                    [[d0, i64, [shr, sw_o, [shl, ['-', 8, olen], 3]]]],
                                    [store, i64, p, 0, d0],
                                    [store, i64, p, ['+', int_d, 1], [shr, d0, [shl, int_d, 3]]],
                                    [store, i8, p, int_d, [trunc, i8, 46]],
                                    ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                                    [ret, ['+', ['+', sign, olen], 1]]
                                ]
                            ]
                        ],
                        [
                            progn,
                            [store, i64, p, 0, 3472328296227680304],
                            [store, i64, p, ['-', ['-', ['+', olen, 1], exp], 8], sw_o],
                            [store, i16, p, 0, [trunc, i16, 11824]],
                            ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                            [ret, ['-', ['+', ['+', sign, olen], 1], exp]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_ryu_emit_sci",
            [[vr, i64], [olen, i64], [exp, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['ptr+', buf, sign]],
                    [kk, i64, [select, ['==', olen, 1], 2, olen]],
                    [xx, i64, [select, ['==', olen, 1], ['*', vr, 10], vr]],
                    [aexp, i64, [select, ['<', exp, 0], ['-', 0, exp], exp]],
                    [ew, i64, ['or', 101, [shl, [select, ['<', exp, 0], 45, 43], 8]]],
                    [el, i64, 3]
                ],
                [
                    'if',
                    ['u<', aexp, 10],
                    ['set!', ew, ['or', ew, [shl, ['+', aexp, 48], 16]]],
                    [
                        'if',
                        ['u<', aexp, 100],
                        [
                            'let',
                            [[true, i64, [shr, ['*', aexp, 103], 10]]],
                            [
                                'set!',
                                ew,
                                ['or', ew, ['or', [shl, ['+', true, 48], 16], [shl, ['+', ['-', aexp, ['*', true, 10]], 48], 24]]]
                            ],
                            ['set!', el, 4]
                        ],
                        [
                            'let*',
                            [
                                [h, i64, [shr, ['*', aexp, 5243], 19]],
                                [r, i64, ['-', aexp, ['*', h, 100]]],
                                [true, i64, [shr, ['*', r, 103], 10]]
                            ],
                            [
                                'set!',
                                ew,
                                [
                                    'or',
                                    ew,
                                    [
                                        'or',
                                        [shl, ['+', h, 48], 16],
                                        ['or', [shl, ['+', true, 48], 24], [shl, ['+', ['-', r, ['*', true, 10]], 48], 32]]
                                    ]
                                ]
                            ],
                            ['set!', el, 5]
                        ]
                    ]
                ],
                [
                    'let',
                    [[rx, i64, xx], [rk, i64, kk], [re, ptr, ['ptr+', p, ['+', kk, 1]]]],
                    [
                        while,
                        ['>', rk, 0],
                        [
                            'let*',
                            [
                                [q, i64, [shr, [umulh, rx, -6067343680855748867], 26]],
                                [rr, i64, ['-', rx, ['*', q, 100000000]]],
                                [sw_h, i64, [shr, ['*', rr, 109951163], 40]],
                                [sw_v, i64, ['or', sw_h, [shl, ['-', rr, ['*', sw_h, 10000]], 32]]],
                                [sw_t, i64, ['and', [shr, ['*', sw_v, 10486], 20], 545460846719]],
                                [sw_w, i64, ['+', [shl, sw_v, 16], ['*', sw_t, -6553599]]],
                                [sw_d, i64, ['and', [shr, ['*', sw_w, 103], 10], 4222189076152335]],
                                [dw, i64, ['+', ['+', [shl, sw_w, 8], ['*', sw_d, -2559]], 3472328296227680304]]
                            ],
                            [store, i64, re, -8, dw],
                            ['set!', rx, q],
                            ['set!', re, ['ptr+', re, -8]],
                            ['set!', rk, ['-', rk, 8]]
                        ]
                    ]
                ],
                [store, i16, p, 0, [trunc, i16, ['or', [zext, i64, [load, i8, p, 1]], 11776]]],
                [store, i64, p, ['+', kk, 1], ew],
                ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                [ret, ['+', ['+', ['+', sign, kk], 1], el]]
            ]
        ]
    ].

%% Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
%% (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
xa_air_rt_w1n_ryu_emit_long_routines() ->
    [
        [
            routine,
            "rt_w1n_ryu_emit_long",
            [[vr, i64], [e10_tot, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hi, i64, [shr, [umulh, vr, -6067343680855748867], 26]],
                    [lo, i64, ['-', vr, ['*', hi, 100000000]]]
                ],
                ['if', ['u>=', hi, 100000000], [tailcall, "rt_w1n_ryu_emit_d17", vr, hi, lo, e10_tot, sign, buf]],
                [
                    'let*',
                    [
                        [
                            hi_len,
                            i64,
                            [
                                'if',
                                ['u<', hi, 10000],
                                ['if', ['u<', hi, 100], [select, ['u<', hi, 10], 1, 2], [select, ['u<', hi, 1000], 3, 4]],
                                [
                                    'if',
                                    ['u<', hi, 1000000],
                                    [select, ['u<', hi, 100000], 5, 6],
                                    [select, ['u<', hi, 10000000], 7, 8]
                                ]
                            ]
                        ],
                        [olen, i64, ['+', hi_len, 8]],
                        [exp, i64, ['-', ['+', e10_tot, olen], 1]]
                    ],
                    ['if', ['u>=', ['+', exp, 4], 19], [tailcall, "rt_w1n_ryu_emit_sci", vr, olen, exp, sign, buf]],
                    [
                        'let*',
                        [
                            [p, ptr, ['ptr+', buf, sign]],
                            [h1, i64, [shr, ['*', hi, 109951163], 40]],
                            [hv, i64, ['or', h1, [shl, ['-', hi, ['*', h1, 10000]], 32]]],
                            [ht, i64, ['and', [shr, ['*', hv, 10486], 20], 545460846719]],
                            [hw, i64, ['+', [shl, hv, 16], ['*', ht, -6553599]]],
                            [hd, i64, ['and', [shr, ['*', hw, 103], 10], 4222189076152335]],
                            [sw_hi, i64, ['+', ['+', [shl, hw, 8], ['*', hd, -2559]], 3472328296227680304]],
                            [d_hi, i64, [shr, sw_hi, [shl, ['-', 8, hi_len], 3]]],
                            [l1, i64, [shr, ['*', lo, 109951163], 40]],
                            [lv, i64, ['or', l1, [shl, ['-', lo, ['*', l1, 10000]], 32]]],
                            [lt, i64, ['and', [shr, ['*', lv, 10486], 20], 545460846719]],
                            [lw, i64, ['+', [shl, lv, 16], ['*', lt, -6553599]]],
                            [ld, i64, ['and', [shr, ['*', lw, 103], 10], 4222189076152335]],
                            [sw_lo, i64, ['+', ['+', [shl, lw, 8], ['*', ld, -2559]], 3472328296227680304]]
                        ],
                        [
                            'if',
                            ['u<', exp, 15],
                            [
                                'let',
                                [[int_d, i64, ['+', exp, 1]]],
                                [
                                    'if',
                                    ['u<=', olen, int_d],
                                    [
                                        progn,
                                        [store, i64, p, 0, d_hi],
                                        [store, i64, p, hi_len, sw_lo],
                                        [store, i64, p, olen, 3472328296227680304],
                                        [store, i16, p, int_d, [trunc, i16, 12334]],
                                        ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                                        [ret, ['+', ['+', sign, int_d], 2]]
                                    ],
                                    [
                                        progn,
                                        [store, i64, p, 0, d_hi],
                                        [
                                            'if',
                                            ['u<=', int_d, hi_len],
                                            [
                                                progn,
                                                ['if', ['u<', int_d, hi_len], [store, i64, p, ['+', int_d, 1], [shr, d_hi, [shl, int_d, 3]]]],
                                                [store, i64, p, ['+', hi_len, 1], sw_lo]
                                            ],
                                            [
                                                progn,
                                                [store, i64, p, hi_len, sw_lo],
                                                [store, i64, p, ['+', int_d, 1], [shr, sw_lo, [shl, ['-', int_d, hi_len], 3]]]
                                            ]
                                        ],
                                        [store, i8, p, int_d, [trunc, i8, 46]],
                                        ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                                        [ret, ['+', ['+', sign, olen], 1]]
                                    ]
                                ]
                            ],
                            [
                                progn,
                                [store, i64, p, 0, 3472328296227680304],
                                [store, i64, p, ['-', 1, exp], d_hi],
                                [store, i64, p, ['+', ['-', 1, exp], hi_len], sw_lo],
                                [store, i16, p, 0, [trunc, i16, 11824]],
                                ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                                [ret, ['-', ['+', ['+', sign, olen], 1], exp]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_ryu_emit_d17",
            [[vr, i64], [q1, i64], [r0, i64], [e10_tot, i64], [sign, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[exp, i64, ['+', e10_tot, 16]]],
                ['if', ['u>=', ['+', exp, 4], 19], [tailcall, "rt_w1n_ryu_emit_sci", vr, 17, exp, sign, buf]],
                [
                    'let*',
                    [
                        [p, ptr, ['ptr+', buf, sign]],
                        [d0, i64, [shr, [umulh, q1, -6067343680855748867], 26]],
                        [r1, i64, ['-', q1, ['*', d0, 100000000]]],
                        [m1, i64, [shr, ['*', r1, 109951163], 40]],
                        [mv, i64, ['or', m1, [shl, ['-', r1, ['*', m1, 10000]], 32]]],
                        [mt, i64, ['and', [shr, ['*', mv, 10486], 20], 545460846719]],
                        [mw, i64, ['+', [shl, mv, 16], ['*', mt, -6553599]]],
                        [md, i64, ['and', [shr, ['*', mw, 103], 10], 4222189076152335]],
                        [sw_mid, i64, ['+', ['+', [shl, mw, 8], ['*', md, -2559]], 3472328296227680304]],
                        [l1, i64, [shr, ['*', r0, 109951163], 40]],
                        [lv, i64, ['or', l1, [shl, ['-', r0, ['*', l1, 10000]], 32]]],
                        [lt, i64, ['and', [shr, ['*', lv, 10486], 20], 545460846719]],
                        [lw, i64, ['+', [shl, lv, 16], ['*', lt, -6553599]]],
                        [ld, i64, ['and', [shr, ['*', lw, 103], 10], 4222189076152335]],
                        [sw_lo, i64, ['+', ['+', [shl, lw, 8], ['*', ld, -2559]], 3472328296227680304]]
                    ],
                    [
                        'if',
                        ['u<', exp, 15],
                        [
                            'let',
                            [[int_d, i64, ['+', exp, 1]]],
                            [store, i8, p, 0, [trunc, i8, ['+', d0, 48]]],
                            [store, i64, p, 1, sw_mid],
                            [
                                'if',
                                ['u<=', int_d, 9],
                                [
                                    'let',
                                    [[mid_k, i64, ['-', int_d, 1]]],
                                    ['if', ['u<', mid_k, 8], [store, i64, p, ['+', int_d, 1], [shr, sw_mid, [shl, mid_k, 3]]]],
                                    [store, i64, p, 10, sw_lo]
                                ],
                                [
                                    progn,
                                    [store, i64, p, 9, sw_lo],
                                    [store, i64, p, ['+', int_d, 1], [shr, sw_lo, [shl, ['-', int_d, 9], 3]]]
                                ]
                            ],
                            [store, i8, p, int_d, [trunc, i8, 46]],
                            ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                            [ret, ['+', sign, 18]]
                        ],
                        [
                            progn,
                            [store, i64, p, 0, 3472328296227680304],
                            [store, i8, p, ['-', 1, exp], [trunc, i8, ['+', d0, 48]]],
                            [store, i64, p, ['-', 2, exp], sw_mid],
                            [store, i64, p, ['-', 10, exp], sw_lo],
                            [store, i16, p, 0, [trunc, i16, 11824]],
                            ['if', ['!=', sign, 0], [store, i8, buf, 0, [trunc, i8, 45]]],
                            [ret, ['-', ['+', sign, 18], exp]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
%% to the coercer; cold cases still perform the original left-to-right coercions.
xa_air_rt_w1n_f64_binop(Name, SlowName, Op, Pred) ->
    ApplyOp = case al_truthy(Pred) of
        true -> [ret, ['if', [Op, fa, fb], ['$alien:sym:true'], [nil]]];
        false -> [tailcall, "rt_f64_box", [Op, fa, fb]]
    end,
    [
        [
            routine,
            Name,
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'let',
                    [[fa, f64, [f, 0.0]], [fb, f64, [f, 0.0]]],
                    [
                        'if',
                        ['==', ['and', wa, 7], 0],
                        ['set!', fa, ['i64->f64', [sar, wa, 3]]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['and', wa, 7], 5],
                                ['==', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 216]
                            ],
                            ['set!', fa, [load, f64, ['i64->ptr', ['-', wa, 5]], 8]],
                            [tailcall, SlowName, a, b]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['and', wb, 7], 0],
                        ['set!', fb, ['i64->f64', [sar, wb, 3]]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['and', wb, 7], 5],
                                ['==', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 216]
                            ],
                            ['set!', fb, [load, f64, ['i64->ptr', ['-', wb, 5]], 8]],
                            [tailcall, SlowName, a, b]
                        ]
                    ],
                    ApplyOp
                ]
            ]
        ],
        [
            routine,
            SlowName,
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[fa, f64, [call, "rt_f64_unbox", a]], [fb, f64, [call, "rt_f64_unbox", b]]], ApplyOp]
        ]
    ].

%% Keep the arithmetic and ordered predicates on the same dispatch path.
xa_air_rt_w1n_f64_binops() ->
    (xa_air_rt_w1n_f64_binop("rt_b_f64_add", "rt_w1n_f64_add_slow", fadd, nil) ++ (xa_air_rt_w1n_f64_binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", fsub, nil) ++ (xa_air_rt_w1n_f64_binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", fmul, nil) ++ (xa_air_rt_w1n_f64_binop("rt_b_f64_div", "rt_w1n_f64_div_slow", fdiv, nil) ++ (xa_air_rt_w1n_f64_binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", 'f<', true) ++ (xa_air_rt_w1n_f64_binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", 'f>', true) ++ xa_air_rt_w1n_f64_binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", 'f==', true))))))).

%% Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
%% (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
xa_air_rt_w1n_store_d8_stmt(R, TblI, Dst, Off) ->
    ['let*', xa_air_rt_w1n_swar8_binds(R, d8_w), [store, i64, Dst, Off, d8_w]].

%% Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores.
xa_air_rt_w1n_store_d4_stmt(X, TblI, Dst) ->
    [
        'if',
        ['u<', X, 100],
        [
            'if',
            ['u<', X, 10],
            [store, i8, Dst, 0, [trunc, i8, ['+', X, 48]]],
            [store, i16, Dst, 0, [load, i16, ['i64->ptr', ['+', TblI, [shl, X, 1]]], 0]]
        ],
        [
            'let*',
            [[d4_h, i64, [shr, ['*', X, 5243], 19]], [d4_l, i64, ['-', X, ['*', d4_h, 100]]]],
            [
                'if',
                ['u<', d4_h, 10],
                [
                    progn,
                    [store, i8, Dst, 0, [trunc, i8, ['+', d4_h, 48]]],
                    [store, i16, Dst, 1, [load, i16, ['i64->ptr', ['+', TblI, [shl, d4_l, 1]]], 0]]
                ],
                [
                    progn,
                    [store, i16, Dst, 0, [load, i16, ['i64->ptr', ['+', TblI, [shl, d4_h, 1]]], 0]],
                    [store, i16, Dst, 2, [load, i16, ['i64->ptr', ['+', TblI, [shl, d4_l, 1]]], 0]]
                ]
            ]
        ]
    ].

%% Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
%% table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
xa_air_rt_w1n_fmt_u64_d8_routine() ->
    [
        routine,
        "rt_w1n_fmt_u64_d8",
        [[u, i64], [neg, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['u<', u, 1000000],
            [
                'let*',
                [
                    [tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]],
                    [q, i64, [shr, ['*', u, 109951163], 40]],
                    [r, i64, ['-', u, ['*', q, 10000]]],
                    [rhi, i64, [shr, ['*', r, 5243], 19]],
                    [rlo, i64, ['-', r, ['*', rhi, 100]]],
                    [
                        lo4,
                        i64,
                        [
                            'or',
                            [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, rhi, 1]]], 0]],
                            [shl, [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, rlo, 1]]], 0]], 16]
                        ]
                    ],
                    [out_d, i64, 0],
                    [slen, i64, 0]
                ],
                [
                    'if',
                    ['u<', q, 10],
                    [progn, ['set!', out_d, ['or', ['+', q, 48], [shl, lo4, 8]]], ['set!', slen, 5]],
                    [
                        progn,
                        [
                            'set!',
                            out_d,
                            ['or', [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, q, 1]]], 0]], [shl, lo4, 16]]
                        ],
                        ['set!', slen, 6]
                    ]
                ],
                [
                    'if',
                    ['!=', neg, 0],
                    [progn, ['set!', out_d, ['or', [shl, out_d, 8], 45]], ['set!', slen, ['+', slen, 1]]]
                ],
                [
                    'let*',
                    [[hp, i64, ['hp-get']], ['end', i64, ['+', hp, 24]]],
                    [
                        'if',
                        ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                        [tailcall, "rt_w1n_fmt_short_slow", out_d, slen]
                    ],
                    ['hp-set', 'end'],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', hp]]],
                        [store, i64, p, 0, 6160],
                        [store, i64, p, 8, slen],
                        [store, i64, p, 16, out_d],
                        [ret, ['i64->val', ['or', hp, 2]]]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [sw_h, i64, [shr, ['*', u, 109951163], 40]],
                    [sw_v, i64, ['or', sw_h, [shl, ['-', u, ['*', sw_h, 10000]], 32]]],
                    [sw_t, i64, ['and', [shr, ['*', sw_v, 10486], 20], 545460846719]],
                    [sw_w, i64, ['+', [shl, sw_v, 16], ['*', sw_t, -6553599]]],
                    [sw_d, i64, ['and', [shr, ['*', sw_w, 103], 10], 4222189076152335]],
                    [sw_o, i64, ['+', ['+', [shl, sw_w, 8], ['*', sw_d, -2559]], 3472328296227680304]]
                ],
                [
                    'if',
                    ['u<', u, 10000000],
                    [
                        'let',
                        [[digits, i64, [shr, sw_o, 8]], [hp, i64, ['hp-get']]],
                        [
                            'if',
                            ['==', neg, 0],
                            [
                                'let',
                                [['end', i64, ['+', hp, 24]]],
                                [
                                    'if',
                                    ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                                    [tailcall, "rt_w1n_fmt_short_slow", digits, 7]
                                ],
                                ['hp-set', 'end'],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', hp]]],
                                    [store, i64, p, 0, 6160],
                                    [store, i64, p, 8, 7],
                                    [store, i64, p, 16, digits],
                                    [ret, ['i64->val', ['or', hp, 2]]]
                                ]
                            ],
                            [
                                'let',
                                [[out_d, i64, ['or', [shl, digits, 8], 45]], ['end', i64, ['+', hp, 32]]],
                                [
                                    'if',
                                    ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                                    [tailcall, "rt_w1n_fmt_short_slow", out_d, 8]
                                ],
                                ['hp-set', 'end'],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', hp]]],
                                    [store, i64, p, 0, 8208],
                                    [store, i64, p, 8, 8],
                                    [store, i64, p, 16, out_d],
                                    [store, i64, p, 24, 0],
                                    [ret, ['i64->val', ['or', hp, 2]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [[hp, i64, ['hp-get']], ['end', i64, ['+', hp, 32]]],
                        [
                            'if',
                            ['==', neg, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                                    [tailcall, "rt_w1n_fmt_short_slow", sw_o, 8]
                                ],
                                ['hp-set', 'end'],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', hp]]],
                                    [store, i64, p, 0, 8208],
                                    [store, i64, p, 8, 8],
                                    [store, i64, p, 16, sw_o],
                                    [store, i64, p, 24, 0],
                                    [ret, ['i64->val', ['or', hp, 2]]]
                                ]
                            ],
                            [
                                progn,
                                [
                                    'if',
                                    ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                                    [tailcall, "rt_w1n_fmt_neg8_slow", sw_o]
                                ],
                                ['hp-set', 'end'],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', hp]]],
                                    [store, i64, p, 0, 8208],
                                    [store, i64, p, 8, 9],
                                    [store, i64, p, 24, 0],
                                    [store, i8, p, 16, [trunc, i8, 45]],
                                    [store, i64, p, 17, sw_o],
                                    [ret, ['i64->val', ['or', hp, 2]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
%% (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
%% values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
xa_air_rt_w1n_fmt_u64_long_routine() ->
    [
        routine,
        "rt_w1n_fmt_u64_long",
        [[u, i64], [neg, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [[q1, i64, [shr, [umulh, u, -6067343680855748867], 26]], [r0, i64, ['-', u, ['*', q1, 100000000]]]],
            [
                'if',
                ['u>=', q1, 10000],
                [
                    'if',
                    ['u<', q1, 100000000],
                    [tailcall, "rt_w1n_fmt_u64_d16", q1, r0, neg],
                    [tailcall, "rt_w1n_fmt_u64_d20", q1, r0, neg]
                ]
            ],
            [
                'let*',
                [
                    [
                        hi_len,
                        i64,
                        ['if', ['u<', q1, 100], [select, ['u<', q1, 10], 1, 2], [select, ['u<', q1, 1000], 3, 4]]
                    ],
                    [tot_len, i64, ['+', ['+', hi_len, 8], neg]],
                    [hp, i64, ['hp-get']],
                    ['end', i64, ['+', hp, 32]]
                ],
                [
                    'if',
                    ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                    [tailcall, "rt_w1n_fmt_d16_slow", q1, r0, hi_len, neg]
                ],
                ['hp-set', 'end'],
                [
                    'let*',
                    [
                        [p, ptr, ['i64->ptr', hp]],
                        [p0, ptr, ['ptr+', p, ['+', 16, neg]]],
                        [dst, ptr, ['ptr+', p0, hi_len]],
                        [tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]
                    ],
                    [store, i64, p, 0, 8208],
                    [store, i64, p, 8, tot_len],
                    [store, i64, p, 24, 0],
                    ['if', ['!=', neg, 0], [store, i8, p, 16, [trunc, i8, 45]]],
                    xa_air_rt_w1n_store_d4_stmt(q1, tbl_i, p0),
                    xa_air_rt_w1n_store_d8_stmt(r0, tbl_i, dst, 0),
                    [ret, ['i64->val', ['or', hp, 2]]]
                ]
            ]
        ]
    ].

%% Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
%% (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
xa_air_rt_w1n_fmt_u64_d16_routine() ->
    [
        routine,
        "rt_w1n_fmt_u64_d16",
        [[q1, i64], [r0, i64], [neg, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [qa, i64, [shr, ['*', q1, 109951163], 40]],
                [qb, i64, ['-', q1, ['*', qa, 10000]]],
                [
                    qal,
                    i64,
                    ['if', ['u<', qa, 100], [select, ['u<', qa, 10], 1, 2], [select, ['u<', qa, 1000], 3, 4]]
                ],
                [tot_len, i64, ['+', ['+', qal, 12], neg]],
                [totb, i64, [select, ['u<=', tot_len, 15], 32, 40]],
                [hp, i64, ['hp-get']],
                ['end', i64, ['+', hp, totb]]
            ],
            [
                'if',
                ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                [tailcall, "rt_w1n_fmt_d16_slow", q1, r0, ['+', qal, 4], neg]
            ],
            ['hp-set', 'end'],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', hp]],
                    [p0, ptr, ['ptr+', p, ['+', 16, neg]]],
                    [pb, ptr, ['ptr+', p0, qal]],
                    [tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]
                ],
                [store, i64, p, 0, ['or', [shl, totb, 8], 16]],
                [store, i64, p, 8, tot_len],
                [store, i64, p, ['-', totb, 8], 0],
                ['if', ['!=', neg, 0], [store, i8, p, 16, [trunc, i8, 45]]],
                xa_air_rt_w1n_store_d4_stmt(qa, tbl_i, p0),
                [
                    'let*',
                    [[qbh, i64, [shr, ['*', qb, 5243], 19]], [qbl, i64, ['-', qb, ['*', qbh, 100]]]],
                    [store, i16, pb, 0, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, qbh, 1]]], 0]],
                    [store, i16, pb, 2, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, qbl, 1]]], 0]]
                ],
                xa_air_rt_w1n_store_d8_stmt(r0, tbl_i, pb, 4),
                [ret, ['i64->val', ['or', hp, 2]]]
            ]
        ]
    ].

%% Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
%% bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
xa_air_rt_w1n_fmt_u64_d20_routine() ->
    [
        routine,
        "rt_w1n_fmt_u64_d20",
        [[q1, i64], [r0, i64], [neg, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [q2, i64, [shr, [umulh, q1, -6067343680855748867], 26]],
                [r1, i64, ['-', q1, ['*', q2, 100000000]]],
                [
                    tlen,
                    i64,
                    ['if', ['u<', q2, 100], [select, ['u<', q2, 10], 1, 2], [select, ['u<', q2, 1000], 3, 4]]
                ],
                [tot_len, i64, ['+', ['+', tlen, 16], neg]],
                [hp, i64, ['hp-get']],
                ['end', i64, ['+', hp, 40]]
            ],
            [
                'if',
                ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                [tailcall, "rt_w1n_fmt_d20_slow", q2, r1, r0, tlen, neg]
            ],
            ['hp-set', 'end'],
            [
                'let*',
                [[p, ptr, ['i64->ptr', hp]], [p0, ptr, ['ptr+', p, ['+', 16, neg]]], [dst, ptr, ['ptr+', p0, tlen]]],
                [store, i64, p, 0, 10256],
                [store, i64, p, 8, tot_len],
                [store, i64, p, 32, 0],
                ['if', ['!=', neg, 0], [store, i8, p, 16, [trunc, i8, 45]]],
                [
                    'let',
                    [[tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]],
                    xa_air_rt_w1n_store_d4_stmt(q2, tbl_i, p0),
                    xa_air_rt_w1n_store_d8_stmt(r1, tbl_i, dst, 0),
                    xa_air_rt_w1n_store_d8_stmt(r0, tbl_i, dst, 8)
                ],
                [ret, ['i64->val', ['or', hp, 2]]]
            ]
        ]
    ].

%% Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies.
xa_air_rt_w1n_fmt_d16_slow_routine() ->
    [
        routine,
        "rt_w1n_fmt_d16_slow",
        [[q1, i64], [r0, i64], [hi_len, i64], [neg, i64]],
        '->',
        [val],
        [
            'let*',
            [
                [tot_len, i64, ['+', ['+', hi_len, 8], neg]],
                [s, val, [call, "rt_str_alloc", tot_len]],
                [p, ptr, ['i64->ptr', ['-', ['val->i64', s], 2]]],
                [p0, ptr, ['ptr+', p, ['+', 16, neg]]],
                [tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]
            ],
            ['if', ['!=', neg, 0], [store, i8, p, 16, [trunc, i8, 45]]],
            [
                'if',
                ['u<', q1, 10000],
                xa_air_rt_w1n_store_d4_stmt(q1, tbl_i, p0),
                [
                    'let*',
                    [
                        [qa, i64, [shr, ['*', q1, 109951163], 40]],
                        [qb, i64, ['-', q1, ['*', qa, 10000]]],
                        [qbh, i64, [shr, ['*', qb, 5243], 19]],
                        [qbl, i64, ['-', qb, ['*', qbh, 100]]],
                        [pb, ptr, ['ptr+', p0, ['-', hi_len, 4]]]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(qa, tbl_i, p0),
                    [store, i16, pb, 0, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, qbh, 1]]], 0]],
                    [store, i16, pb, 2, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, qbl, 1]]], 0]]
                ]
            ],
            xa_air_rt_w1n_store_d8_stmt(r0, tbl_i, ['ptr+', p0, hi_len], 0),
            [ret, s]
        ]
    ].

%% Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies.
xa_air_rt_w1n_fmt_d20_slow_routine() ->
    [
        routine,
        "rt_w1n_fmt_d20_slow",
        [[q2, i64], [r1, i64], [r0, i64], [tlen, i64], [neg, i64]],
        '->',
        [val],
        [
            'let*',
            [
                [tot_len, i64, ['+', ['+', tlen, 16], neg]],
                [s, val, [call, "rt_str_alloc", tot_len]],
                [p, ptr, ['i64->ptr', ['-', ['val->i64', s], 2]]],
                [p0, ptr, ['ptr+', p, ['+', 16, neg]]],
                [dst, ptr, ['ptr+', p0, tlen]],
                [tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]
            ],
            ['if', ['!=', neg, 0], [store, i8, p, 16, [trunc, i8, 45]]],
            xa_air_rt_w1n_store_d4_stmt(q2, tbl_i, p0),
            xa_air_rt_w1n_store_d8_stmt(r1, tbl_i, dst, 0),
            xa_air_rt_w1n_store_d8_stmt(r0, tbl_i, dst, 8),
            [ret, s]
        ]
    ].

%% Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_1() ->
    [
        [
            routine,
            "rt_f64_unbox",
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
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                        [ret, [load, f64, ['i64->ptr', ['-', w, 5]], 8]]
                    ]
                ],
                [tailcall, "rt_w1n_f64_unbox_slow", x]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_unbox_slow",
            [[x, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 6], [progn, ['call-void', "rt_err_not_num"], [ret, ['bits->f64', 0]]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 6]],
                        [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                        [lp, ptr, ['i64->ptr', ['+', obj, 24]]]
                    ],
                    [
                        while,
                        ['>', nl, 0],
                        [
                            'if',
                            ['!=', [zext, i64, [load, i32, lp, ['*', ['-', nl, 1], 4]]], 0],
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
                            [l0, i64, [zext, i64, [load, i32, lp, ['*', top_idx, 4]]]],
                            [hi64, i64, [shl, l0, 32]],
                            [lo32, i64, 0],
                            [sticky, i64, 0]
                        ],
                        [
                            'if',
                            ['>=', top_idx, 1],
                            ['set!', hi64, ['or', hi64, [zext, i64, [load, i32, lp, ['*', ['-', top_idx, 1], 4]]]]]
                        ],
                        [
                            'if',
                            ['>=', top_idx, 2],
                            ['set!', lo32, [zext, i64, [load, i32, lp, ['*', ['-', top_idx, 2], 4]]]]
                        ],
                        [
                            'let',
                            [[si, i64, ['-', top_idx, 2]]],
                            [
                                while,
                                ['>', si, 0],
                                ['set!', si, ['-', si, 1]],
                                ['set!', sticky, ['or', sticky, [zext, i64, [load, i32, lp, ['*', si, 4]]]]]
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
            ]
        ],
        [
            routine,
            "rt_b_f64p",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    'if',
                    ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                    [ret, ['$alien:sym:true']],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_sqrt",
            [[a, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[fa, f64, [call, "rt_f64_unbox", a]]], [tailcall, "rt_f64_box", [fsqrt, fa]]]
        ],
        [
            routine,
            "rt_b_f64_floor",
            [[a, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[fa, f64, [call, "rt_f64_unbox", a]]], [tailcall, "rt_f64_box", [ffloor, fa]]]
        ],
        [
            routine,
            "rt_b_f64_ceil",
            [[a, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[fa, f64, [call, "rt_f64_unbox", a]]], [tailcall, "rt_f64_box", [fceil, fa]]]
        ],
        [
            routine,
            "rt_b_f64_trunc",
            [[a, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[fa, f64, [call, "rt_f64_unbox", a]]], [tailcall, "rt_f64_box", [ftrunc, fa]]]
        ],
        [
            routine,
            "rt_b_f64_to_int",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [f, f64, [call, "rt_f64_unbox", x]],
                    [bits, i64, ['f64->bits', f]],
                    [abs_bits, i64, ['and', bits, 9223372036854775807]]
                ],
                [
                    'if',
                    ['u>=', abs_bits, 4890909195324358656],
                    [
                        progn,
                        ['if', ['==', bits, -4332462841530417152], [tailcall, "rt_i64_to_val", -9223372036854775808]],
                        ['call-void', "rt_err_f64_int"],
                        [ret, [nil]]
                    ]
                ],
                [tailcall, "rt_i64_to_val", ['f64->i64', f]]
            ]
        ],
        [
            routine,
            "rt_f64_pow10",
            [[e, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'if',
                ['u<=', e, 22],
                [ret, [loadx, f64, ['i64->ptr', ['val->i64', [data, "rt_d_f64_pow10"]]], e, 8, 0]]
            ],
            [
                'let',
                [
                    [res, f64, ['bits->f64', 4607182418800017408]],
                    [cur, f64, ['bits->f64', 4621819117588971520]],
                    [n, i64, e]
                ],
                [
                    while,
                    ['>', n, 0],
                    ['if', ['!=', ['and', n, 1], 0], ['set!', res, [fmul, res, cur]]],
                    ['set!', n, [shr, n, 1]],
                    ['if', ['>', n, 0], ['set!', cur, [fmul, cur, cur]]]
                ],
                [ret, res]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_2() ->
    [
        [
            routine,
            "rt_b_f64",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [tailcall, "rt_f64_box", ['i64->f64', [sar, w, 3]]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                        ],
                        [ret, x]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 6],
                    ['let', [[f, f64, [call, "rt_w1d_big_to_f64", x]]], [tailcall, "rt_f64_box", f]]
                ],
                ['if', ['==', tg, 2], [tailcall, "rt_f64_parse_str", x]],
                ['call-void', "rt_err_not_num"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_f64_from_i64_u",
            [[x, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [ret, ['i64->f64', [sar, w, 3]]]],
                ['if', ['==', tg, 6], [tailcall, "rt_w1d_big_to_f64", x]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                        [ret, [load, f64, ['i64->ptr', ['-', w, 5]], 8]]
                    ]
                ],
                ['call-void', "rt_err_not_num"],
                [ret, ['bits->f64', 0]]
            ]
        ],
        [
            routine,
            "rt_b_f64_i64",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 0], [tailcall, "rt_f64_box", ['i64->f64', [sar, w, 3]]]],
                [
                    'if',
                    ['==', tg, 6],
                    ['let', [[f, f64, [call, "rt_w1d_big_to_f64", x]]], [tailcall, "rt_f64_box", f]]
                ],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                        ],
                        [ret, x]
                    ]
                ],
                ['call-void', "rt_err_not_num"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_ryu_ent_mv",
            [[q, i64], [is_inv, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'if',
                ['u<', q, 64],
                [
                    'let*',
                    [
                        [
                            base,
                            i64,
                            [
                                'if',
                                ['==', is_inv, 0],
                                ['val->i64', [data, "rt_d_w1n_ryu_hot_pos"]],
                                ['val->i64', [data, "rt_d_w1n_ryu_hot_inv"]]
                            ]
                        ],
                        [p, ptr, ['i64->ptr', ['+', base, [shl, q, 4]]]]
                    ],
                    [ret, [load, i64, p, 0], [load, i64, p, 8]]
                ]
            ],
            [tailcall, "rt_w1n_ryu_ent_cold", q, is_inv]
        ],
        [
            routine,
            "rt_w1n_ryu_ent_cold",
            [[q, i64], [is_inv, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [['rem', i64, 0], [blo, i64, 0], [bhi, i64, 0], [delta, i64, 0], [corr, i64, 0]],
                [
                    'if',
                    ['==', is_inv, 0],
                    [
                        'let*',
                        [
                            [bsp_a, i64, ['val->i64', [data, "rt_d_ryu_bsp"]]],
                            [bsp_p, ptr, ['i64->ptr', bsp_a]],
                            [bi, i64, [shr, ['*', q, 2521], 16]],
                            [bq, i64, ['*', bi, 26]]
                        ],
                        ['set!', 'rem', ['-', q, bq]],
                        ['set!', blo, [load, i64, bsp_p, ['*', bi, 16]]],
                        ['set!', bhi, [load, i64, bsp_p, ['+', ['*', bi, 16], 8]]],
                        ['if', ['==', 'rem', 0], [ret, blo, bhi]],
                        ['set!', delta, ['-', [shr, ['*', q, 1217359], 19], [shr, ['*', bq, 1217359], 19]]],
                        [
                            'let*',
                            [
                                [csp_a, i64, ['val->i64', [data, "rt_d_ryu_csp"]]],
                                [cw, i64, [load, i64, ['i64->ptr', csp_a], ['*', [shr, q, 5], 8]]],
                                [sh, i64, [shl, ['and', q, 31], 1]]
                            ],
                            ['set!', corr, ['and', [shr, cw, sh], 3]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [binv_a, i64, ['val->i64', [data, "rt_d_ryu_binv"]]],
                            [binv_p, ptr, ['i64->ptr', binv_a]],
                            [bi, i64, [shr, ['*', ['+', q, 25], 2521], 16]],
                            [bq, i64, ['*', bi, 26]]
                        ],
                        ['set!', 'rem', ['-', bq, q]],
                        ['set!', blo, [load, i64, binv_p, ['*', bi, 16]]],
                        ['set!', bhi, [load, i64, binv_p, ['+', ['*', bi, 16], 8]]],
                        ['if', ['==', 'rem', 0], [ret, blo, bhi]],
                        ['set!', delta, ['-', [shr, ['*', bq, 1217359], 19], [shr, ['*', q, 1217359], 19]]],
                        ['if', ['==', blo, 0], ['set!', bhi, ['-', bhi, 1]]],
                        ['set!', blo, ['-', blo, 1]],
                        [
                            'let*',
                            [
                                [cinv_a, i64, ['val->i64', [data, "rt_d_ryu_cinv"]]],
                                [cw, i64, [load, i64, ['i64->ptr', cinv_a], ['*', [shr, q, 5], 8]]],
                                [sh, i64, [shl, ['and', q, 31], 1]]
                            ],
                            ['set!', corr, ['+', ['and', [shr, cw, sh], 3], 1]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [p5_p, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ryu_p5"]]]],
                        [p5, i64, [loadx, i64, p5_p, 'rem', 8, 0]],
                        [p0_lo, i64, ['*', blo, p5]],
                        [p0_hi, i64, [umulh, blo, p5]],
                        [p1_lo, i64, ['*', bhi, p5]],
                        [p1_hi, i64, [umulh, bhi, p5]],
                        [mid, i64, ['+', p0_hi, p1_lo]],
                        [carry, i64, ['if', ['u<', mid, p0_hi], 1, 0]],
                        [top, i64, ['+', p1_hi, carry]],
                        [sh_inv, i64, ['-', 64, delta]],
                        [r_lo, i64, ['or', [shr, p0_lo, delta], [shl, mid, sh_inv]]],
                        [r_hi, i64, ['or', [shr, mid, delta], [shl, top, sh_inv]]],
                        [f_lo, i64, ['+', r_lo, corr]],
                        [f_hi, i64, ['+', r_hi, ['if', ['u<', f_lo, r_lo], 1, 0]]]
                    ],
                    [ret, f_lo, f_hi]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_ryu_shorten",
            [[vr, i64], [vp, i64], [vm, i64], [jf, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['and', jf, 3072], 0], [tailcall, "rt_ryu_shorten_slow", vr, vp, vm, jf, buf]],
            [
                'let',
                [
                    [qvp0, i64, [shr, [umulh, vp, -3689348814741910323], 3]],
                    [qvm0, i64, [shr, [umulh, vm, -3689348814741910323], 3]]
                ],
                [
                    'if',
                    ['u<=', qvp0, qvm0],
                    [
                        tailcall,
                        "rt_ryu_emit_digits",
                        ['+', vr, [select, ['==', vr, vm], 1, 0]],
                        [sar, jf, 16],
                        ['and', [shr, jf, 8], 1],
                        buf
                    ]
                ],
                [
                    'let',
                    [
                        [qvp1, i64, [shr, [umulh, qvp0, -3689348814741910323], 3]],
                        [qvm1, i64, [shr, [umulh, qvm0, -3689348814741910323], 3]]
                    ],
                    [
                        'if',
                        ['u<=', qvp1, qvm1],
                        [
                            'let*',
                            [
                                [qvr0, i64, [shr, [umulh, vr, -3689348814741910323], 3]],
                                [ru0, i64, [select, ['u>=', ['-', vr, ['*', qvr0, 10]], 5], 1, 0]]
                            ],
                            [
                                tailcall,
                                "rt_ryu_emit_digits",
                                ['+', qvr0, [select, ['==', qvr0, qvm0], 1, ru0]],
                                ['+', [sar, jf, 16], 1],
                                ['and', [shr, jf, 8], 1],
                                buf
                            ]
                        ]
                    ],
                    [
                        'let',
                        [
                            [qvp2, i64, [shr, [umulh, qvp1, -3689348814741910323], 3]],
                            [qvm2, i64, [shr, [umulh, qvm1, -3689348814741910323], 3]]
                        ],
                        [
                            'if',
                            ['u<=', qvp2, qvm2],
                            [
                                'let*',
                                [
                                    [qvr1, i64, [shr, [umulh, [shr, vr, 2], 2951479051793528259], 2]],
                                    [ru1, i64, [select, ['u>=', ['-', vr, ['*', qvr1, 100]], 50], 1, 0]]
                                ],
                                [
                                    tailcall,
                                    "rt_ryu_emit_digits",
                                    ['+', qvr1, [select, ['==', qvr1, qvm1], 1, ru1]],
                                    ['+', [sar, jf, 16], 2],
                                    ['and', [shr, jf, 8], 1],
                                    buf
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1n_ryu_shorten_long", vr, qvp2, qvm2, ['+', ['and', jf, -16], 196608], buf]
                    ]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_3() ->
    [
        [
            routine,
            "rt_w1n_ryu_shorten_long",
            [[vr_in, i64], [vp_in, i64], [vm_in, i64], [jf_in, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[vp, i64, vp_in], [vm, i64, vm_in], [jf, i64, jf_in]],
                [
                    'let',
                    [
                        [qvp, i64, [shr, [umulh, vp, -6067343680855748867], 26]],
                        [qvm, i64, [shr, [umulh, vm, -6067343680855748867], 26]]
                    ],
                    [
                        'if',
                        ['u>', qvp, qvm],
                        [progn, ['set!', vp, qvp], ['set!', vm, qvm], ['set!', jf, ['+', jf, 524296]]]
                    ]
                ],
                [
                    'let',
                    [
                        [qvp, i64, [shr, [umulh, vp, 3777893186295716171], 11]],
                        [qvm, i64, [shr, [umulh, vm, 3777893186295716171], 11]]
                    ],
                    [
                        'if',
                        ['u>', qvp, qvm],
                        [progn, ['set!', vp, qvp], ['set!', vm, qvm], ['set!', jf, ['+', jf, 262148]]]
                    ]
                ],
                [
                    'let',
                    [
                        [qvp, i64, [shr, [umulh, [shr, vp, 2], 2951479051793528259], 2]],
                        [qvm, i64, [shr, [umulh, [shr, vm, 2], 2951479051793528259], 2]]
                    ],
                    [
                        'if',
                        ['u>', qvp, qvm],
                        [progn, ['set!', vp, qvp], ['set!', vm, qvm], ['set!', jf, ['+', jf, 131074]]]
                    ]
                ],
                [
                    'let',
                    [
                        [qvp, i64, [shr, [umulh, vp, -3689348814741910323], 3]],
                        [qvm, i64, [shr, [umulh, vm, -3689348814741910323], 3]]
                    ],
                    [
                        'if',
                        ['u>', qvp, qvm],
                        [progn, ['set!', vp, qvp], ['set!', vm, qvm], ['set!', jf, ['+', jf, 65537]]]
                    ]
                ],
                [
                    'let',
                    [[vr, i64, [shr, [umulh, [shr, vr_in, 3], 2361183241434822607], 4]], ['rem', i64, ['and', jf, 15]]],
                    ['if', ['!=', ['and', 'rem', 8], 0], ['set!', vr, [shr, [umulh, vr, -6067343680855748867], 26]]],
                    ['if', ['!=', ['and', 'rem', 4], 0], ['set!', vr, [shr, [umulh, vr, 3777893186295716171], 11]]],
                    [
                        'if',
                        ['!=', ['and', 'rem', 2], 0],
                        ['set!', vr, [shr, [umulh, [shr, vr, 2], 2951479051793528259], 2]]
                    ],
                    ['if', ['!=', ['and', 'rem', 1], 0], ['set!', vr, [shr, [umulh, vr, -3689348814741910323], 3]]],
                    [
                        'let*',
                        [
                            [
                                p10,
                                i64,
                                [loadx, i64, ['i64->ptr', ['val->i64', [data, "rt_d_ryu_pow10_u64"]]], ['+', 'rem', 3], 8, 0]
                            ],
                            [ru, i64, [select, ['u>=', ['-', vr_in, ['*', vr, p10]], [shr, p10, 1]], 1, 0]]
                        ],
                        [
                            tailcall,
                            "rt_ryu_emit_digits",
                            ['+', vr, [select, ['==', vr, vm], 1, ru]],
                            [sar, jf, 16],
                            ['and', [shr, jf, 8], 1],
                            buf
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ryu_shorten_slow",
            [[vr_in, i64], [vp_in, i64], [vm_in, i64], [jf, i64], [buf, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [vr, i64, vr_in],
                    [vp, i64, vp_in],
                    [vm, i64, vm_in],
                    [even, i64, ['and', [shr, jf, 9], 1]],
                    [vr_tz, i64, ['and', [shr, jf, 10], 1]],
                    [vm_tz, i64, ['and', [shr, jf, 11], 1]],
                    [removed, i64, 0],
                    [last_rem, i64, 0],
                    [m10, i64, -3689348814741910323]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [
                            [qvp, i64, [shr, [umulh, vp, -6067343680855748867], 26]],
                            [qvm, i64, [shr, [umulh, vm, -6067343680855748867], 26]]
                        ],
                        ['if', ['u<=', qvp, qvm], [break]],
                        [
                            'let*',
                            [
                                [qvr, i64, [shr, [umulh, vr, -6067343680855748867], 26]],
                                [rvr, i64, ['-', vr, ['*', qvr, 100000000]]],
                                [top, i64, [shr, ['*', rvr, 112589991], 50]]
                            ],
                            ['set!', vm_tz, [select, ['==', vm, ['*', qvm, 100000000]], vm_tz, 0]],
                            ['set!', vr_tz, [select, ['and', ['==', last_rem, 0], ['==', rvr, ['*', top, 10000000]]], vr_tz, 0]],
                            ['set!', last_rem, top],
                            ['set!', vr, qvr],
                            ['set!', vp, qvp],
                            ['set!', vm, qvm],
                            ['set!', removed, ['+', removed, 8]]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [qvp4, i64, [shr, [umulh, vp, 3777893186295716171], 11]],
                        [qvm4, i64, [shr, [umulh, vm, 3777893186295716171], 11]]
                    ],
                    [
                        'if',
                        ['u>', qvp4, qvm4],
                        [
                            'let*',
                            [
                                [qvr4, i64, [shr, [umulh, vr, 3777893186295716171], 11]],
                                [rvr4, i64, ['-', vr, ['*', qvr4, 10000]]],
                                [top4, i64, [shr, ['*', rvr4, 67109], 26]]
                            ],
                            ['set!', vm_tz, [select, ['==', vm, ['*', qvm4, 10000]], vm_tz, 0]],
                            ['set!', vr_tz, [select, ['and', ['==', last_rem, 0], ['==', rvr4, ['*', top4, 1000]]], vr_tz, 0]],
                            ['set!', last_rem, top4],
                            ['set!', vr, qvr4],
                            ['set!', vp, qvp4],
                            ['set!', vm, qvm4],
                            ['set!', removed, ['+', removed, 4]]
                        ]
                    ]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[qvp, i64, [shr, [umulh, vp, m10], 3]], [qvm, i64, [shr, [umulh, vm, m10], 3]]],
                        ['if', ['u<=', qvp, qvm], [break]],
                        [
                            'let*',
                            [
                                [vm_rem, i64, ['-', vm, ['*', qvm, 10]]],
                                [qvr, i64, [shr, [umulh, vr, m10], 3]],
                                [vr_rem, i64, ['-', vr, ['*', qvr, 10]]]
                            ],
                            ['set!', vm_tz, [select, ['==', vm_rem, 0], vm_tz, 0]],
                            ['set!', vr_tz, [select, ['==', last_rem, 0], vr_tz, 0]],
                            ['set!', last_rem, vr_rem],
                            ['set!', vr, qvr],
                            ['set!', vp, qvp],
                            ['set!', vm, qvm],
                            ['set!', removed, ['+', removed, 1]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', vm_tz, 0],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let*',
                            [[qvm, i64, [shr, [umulh, vm, m10], 3]], [vm_rem, i64, ['-', vm, ['*', qvm, 10]]]],
                            ['if', ['!=', vm_rem, 0], [break]],
                            ['set!', vr_tz, [select, ['==', last_rem, 0], vr_tz, 0]],
                            [
                                'let*',
                                [
                                    [qvr, i64, [shr, [umulh, vr, m10], 3]],
                                    [vr_rem, i64, ['-', vr, ['*', qvr, 10]]],
                                    [qvp, i64, [shr, [umulh, vp, m10], 3]]
                                ],
                                ['set!', last_rem, vr_rem],
                                ['set!', vr, qvr],
                                ['set!', vp, qvp],
                                ['set!', vm, qvm],
                                ['set!', removed, ['+', removed, 1]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', vr_tz, 0], ['==', last_rem, 5], ['==', ['and', vr, 1], 0]],
                    ['set!', last_rem, 4]
                ],
                [
                    'if',
                    ['or', ['and', ['==', vr, vm], ['or', ['==', even, 0], ['==', vm_tz, 0]]], ['u>=', last_rem, 5]],
                    ['set!', vr, ['+', vr, 1]]
                ],
                [tailcall, "rt_ryu_emit_digits", vr, ['+', [sar, jf, 16], removed], ['and', [shr, jf, 8], 1], buf]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_4() ->
    [
        [
            routine,
            "rt_f64_to_str_raw",
            [[f, f64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [bits, i64, ['f64->bits', f]],
                    [sign, i64, [shr, bits, 63]],
                    [abs_bits, i64, ['and', bits, 9223372036854775807]]
                ],
                [
                    'if',
                    ['u>=', ['-', abs_bits, 1], 9218868437227405311],
                    [tailcall, "rt_w1n_f64_str_special", abs_bits, sign]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [chk, i64, ['+', cur, 48]]],
                    [
                        'if',
                        ['and', ['u>=', chk, cur], ['u<=', chk, ['hl-get']]],
                        [
                            'let*',
                            [
                                [len, i64, [call, "rt_ryu_format", abs_bits, sign, ['i64->ptr', ['+', cur, 16]]]],
                                [totb, i64, ['and', ['+', len, 24], -8]],
                                [pp, ptr, ['i64->ptr', cur]]
                            ],
                            ['hp-set', ['+', cur, totb]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, pp, 8, len],
                            [store, i64, pp, ['+', 16, len], 0],
                            [ret, ['i64->val', ['or', cur, 2]]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1n_f64_str_slow", abs_bits, sign]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_str_special",
            [[abs_bits, i64], [sign, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u>', abs_bits, 9218868437227405312], [ret, [data, "rt_d_nan"]]],
            [
                'if',
                ['==', abs_bits, 9218868437227405312],
                [ret, ['if', ['!=', sign, 0], [data, "rt_d_neg_inf"], [data, "rt_d_inf"]]]
            ],
            [ret, ['if', ['!=', sign, 0], [data, "rt_d_neg_zero"], [data, "rt_d_pos_zero"]]]
        ],
        [
            routine,
            "rt_w1n_f64_str_slow",
            [[abs_bits, i64], [sign, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [buf, ptr, ['ptr+', [alloca, 48], 8]],
                    [buf_i, i64, ['ptr->i64', buf]],
                    [len, i64, [call, "rt_ryu_format", abs_bits, sign, buf]],
                    [out, val, [call, "rt_str_alloc", len]],
                    [src, ptr, ['i64->ptr', buf_i]]
                ],
                [memcpy, ['i64->ptr', ['+', ['val->i64', out], 14]], src, len],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_b_f64_to_str",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['-', w, 5]]]],
                        [
                            'if',
                            ['==', ['and', [load, i64, p, 0], 248], 216],
                            [tailcall, "rt_f64_to_str_raw", [load, f64, p, 8]]
                        ],
                        [tailcall, "rt_w1n_fmt_bad"]
                    ]
                ],
                ['if', ['==', tg, 0], [tailcall, "rt_f64_to_str_raw", ['i64->f64', [sar, w, 3]]]],
                ['if', ['==', tg, 6], [tailcall, "rt_w1n_f64_str_big", x]],
                [tailcall, "rt_w1n_fmt_bad"]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_str_big",
            [[x, val]],
            '->',
            [val],
            [tailcall, "rt_f64_to_str_raw", [call, "rt_f64_unbox", x]]
        ],
        [
            routine,
            "rt_el_core",
            [[w0, i64], [q, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>=', ['+', q, 63], 127], [tailcall, "rt_w1n_el_core_cold", w0, q]],
            [
                'let*',
                [[lz, i64, [clz, w0]], [w, i64, [shl, w0, lz]], [exp2_base, i64, 0], [elo, i64, 0], [ehi, i64, 0]],
                [
                    'if',
                    ['>=', q, 0],
                    [
                        'let',
                        [
                            [k, i64, ['+', [shr, ['*', q, 1217359], 19], 1]],
                            [ep, ptr, ['i64->ptr', ['+', ['val->i64', [data, "rt_d_w1n_ryu_hot_pos"]], [shl, q, 4]]]]
                        ],
                        ['set!', exp2_base, ['+', ['-', ['+', k, q], lz], 10]],
                        ['set!', elo, [load, i64, ep, 0]],
                        ['set!', ehi, [load, i64, ep, 8]]
                    ],
                    [
                        'let*',
                        [
                            [ae, i64, ['-', 0, q]],
                            [k, i64, ['+', [shr, ['*', ae, 1217359], 19], 1]],
                            [ep, ptr, ['i64->ptr', ['+', ['val->i64', [data, "rt_d_w1n_ryu_hot_inv"]], [shl, ae, 4]]]]
                        ],
                        ['set!', exp2_base, ['-', ['-', ['-', 11, lz], ae], k]],
                        ['set!', elo, [load, i64, ep, 0]],
                        ['set!', ehi, [load, i64, ep, 8]]
                    ]
                ],
                [
                    'let*',
                    [
                        [hi_w, i64, ['or', [shl, ehi, 3], [shr, elo, 61]]],
                        [lo_w, i64, [shl, elo, 3]],
                        [p0_hi, i64, [umulh, w, lo_w]],
                        [p1_lo, i64, ['*', w, hi_w]],
                        [p1_hi, i64, [umulh, w, hi_w]],
                        [mid_sum, i64, ['+', p1_lo, p0_hi]],
                        [carry, i64, [select, ['u<', mid_sum, p1_lo], 1, 0]],
                        [upper, i64, ['+', p1_hi, carry]],
                        [u_low9, i64, ['and', upper, 511]]
                    ],
                    ['if', ['and', ['==', u_low9, 511], ['u>=', mid_sum, -16]], [ret, -1]],
                    ['if', ['and', ['==', u_low9, 0], ['u<', mid_sum, 16]], [ret, -1]],
                    [
                        'let*',
                        [[msb, i64, [shr, upper, 63]], [bexp, i64, ['+', ['+', exp2_base, msb], 1075]]],
                        ['if', ['<=', bexp, 0], [ret, -1]],
                        [
                            'let*',
                            [[mant, i64, [shr, upper, ['+', 9, msb]]], [half_bit, i64, ['and', mant, 1]]],
                            ['set!', mant, [shr, ['+', mant, half_bit], 1]],
                            [
                                'if',
                                ['!=', [shr, mant, 53], 0],
                                [progn, ['set!', mant, [shr, mant, 1]], ['set!', bexp, ['+', bexp, 1]]]
                            ],
                            ['if', ['>=', bexp, 2047], [ret, 9218868437227405312]],
                            [ret, ['or', [shl, bexp, 52], ['and', mant, 4503599627370495]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_5() ->
    [
        [
            routine,
            "rt_el_scan",
            [[s, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [os, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', os], 8]],
                    [sp, ptr, ['i64->ptr', ['+', os, 16]]],
                    [i, i64, 0],
                    [neg, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, sp, i]]]],
                        [
                            'if',
                            ['or', ['==', c, 32], ['==', c, 10], ['==', c, 9], ['==', c, 13]],
                            ['set!', i, ['+', i, 1]],
                            [break]
                        ]
                    ]
                ],
                ['if', ['>=', i, slen], [ret, -1]],
                [
                    'let',
                    [[c0, i64, [zext, i64, [load, i8, sp, i]]]],
                    [
                        'if',
                        ['==', c0, 45],
                        [progn, ['set!', neg, 1], ['set!', i, ['+', i, 1]]],
                        ['if', ['==', c0, 43], ['set!', i, ['+', i, 1]]]
                    ]
                ],
                [
                    'let',
                    [[w, i64, 0], [nd, i64, 0], [exp_adj, i64, 0], [trunc_f, i64, 0]],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'let',
                            [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                            ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                            [
                                'if',
                                ['or', ['!=', nd, 0], ['!=', d, 0]],
                                [
                                    'if',
                                    ['<', nd, 19],
                                    [progn, ['set!', w, ['+', ['*', w, 10], d]], ['set!', nd, ['+', nd, 1]]],
                                    [progn, ['set!', exp_adj, ['+', exp_adj, 1]], ['if', ['!=', d, 0], ['set!', trunc_f, 1]]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<', i, slen], ['==', [zext, i64, [load, i8, sp, i]], 46]],
                        [
                            progn,
                            ['set!', i, ['+', i, 1]],
                            [
                                while,
                                ['<', i, slen],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                                    ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                    [
                                        'if',
                                        ['or', ['!=', nd, 0], ['!=', d, 0]],
                                        [
                                            'if',
                                            ['<', nd, 19],
                                            [
                                                progn,
                                                ['set!', w, ['+', ['*', w, 10], d]],
                                                ['set!', nd, ['+', nd, 1]],
                                                ['set!', exp_adj, ['-', exp_adj, 1]]
                                            ],
                                            ['if', ['!=', d, 0], ['set!', trunc_f, 1]]
                                        ],
                                        ['set!', exp_adj, ['-', exp_adj, 1]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[e_val, i64, [call, "rt_w1n_scan_dec_exp", ['+', os, 16], slen, i]]],
                        [
                            'let',
                            [[q, i64, ['+', exp_adj, e_val]]],
                            ['if', ['==', w, 0], [ret, -1]],
                            [
                                'if',
                                ['>', q, 308],
                                [
                                    ret,
                                    ['if', ['!=', neg, 0], ['xor', 9218868437227405312, -9223372036854775808], 9218868437227405312]
                                ]
                            ],
                            ['if', ['<', q, -342], [ret, ['if', ['!=', neg, 0], -9223372036854775808, 0]]],
                            [
                                'let',
                                [[res, i64, [call, "rt_el_core", w, q]]],
                                ['if', ['==', res, -1], [ret, -1]],
                                [
                                    'if',
                                    ['!=', trunc_f, 0],
                                    ['let', [[res2, i64, [call, "rt_el_core", ['+', w, 1], q]]], ['if', ['!=', res, res2], [ret, -1]]]
                                ],
                                ['if', ['!=', neg, 0], ['set!', res, ['xor', res, -9223372036854775808]]],
                                [ret, res]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_big_bitlen",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 0],
                    ['let', [[v, i64, [sar, w, 3]]], ['if', ['<=', v, 0], [ret, 0]], [ret, ['-', 64, [clz, v]]]]
                ],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 6]],
                        [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                        [lp, ptr, ['i64->ptr', ['+', obj, 24]]]
                    ],
                    [
                        while,
                        ['>', nl, 0],
                        [
                            'let',
                            [[top, i64, [zext, i64, [load, i32, lp, ['*', ['-', nl, 1], 4]]]]],
                            [
                                'if',
                                ['!=', top, 0],
                                [ret, ['+', [shl, ['-', nl, 1], 5], ['-', 64, [clz, top]]]],
                                ['set!', nl, ['-', nl, 1]]
                            ]
                        ]
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_big_shl",
            [[x, val], [shift, i64]],
            '->',
            [val],
            ['if', ['or', ['<=', shift, 0], ['==', ['val->i64', x], 0]], [ret, x]],
            [
                'let*',
                [
                    [bx, val, [call, "rt_to_big", x]],
                    [ob0, i64, ['-', ['val->i64', bx], 6]],
                    [nx, i64, [load, i64, ['i64->ptr', ob0], 16]],
                    [sx, i64, [load, i64, ['i64->ptr', ob0], 8]],
                    [ws, i64, [shr, shift, 5]],
                    [bs, i64, ['and', shift, 31]],
                    [out_n, i64, ['+', nx, ['+', ws, 1]]],
                    [out, val, [call, "rt_alloc_big", out_n, sx]],
                    [lx, ptr, ['i64->ptr', ['+', ['-', ['val->i64', bx], 6], 24]]],
                    [lo, ptr, ['i64->ptr', ['+', ['-', ['val->i64', out], 6], 24]]],
                    [i, i64, 0],
                    [carry, i64, 0]
                ],
                [
                    'if',
                    ['==', bs, 0],
                    [
                        while,
                        ['u<', i, nx],
                        [store, i32, lo, ['*', ['+', i, ws], 4], [load, i32, lx, ['*', i, 4]]],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        progn,
                        [
                            while,
                            ['u<', i, nx],
                            [
                                'let*',
                                [[v, i64, [zext, i64, [load, i32, lx, ['*', i, 4]]]], [nv, i64, ['or', [shl, v, bs], carry]]],
                                [store, i32, lo, ['*', ['+', i, ws], 4], [trunc, i32, nv]],
                                ['set!', carry, [shr, v, ['-', 32, bs]]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [store, i32, lo, ['*', ['+', nx, ws], 4], [trunc, i32, carry]]
                    ]
                ],
                [tailcall, "rt_big_norm", out]
            ]
        ],
        [
            routine,
            "rt_big_pow",
            [[base, i64], [exp, i64]],
            '->',
            [val],
            [
                'let',
                [[acc, val, ['i64->val', 8]], [b, val, ['i64->val', [shl, base, 3]]], [n, i64, exp]],
                [
                    while,
                    ['>', n, 0],
                    ['call-void', "rt_w1n_sb_charge", 1],
                    ['if', ['!=', ['and', n, 1], 0], ['set!', acc, [call, "rt_mul2", acc, b]]],
                    ['set!', n, [shr, n, 1]],
                    ['if', ['>', n, 0], ['set!', b, [call, "rt_mul2", b, b]]]
                ],
                [ret, acc]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_6() ->
    [
        [
            routine,
            "rt_w1n_el_core_cold",
            [[w0, i64], [q, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[lz, i64, [clz, w0]], [w, i64, [shl, w0, lz]], [exp2_base, i64, 0], [elo, i64, 0], [ehi, i64, 0]],
                [
                    'if',
                    ['>=', q, 0],
                    [
                        'let',
                        [[k, i64, ['+', [shr, ['*', q, 1217359], 19], 1]]],
                        ['set!', exp2_base, ['+', ['-', ['+', k, q], lz], 10]],
                        [
                            'let-mv',
                            [[rlo, i64], [rhi, i64]],
                            [call, "rt_w1n_ryu_ent_cold", q, 0],
                            ['set!', elo, rlo],
                            ['set!', ehi, rhi]
                        ]
                    ],
                    [
                        'let*',
                        [[ae, i64, ['-', 0, q]], [k, i64, ['+', [shr, ['*', ae, 1217359], 19], 1]]],
                        ['set!', exp2_base, ['-', ['-', ['-', 11, lz], ae], k]],
                        [
                            'let-mv',
                            [[rlo, i64], [rhi, i64]],
                            [call, "rt_w1n_ryu_ent_cold", ae, 1],
                            ['set!', elo, rlo],
                            ['set!', ehi, rhi]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [hi_w, i64, ['or', [shl, ehi, 3], [shr, elo, 61]]],
                        [lo_w, i64, [shl, elo, 3]],
                        [p0_hi, i64, [umulh, w, lo_w]],
                        [p1_lo, i64, ['*', w, hi_w]],
                        [p1_hi, i64, [umulh, w, hi_w]],
                        [mid_sum, i64, ['+', p1_lo, p0_hi]],
                        [carry, i64, [select, ['u<', mid_sum, p1_lo], 1, 0]],
                        [upper, i64, ['+', p1_hi, carry]],
                        [u_low9, i64, ['and', upper, 511]]
                    ],
                    ['if', ['and', ['==', u_low9, 511], ['u>=', mid_sum, -16]], [ret, -1]],
                    ['if', ['and', ['==', u_low9, 0], ['u<', mid_sum, 16]], [ret, -1]],
                    [
                        'let*',
                        [[msb, i64, [shr, upper, 63]], [bexp, i64, ['+', ['+', exp2_base, msb], 1075]]],
                        ['if', ['<=', bexp, 0], [ret, -1]],
                        [
                            'let*',
                            [[mant, i64, [shr, upper, ['+', 9, msb]]], [half_bit, i64, ['and', mant, 1]]],
                            ['set!', mant, [shr, ['+', mant, half_bit], 1]],
                            [
                                'if',
                                ['!=', [shr, mant, 53], 0],
                                [progn, ['set!', mant, [shr, mant, 1]], ['set!', bexp, ['+', bexp, 1]]]
                            ],
                            ['if', ['>=', bexp, 2047], [ret, 9218868437227405312]],
                            [ret, ['or', [shl, bexp, 52], ['and', mant, 4503599627370495]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_f64_ldexp",
            [[x_in, f64], [k_in, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [x, f64, x_in],
                    [k, i64, k_in],
                    [two64, f64, ['bits->f64', 4895412794951729152]],
                    [two, f64, ['bits->f64', 4611686018427387904]]
                ],
                [while, ['>=', k, 64], ['set!', x, [fdiv, x, two64]], ['set!', k, ['-', k, 64]]],
                [while, ['>=', k, 1], ['set!', x, [fdiv, x, two]], ['set!', k, ['-', k, 1]]],
                [while, ['<=', k, -64], ['set!', x, [fmul, x, two64]], ['set!', k, ['+', k, 64]]],
                [while, ['<=', k, -1], ['set!', x, [fmul, x, two]], ['set!', k, ['+', k, 1]]],
                [ret, x]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_7() ->
    [
        [
            routine,
            "rt_f64_parse_exact",
            [[s, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [os0, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', os0], 8]],
                    [sp0, ptr, ['i64->ptr', ['+', os0, 16]]],
                    [i, i64, 0],
                    [neg, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, sp0, i]]]],
                        [
                            'if',
                            ['or', ['==', c, 32], ['==', c, 10], ['==', c, 9], ['==', c, 13]],
                            ['set!', i, ['+', i, 1]],
                            [break]
                        ]
                    ]
                ],
                [
                    'if',
                    ['<', i, slen],
                    [
                        'let',
                        [[c0, i64, [zext, i64, [load, i8, sp0, i]]]],
                        [
                            'if',
                            ['==', c0, 45],
                            [progn, ['set!', neg, 1], ['set!', i, ['+', i, 1]]],
                            ['if', ['==', c0, 43], ['set!', i, ['+', i, 1]]]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [sig, i64, 0],
                        [frac_len, i64, 0],
                        [saw_nz, i64, 0],
                        [saw_digit, i64, 0],
                        [sticky_800, i64, 0],
                        [j, i64, i]
                    ],
                    [
                        while,
                        ['<', j, slen],
                        [
                            'let',
                            [[d, i64, ['-', [zext, i64, [load, i8, sp0, j]], 48]]],
                            ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                            ['set!', saw_digit, 1],
                            [
                                'if',
                                ['or', ['!=', saw_nz, 0], ['!=', d, 0]],
                                [
                                    progn,
                                    ['set!', saw_nz, 1],
                                    ['if', ['>=', sig, 800], ['if', ['!=', d, 0], ['set!', sticky_800, 1]]],
                                    ['set!', sig, ['+', sig, 1]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<', j, slen], ['==', [zext, i64, [load, i8, sp0, j]], 46]],
                        [
                            progn,
                            ['set!', j, ['+', j, 1]],
                            [
                                while,
                                ['<', j, slen],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp0, j]], 48]]],
                                    ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                    ['set!', saw_digit, 1],
                                    ['set!', frac_len, ['+', frac_len, 1]],
                                    [
                                        'if',
                                        ['or', ['!=', saw_nz, 0], ['!=', d, 0]],
                                        [
                                            progn,
                                            ['set!', saw_nz, 1],
                                            ['if', ['>=', sig, 800], ['if', ['!=', d, 0], ['set!', sticky_800, 1]]],
                                            ['set!', sig, ['+', sig, 1]]
                                        ]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[e_val, i64, [call, "rt_w1n_scan_dec_exp", ['+', os0, 16], slen, j]]],
                        [
                            'if',
                            ['==', saw_nz, 0],
                            [
                                'let',
                                [[z_neg, i64, ['if', ['and', ['!=', neg, 0], ['!=', saw_digit, 0]], 1, 0]]],
                                [tailcall, "rt_f64_box", ['bits->f64', ['if', ['!=', z_neg, 0], -9223372036854775808, 0]]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [keep_sig, i64, ['if', ['>', sig, 800], 801, sig]],
                                [e, i64, ['-', e_val, frac_len]],
                                [e_adj, i64, ['if', ['>', sig, 800], ['+', e, ['-', sig, 801]], e]]
                            ],
                            [
                                'if',
                                ['>=', ['+', ['-', keep_sig, 1], e_adj], 309],
                                [
                                    tailcall,
                                    "rt_f64_box",
                                    [
                                        'bits->f64',
                                        ['if', ['!=', neg, 0], ['xor', 9218868437227405312, -9223372036854775808], 9218868437227405312]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['<=', ['+', keep_sig, e_adj], -326],
                                [tailcall, "rt_f64_box", ['bits->f64', ['if', ['!=', neg, 0], -9223372036854775808, 0]]]
                            ],
                            [
                                'let*',
                                [
                                    [digbuf, val, [call, "rt_str_alloc", keep_sig]],
                                    [sp, ptr, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]]],
                                    [dp, ptr, ['i64->ptr', ['+', ['-', ['val->i64', digbuf], 2], 16]]],
                                    [k, i64, i],
                                    [wp, i64, 0],
                                    [nz2, i64, 0],
                                    [max_fill, i64, ['if', ['>', sig, 800], 800, sig]]
                                ],
                                [
                                    while,
                                    ['and', ['<', k, slen], ['<', wp, max_fill]],
                                    [
                                        'let',
                                        [[d, i64, ['-', [zext, i64, [load, i8, sp, k]], 48]]],
                                        ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                        [
                                            'if',
                                            ['or', ['!=', nz2, 0], ['!=', d, 0]],
                                            [
                                                progn,
                                                ['set!', nz2, 1],
                                                [store, i8, dp, wp, [trunc, i8, ['+', d, 48]]],
                                                ['set!', wp, ['+', wp, 1]]
                                            ]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['and', ['<', k, slen], ['==', [zext, i64, [load, i8, sp, k]], 46], ['<', wp, max_fill]],
                                    [
                                        progn,
                                        ['set!', k, ['+', k, 1]],
                                        [
                                            while,
                                            ['and', ['<', k, slen], ['<', wp, max_fill]],
                                            [
                                                'let',
                                                [[d, i64, ['-', [zext, i64, [load, i8, sp, k]], 48]]],
                                                ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                                [
                                                    'if',
                                                    ['or', ['!=', nz2, 0], ['!=', d, 0]],
                                                    [
                                                        progn,
                                                        ['set!', nz2, 1],
                                                        [store, i8, dp, wp, [trunc, i8, ['+', d, 48]]],
                                                        ['set!', wp, ['+', wp, 1]]
                                                    ]
                                                ],
                                                ['set!', k, ['+', k, 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['>', sig, 800], [store, i8, dp, 800, [trunc, i8, ['if', ['!=', sticky_800, 0], 49, 48]]]],
                                [
                                    'let*',
                                    [
                                        [dval, val, [call, "rt_b_string_to_number", digbuf]],
                                        [num, val, dval],
                                        [den, val, ['i64->val', 8]]
                                    ],
                                    [
                                        'if',
                                        ['>=', e_adj, 0],
                                        ['let', [[p10, val, [call, "rt_big_pow", 10, e_adj]]], ['set!', num, [call, "rt_mul2", dval, p10]]],
                                        ['set!', den, [call, "rt_big_pow", 10, ['-', 0, e_adj]]]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [bl_n, i64, [call, "rt_big_bitlen", num]],
                                            [bl_d, i64, [call, "rt_big_bitlen", den]],
                                            [k0, i64, ['-', 52, ['-', bl_n, bl_d]]],
                                            [nn, val, num],
                                            [dd, val, den]
                                        ],
                                        [
                                            'if',
                                            ['>=', k0, 0],
                                            ['set!', nn, [call, "rt_big_shl", num, k0]],
                                            ['set!', dd, [call, "rt_big_shl", den, ['-', 0, k0]]]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [q0, val, [call, "rt_div2", nn, dd]],
                                                [
                                                    k1,
                                                    i64,
                                                    ['if', ['<', [call, "rt_cmp", q0, ['i64->val', [shl, 4503599627370496, 3]]], 0], ['+', k0, 1], k0]
                                                ],
                                                [kf, i64, ['if', ['>', k1, 1074], 1074, k1]],
                                                [nn2, val, num],
                                                [dd2, val, den]
                                            ],
                                            [
                                                'if',
                                                ['>=', kf, 0],
                                                ['set!', nn2, [call, "rt_big_shl", num, kf]],
                                                ['set!', dd2, [call, "rt_big_shl", den, ['-', 0, kf]]]
                                            ],
                                            [
                                                'let*',
                                                [
                                                    [q, val, [call, "rt_div2", nn2, dd2]],
                                                    ['rem', val, [call, "rt_mod2", nn2, dd2]],
                                                    [r2, val, [call, "rt_mul2", 'rem', ['i64->val', 16]]],
                                                    [c, i64, [call, "rt_cmp", r2, dd2]]
                                                ],
                                                [
                                                    'if',
                                                    ['or', ['>', c, 0], ['and', ['==', c, 0], ['!=', ['and', [call, "rt_val_to_i64", q], 1], 0]]],
                                                    ['set!', q, [call, "rt_add2", q, ['i64->val', 8]]]
                                                ],
                                                [
                                                    'let*',
                                                    [
                                                        [qi, i64, [call, "rt_val_to_i64", q]],
                                                        [bl_q, i64, ['-', 64, [clz, qi]]],
                                                        [
                                                            res,
                                                            f64,
                                                            [
                                                                'if',
                                                                ['>', ['-', bl_q, kf], 1024],
                                                                ['bits->f64', 9218868437227405312],
                                                                [call, "rt_f64_ldexp", ['i64->f64', qi], kf]
                                                            ]
                                                        ],
                                                        [rbits, i64, ['f64->bits', res]]
                                                    ],
                                                    ['if', ['!=', neg, 0], ['set!', rbits, ['xor', rbits, -9223372036854775808]]],
                                                    [tailcall, "rt_f64_box", ['bits->f64', rbits]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general.
% local
xa_air_rt_w1n_parse_fast_exp_step() ->
    [
        'if',
        ['<', i, slen],
        [
            'if',
            ['==', ['or', [zext, i64, [load, i8, p, i]], 32], 101],
            [
                'let',
                [[e_neg, i64, 0], [e_val, i64, 0], [e_dig, i64, 0]],
                ['set!', i, ['+', i, 1]],
                [
                    'if',
                    ['<', i, slen],
                    [
                        'let',
                        [[ce1, i64, [zext, i64, [load, i8, p, i]]]],
                        [
                            'if',
                            ['==', ce1, 45],
                            [progn, ['set!', e_neg, 1], ['set!', i, ['+', i, 1]]],
                            ['if', ['==', ce1, 43], ['set!', i, ['+', i, 1]]]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[d, i64, ['-', [zext, i64, [load, i8, p, i]], 48]]],
                        ['if', ['u>=', d, 10], [break]],
                        ['if', ['>=', e_dig, 4], [tailcall, "rt_w1n_f64_parse_general", s, slen]],
                        ['set!', e_val, ['+', ['*', e_val, 10], d]],
                        ['set!', e_dig, ['+', e_dig, 1]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', e_dig, 0],
                    [tailcall, "rt_w1n_f64_parse_general", s, slen],
                    ['set!', exp, ['+', exp, [select, ['!=', e_neg, 0], ['-', 0, e_val], e_val]]]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_8() ->
    [[routine, "rt_f64_parse_fast_raw", [[s, val], [slen, i64]], '->', [val], [attrs, noguard], ['if', ['or', ['<=', slen, 0], ['>', slen, 32]], [tailcall, "rt_w1n_f64_parse_general", s, slen]], ['let*', [[p, ptr, ['i64->ptr', ['+', ['val->i64', s], 14]]], [first, i64, [zext, i64, [load, i8, p, 0]]], [is_d0, i64, [select, ['u<', ['-', first, 48], 10], 1, 0]]], ['if', ['or', ['!=', is_d0, 0], ['==', first, 45], ['==', first, 43]], ['let', [[i, i64, [select, ['!=', is_d0, 0], 0, 1]], [w, i64, 0], [sig, i64, 0], [saw_digit, i64, 0], [exp, i64, 0], [in_frac, i64, 0]], ['if', ['<', i, slen], [progn, ['let', [[d0, i64, ['-', [zext, i64, [load, i8, p, i]], 48]]], ['if', ['and', ['u<', d0, 10], ['<', ['+', i, 1], slen], ['==', [zext, i64, [load, i8, p, ['+', i, 1]]], 46]], [progn, ['set!', saw_digit, 1], ['set!', w, d0], ['set!', sig, [select, ['!=', d0, 0], 1, 0]], ['set!', i, ['+', i, 2]], ['set!', in_frac, 1]], [progn, [while, ['and', ['<', i, slen], ['==', [zext, i64, [load, i8, p, i]], 48]], ['set!', saw_digit, 1], ['set!', i, ['+', i, 1]]], [while, ['and', ['<=', ['+', i, 8], slen], ['<=', sig, 11]], ['let', [[v0, i64, ['xor', [load, i64, p, i], 3472328296227680304]]], ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]], ['let*', [[v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]], [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]], [d8, i64, [shr, ['*', v2, 42949672960001], 32]]], ['set!', saw_digit, 1], ['set!', w, ['+', ['*', w, 100000000], d8]], ['set!', sig, ['+', sig, 8]], ['set!', i, ['+', i, 8]]]]], [while, ['<', i, slen], ['let', [[d, i64, ['-', [zext, i64, [load, i8, p, i]], 48]]], ['if', ['u>=', d, 10], [break]], ['set!', saw_digit, 1], ['if', ['>=', sig, 19], [tailcall, "rt_w1n_f64_parse_general", s, slen]], ['set!', w, ['+', ['*', w, 10], d]], ['set!', sig, ['+', sig, 1]], ['set!', i, ['+', i, 1]]]], ['if', ['and', ['<', i, slen], ['==', [zext, i64, [load, i8, p, i]], 46]], [progn, ['set!', i, ['+', i, 1]], ['set!', in_frac, 1]]]]]], ['if', ['!=', in_frac, 0], ['let', [[frac_start, i64, i]], ['if', ['==', sig, 0], [while, ['and', ['<', i, slen], ['==', [zext, i64, [load, i8, p, i]], 48]], ['set!', saw_digit, 1], ['set!', i, ['+', i, 1]]]], ['let', [[sig_rem, i64, ['-', 19, sig]]], [while, ['and', ['<=', ['+', i, 8], slen], ['>=', sig_rem, 8]], ['let', [[v0, i64, ['xor', [load, i64, p, i], 3472328296227680304]]], ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]], ['let*', [[v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]], [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]], [d8, i64, [shr, ['*', v2, 42949672960001], 32]]], ['set!', saw_digit, 1], ['set!', w, ['+', ['*', w, 100000000], d8]], ['set!', i, ['+', i, 8]], ['set!', sig_rem, ['-', sig_rem, 8]]]]], ['if', ['and', ['<=', ['+', i, 4], slen], ['>=', sig_rem, 4]], ['let*', [[ch4, i64, [zext, i64, [load, i32, p, i]]], [mask4, i64, 4042322160], [ascii4, i64, 808464432]], ['if', ['==', ['or', ['xor', ['and', ch4, mask4], ascii4], ['xor', ['and', ['+', ch4, 101058054], mask4], ascii4]], 0], ['let*', [[v0, i64, ['and', ch4, 252645135]], [v1, i64, ['+', ['*', ['and', v0, 16711935], 10], ['and', [shr, v0, 8], 16711935]]], [d4, i64, ['+', ['*', ['and', v1, 65535], 100], [shr, v1, 16]]]], ['set!', saw_digit, 1], ['set!', w, ['+', ['*', w, 10000], d4]], ['set!', i, ['+', i, 4]], ['set!', sig_rem, ['-', sig_rem, 4]]]]]], [while, ['<', i, slen], ['let', [[d, i64, ['-', [zext, i64, [load, i8, p, i]], 48]]], ['if', ['u>=', d, 10], [break]], ['set!', saw_digit, 1], ['if', ['<=', sig_rem, 0], [tailcall, "rt_w1n_f64_parse_general", s, slen]], ['set!', w, ['+', ['*', w, 10], d]], ['set!', i, ['+', i, 1]], ['set!', sig_rem, ['-', sig_rem, 1]]]], ['set!', exp, ['-', frac_start, i]]]]], xa_air_rt_w1n_parse_fast_exp_step(), ['if', ['and', ['==', i, slen], ['!=', saw_digit, 0]], ['let', [[neg, i64, [select, ['==', [zext, i64, [load, i8, p, 0]], 45], -9223372036854775808, 0]]], ['if', ['==', w, 0], [tailcall, "rt_f64_box", ['bits->f64', neg]]], ['if', ['and', ['u<=', w, 9007199254740992], ['u<=', ['+', exp, 22], 44]], ['let', [[f, f64, ['i64->f64', w]]], ['if', ['>', exp, 0], ['set!', f, [fmul, f, [loadx, f64, ['i64->ptr', ['val->i64', [data, "rt_d_f64_pow10"]]], exp, 8, 0]]], ['if', ['<', exp, 0], ['set!', f, [fdiv, f, [loadx, f64, ['i64->ptr', ['val->i64', [data, "rt_d_f64_pow10"]]], ['-', 0, exp], 8, 0]]]]], [tailcall, "rt_f64_box", ['bits->f64', ['or', ['f64->bits', f], neg]]]]], ['if', ['and', ['>=', exp, -342], ['<=', exp, 308]], [tailcall, "rt_w1n_f64_parse_el", s, w, exp, neg]]]]]]]]], [tailcall, "rt_w1n_f64_parse_general", s, slen]]].

%% Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_9() ->
    [
        [
            routine,
            "rt_w1n_f64_parse_general",
            [[s, val], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [sp, ptr, ['i64->ptr', ['+', ['val->i64', s], 14]]],
                    [i, i64, 0],
                    [neg, i64, 0],
                    [saw_digit, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, sp, i]]]],
                        ['if', ['>', c, 32], [break]],
                        [
                            'if',
                            ['or', ['==', c, 32], ['==', c, 10], ['==', c, 9], ['==', c, 13]],
                            ['set!', i, ['+', i, 1]],
                            [break]
                        ]
                    ]
                ],
                ['if', ['>=', i, slen], [tailcall, "rt_f64_box", ['bits->f64', 0]]],
                [
                    'let',
                    [[c0, i64, [zext, i64, [load, i8, sp, i]]]],
                    [
                        'if',
                        ['==', c0, 45],
                        [progn, ['set!', neg, 1], ['set!', i, ['+', i, 1]]],
                        ['if', ['==', c0, 43], ['set!', i, ['+', i, 1]]]
                    ]
                ],
                [
                    'if',
                    ['>=', ['-', slen, i], 3],
                    [
                        'let',
                        [[c0n, i64, [zext, i64, [load, i8, sp, i]]]],
                        [
                            'if',
                            ['and', ['u>=', ['-', c0n, 48], 10], ['!=', c0n, 46]],
                            [
                                'let',
                                [
                                    [c1, i64, ['or', c0n, 32]],
                                    [c2, i64, ['or', [zext, i64, [load, i8, sp, ['+', i, 1]]], 32]],
                                    [c3, i64, ['or', [zext, i64, [load, i8, sp, ['+', i, 2]]], 32]]
                                ],
                                [
                                    'if',
                                    ['and', ['==', c1, 110], ['==', c2, 97], ['==', c3, 110]],
                                    [tailcall, "rt_f64_box", ['bits->f64', 9221120237041090560]]
                                ],
                                [
                                    'if',
                                    ['and', ['==', c1, 105], ['==', c2, 110], ['==', c3, 102]],
                                    [
                                        tailcall,
                                        "rt_f64_box",
                                        [
                                            'bits->f64',
                                            ['if', ['!=', neg, 0], ['xor', 9218868437227405312, -9223372036854775808], 9218868437227405312]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[mant, i64, 0], [sig_cnt, i64, 0], [dec_exp, i64, 0], [trunc_f, i64, 0]],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'if',
                            ['and', ['>', sig_cnt, 0], ['<=', sig_cnt, 11], ['<=', ['+', i, 8], slen]],
                            [
                                'let',
                                [[v0, i64, ['xor', [load, i64, sp, i], 3472328296227680304]]],
                                [
                                    'if',
                                    ['==', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0],
                                    [
                                        'let*',
                                        [
                                            [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                            [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]],
                                            [d8, i64, [shr, ['*', v2, 42949672960001], 32]]
                                        ],
                                        ['set!', mant, ['+', ['*', mant, 100000000], d8]],
                                        ['set!', sig_cnt, ['+', sig_cnt, 8]],
                                        ['set!', i, ['+', i, 8]],
                                        [continue]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                            ['if', ['u>=', d, 10], [break]],
                            ['set!', saw_digit, 1],
                            [
                                'if',
                                ['or', ['!=', sig_cnt, 0], ['!=', d, 0]],
                                [
                                    'if',
                                    ['<', sig_cnt, 19],
                                    [progn, ['set!', mant, ['+', ['*', mant, 10], d]], ['set!', sig_cnt, ['+', sig_cnt, 1]]],
                                    [progn, ['set!', dec_exp, ['+', dec_exp, 1]], ['if', ['!=', d, 0], ['set!', trunc_f, 1]]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<', i, slen], ['==', [zext, i64, [load, i8, sp, i]], 46]],
                        [
                            progn,
                            ['set!', i, ['+', i, 1]],
                            [
                                while,
                                ['<', i, slen],
                                [
                                    'if',
                                    ['and', ['>', sig_cnt, 0], ['<=', sig_cnt, 11], ['<=', ['+', i, 8], slen]],
                                    [
                                        'let',
                                        [[v0, i64, ['xor', [load, i64, sp, i], 3472328296227680304]]],
                                        [
                                            'if',
                                            ['==', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0],
                                            [
                                                'let*',
                                                [
                                                    [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                                    [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]],
                                                    [d8, i64, [shr, ['*', v2, 42949672960001], 32]]
                                                ],
                                                ['set!', saw_digit, 1],
                                                ['set!', mant, ['+', ['*', mant, 100000000], d8]],
                                                ['set!', sig_cnt, ['+', sig_cnt, 8]],
                                                ['set!', dec_exp, ['-', dec_exp, 8]],
                                                ['set!', i, ['+', i, 8]],
                                                [continue]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                                    ['if', ['u>=', d, 10], [break]],
                                    ['set!', saw_digit, 1],
                                    [
                                        'if',
                                        ['or', ['!=', sig_cnt, 0], ['!=', d, 0]],
                                        [
                                            'if',
                                            ['<', sig_cnt, 19],
                                            [
                                                progn,
                                                ['set!', mant, ['+', ['*', mant, 10], d]],
                                                ['set!', sig_cnt, ['+', sig_cnt, 1]],
                                                ['set!', dec_exp, ['-', dec_exp, 1]]
                                            ],
                                            ['if', ['!=', d, 0], ['set!', trunc_f, 1]]
                                        ],
                                        ['set!', dec_exp, ['-', dec_exp, 1]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['<', i, slen],
                        [
                            'let',
                            [[ce, i64, [zext, i64, [load, i8, sp, i]]]],
                            [
                                'if',
                                ['or', ['==', ce, 101], ['==', ce, 69]],
                                [
                                    'let',
                                    [[e_neg, i64, 0], [e_val, i64, 0]],
                                    ['set!', i, ['+', i, 1]],
                                    [
                                        'if',
                                        ['<', i, slen],
                                        [
                                            'let',
                                            [[ce1, i64, [zext, i64, [load, i8, sp, i]]]],
                                            [
                                                'if',
                                                ['==', ce1, 45],
                                                [progn, ['set!', e_neg, 1], ['set!', i, ['+', i, 1]]],
                                                ['if', ['==', ce1, 43], ['set!', i, ['+', i, 1]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['<', i, slen],
                                        [
                                            'let',
                                            [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                                            ['if', ['u>=', d, 10], [break]],
                                            ['if', ['<=', e_val, 100000000000000], ['set!', e_val, ['+', ['*', e_val, 10], d]]],
                                            ['set!', i, ['+', i, 1]]
                                        ]
                                    ],
                                    ['if', ['!=', e_neg, 0], ['set!', e_val, ['-', 0, e_val]]],
                                    ['set!', dec_exp, ['+', dec_exp, e_val]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', mant, 0],
                        [
                            'let',
                            [[z_neg, i64, ['if', ['and', ['!=', neg, 0], ['!=', saw_digit, 0]], 1, 0]]],
                            [tailcall, "rt_f64_box", ['bits->f64', ['if', ['!=', z_neg, 0], -9223372036854775808, 0]]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<=', sig_cnt, 15], ['<=', dec_exp, 22], ['>=', dec_exp, -22]],
                        [
                            'let',
                            [[f, f64, ['i64->f64', mant]]],
                            [
                                'if',
                                ['>', dec_exp, 0],
                                [
                                    'let',
                                    [[p, f64, [loadx, f64, ['i64->ptr', ['val->i64', [data, "rt_d_f64_pow10"]]], dec_exp, 8, 0]]],
                                    ['set!', f, [fmul, f, p]]
                                ],
                                [
                                    'if',
                                    ['<', dec_exp, 0],
                                    [
                                        'let',
                                        [
                                            [
                                                p,
                                                f64,
                                                [loadx, f64, ['i64->ptr', ['val->i64', [data, "rt_d_f64_pow10"]]], ['-', 0, dec_exp], 8, 0]
                                            ]
                                        ],
                                        ['set!', f, [fdiv, f, p]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[fb, i64, ['f64->bits', f]]],
                                ['if', ['!=', neg, 0], ['set!', fb, ['xor', fb, -9223372036854775808]]],
                                [tailcall, "rt_f64_box", ['bits->f64', fb]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['>', dec_exp, 308],
                        [
                            tailcall,
                            "rt_f64_box",
                            [
                                'bits->f64',
                                ['if', ['!=', neg, 0], ['xor', 9218868437227405312, -9223372036854775808], 9218868437227405312]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['<', dec_exp, -342],
                        [tailcall, "rt_f64_box", ['bits->f64', ['if', ['!=', neg, 0], -9223372036854775808, 0]]]
                    ],
                    [
                        'let',
                        [[res, i64, [call, "rt_el_core", mant, dec_exp]]],
                        ['if', ['==', res, -1], [tailcall, "rt_f64_parse_exact", s]],
                        [
                            'if',
                            ['!=', trunc_f, 0],
                            [
                                'let',
                                [[res2, i64, [call, "rt_el_core", ['+', mant, 1], dec_exp]]],
                                ['if', ['!=', res, res2], [tailcall, "rt_f64_parse_exact", s]]
                            ]
                        ],
                        ['if', ['!=', neg, 0], ['set!', res, ['xor', res, -9223372036854775808]]],
                        [tailcall, "rt_f64_box", ['bits->f64', res]]
                    ]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines).
% local
xa_air_rt_w1n_flt_part_10() ->
    [
        [
            routine,
            "rt_w1n_f64_parse_el",
            [[s, val], [w, i64], [exp, i64], [neg, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[res, i64, [call, "rt_el_core", w, exp]]],
                ['if', ['==', res, -1], [tailcall, "rt_f64_parse_exact", s]],
                [tailcall, "rt_f64_box", ['bits->f64', ['or', res, neg]]]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_parse_sb",
            [[s, val], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_w1n_sb_charge", ['+', [shr, slen, 4], 1]],
            [tailcall, "rt_f64_parse_fast_raw", s, slen]
        ],
        [
            routine,
            "rt_f64_parse_str",
            [[s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[slen, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 6]]],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1n_f64_parse_sb", s, slen]],
                [tailcall, "rt_f64_parse_fast_raw", s, slen]
            ]
        ],
        [
            routine,
            "rt_vref_f64s",
            [[s, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                ['if', ['!=', ['and', ws, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]],
                [
                    'let',
                    [[hdr, i64, [load, i64, ['i64->ptr', ['-', ws, 5]], 0]]],
                    ['if', ['!=', ['and', hdr, 248], 120], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]],
                    [
                        'let*',
                        [[i, i64, [sar, wi, 3]], [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]]],
                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                        ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                        ['if', ['==', i, 0], [ret, [load, val, ['i64->ptr', ['-', ws, 5]], 8]]],
                        [
                            'let',
                            [[f, f64, [load, f64, ['i64->ptr', ['-', ws, 5]], ['+', 8, ['*', i, 8]]]]],
                            [tailcall, "rt_f64_box", f]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_vref_i64s",
            [[s, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                ['if', ['!=', ['and', ws, 7], 5], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]],
                [
                    'let',
                    [[hdr, i64, [load, i64, ['i64->ptr', ['-', ws, 5]], 0]]],
                    ['if', ['!=', ['and', hdr, 248], 152], [progn, ['call-void', "rt_err_type"], [ret, [nil]]]],
                    [
                        'let*',
                        [[i, i64, [sar, wi, 3]], [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]]],
                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                        ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                        ['if', ['==', i, 0], [ret, [load, val, ['i64->ptr', ['-', ws, 5]], 8]]],
                        [
                            'let',
                            [[v, i64, [load, i64, ['i64->ptr', ['-', ws, 5]], ['+', 8, ['*', i, 8]]]]],
                            [tailcall, "rt_i64_to_val", v]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
%% below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
%% pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
% local
xa_air_rt_w1n_bits_routines() ->
    [
        [
            routine,
            "rt_b_f64_to_bits",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_f64", w], [ret, [nil]]]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 216],
                    [progn, ['call-void', "rt_err_not_f64", w], [ret, [nil]]]
                ],
                [
                    'let',
                    [[u, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                    ['if', ['==', [shr, u, 60], 0], [ret, ['fix-word', [shl, u, 3]]]],
                    [tailcall, "rt_w1d_alloc_big2", 1, u]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bits_to_f64",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 0],
                    [
                        progn,
                        ['if', ['<', w, 0], [tailcall, "rt_w1n_err_bits_f64"]],
                        [tailcall, "rt_f64_box", ['bits->f64', [sar, w, 3]]]
                    ]
                ],
                ['if', ['==', tg, 6], [tailcall, "rt_w1n_bits_f64_big", x]],
                ['call-void', "rt_err_not_num"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_w1n_bits_f64_big",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', x], 6]],
                    [sign, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [nl, i64, [load, i64, ['i64->ptr', obj], 16]],
                    [lp, ptr, ['i64->ptr', ['+', obj, 24]]]
                ],
                [
                    while,
                    ['>', nl, 0],
                    [
                        'if',
                        ['!=', [zext, i64, [load, i32, lp, ['*', ['-', nl, 1], 4]]], 0],
                        [break],
                        ['set!', nl, ['-', nl, 1]]
                    ]
                ],
                ['if', ['>', nl, 2], [tailcall, "rt_w1n_err_bits_f64"]],
                ['if', ['<', sign, 0], ['if', ['>', nl, 0], [tailcall, "rt_w1n_err_bits_f64"]]],
                [
                    'let*',
                    [
                        [lo, i64, ['if', ['>=', nl, 1], [zext, i64, [load, i32, lp, 0]], 0]],
                        [hi, i64, ['if', ['>=', nl, 2], [zext, i64, [load, i32, lp, 4]], 0]]
                    ],
                    [tailcall, "rt_f64_box", ['bits->f64', ['or', lo, [shl, hi, 32]]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_err_bits_f64",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_fatal_str", [data, "rt_d_msg_bits_f64"]],
            [ret, [nil]]
        ]
    ].

%% Build the integer accumulator helpers for a single round-to-nearest-even FMA.
% local
xa_air_rt_w1n_fmx_acc_routines() ->
    [
        [
            routine,
            "rt_fmx_src_word",
            [[lo, i64], [hi, i64], [i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['if', ['==', i, 0], lo, ['if', ['==', i, 1], hi, 0]]]
        ],
        [
            routine,
            "rt_fmx_align",
            [[dst, ptr], [lo, i64], [hi, i64], [shift, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[words, i64, [sar, shift, 6]], [bits, i64, ['and', shift, 63]], [i, i64, 0]],
                [
                    while,
                    ['<', i, 3],
                    [
                        'let*',
                        [
                            [k, i64, ['-', i, words]],
                            [here, i64, [shl, [call, "rt_fmx_src_word", lo, hi, k], bits]],
                            [
                                prev,
                                i64,
                                ['if', ['==', bits, 0], 0, [shr, [call, "rt_fmx_src_word", lo, hi, ['-', k, 1]], ['-', 64, bits]]]
                            ]
                        ],
                        [store, i64, dst, [shl, i, 3], ['or', here, prev]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ],
            [
                'if',
                ['<', shift, 0],
                [
                    'let*',
                    [
                        [d, i64, ['-', 0, shift]],
                        [
                            lost,
                            i64,
                            [
                                'if',
                                ['>=', d, 128],
                                ['or', lo, hi],
                                [
                                    'if',
                                    ['>', d, 64],
                                    ['or', lo, [shl, hi, ['-', 128, d]]],
                                    ['if', ['==', d, 64], lo, [shl, lo, ['-', 64, d]]]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['!=', lost, 0], [store, i64, dst, 0, ['or', [load, i64, dst, 0], 1]]]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_fmx_combine",
            [[x, ptr], [y, ptr], [sub, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [carry, i64, 0]],
                [
                    while,
                    ['<', i, 24],
                    [
                        'let*',
                        [
                            [a, i64, [load, i64, x, i]],
                            [b, i64, [load, i64, y, i]],
                            [mid, i64, ['if', ['==', sub, 0], ['+', a, b], ['-', a, b]]],
                            [out, i64, ['if', ['==', sub, 0], ['+', mid, carry], ['-', mid, carry]]],
                            [
                                wrap,
                                i64,
                                [
                                    'if',
                                    ['==', sub, 0],
                                    [select, ['or', ['u<', mid, a], ['u<', out, mid]], 1, 0],
                                    [select, ['or', ['u<', a, b], ['u<', mid, carry]], 1, 0]
                                ]
                            ]
                        ],
                        [store, i64, x, i, out],
                        ['set!', carry, wrap],
                        ['set!', i, ['+', i, 8]]
                    ]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_fmx_round",
            [[x, ptr], [top_exp, i64], [frac, i64], [bias, i64], [sign, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [lo, i64, [load, i64, x, 0]],
                    [mid, i64, [load, i64, x, 8]],
                    [hi, i64, [load, i64, x, 16]],
                    [
                        lead,
                        i64,
                        [
                            'if',
                            ['!=', hi, 0],
                            ['-', 191, [clz, hi]],
                            ['if', ['!=', mid, 0], ['-', 127, [clz, mid]], ['-', 63, [clz, lo]]]
                        ]
                    ],
                    [exp, i64, ['+', top_exp, ['-', lead, 190]]],
                    [emin, i64, ['-', 1, bias]],
                    [e, i64, ['if', ['<', exp, emin], emin, exp]],
                    [shift, i64, ['-', ['+', 190, ['-', e, top_exp]], frac]],
                    [hidden, i64, [shl, 1, frac]]
                ],
                ['if', ['>', exp, bias], [ret, ['or', sign, [shl, ['+', ['*', bias, 2], 1], frac]]]],
                ['if', ['>', shift, 192], [ret, sign]],
                [
                    'let*',
                    [
                        [gidx, i64, ['-', shift, 1]],
                        [word, i64, [sar, gidx, 6]],
                        [k, i64, ['and', gidx, 63]],
                        [cur, i64, [load, i64, x, [shl, word, 3]]],
                        [above, i64, ['if', ['<', word, 2], [load, i64, x, [shl, ['+', word, 1], 3]], 0]],
                        [q, i64, ['if', ['==', k, 63], above, ['or', [shr, cur, ['+', k, 1]], [shl, above, ['-', 63, k]]]]],
                        [guard, i64, ['and', [shr, cur, k], 1]],
                        [
                            sticky,
                            i64,
                            [
                                'or',
                                ['and', cur, ['-', [shl, 1, k], 1]],
                                ['if', ['==', word, 2], ['or', lo, mid], ['if', ['==', word, 1], lo, 0]]
                            ]
                        ],
                        [
                            r,
                            i64,
                            ['+', q, ['and', guard, [select, ['or', ['!=', sticky, 0], ['!=', ['and', q, 1], 0]], 1, 0]]]
                        ]
                    ],
                    ['if', ['u>=', r, [shl, hidden, 1]], [progn, ['set!', r, [shr, r, 1]], ['set!', e, ['+', e, 1]]]],
                    ['if', ['>', e, bias], [ret, ['or', sign, [shl, ['+', ['*', bias, 2], 1], frac]]]],
                    [
                        ret,
                        [
                            'or',
                            sign,
                            ['if', ['u<', r, hidden], r, ['or', [shl, ['+', e, bias], frac], ['and', r, ['-', hidden, 1]]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Build the binary32/binary64 core, handling special values before changing a product sign.
% local
xa_air_rt_w1n_fmx_core_routines() ->
    [
        [
            routine,
            "rt_fmx_nan",
            [[a, i64], [b, i64], [c, i64], [inf, i64], [quiet, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', mode, 2], [ret, ['or', inf, quiet]]],
            [
                'let*',
                [
                    [sign, i64, ['+', inf, [shl, quiet, 1]]],
                    [abs, i64, ['-', sign, 1]],
                    [aa, i64, ['and', a, abs]],
                    [bb, i64, ['and', b, abs]],
                    [cc, i64, ['and', c, abs]]
                ],
                [
                    'if',
                    ['==', mode, 0],
                    [
                        progn,
                        ['if', ['u>', aa, inf], [ret, ['or', a, quiet]]],
                        ['if', ['u>', bb, inf], [ret, ['or', b, quiet]]],
                        ['if', ['u>', cc, inf], [ret, ['or', c, quiet]]],
                        [ret, ['or', sign, ['or', inf, quiet]]]
                    ]
                ],
                ['if', ['and', ['u>', cc, inf], ['==', ['and', c, quiet], 0]], [ret, ['or', c, quiet]]],
                ['if', ['and', ['u>', aa, inf], ['==', ['and', a, quiet], 0]], [ret, ['or', a, quiet]]],
                ['if', ['and', ['u>', bb, inf], ['==', ['and', b, quiet], 0]], [ret, ['or', b, quiet]]],
                [
                    'if',
                    ['or', ['and', ['==', aa, inf], ['==', bb, 0]], ['and', ['==', aa, 0], ['==', bb, inf]]],
                    [ret, ['or', inf, quiet]]
                ],
                ['if', ['u>', cc, inf], [ret, c]],
                ['if', ['u>', aa, inf], [ret, a]],
                ['if', ['u>', bb, inf], [ret, b]],
                [ret, ['or', inf, quiet]]
            ]
        ],
        [
            routine,
            "rt_fmx_soft_core",
            [[a, i64], [b, i64], [c, i64], [frac, i64], [neg, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [bias, i64, ['if', ['==', frac, 52], 1023, 127]],
                    [expmask, i64, ['+', ['*', bias, 2], 1]],
                    [one, i64, [shl, 1, frac]],
                    [fm, i64, ['-', one, 1]],
                    [inf, i64, [shl, expmask, frac]],
                    [signbit, i64, ['+', inf, one]],
                    [aa, i64, ['and', a, ['-', signbit, 1]]],
                    [bb, i64, ['and', b, ['-', signbit, 1]]],
                    [cc, i64, ['and', c, ['-', signbit, 1]]],
                    [ps, i64, ['xor', ['and', ['xor', a, b], signbit], ['if', ['==', neg, 0], 0, signbit]]],
                    [cs, i64, ['and', c, signbit]]
                ],
                [
                    'if',
                    ['or', ['u>', aa, inf], ['u>', bb, inf], ['u>', cc, inf]],
                    [
                        tailcall,
                        "rt_fmx_nan",
                        ['if', ['and', ['==', mode, 1], ['!=', neg, 0]], ['xor', a, signbit], a],
                        b,
                        c,
                        inf,
                        [shr, one, 1],
                        mode
                    ]
                ],
                [
                    'if',
                    ['or', ['==', aa, inf], ['==', bb, inf]],
                    [
                        progn,
                        [
                            'if',
                            ['or', ['==', aa, 0], ['==', bb, 0], ['and', ['==', cc, inf], ['!=', ps, cs]]],
                            [tailcall, "rt_fmx_nan", a, b, c, inf, [shr, one, 1], mode]
                        ],
                        [ret, ['or', ps, inf]]
                    ]
                ],
                ['if', ['==', cc, inf], [ret, c]],
                ['if', ['or', ['==', aa, 0], ['==', bb, 0]], [ret, ['if', ['==', cc, 0], ['and', ps, cs], c]]],
                [
                    'let*',
                    [
                        [ae, i64, [shr, aa, frac]],
                        [be, i64, [shr, bb, frac]],
                        [ce, i64, [shr, cc, frac]],
                        [as, i64, ['if', ['==', ae, 0], aa, ['or', one, ['and', aa, fm]]]],
                        [bs, i64, ['if', ['==', be, 0], bb, ['or', one, ['and', bb, fm]]]],
                        [cm, i64, ['if', ['==', ce, 0], cc, ['or', one, ['and', cc, fm]]]],
                        [plo, i64, ['*', as, bs]],
                        [phi, i64, ['if', ['==', frac, 52], [umulh, as, bs], 0]],
                        [pbit, i64, ['if', ['==', phi, 0], ['-', 63, [clz, plo]], ['-', 127, [clz, phi]]]],
                        [cbit, i64, ['if', ['==', cm, 0], 0, ['-', 63, [clz, cm]]]],
                        [
                            pe,
                            i64,
                            [
                                '-',
                                ['+', ['if', ['==', ae, 0], 1, ae], ['if', ['==', be, 0], 1, be]],
                                ['*', 2, ['+', bias, frac]]
                            ]
                        ],
                        [qe, i64, ['-', ['if', ['==', ce, 0], 1, ce], ['+', bias, frac]]],
                        [pt, i64, ['+', pe, pbit]],
                        [ct, i64, ['+', qe, cbit]],
                        [top_exp, i64, ['if', ['or', ['==', cm, 0], ['>=', pt, ct]], pt, ct]],
                        [x, ptr, [alloca, 24]],
                        [y, ptr, [alloca, 24]]
                    ],
                    ['call-void', "rt_fmx_align", x, plo, phi, ['+', 190, ['-', pe, top_exp]]],
                    ['call-void', "rt_fmx_align", y, cm, 0, ['+', 190, ['-', qe, top_exp]]],
                    [
                        'let*',
                        [
                            [xh, i64, [load, i64, x, 16]],
                            [yh, i64, [load, i64, y, 16]],
                            [xm, i64, [load, i64, x, 8]],
                            [ym, i64, [load, i64, y, 8]],
                            [xl, i64, [load, i64, x, 0]],
                            [yl, i64, [load, i64, y, 0]],
                            [other, i64, [select, ['!=', ps, cs], 1, 0]]
                        ],
                        ['if', ['and', ['!=', other, 0], ['==', xh, yh], ['==', xm, ym], ['==', xl, yl]], [ret, 0]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', other, 0],
                                [
                                    'or',
                                    ['u<', xh, yh],
                                    ['and', ['==', xh, yh], ['or', ['u<', xm, ym], ['and', ['==', xm, ym], ['u<', xl, yl]]]]
                                ]
                            ],
                            [
                                progn,
                                ['call-void', "rt_fmx_combine", y, x, 1],
                                [ret, [call, "rt_fmx_round", y, top_exp, frac, bias, cs]]
                            ]
                        ],
                        ['call-void', "rt_fmx_combine", x, y, other],
                        [ret, [call, "rt_fmx_round", x, top_exp, frac, bias, ps]]
                    ]
                ]
            ]
        ]
    ].

%% Build an ABI adapter that only bitcasts FP operands before entering the integer core.
% local
xa_air_rt_w1n_fmx_scalar(Name, Ty, Frac, Neg, FromBits, ToBits) ->
    A = [ToBits, a],
    B = [ToBits, b],
    C = [ToBits, c],
    Aa = case (Ty =:= f32) of
        true -> [zext, i64, A];
        false -> A
    end,
    Bb = case (Ty =:= f32) of
        true -> [zext, i64, B];
        false -> B
    end,
    Cc = case (Ty =:= f32) of
        true -> [zext, i64, C];
        false -> C
    end,
    [
        routine,
        Name,
        [[a, Ty], [b, Ty], [c, Ty]],
        '->',
        [Ty],
        [attrs, noguard],
        [
            impl,
            ['x86-64', xa_air_rt_w1n_fmx_ret(Ty, FromBits, Aa, Bb, Cc, Frac, Neg, 0)],
            [wasm32, xa_air_rt_w1n_fmx_ret(Ty, FromBits, Aa, Bb, Cc, Frac, Neg, 2)],
            [portable, xa_air_rt_w1n_fmx_ret(Ty, FromBits, Aa, Bb, Cc, Frac, Neg, 1)]
        ]
    ].

%% Build the bitcast and call for the target-specific NaN policy of an ABI adapter.
% local
xa_air_rt_w1n_fmx_ret(Ty, FromBits, A, B, C, Frac, Neg, Mode) ->
    Bits = [call, "rt_fmx_soft_core", A, B, C, Frac, Neg, Mode],
    [
        ret,
        [
            FromBits,
            case (Ty =:= f32) of
                true -> [trunc, i32, Bits];
                false -> Bits
            end
        ]
    ].

%% Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
%% `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
% local
xa_air_rt_w1n_fmx_vector(Name, Helper, Ty, Lanes, Width) ->
    [
        routine,
        Name,
        [[buf, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[i, i64, 0]],
            [
                while,
                ['<', i, Lanes],
                [
                    'let',
                    [[off, i64, ['*', i, Width]]],
                    [
                        store,
                        Ty,
                        ['i64->ptr', buf],
                        off,
                        [
                            call,
                            Helper,
                            [load, Ty, ['i64->ptr', buf], off],
                            [load, Ty, ['i64->ptr', buf], ['+', off, 16]],
                            [load, Ty, ['i64->ptr', buf], ['+', off, 32]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [ret, buf]
    ].

%% Collect the scalar and vector ABI adapters and the shared integer FMA routines.
% local
xa_air_rt_w1n_fmx_routines() ->
    xa_append_fast(
        xa_air_rt_w1n_fmx_acc_routines(),
        xa_append_fast(
            xa_air_rt_w1n_fmx_core_routines(),
            [
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f64", f64, 52, 0, 'bits->f64', 'f64->bits'),
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f32", f32, 23, 0, 'bits->f32', 'f32->bits'),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f64", f64, 52, 1, 'bits->f64', 'f64->bits'),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f32", f32, 23, 1, 'bits->f32', 'f32->bits'),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v2f64", "rt_fma_soft_f64", f64, 2, 8),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v4f32", "rt_fma_soft_f32", f32, 4, 4)
            ]
        )
    ).

%% Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation.
% local
xa_air_rt_w1n_f16_routines() ->
    [
        [
            routine,
            "rt_f16_widen_bits",
            [[bits, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [sign, i64, [shl, ['and', bits, 32768], 16]],
                    [exp, i64, ['and', [shr, bits, 10], 31]],
                    [frac, i64, ['and', bits, 1023]]
                ],
                [
                    'if',
                    ['==', exp, 0],
                    [
                        progn,
                        ['if', ['==', frac, 0], [ret, sign]],
                        [
                            'let',
                            [[shift, i64, ['-', [clz, frac], 53]]],
                            [
                                ret,
                                ['or', sign, ['or', [shl, ['-', 113, shift], 23], [shl, ['and', [shl, frac, shift], 1023], 13]]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', exp, 31],
                    [
                        ret,
                        ['or', sign, ['or', 2139095040, ['if', ['==', frac, 0], 0, ['or', [shl, frac, 13], 4194304]]]]
                    ]
                ],
                [ret, ['or', sign, ['or', [shl, ['+', exp, 112], 23], [shl, frac, 13]]]]
            ]
        ],
        [
            routine,
            "rt_f16_narrow_bits",
            [[bits, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [sign, i64, ['and', [shr, bits, 16], 32768]],
                    [exp, i64, ['and', [shr, bits, 23], 255]],
                    [frac, i64, ['and', bits, 8388607]]
                ],
                ['if', ['and', ['==', exp, 255], ['!=', frac, 0]], [ret, 32256]],
                ['if', ['>=', exp, 143], [ret, ['or', sign, 31744]]],
                ['if', ['<', exp, 102], [ret, sign]],
                [
                    'let*',
                    [
                        [he, i64, ['-', exp, 112]],
                        [shift, i64, ['if', ['>', he, 0], 13, ['-', 14, he]]],
                        [sig, i64, ['or', frac, 8388608]],
                        [q, i64, [shr, sig, shift]],
                        [half, i64, [shl, 1, ['-', shift, 1]]],
                        ['rem', i64, ['and', sig, ['-', [shl, half, 1], 1]]],
                        [
                            inc,
                            i64,
                            [select, ['or', ['>', 'rem', half], ['and', ['==', 'rem', half], ['!=', ['and', q, 1], 0]]], 1, 0]
                        ],
                        [base, i64, ['if', ['>', he, 0], [shl, ['-', he, 1], 10], 0]]
                    ],
                    [ret, ['or', sign, ['+', base, ['+', q, inc]]]]
                ]
            ]
        ],
        [
            routine,
            "rt_f16_to_f32",
            [[bits, i64]],
            '->',
            [f32],
            [attrs, noguard],
            [ret, ['bits->f32', [trunc, i32, [call, "rt_f16_widen_bits", bits]]]]
        ],
        [
            routine,
            "rt_f32_to_f16",
            [[x, f32]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_f16_narrow_bits", [zext, i64, ['f32->bits', x]]]
        ],
        [
            routine,
            "rt_f16_widen_v",
            [[buf, i64], [half, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[n, i64, 0]],
                [
                    while,
                    ['<', n, 4],
                    [
                        'let*',
                        [
                            [i, i64, ['if', ['==', half, 0], ['-', 3, n], n]],
                            [src, i64, ['+', [shl, half, 3], [shl, i, 1]]],
                            [h, i64, [zext, i64, [load, i16, ['i64->ptr', buf], src]]],
                            [f, i64, [call, "rt_f16_widen_bits", h]]
                        ],
                        [store, i32, ['i64->ptr', buf], [shl, i, 2], [trunc, i32, f]],
                        ['set!', n, ['+', n, 1]]
                    ]
                ]
            ],
            [ret, buf]
        ],
        [
            routine,
            "rt_f16_narrow_v",
            [[buf, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, 8],
                    [
                        'let*',
                        [
                            [f, i64, [zext, i64, [load, i32, ['i64->ptr', buf], [shl, i, 2]]]],
                            [h, i64, [call, "rt_f16_narrow_bits", f]]
                        ],
                        [store, i16, ['i64->ptr', buf], [shl, i, 1], [trunc, i16, h]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ],
            [ret, buf]
        ]
    ].

%% Provide boxed entry points for callers that cannot inline the raw numeric operations.
% local
xa_air_rt_w1n_fpx_builtins() ->
    [
        [
            routine,
            "rt_b_f64_fma",
            [[a, val], [b, val], [c, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [x, f64, [call, "rt_f64_unbox", a]],
                    [y, f64, [call, "rt_f64_unbox", b]],
                    [z, f64, [call, "rt_f64_unbox", c]]
                ],
                [tailcall, "rt_f64_box", [fma, x, y, z]]
            ]
        ],
        [
            routine,
            "rt_b_f32_fma",
            [[a, val], [b, val], [c, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [x, f32, ['f64->f32', [call, "rt_f64_unbox", a]]],
                    [y, f32, ['f64->f32', [call, "rt_f64_unbox", b]]],
                    [z, f32, ['f64->f32', [call, "rt_f64_unbox", c]]]
                ],
                [tailcall, "rt_f64_box", ['f32->f64', ['f32-fma', x, y, z]]]
            ]
        ],
        [
            routine,
            "rt_b_f16_bits_to_f32",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[bits, i64, [call, "rt_val_to_i64", h]]],
                [tailcall, "rt_f64_box", ['f32->f64', [call, "rt_f16_to_f32", bits]]]
            ]
        ],
        [
            routine,
            "rt_soft_f64_round",
            [[x, f64], [mode, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let*',
                [
                    [bx, i64, ['f64->bits', x]],
                    [exp, i64, ['and', [shr, bx, 52], 2047]],
                    [frac, i64, ['and', bx, 4503599627370495]]
                ],
                [
                    'if',
                    ['==', exp, 2047],
                    [ret, ['if', ['!=', frac, 0], ['bits->f64', ['or', bx, 2251799813685248]], x]]
                ],
                ['if', ['or', ['>=', exp, 1075], ['and', ['==', exp, 0], ['==', frac, 0]]], [ret, x]],
                [
                    'let*',
                    [
                        [sgn, i64, ['and', bx, [shl, 1, 63]]],
                        [m, f64, ['bits->f64', ['or', sgn, [shl, 1075, 52]]]],
                        [r, f64, [fsub, [fadd, x, m], m]],
                        [down, b1, ['or', ['==', mode, 0], ['and', ['==', mode, 2], ['==', sgn, 0]]]],
                        [
                            res,
                            f64,
                            [
                                'if',
                                down,
                                ['if', ['f>', r, x], [fsub, r, [f, 1.0]], r],
                                ['if', ['f<', r, x], [fadd, r, [f, 1.0]], r]
                            ]
                        ]
                    ],
                    [ret, ['bits->f64', ['or', ['f64->bits', res], sgn]]]
                ]
            ]
        ],
        [
            routine,
            "rt_soft_f64_floor",
            [[x, f64]],
            '->',
            [f64],
            [attrs, noguard],
            [tailcall, "rt_soft_f64_round", x, 0]
        ],
        [
            routine,
            "rt_soft_f64_ceil",
            [[x, f64]],
            '->',
            [f64],
            [attrs, noguard],
            [tailcall, "rt_soft_f64_round", x, 1]
        ],
        [
            routine,
            "rt_soft_f64_trunc",
            [[x, f64]],
            '->',
            [f64],
            [attrs, noguard],
            [tailcall, "rt_soft_f64_round", x, 2]
        ],
        [
            routine,
            "rt_b_f32_to_f16_bits",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[f, f32, ['f64->f32', [call, "rt_f64_unbox", x]]], [h, i64, [call, "rt_f32_to_f16", f]]],
                [ret, ['fix-word', [shl, h, 3]]]
            ]
        ]
    ].

%% Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
%% the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
%% canonical runtime order.
% local
xa_air_rt_w1n_flt_routines() ->
    _Th1 = xa_append_fast(xa_air_rt_w1n_fmx_routines(), xa_air_rt_w1n_fpx_builtins()),
    _Th2 = xa_append_fast(xa_air_rt_w1n_f16_routines(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_w1n_bits_routines(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_w1n_flt_part_10(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_w1n_flt_part_9(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_w1n_flt_part_8(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_w1n_flt_part_7(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_w1n_flt_part_6(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_w1n_flt_part_5(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_w1n_flt_part_4(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_w1n_flt_part_3(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_w1n_flt_part_2(), _Th11),
    xa_append_fast(xa_air_rt_w1n_flt_part_1(), _Th12).

%% Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
%% results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
%% kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
%% takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
%% the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
%% so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
xa_air_rt_w1n_f64v_red_routines() ->
    [
        [
            routine,
            "rt_b_f64_vec_sum_u",
            [[v, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', w, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1n_err_not_f64v_f64", w]
                ],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                    [
                        'if',
                        ['or', ['>=', n, 16384], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1n_f64_sum_u_big", v, n]
                    ],
                    [
                        tailcall,
                        "rt_w1d_f64_sum_chunk",
                        v,
                        0,
                        n,
                        [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_sum_u_big",
            [[v, val], [n, i64]],
            '->',
            [f64],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
            [
                'let',
                [[has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]],
                ['if', ['<', n, 16384], [tailcall, "rt_w1d_f64_sum_chunk", v, 0, n, has_avx]],
                [
                    'let*',
                    [
                        [ch, i64, ['and', [shr, n, 2], -8]],
                        [c0, f64, [call, "rt_w1d_f64_sum_chunk", v, 0, ch, has_avx]],
                        [c1, f64, [call, "rt_w1d_f64_sum_chunk", v, ch, ch, has_avx]],
                        [c2, f64, [call, "rt_w1d_f64_sum_chunk", v, ['*', ch, 2], ch, has_avx]],
                        [s3, i64, ['*', ch, 3]],
                        [c3, f64, [call, "rt_w1d_f64_sum_chunk", v, s3, ['-', n, s3], has_avx]]
                    ],
                    [ret, [fadd, [fadd, c0, c1], [fadd, c2, c3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_dot_u",
            [[a, val], [b, val]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1n_err_not_f64v_f64", wa]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wb, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1n_err_not_f64v_f64", wb]
                ],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', ['-', wa, 5]], 8]]],
                    ['if', ['!=', na, [load, i64, ['i64->ptr', ['-', wb, 5]], 8]], [tailcall, "rt_w1n_prim_oob_f64"]],
                    [
                        'if',
                        ['or', ['>=', na, 16384], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1n_f64_dot_u_big", a, b, na]
                    ],
                    [
                        tailcall,
                        "rt_w1d_f64_dot_chunk",
                        a,
                        b,
                        0,
                        na,
                        [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_dot_u_big",
            [[a, val], [b, val], [na, i64]],
            '->',
            [f64],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
            [
                'let',
                [[has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]],
                ['if', ['<', na, 16384], [tailcall, "rt_w1d_f64_dot_chunk", a, b, 0, na, has_avx]],
                [
                    'let*',
                    [
                        [ch, i64, ['and', [shr, na, 2], -8]],
                        [c0, f64, [call, "rt_w1d_f64_dot_chunk", a, b, 0, ch, has_avx]],
                        [c1, f64, [call, "rt_w1d_f64_dot_chunk", a, b, ch, ch, has_avx]],
                        [c2, f64, [call, "rt_w1d_f64_dot_chunk", a, b, ['*', ch, 2], ch, has_avx]],
                        [s3, i64, ['*', ch, 3]],
                        [c3, f64, [call, "rt_w1d_f64_dot_chunk", a, b, s3, ['-', na, s3], has_avx]]
                    ],
                    [ret, [fadd, [fadd, c0, c1], [fadd, c2, c3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_err_not_f64v_f64",
            [[w, i64]],
            '->',
            [f64],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_f64v", w],
            [ret, [f, 0.0]]
        ],
        [
            routine,
            "rt_w1n_prim_oob_f64",
            nil,
            '->',
            [f64],
            [attrs, noguard, noreturn],
            ['call-void', "rt_prim_oob"],
            [ret, [f, 0.0]]
        ],
        [
            routine,
            "rt_w1n_err_not_f64_val",
            [[w, i64]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_f64", w],
            [ret, [nil]]
        ]
    ].

%% Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
%% unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
%% check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
%% in-place axpy needs no frame on its in-place path.
xa_air_rt_w1n_f64v_blas_routines() ->
    [
        [
            routine,
            "rt_b_f64_vec_axpy_u",
            [[sc, f64], [x, val], [y, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wx, i64, ['val->i64', x]], [wy, i64, ['val->i64', y]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wx, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wx, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wx]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wy, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wy, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wy]
                ],
                [
                    'let',
                    [[nx, i64, [load, i64, ['i64->ptr', ['-', wx, 5]], 8]]],
                    ['if', ['!=', nx, [load, i64, ['i64->ptr', ['-', wy, 5]], 8]], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1n_f64_vec_axpy_u_slow", sc, x, y, nx]],
                    [
                        'let*',
                        [[totb, i64, ['+', 16, [shl, nx, 3]]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1n_f64_vec_axpy_u_slow", sc, x, y, nx]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, ['i64->ptr', cur], 8, nx],
                        [
                            'let',
                            [[has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]],
                            [
                                tailcall,
                                "rt_w1d_f64_axpy_lanes",
                                ['+', cur, 16],
                                ['+', wx, 11],
                                ['+', wy, 11],
                                ['if', ['!=', has_avx, 0], [shr, nx, 2], 0],
                                ['if', ['!=', has_avx, 0], ['and', nx, 3], nx],
                                sc,
                                ['i64->val', ['or', cur, 5]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_vec_axpy_u_slow",
            [[sc, f64], [x, val], [y, val], [nx, i64]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', nx, 1]]],
            [
                'let*',
                [
                    [totb, i64, ['+', 16, ['*', nx, 8]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                [store, i64, pp, 8, nx],
                [
                    tailcall,
                    "rt_w1d_f64_axpy_lanes",
                    ['+', p, 16],
                    ['+', ['val->i64', x], 11],
                    ['+', ['val->i64', y], 11],
                    ['if', ['!=', has_avx, 0], [shr, nx, 2], 0],
                    ['if', ['!=', has_avx, 0], ['and', nx, 3], nx],
                    sc,
                    ['i64->val', ['or', p, 5]]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_vec_axpy_u",
            [[sc, f64], [x, val], [y, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_f64_vec_axpy_u", sc, x, y]],
            [
                'let',
                [[wx, i64, ['val->i64', x]], [wy, i64, ['val->i64', y]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wx, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wx, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wx]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wy, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wy, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wy]
                ],
                [
                    'let*',
                    [
                        [oy, i64, ['-', wy, 5]],
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ab, i64, ['tc-load', 'arena-base']],
                        [ne, i64, ['tc-load', 'nursery-end']],
                        [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['or', ['u<', oy, lo], ['u>=', oy, ne]],
                            [
                                'or',
                                ['!=', ab, 0],
                                ['!=', ['tc-load', 'arena-depth'], 0],
                                ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                ['u<', oy, ['tc-load', 'old-start']],
                                ['u>=', oy, ['tc-load', 'old-bump']]
                            ]
                        ],
                        [tailcall, "rt_b_f64_vec_axpy_u", sc, x, y]
                    ],
                    [
                        'let',
                        [
                            [nx, i64, [load, i64, ['i64->ptr', ['-', wx, 5]], 8]],
                            [has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]
                        ],
                        ['if', ['!=', nx, [load, i64, ['i64->ptr', oy], 8]], [tailcall, "rt_prim_oob_val"]],
                        [
                            tailcall,
                            "rt_w1d_f64_axpy_lanes",
                            ['+', wy, 11],
                            ['+', wx, 11],
                            ['+', wy, 11],
                            ['if', ['!=', has_avx, 0], [shr, nx, 2], 0],
                            ['if', ['!=', has_avx, 0], ['and', nx, 3], nx],
                            sc,
                            y
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_scale_u",
            [[v, val], [sc, f64]],
            '->',
            [val],
            [
                'let',
                [[wv, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wv, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wv]
                ],
                [
                    'let*',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', wv, 5]], 8]], [totb, i64, ['+', 16, [shl, n, 3]]]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1n_f64_vec_scale_u_slow", v, sc, n]],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1n_f64_vec_scale_u_slow", v, sc, n]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, ['i64->ptr', cur], 8, n],
                        ['call-void', "rt_w1d_f64_scale_lanes", ['+', cur, 16], ['+', wv, 11], n, sc],
                        [ret, ['i64->val', ['or', cur, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_f64_vec_scale_u_slow",
            [[v, val], [sc, f64], [n, i64]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
            [
                'let*',
                [
                    [totb, i64, ['+', 16, ['*', n, 8]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                [store, i64, pp, 8, n],
                ['call-void', "rt_w1d_f64_scale_lanes", ['+', p, 16], ['+', ['val->i64', v], 11], n, sc],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries.
xa_air_rt_w1n_f64_ops() ->
    (xa_air_rt_w1n_f64_binops() ++ (xa_air_rt_w1n_f64v_red_routines() ++ xa_air_rt_w1n_f64v_blas_routines())).

%% Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
%% fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
xa_air_rt_w1n_routines() ->
    (xa_air_rt_w1n_f64_ops() ++ [xa_air_rt_w1n_fmt_u64_d8_routine() | [xa_air_rt_w1n_fmt_u64_long_routine() | [xa_air_rt_w1n_fmt_u64_d16_routine() | [xa_air_rt_w1n_fmt_u64_d20_routine() | [xa_air_rt_w1n_fmt_d16_slow_routine() | [xa_air_rt_w1n_fmt_d20_slow_routine() | [xa_air_rt_w1n_parse_fixnum_fast_routine() | al_cons(xa_air_rt_w1n_scan_dec_exp_routine(), (xa_air_rt_w1n_ryu_format_routines() ++ (xa_air_rt_w1n_ryu_emit_fast_routines() ++ (xa_air_rt_w1n_ryu_emit_long_routines() ++ (xa_air_rt_w1n_big_routines() ++ xa_air_rt_w1n_flt_routines())))))]]]]]]]).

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

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

