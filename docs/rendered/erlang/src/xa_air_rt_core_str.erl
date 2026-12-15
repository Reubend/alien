% [Alien pure view (erlang) | 16 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_core_str_routines/0, xa_air_rt_core_vec_io_routines/0]).

%% Core string and symbol routines rt_str_alloc_slow through rt_b_char_code_at (part 1 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_1() ->
    [
        [
            routine,
            "rt_str_alloc_slow",
            [[nbytes, i64], [totb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                [store, i64, pp, 8, nbytes],
                [store, i64, pp, ['-', totb, 8], 0],
                [ret, ['i64->val', ['or', p, 2]]]
            ]
        ],
        [
            routine,
            "rt_str_alloc",
            [[nbytes, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u>', ['-', nbytes, 1], 67108863],
                [
                    'if',
                    ['==', nbytes, 0],
                    [ret, [data, "rt_d_empty"]],
                    ['if', ['<', nbytes, 0], [tailcall, "rt_prim_oob_val"], [tailcall, "rt_err_str_big_val"]]
                ]
            ],
            [
                'let*',
                [[totb, i64, ['and', ['+', nbytes, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_str_alloc_slow", nbytes, totb]],
                ['hp-set', nxt],
                [
                    'let',
                    [[pp, ptr, ['i64->ptr', cur]]],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                    [store, i64, pp, 8, nbytes],
                    [store, i64, ['i64->ptr', nxt], -8, 0],
                    [ret, ['i64->val', ['or', cur, 2]]]
                ]
            ]
        ],
        [
            routine,
            "rt_str_alloc_any",
            [[nbytes, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u<=', nbytes, 67108864], [tailcall, "rt_str_alloc", nbytes]],
            ['if', ['u>', nbytes, 536870888], [tailcall, "rt_prim_oob_val"]],
            [tailcall, "rt_str_alloc_slow", nbytes, ['and', ['+', nbytes, 24], -8]]
        ],
        [
            routine,
            "rt_b_string_length",
            [[s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', w, 7], 2], [tailcall, "rt_err_not_str_val"]],
                [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', w], 6], 3]]]
            ]
        ],
        [
            routine,
            "rt_b_char_code_at",
            [[s, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]], [i, i64, [sar, wi, 3]]],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, slen]]],
                    ['if', ['or', ['<', i, 0], ['>=', i, slen]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let',
                        [[b, i8, [load, i8, ['i64->ptr', ['-', ws, 2]], ['+', 16, i]]]],
                        [ret, ['fix-word', [shl, [zext, i64, b], 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Core string and symbol routines rt_str_append2 through rt_str_fill2 (part 2 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_2() ->
    [[routine, "rt_str_append2", [[a, val], [b, val]], '->', [val], [attrs, noguard], [
        'if',
        [
            'or',
            ['!=', ['and', ['or', ['xor', ['val->i64', a], 2], ['xor', ['val->i64', b], 2]], 7], 0],
            ['==', ['tc-load', sandbox], 2]
        ],
        [tailcall, "rt_str_append2_slow", a, b]
    ], [
        'let',
        [
            [la, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 6]],
            [lb, i64, [load, i64, ['i64->ptr', ['val->i64', b]], 6]]
        ],
        ['if', ['==', la, 0], [ret, b]],
        ['if', ['==', lb, 0], [ret, a]],
        [
            'let*',
            [[n, i64, ['+', la, lb]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, ['and', ['+', n, 24], -8]]]],
            [
                'if',
                ['or', ['u>', n, 67108864], ['u>', nxt, ['hl-get']]],
                [tailcall, "rt_str_append2_slow", a, b]
            ],
            ['hp-set', nxt],
            [store, i64, ['i64->ptr', nxt], -8, 0],
            [store, i64, ['i64->ptr', cur], 0, ['or', [shl, ['-', nxt, cur], 8], 16]],
            [store, i64, ['i64->ptr', cur], 8, n],
            [
                'if',
                ['u<=', la, 16],
                [
                    progn,
                    [
                        'if',
                        ['u<', la, 8],
                        [
                            'if',
                            ['u<', la, 4],
                            [
                                'if',
                                ['u<', la, 2],
                                [store, i8, ['i64->ptr', cur], 16, [load, i8, ['i64->ptr', ['val->i64', a]], 14]],
                                [
                                    progn,
                                    [store, i16, ['i64->ptr', cur], 16, [load, i16, ['i64->ptr', ['val->i64', a]], 14]],
                                    [
                                        store,
                                        i16,
                                        ['i64->ptr', ['+', cur, la]],
                                        14,
                                        [load, i16, ['i64->ptr', ['+', ['val->i64', a], la]], 12]
                                    ]
                                ]
                            ],
                            [
                                progn,
                                [store, i32, ['i64->ptr', cur], 16, [load, i32, ['i64->ptr', ['val->i64', a]], 14]],
                                [
                                    store,
                                    i32,
                                    ['i64->ptr', ['+', cur, la]],
                                    12,
                                    [load, i32, ['i64->ptr', ['+', ['val->i64', a], la]], 10]
                                ]
                            ]
                        ],
                        [
                            progn,
                            [store, i64, ['i64->ptr', cur], 16, [load, i64, ['i64->ptr', ['val->i64', a]], 14]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', cur, la]],
                                8,
                                [load, i64, ['i64->ptr', ['+', ['val->i64', a], la]], 6]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[db, i64, ['+', cur, la]]],
                        [
                            'if',
                            ['u<=', lb, 16],
                            [
                                progn,
                                [
                                    'if',
                                    ['u<', lb, 8],
                                    [
                                        'if',
                                        ['u<', lb, 4],
                                        [
                                            'if',
                                            ['u<', lb, 2],
                                            [store, i8, ['i64->ptr', db], 16, [load, i8, ['i64->ptr', ['val->i64', b]], 14]],
                                            [
                                                progn,
                                                [store, i16, ['i64->ptr', db], 16, [load, i16, ['i64->ptr', ['val->i64', b]], 14]],
                                                [
                                                    store,
                                                    i16,
                                                    ['i64->ptr', ['+', db, lb]],
                                                    14,
                                                    [load, i16, ['i64->ptr', ['+', ['val->i64', b], lb]], 12]
                                                ]
                                            ]
                                        ],
                                        [
                                            progn,
                                            [store, i32, ['i64->ptr', db], 16, [load, i32, ['i64->ptr', ['val->i64', b]], 14]],
                                            [
                                                store,
                                                i32,
                                                ['i64->ptr', ['+', db, lb]],
                                                12,
                                                [load, i32, ['i64->ptr', ['+', ['val->i64', b], lb]], 10]
                                            ]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', db], 16, [load, i64, ['i64->ptr', ['val->i64', b]], 14]],
                                        [
                                            store,
                                            i64,
                                            ['i64->ptr', ['+', db, lb]],
                                            8,
                                            [load, i64, ['i64->ptr', ['+', ['val->i64', b], lb]], 6]
                                        ]
                                    ]
                                ],
                                [ret, ['i64->val', ['or', cur, 2]]]
                            ]
                        ],
                        [tailcall, "rt_str_fill_at", cur, db, ['val->i64', b], lb]
                    ]
                ]
            ],
            [
                'if',
                ['u<=', lb, 16],
                [
                    'let',
                    [[db, i64, ['+', cur, la]]],
                    [
                        'if',
                        ['u<', lb, 8],
                        [
                            'if',
                            ['u<', lb, 4],
                            [
                                'if',
                                ['u<', lb, 2],
                                [store, i8, ['i64->ptr', db], 16, [load, i8, ['i64->ptr', ['val->i64', b]], 14]],
                                [
                                    progn,
                                    [store, i16, ['i64->ptr', db], 16, [load, i16, ['i64->ptr', ['val->i64', b]], 14]],
                                    [
                                        store,
                                        i16,
                                        ['i64->ptr', ['+', db, lb]],
                                        14,
                                        [load, i16, ['i64->ptr', ['+', ['val->i64', b], lb]], 12]
                                    ]
                                ]
                            ],
                            [
                                progn,
                                [store, i32, ['i64->ptr', db], 16, [load, i32, ['i64->ptr', ['val->i64', b]], 14]],
                                [
                                    store,
                                    i32,
                                    ['i64->ptr', ['+', db, lb]],
                                    12,
                                    [load, i32, ['i64->ptr', ['+', ['val->i64', b], lb]], 10]
                                ]
                            ]
                        ],
                        [
                            progn,
                            [store, i64, ['i64->ptr', db], 16, [load, i64, ['i64->ptr', ['val->i64', b]], 14]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', db, lb]],
                                8,
                                [load, i64, ['i64->ptr', ['+', ['val->i64', b], lb]], 6]
                            ]
                        ]
                    ],
                    [tailcall, "rt_str_fill_at", cur, cur, ['val->i64', a], la]
                ]
            ],
            [tailcall, "rt_str_fill2", cur, ['val->i64', a], la, ['val->i64', b], lb]
        ]
    ]], [
        routine,
        "rt_str_fill2",
        [[dst, i64], [wa, i64], [la, i64], [wb, i64], [lb, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['u>=', la, 64],
            [memcpy, ['i64->ptr', ['+', dst, 16]], ['i64->ptr', ['+', wa, 14]], la],
            [
                'let',
                [[off, i64, 8], [lim, i64, ['-', la, 8]]],
                [store, i64, ['i64->ptr', dst], 16, [load, i64, ['i64->ptr', wa], 14]],
                [store, i64, ['i64->ptr', ['+', dst, la]], 8, [load, i64, ['i64->ptr', ['+', wa, la]], 6]],
                [
                    while,
                    ['u<', off, lim],
                    [store, i64, ['i64->ptr', ['+', dst, off]], 16, [load, i64, ['i64->ptr', ['+', wa, off]], 14]],
                    ['set!', off, ['+', off, 8]]
                ]
            ]
        ],
        [tailcall, "rt_str_fill_at", dst, ['+', dst, la], wb, lb]
    ]].

%% Core string and symbol routines rt_str_append2_slow through rt_str_append_fill (part 3 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_3() ->
    [
        [
            routine,
            "rt_str_append2_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wb, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [la, i64, [load, i64, ['i64->ptr', ['-', wa, 2]], 8]],
                        [lb, i64, [load, i64, ['i64->ptr', ['-', wb, 2]], 8]]
                    ],
                    ['if', ['==', la, 0], [progn, ['call-void', "rt_sb_charge", 1], [ret, b]]],
                    ['if', ['==', lb, 0], [progn, ['call-void', "rt_sb_charge", 1], [ret, a]]],
                    ['call-void', "rt_sb_charge", ['+', 1, [shr, ['+', la, lb], 6]]],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', la, lb]]],
                            [oo, i64, ['-', ['val->i64', out], 2]],
                            [oa, i64, ['-', ['val->i64', a], 2]],
                            [ob, i64, ['-', ['val->i64', b], 2]]
                        ],
                        [
                            'if',
                            ['<', la, 64],
                            [
                                'let',
                                [[da, ptr, ['i64->ptr', ['+', oo, 16]]], [sa, ptr, ['i64->ptr', ['+', oa, 16]]], [k, i64, 0]],
                                [while, ['<=', ['+', k, 8], la], [store, i64, da, k, [load, i64, sa, k]], ['set!', k, ['+', k, 8]]],
                                [while, ['<', k, la], [store, i8, da, k, [load, i8, sa, k]], ['set!', k, ['+', k, 1]]]
                            ],
                            [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', oa, 16]], la]
                        ],
                        [
                            'if',
                            ['<', lb, 64],
                            [
                                'let',
                                [
                                    [db, ptr, ['i64->ptr', ['+', ['+', oo, 16], la]]],
                                    [sb, ptr, ['i64->ptr', ['+', ob, 16]]],
                                    [k, i64, 0]
                                ],
                                [while, ['<=', ['+', k, 8], lb], [store, i64, db, k, [load, i64, sb, k]], ['set!', k, ['+', k, 8]]],
                                [while, ['<', k, lb], [store, i8, db, k, [load, i8, sb, k]], ['set!', k, ['+', k, 1]]]
                            ],
                            [memcpy, ['i64->ptr', ['+', ['+', oo, 16], la]], ['i64->ptr', ['+', ob, 16]], lb]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_string_append",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [tailcall, "rt_variadic_string_append", [nil], argc, ['ptr->i64', argv]]
            ],
            [
                'let',
                [[tot, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[ws, i64, ['val->i64', [loadx, val, argv, i, 8, 0]]]],
                        [
                            'if',
                            ['!=', ['and', ws, 7], 2],
                            [tailcall, "rt_variadic_string_append", [nil], argc, ['ptr->i64', argv]]
                        ],
                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ws], 6]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, ['and', ['+', tot, 24], -8]]]],
                    [
                        'if',
                        ['or', ['u>', tot, 67108864], ['u>', nxt, ['hl-get']]],
                        [tailcall, "rt_variadic_string_append", [nil], argc, ['ptr->i64', argv]]
                    ],
                    ['hp-set', nxt],
                    [store, i64, ['i64->ptr', nxt], -8, 0],
                    [store, i64, ['i64->ptr', cur], 0, ['or', [shl, ['-', nxt, cur], 8], 16]],
                    [store, i64, ['i64->ptr', cur], 8, tot],
                    [tailcall, "rt_str_append_fill", cur, argc, ['ptr->i64', argv]]
                ]
            ]
        ],
        [
            routine,
            "rt_str_append_fill",
            [[dst, i64], [argc, i64], [argv, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dw, i64, dst], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let*',
                        [
                            [ws, i64, ['val->i64', [loadx, val, ['i64->ptr', argv], i, 8, 0]]],
                            [n, i64, [load, i64, ['i64->ptr', ws], 6]]
                        ],
                        [
                            'if',
                            ['!=', n, 0],
                            [
                                'if',
                                ['u<=', n, 16],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['u<', n, 8],
                                        [
                                            'if',
                                            ['u<', n, 4],
                                            [
                                                'if',
                                                ['u<', n, 2],
                                                [store, i8, ['i64->ptr', dw], 16, [load, i8, ['i64->ptr', ws], 14]],
                                                [
                                                    progn,
                                                    [store, i16, ['i64->ptr', dw], 16, [load, i16, ['i64->ptr', ws], 14]],
                                                    [store, i16, ['i64->ptr', ['+', dw, n]], 14, [load, i16, ['i64->ptr', ['+', ws, n]], 12]]
                                                ]
                                            ],
                                            [
                                                progn,
                                                [store, i32, ['i64->ptr', dw], 16, [load, i32, ['i64->ptr', ws], 14]],
                                                [store, i32, ['i64->ptr', ['+', dw, n]], 12, [load, i32, ['i64->ptr', ['+', ws, n]], 10]]
                                            ]
                                        ],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', ws], 14]],
                                            [store, i64, ['i64->ptr', ['+', dw, n]], 8, [load, i64, ['i64->ptr', ['+', ws, n]], 6]]
                                        ]
                                    ],
                                    ['set!', dw, ['+', dw, n]]
                                ],
                                [
                                    'let',
                                    [[off, i64, 8], [lim, i64, ['-', n, 8]]],
                                    [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', ws], 14]],
                                    [store, i64, ['i64->ptr', ['+', dw, n]], 8, [load, i64, ['i64->ptr', ['+', ws, n]], 6]],
                                    [
                                        while,
                                        ['u<', off, lim],
                                        [store, i64, ['i64->ptr', ['+', dw, off]], 16, [load, i64, ['i64->ptr', ['+', ws, off]], 14]],
                                        ['set!', off, ['+', off, 8]]
                                    ],
                                    ['set!', dw, ['+', dw, ['+', lim, 8]]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, ['i64->val', ['or', dst, 2]]]
            ]
        ]
    ].

%% Core string and symbol routines rt_variadic_string_append through rt_str_join_fill0 (part 4 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_4() ->
    [
        [
            routine,
            "rt_variadic_string_append",
            [[args, val], [argc, i64], [argv, i64]],
            '->',
            [val],
            ['call-void', "rt_sb_charge", ['+', 1, argc]],
            [
                'let',
                [[av, i64, argv], [tot, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let*',
                        [[s, val, [call, "rt_variadic_arg", args, av, i]], [ws, i64, ['val->i64', s]]],
                        [
                            'if',
                            ['!=', ['and', ws, 7], 2],
                            [
                                progn,
                                [
                                    'if',
                                    ['>', argc, 1030],
                                    ['call-void', "rt_err_expects", [data, "rt_d_efs_sapp"], ws],
                                    ['call-void', "rt_err_not_str"]
                                ],
                                [ret, [nil]]
                            ]
                        ],
                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                ['call-void', "rt_sb_charge", [shr, ['if', ['u>', tot, 67108864], 67108864, tot], 6]],
                [
                    'let*',
                    [[out, val, [call, "rt_str_alloc", tot]], [dst_off, i64, 0], [j, i64, 0]],
                    [
                        while,
                        ['<', j, argc],
                        [
                            'let*',
                            [
                                [s, val, [call, "rt_variadic_arg", args, av, j]],
                                [os, i64, ['-', ['val->i64', s], 2]],
                                [slen, i64, [load, i64, ['i64->ptr', os], 8]],
                                [oo, i64, ['-', ['val->i64', out], 2]]
                            ],
                            [
                                'if',
                                ['>', slen, 0],
                                [
                                    'if',
                                    ['<', slen, 64],
                                    [
                                        'let',
                                        [
                                            [da, ptr, ['i64->ptr', ['+', ['+', oo, 16], dst_off]]],
                                            [sa, ptr, ['i64->ptr', ['+', os, 16]]],
                                            [k, i64, 0]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', k, 8], slen],
                                            [store, i64, da, k, [load, i64, sa, k]],
                                            ['set!', k, ['+', k, 8]]
                                        ],
                                        [while, ['<', k, slen], [store, i8, da, k, [load, i8, sa, k]], ['set!', k, ['+', k, 1]]]
                                    ],
                                    [memcpy, ['i64->ptr', ['+', ['+', oo, 16], dst_off]], ['i64->ptr', ['+', os, 16]], slen]
                                ]
                            ],
                            ['set!', dst_off, ['+', dst_off, slen]],
                            ['set!', j, ['+', j, 1]]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_string_join",
            [[lst, val], [sep, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', sep], 7], 2], ['==', ['tc-load', sandbox], 2]],
                [tailcall, "rt_string_join_slow", lst, sep]
            ],
            [
                'let',
                [[c, i64, ['val->i64', lst]], [cnt, i64, 0], [sum, i64, 0]],
                [
                    while,
                    ['==', ['and', c, 7], 1],
                    [
                        'let',
                        [[we, i64, ['val->i64', [load, val, ['i64->ptr', c], 7]]]],
                        ['if', ['!=', ['and', we, 7], 2], [tailcall, "rt_string_join_slow", lst, sep]],
                        ['set!', sum, ['+', sum, [load, i64, ['i64->ptr', we], 6]]],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]]
                    ]
                ],
                ['if', ['!=', c, 7], [tailcall, "rt_string_join_slow", lst, sep]],
                ['if', ['==', cnt, 0], [ret, [data, "rt_d_empty"]]],
                ['if', ['==', cnt, 1], [ret, [load, val, ['i64->ptr', ['val->i64', lst]], 7]]],
                [
                    'let',
                    [[tot, i64, ['+', sum, ['*', ['-', cnt, 1], [load, i64, ['i64->ptr', ['val->i64', sep]], 6]]]]],
                    ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, ['and', ['+', tot, 24], -8]]]],
                        [
                            'if',
                            ['or', ['u>', tot, 67108864], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_string_join_slow", lst, sep]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', nxt], -8, 0],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, ['-', nxt, cur], 8], 16]],
                        [store, i64, ['i64->ptr', cur], 8, tot],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', ['val->i64', sep]], 6], 0],
                            [tailcall, "rt_str_join_fill0", cur, ['val->i64', lst]]
                        ],
                        [tailcall, "rt_str_join_fill", cur, ['val->i64', lst], ['val->i64', sep]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_str_join_fill0",
            [[dst, i64], [c, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dp, ptr, ['i64->ptr', dst]], [cv, val, ['i64->val', c]]],
                [
                    while,
                    ['!=', ['val->i64', cv], 7],
                    [
                        'let',
                        [[wv, val, [load, val, cv, 7]]],
                        [
                            'if',
                            ['u<=', [load, i64, wv, 6], 16],
                            [
                                'let',
                                [[n, i64, [load, i64, wv, 6]]],
                                [
                                    'if',
                                    ['!=', n, 0],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['u<', n, 8],
                                            [
                                                'if',
                                                ['u<', n, 4],
                                                [
                                                    'if',
                                                    ['u<', n, 2],
                                                    [store, i8, dp, 16, [load, i8, wv, 14]],
                                                    [
                                                        progn,
                                                        [store, i16, dp, 16, [load, i16, wv, 14]],
                                                        [store, i16, ['ptr+', dp, n], 14, [load, i16, ['i64->ptr', ['+', ['val->i64', wv], n]], 12]]
                                                    ]
                                                ],
                                                [
                                                    progn,
                                                    [store, i32, dp, 16, [load, i32, wv, 14]],
                                                    [store, i32, ['ptr+', dp, n], 12, [load, i32, ['i64->ptr', ['+', ['val->i64', wv], n]], 10]]
                                                ]
                                            ],
                                            [
                                                progn,
                                                [store, i64, dp, 16, [load, i64, wv, 14]],
                                                [store, i64, ['ptr+', dp, n], 8, [load, i64, ['i64->ptr', ['+', ['val->i64', wv], n]], 6]]
                                            ]
                                        ],
                                        ['set!', dp, ['ptr+', dp, n]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [[n, i64, [load, i64, wv, 6]], [off, i64, 8], [lim, i64, ['-', n, 8]]],
                                [store, i64, dp, 16, [load, i64, wv, 14]],
                                [store, i64, ['ptr+', dp, n], 8, [load, i64, ['i64->ptr', ['+', ['val->i64', wv], n]], 6]],
                                [
                                    while,
                                    ['u<', off, lim],
                                    [store, i64, ['ptr+', dp, off], 16, [load, i64, ['i64->ptr', ['+', ['val->i64', wv], off]], 14]],
                                    ['set!', off, ['+', off, 8]]
                                ],
                                ['set!', dp, ['ptr+', dp, ['+', lim, 8]]]
                            ]
                        ]
                    ],
                    ['set!', cv, [load, val, cv, 15]]
                ],
                [ret, ['i64->val', ['or', dst, 2]]]
            ]
        ]
    ].

%% Core string and symbol routines rt_str_join_fill through rt_string_join_slow (part 5 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_5() ->
    [
        [
            routine,
            "rt_str_join_fill",
            [[dst, i64], [c, i64], [wsep, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dw, i64, dst]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [we, i64, ['val->i64', [load, val, ['i64->ptr', c], 7]]],
                            [n, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['!=', n, 0],
                            [
                                'if',
                                ['u<=', n, 16],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['u<', n, 8],
                                        [
                                            'if',
                                            ['u<', n, 4],
                                            [
                                                'if',
                                                ['u<', n, 2],
                                                [store, i8, ['i64->ptr', dw], 16, [load, i8, ['i64->ptr', we], 14]],
                                                [
                                                    progn,
                                                    [store, i16, ['i64->ptr', dw], 16, [load, i16, ['i64->ptr', we], 14]],
                                                    [store, i16, ['i64->ptr', ['+', dw, n]], 14, [load, i16, ['i64->ptr', ['+', we, n]], 12]]
                                                ]
                                            ],
                                            [
                                                progn,
                                                [store, i32, ['i64->ptr', dw], 16, [load, i32, ['i64->ptr', we], 14]],
                                                [store, i32, ['i64->ptr', ['+', dw, n]], 12, [load, i32, ['i64->ptr', ['+', we, n]], 10]]
                                            ]
                                        ],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', we], 14]],
                                            [store, i64, ['i64->ptr', ['+', dw, n]], 8, [load, i64, ['i64->ptr', ['+', we, n]], 6]]
                                        ]
                                    ],
                                    ['set!', dw, ['+', dw, n]]
                                ],
                                [
                                    'let',
                                    [[off, i64, 8], [lim, i64, ['-', n, 8]]],
                                    [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', we], 14]],
                                    [store, i64, ['i64->ptr', ['+', dw, n]], 8, [load, i64, ['i64->ptr', ['+', we, n]], 6]],
                                    [
                                        while,
                                        ['u<', off, lim],
                                        [store, i64, ['i64->ptr', ['+', dw, off]], 16, [load, i64, ['i64->ptr', ['+', we, off]], 14]],
                                        ['set!', off, ['+', off, 8]]
                                    ],
                                    ['set!', dw, ['+', dw, ['+', lim, 8]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]],
                    ['if', ['==', c, 7], [break]],
                    [
                        'let',
                        [[sl, i64, [load, i64, ['i64->ptr', wsep], 6]]],
                        [
                            'if',
                            ['u<=', sl, 16],
                            [
                                progn,
                                [
                                    'if',
                                    ['u<', sl, 8],
                                    [
                                        'if',
                                        ['u<', sl, 4],
                                        [
                                            'if',
                                            ['u<', sl, 2],
                                            [store, i8, ['i64->ptr', dw], 16, [load, i8, ['i64->ptr', wsep], 14]],
                                            [
                                                progn,
                                                [store, i16, ['i64->ptr', dw], 16, [load, i16, ['i64->ptr', wsep], 14]],
                                                [store, i16, ['i64->ptr', ['+', dw, sl]], 14, [load, i16, ['i64->ptr', ['+', wsep, sl]], 12]]
                                            ]
                                        ],
                                        [
                                            progn,
                                            [store, i32, ['i64->ptr', dw], 16, [load, i32, ['i64->ptr', wsep], 14]],
                                            [store, i32, ['i64->ptr', ['+', dw, sl]], 12, [load, i32, ['i64->ptr', ['+', wsep, sl]], 10]]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', wsep], 14]],
                                        [store, i64, ['i64->ptr', ['+', dw, sl]], 8, [load, i64, ['i64->ptr', ['+', wsep, sl]], 6]]
                                    ]
                                ],
                                ['set!', dw, ['+', dw, sl]]
                            ],
                            [
                                'let',
                                [[off, i64, 8], [lim, i64, ['-', sl, 8]]],
                                [store, i64, ['i64->ptr', dw], 16, [load, i64, ['i64->ptr', wsep], 14]],
                                [store, i64, ['i64->ptr', ['+', dw, sl]], 8, [load, i64, ['i64->ptr', ['+', wsep, sl]], 6]],
                                [
                                    while,
                                    ['u<', off, lim],
                                    [store, i64, ['i64->ptr', ['+', dw, off]], 16, [load, i64, ['i64->ptr', ['+', wsep, off]], 14]],
                                    ['set!', off, ['+', off, 8]]
                                ],
                                ['set!', dw, ['+', dw, ['+', lim, 8]]]
                            ]
                        ]
                    ]
                ],
                [ret, ['i64->val', ['or', dst, 2]]]
            ]
        ],
        [
            routine,
            "rt_string_join_slow",
            [[lst, val], [sep, val]],
            '->',
            [val],
            [
                'let',
                [[wsep, i64, ['val->i64', sep]]],
                ['if', ['!=', ['and', wsep, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['call-void', "rt_sb_charge", 1],
                [
                    'let',
                    [[cur, val, lst], [sb, i64, ['tc-load', sandbox]], [cnt, i64, 0], [sum, i64, 0]],
                    [
                        while,
                        ['==', ['and', ['val->i64', cur], 7], 1],
                        ['if', ['==', sb, 2], ['call-void', "rt_sb_charge", 1]],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [we, i64, ['val->i64', el]]
                            ],
                            ['if', ['!=', ['and', we, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                            [
                                'let',
                                [[elen, i64, [load, i64, ['i64->ptr', ['-', we, 2]], 8]]],
                                ['set!', sum, ['+', sum, elen]],
                                ['set!', cnt, ['+', cnt, 1]],
                                ['set!', cur, [load, val, cp, 16]]
                            ]
                        ]
                    ],
                    ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                    ['if', ['==', cnt, 0], [ret, [data, "rt_d_empty"]]],
                    ['if', ['==', cnt, 1], [ret, [load, val, ['i64->ptr', ['-', ['val->i64', lst], 1]], 8]]],
                    [
                        'let*',
                        [
                            [seplen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', sep], 2]], 8]],
                            [tot, i64, ['+', sum, ['*', ['-', cnt, 1], seplen]]]
                        ],
                        ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                        [
                            'if',
                            ['==', sb, 2],
                            ['call-void', "rt_sb_charge", [shr, ['if', ['u>', tot, 67108864], 67108864, tot], 6]]
                        ],
                        [
                            'let',
                            [[out, val, [call, "rt_str_alloc", tot]], [dst_off, i64, 0], [c2, val, lst], [fst, i64, 1]],
                            [
                                while,
                                ['==', ['and', ['val->i64', c2], 7], 1],
                                [
                                    'if',
                                    ['==', fst, 0],
                                    [
                                        'let*',
                                        [
                                            [os, i64, ['-', ['val->i64', sep], 2]],
                                            [sl, i64, [load, i64, ['i64->ptr', os], 8]],
                                            [oo, i64, ['-', ['val->i64', out], 2]]
                                        ],
                                        [
                                            'if',
                                            ['>', sl, 0],
                                            [memcpy, ['i64->ptr', ['+', ['+', oo, 16], dst_off]], ['i64->ptr', ['+', os, 16]], sl]
                                        ],
                                        ['set!', dst_off, ['+', dst_off, sl]]
                                    ]
                                ],
                                ['set!', fst, 0],
                                [
                                    'let*',
                                    [
                                        [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                        [el, val, [load, val, cp, 8]],
                                        [tl, val, [load, val, cp, 16]],
                                        [oe, i64, ['-', ['val->i64', el], 2]],
                                        [el_len, i64, [load, i64, ['i64->ptr', oe], 8]],
                                        [oo, i64, ['-', ['val->i64', out], 2]]
                                    ],
                                    [
                                        'if',
                                        ['>', el_len, 0],
                                        [memcpy, ['i64->ptr', ['+', ['+', oo, 16], dst_off]], ['i64->ptr', ['+', oe, 16]], el_len]
                                    ],
                                    ['set!', dst_off, ['+', dst_off, el_len]],
                                    ['set!', c2, tl]
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Core string and symbol routines rt_b_substring through rt_str_fill_at (part 6 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_6() ->
    [
        [
            routine,
            "rt_b_substring",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    [
                        '!=',
                        ['and', ['or', ['xor', ['val->i64', s], 2], ['or', ['val->i64', start], ['val->i64', 'end']]], 7],
                        0
                    ],
                    ['==', ['tc-load', sandbox], 2]
                ],
                [tailcall, "rt_substring_slow", s, start, 'end']
            ],
            [
                'let*',
                [
                    [slen, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 6]],
                    [si, i64, [sar, ['val->i64', start], 3]],
                    [ei, i64, [sar, ['val->i64', 'end'], 3]]
                ],
                [
                    'if',
                    ['u>', si, slen],
                    [
                        'if',
                        ['<', si, 0],
                        [progn, ['set!', si, ['+', si, slen]], ['if', ['<', si, 0], ['set!', si, 0]]],
                        ['set!', si, slen]
                    ]
                ],
                [
                    'if',
                    ['u>', ei, slen],
                    [
                        'if',
                        ['<', ei, 0],
                        [progn, ['set!', ei, ['+', ei, slen]], ['if', ['<', ei, 0], ['set!', ei, 0]]],
                        ['set!', ei, slen]
                    ]
                ],
                [
                    'let',
                    [[n, i64, ['-', ei, si]]],
                    ['if', ['<=', n, 0], [ret, [data, "rt_d_empty"]]],
                    ['if', ['==', n, slen], [ret, s]],
                    [
                        'let*',
                        [
                            [cur, i64, ['hp-get']],
                            [nxt, i64, ['+', cur, ['and', ['+', n, 24], -8]]],
                            [w, i64, ['+', ['val->i64', s], si]]
                        ],
                        [
                            'if',
                            ['or', ['u>', n, 67108864], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_substring_slow", s, start, 'end']
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', nxt], -8, 0],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, ['-', nxt, cur], 8], 16]],
                        [store, i64, ['i64->ptr', cur], 8, n],
                        [
                            'if',
                            ['u<=', n, 16],
                            [
                                'if',
                                ['u<', n, 8],
                                [
                                    'if',
                                    ['u<', n, 4],
                                    [
                                        'if',
                                        ['u<', n, 2],
                                        [
                                            progn,
                                            [store, i8, ['i64->ptr', cur], 16, [load, i8, ['i64->ptr', w], 14]],
                                            [ret, ['i64->val', ['or', cur, 2]]]
                                        ],
                                        [
                                            progn,
                                            [store, i16, ['i64->ptr', cur], 16, [load, i16, ['i64->ptr', w], 14]],
                                            [store, i16, ['i64->ptr', ['+', cur, n]], 14, [load, i16, ['i64->ptr', ['+', w, n]], 12]],
                                            [ret, ['i64->val', ['or', cur, 2]]]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [store, i32, ['i64->ptr', cur], 16, [load, i32, ['i64->ptr', w], 14]],
                                        [store, i32, ['i64->ptr', ['+', cur, n]], 12, [load, i32, ['i64->ptr', ['+', w, n]], 10]],
                                        [ret, ['i64->val', ['or', cur, 2]]]
                                    ]
                                ],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', cur], 16, [load, i64, ['i64->ptr', w], 14]],
                                    [store, i64, ['i64->ptr', ['+', cur, n]], 8, [load, i64, ['i64->ptr', ['+', w, n]], 6]],
                                    [ret, ['i64->val', ['or', cur, 2]]]
                                ]
                            ]
                        ],
                        [tailcall, "rt_str_fill_long", cur, w, n]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_str_fill_long",
            [[dst, i64], [w, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u>=', n, 64],
                [memcpy, ['i64->ptr', ['+', dst, 16]], ['i64->ptr', ['+', w, 14]], n],
                [
                    'let',
                    [[off, i64, 8], [lim, i64, ['-', n, 8]]],
                    [store, i64, ['i64->ptr', dst], 16, [load, i64, ['i64->ptr', w], 14]],
                    [store, i64, ['i64->ptr', ['+', dst, n]], 8, [load, i64, ['i64->ptr', ['+', w, n]], 6]],
                    [
                        while,
                        ['u<', off, lim],
                        [store, i64, ['i64->ptr', ['+', dst, off]], 16, [load, i64, ['i64->ptr', ['+', w, off]], 14]],
                        ['set!', off, ['+', off, 8]]
                    ]
                ]
            ],
            [ret, ['i64->val', ['or', dst, 2]]]
        ],
        [
            routine,
            "rt_str_fill_at",
            [[dst, i64], [d, i64], [w, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u<=', n, 16],
                [
                    'if',
                    ['u<', n, 8],
                    [
                        'if',
                        ['u<', n, 4],
                        [
                            'if',
                            ['u<', n, 2],
                            [store, i8, ['i64->ptr', d], 16, [load, i8, ['i64->ptr', w], 14]],
                            [
                                progn,
                                [store, i16, ['i64->ptr', d], 16, [load, i16, ['i64->ptr', w], 14]],
                                [store, i16, ['i64->ptr', ['+', d, n]], 14, [load, i16, ['i64->ptr', ['+', w, n]], 12]]
                            ]
                        ],
                        [
                            progn,
                            [store, i32, ['i64->ptr', d], 16, [load, i32, ['i64->ptr', w], 14]],
                            [store, i32, ['i64->ptr', ['+', d, n]], 12, [load, i32, ['i64->ptr', ['+', w, n]], 10]]
                        ]
                    ],
                    [
                        progn,
                        [store, i64, ['i64->ptr', d], 16, [load, i64, ['i64->ptr', w], 14]],
                        [store, i64, ['i64->ptr', ['+', d, n]], 8, [load, i64, ['i64->ptr', ['+', w, n]], 6]]
                    ]
                ],
                [
                    'if',
                    ['u>=', n, 64],
                    [memcpy, ['i64->ptr', ['+', d, 16]], ['i64->ptr', ['+', w, 14]], n],
                    [
                        'let',
                        [[off, i64, 8], [lim, i64, ['-', n, 8]]],
                        [store, i64, ['i64->ptr', d], 16, [load, i64, ['i64->ptr', w], 14]],
                        [store, i64, ['i64->ptr', ['+', d, n]], 8, [load, i64, ['i64->ptr', ['+', w, n]], 6]],
                        [
                            while,
                            ['u<', off, lim],
                            [store, i64, ['i64->ptr', ['+', d, off]], 16, [load, i64, ['i64->ptr', ['+', w, off]], 14]],
                            ['set!', off, ['+', off, 8]]
                        ]
                    ]
                ]
            ],
            [ret, ['i64->val', ['or', dst, 2]]]
        ]
    ].

%% Core string and symbol routines rt_substring_slow through rt_b_string_downcase (part 7 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_7() ->
    [
        [
            routine,
            "rt_substring_slow",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [w1, i64, ['val->i64', start]], [w2, i64, ['val->i64', 'end']]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['or', ['!=', ['and', w1, 7], 0], ['!=', ['and', w2, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [si, i64, [sar, w1, 3]],
                        [ei, i64, [sar, w2, 3]]
                    ],
                    ['if', ['<', si, 0], ['set!', si, ['+', si, slen]]],
                    ['if', ['<', si, 0], ['set!', si, 0]],
                    ['if', ['>', si, slen], ['set!', si, slen]],
                    ['if', ['<', ei, 0], ['set!', ei, ['+', ei, slen]]],
                    ['if', ['<', ei, 0], ['set!', ei, 0]],
                    ['if', ['>', ei, slen], ['set!', ei, slen]],
                    [
                        'let',
                        [[sub_len, i64, ['-', ei, si]]],
                        ['if', ['<=', sub_len, 0], [progn, ['call-void', "rt_sb_charge", 1], [ret, [data, "rt_d_empty"]]]],
                        ['call-void', "rt_sb_charge", ['+', 1, [shr, sub_len, 6]]],
                        ['if', ['==', sub_len, slen], [ret, s]],
                        [
                            'let*',
                            [
                                [out, val, [call, "rt_str_alloc_any", sub_len]],
                                [oo, i64, ['-', ['val->i64', out], 2]],
                                [os, i64, ['-', ['val->i64', s], 2]]
                            ],
                            [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', ['+', os, 16], si]], sub_len],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_string_downcase_slow",
            [[s, val]],
            '->',
            [val],
            [
                'let*',
                [[ws, i64, ['val->i64', s]], [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                ['call-void', "rt_sb_charge", ['+', 1, [shr, slen, 6]]],
                ['if', ['==', slen, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let',
                    [
                        [sp, ptr, ['i64->ptr', ['+', ['-', ws, 2], 16]]],
                        [m80, i64, -9187201950435737472],
                        [c3f, i64, 4557430888798830399],
                        [c25, i64, 2676586395008836901],
                        [has_up, i64, 0],
                        [si, i64, 0]
                    ],
                    [
                        while,
                        ['<=', ['+', si, 8], slen],
                        [
                            'let',
                            [[w, i64, [load, i64, sp, si]]],
                            [
                                'if',
                                ['==', ['and', w, m80], 0],
                                [
                                    'if',
                                    ['!=', ['and', ['xor', ['+', w, c3f], ['+', w, c25]], m80], 0],
                                    [progn, ['set!', has_up, 1], [break]]
                                ],
                                [
                                    'let',
                                    [[e8, i64, ['+', si, 8]], [j, i64, si]],
                                    [
                                        while,
                                        ['<', j, e8],
                                        [
                                            'let',
                                            [[c, i64, [zext, i64, [load, i8, sp, j]]]],
                                            ['if', ['u<', ['-', c, 65], 26], [progn, ['set!', has_up, 1], [break]]]
                                        ],
                                        ['set!', j, ['+', j, 1]]
                                    ],
                                    ['if', ['!=', has_up, 0], [break]]
                                ]
                            ]
                        ],
                        ['set!', si, ['+', si, 8]]
                    ],
                    [
                        'if',
                        ['==', has_up, 0],
                        [
                            while,
                            ['<', si, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, sp, si]]]],
                                ['if', ['u<', ['-', c, 65], 26], [progn, ['set!', has_up, 1], [break]]]
                            ],
                            ['set!', si, ['+', si, 1]]
                        ]
                    ],
                    ['if', ['==', has_up, 0], [ret, s]]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc_any", slen]],
                        [oo, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                        [os, i64, ['+', ['-', ['val->i64', s], 2], 16]],
                        [m80, i64, -9187201950435737472],
                        [c3f, i64, 4557430888798830399],
                        [c25, i64, 2676586395008836901],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<=', ['+', i, 8], slen],
                        [
                            'let',
                            [[w, i64, [load, i64, ['i64->ptr', ['+', os, i]], 0]]],
                            [
                                'if',
                                ['==', ['and', w, m80], 0],
                                [
                                    'let',
                                    [[up, i64, ['and', ['xor', ['+', w, c3f], ['+', w, c25]], m80]]],
                                    [store, i64, ['i64->ptr', ['+', oo, i]], 0, ['or', w, [shr, up, 2]]]
                                ],
                                [
                                    'let',
                                    [[e8, i64, ['+', i, 8]], [j, i64, i]],
                                    [
                                        while,
                                        ['<', j, e8],
                                        [
                                            'let',
                                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', os], j]]]],
                                            ['if', ['u<', ['-', c, 65], 26], ['set!', c, ['+', c, 32]]],
                                            [store, i8, ['i64->ptr', oo], j, [trunc, i8, c]],
                                            ['set!', j, ['+', j, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 8]]
                    ],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', os], i]]]],
                            ['if', ['u<', ['-', c, 65], 26], ['set!', c, ['+', c, 32]]],
                            [store, i8, ['i64->ptr', oo], i, [trunc, i8, c]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_string_downcase",
            [[s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_err_not_str_val"]],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_string_downcase_slow", s]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['==', slen, 0], [ret, [data, "rt_d_empty"]]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ws, 14]]], [w, i64, 0]],
                        [
                            'if',
                            ['u<=', slen, 8],
                            ['set!', w, ['and', [load, i64, sp, 0], [shr, -1, [shl, ['-', 8, slen], 3]]]],
                            [
                                'let',
                                [[si, i64, 0], [lim, i64, ['-', slen, 8]]],
                                [
                                    while,
                                    ['u<', si, lim],
                                    [
                                        'let*',
                                        [[cw, i64, [load, i64, sp, si]], [lo, i64, ['and', cw, 9187201950435737471]]],
                                        [
                                            'if',
                                            [
                                                '!=',
                                                [
                                                    'and',
                                                    ['and', ['xor', ['+', lo, 4557430888798830399], ['+', lo, 2676586395008836901]], ['xor', cw, -1]],
                                                    -9187201950435737472
                                                ],
                                                0
                                            ],
                                            [tailcall, "rt_string_downcase_slow", s]
                                        ]
                                    ],
                                    ['set!', si, ['+', si, 8]]
                                ],
                                ['set!', w, [load, i64, sp, lim]]
                            ]
                        ],
                        [
                            'let',
                            [[lo, i64, ['and', w, 9187201950435737471]]],
                            [
                                'if',
                                [
                                    '!=',
                                    [
                                        'and',
                                        ['and', ['xor', ['+', lo, 4557430888798830399], ['+', lo, 2676586395008836901]], ['xor', w, -1]],
                                        -9187201950435737472
                                    ],
                                    0
                                ],
                                [tailcall, "rt_string_downcase_slow", s]
                            ]
                        ],
                        [ret, s]
                    ]
                ]
            ]
        ]
    ].

%% Core string and symbol routines rt_b_string_ref through rt_b_str (part 8 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_8() ->
    [
        [
            routine,
            "rt_b_string_ref",
            [[s, val], [idx, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]], [i, i64, [sar, wi, 3]]],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, slen]]],
                    ['if', ['or', ['<', i, 0], ['>=', i, slen]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", 1]],
                            [os, i64, ['-', ['val->i64', s], 2]],
                            [oo, i64, ['-', ['val->i64', out], 2]],
                            [b, i8, [load, i8, ['i64->ptr', ['+', os, 16]], i]]
                        ],
                        [store, i8, ['i64->ptr', ['+', oo, 16]], 0, b],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_char_code",
            [[s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', w, 7], 2], [tailcall, "rt_err_not_str_val"]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', w], 6]]],
                    ['if', ['<=', slen, 0], [ret, ['i64->val', 0]]],
                    ['let', [[b, i8, [load, i8, ['i64->ptr', w], 14]]], [ret, ['fix-word', [shl, [zext, i64, b], 3]]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_symbol_to_string",
            [[sym, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sym]]],
                ['if', ['==', ['and', ['-', w, 3], 7], 0], [ret, [load, val, ['i64->ptr', w], 5]]],
                ['if', ['==', w, 7], [ret, [data, "rt_d_nil"]]],
                ['if', ['==', w, ['val->i64', ['$alien:sym:true']]], [ret, [data, "rt_d_t"]]],
                [tailcall, "rt_err_type_val"]
            ]
        ],
        [
            routine,
            "rt_b_string_to_symbol",
            [[s, val]],
            '->',
            [val],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let*',
                    [[os, i64, ['-', ws, 2]], [slen, i64, [load, i64, ['i64->ptr', os], 8]]],
                    [
                        'if',
                        ['==', slen, 1],
                        [
                            'let',
                            [[c0, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], 0]]]],
                            [
                                'if',
                                ['or', ['==', c0, 116], ['==', c0, 84]],
                                [
                                    'let',
                                    [[tv, i64, ['val->i64', ['$alien:sym:true']]]],
                                    ['if', ['!=', tv, 7], [ret, ['i64->val', tv]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[h, i64, -3750763034362895579], [i, i64, 0]],
                        [
                            while,
                            ['<', i, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], i]]]],
                                ['if', ['and', ['>=', c, 65], ['<=', c, 90]], ['set!', c, ['+', c, 32]]],
                                ['set!', h, ['*', ['xor', h, c], 1099511628211]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [
                            'let',
                            [[cur, i64, ['tc-load', 'weak-sym-head']]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', cur], 16], h],
                                    [
                                        'let*',
                                        [
                                            [nv, val, [load, val, ['i64->ptr', cur], 8]],
                                            [no, i64, ['-', ['val->i64', nv], 2]],
                                            [nl, i64, [load, i64, ['i64->ptr', no], 8]]
                                        ],
                                        [
                                            'if',
                                            ['==', nl, slen],
                                            [
                                                'let',
                                                [[eq_p, i64, 1], [k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, slen],
                                                    [
                                                        'let',
                                                        [
                                                            [c1, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], k]]],
                                                            [c2, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', no, 16]], k]]]
                                                        ],
                                                        ['if', ['and', ['>=', c1, 65], ['<=', c1, 90]], ['set!', c1, ['+', c1, 32]]],
                                                        ['if', ['!=', c1, c2], [progn, ['set!', eq_p, 0], [break]]],
                                                        ['set!', k, ['+', k, 1]]
                                                    ]
                                                ],
                                                ['if', ['!=', eq_p, 0], [ret, ['i64->val', ['or', cur, 3]]]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', cur, [load, i64, ['i64->ptr', cur], 24]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [nm, val, [call, "rt_b_string_downcase", s]],
                                [p, i64, [call, "rt_alloc", 32]],
                                [pp, ptr, ['i64->ptr', p]],
                                [head, i64, ['tc-load', 'weak-sym-head']]
                            ],
                            [store, i64, pp, 0, 8216],
                            [store, val, pp, 8, nm],
                            [store, i64, pp, 16, h],
                            [store, i64, pp, 24, head],
                            ['tc-store', 'weak-sym-head', p],
                            [ret, ['i64->val', ['or', p, 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_intern_buf",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            [
                'let',
                [[s, val, [call, "rt_str_alloc", n]]],
                [
                    'if',
                    ['>', n, 0],
                    [
                        'let',
                        [[os, i64, ['-', ['val->i64', s], 2]]],
                        [memcpy, ['i64->ptr', ['+', os, 16]], ['i64->ptr', buf], n]
                    ]
                ],
                [tailcall, "rt_b_string_to_symbol", s]
            ]
        ],
        [
            routine,
            "rt_b_sym",
            [[x, val]],
            '->',
            [val],
            [
                'let',
                [[tg, i64, ['and', ['val->i64', x], 7]]],
                ['if', ['==', tg, 3], [ret, x]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_to_symbol", x]],
                ['call-void', "rt_err_user"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_str",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [ret, x]],
                ['if', ['==', tg, 0], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['or', ['==', tg, 3], ['==', w, 7]], [tailcall, "rt_b_symbol_to_string", x]],
                [tailcall, "rt_b_format_sexp", x]
            ]
        ]
    ].

%% Core string and symbol routines rt_b_number_to_string through rt_b_int (part 9 of 9 of xa-air-rt-core-str-routines).
% local
xa_air_rt_core_str_part_9() ->
    [
        [
            routine,
            "rt_b_number_to_string",
            [[n, val]],
            '->',
            [val],
            [
                'let',
                [[w, i64, ['val->i64', n]]],
                ['if', ['!=', ['and', w, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [x, i64, [sar, w, 3]],
                        [neg, i64, ['if', ['<', x, 0], 1, 0]],
                        [u, i64, ['if', ['<', x, 0], ['-', 0, x], x]],
                        [tmp, i64, u],
                        [nd, i64, 1]
                    ],
                    [while, ['u>=', tmp, 10], ['set!', nd, ['+', nd, 1]], ['set!', tmp, [udiv, tmp, 10]]],
                    [
                        'let*',
                        [
                            [tot, i64, ['+', nd, neg]],
                            [out, val, [call, "rt_str_alloc", tot]],
                            [oo, i64, ['-', ['val->i64', out], 2]],
                            [idx, i64, ['-', tot, 1]]
                        ],
                        [
                            while,
                            ['u>=', u, 10],
                            [
                                'let',
                                [[d, i64, ['+', [urem, u, 10], 48]]],
                                [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, d]],
                                ['set!', u, [udiv, u, 10]],
                                ['set!', idx, ['-', idx, 1]]
                            ]
                        ],
                        [store, i8, ['i64->ptr', ['+', oo, 16]], idx, [trunc, i8, ['+', u, 48]]],
                        ['if', ['!=', neg, 0], [store, i8, ['i64->ptr', ['+', oo, 16]], 0, [trunc, i8, 45]]],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_string_to_number",
            [[s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [os, i64, ['-', ws, 2]],
                        [slen, i64, [load, i64, ['i64->ptr', os], 8]],
                        [i, i64, 0],
                        [sign, i64, 1]
                    ],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], i]]]],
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
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], i]]]],
                            [
                                'if',
                                ['==', c, 45],
                                [progn, ['set!', sign, -1], ['set!', i, ['+', i, 1]]],
                                ['if', ['==', c, 43], ['set!', i, ['+', i, 1]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[acc, i64, 0]],
                        [
                            while,
                            ['<', i, slen],
                            [
                                'let',
                                [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], i]], 48]]],
                                ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                ['set!', acc, ['+', ['*', acc, 10], d]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, ['fix-word', [shl, ['*', acc, sign], 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_int",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', ['val->i64', x], 7]]],
                ['if', ['==', tg, 0], [ret, x]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_to_number", x]],
                ['call-void', "rt_err_not_num"],
                [ret, [nil]]
            ]
        ]
    ].

%% Returns M4a core string allocation, indexing, concatenation, downcasing, symbol interning, and number/string conversions.
xa_air_rt_core_str_routines() ->
    _Th1 = xa_air_rt_core_str_part_9(),
    _Th2 = xa_append_fast(xa_air_rt_core_str_part_8(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_str_part_7(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_core_str_part_6(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_core_str_part_5(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_core_str_part_4(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_core_str_part_3(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_core_str_part_2(), _Th7),
    xa_append_fast(xa_air_rt_core_str_part_1(), _Th8).

%% Core vector, formatting and printing routines rt_vec_slow through rt_vec_ref_raw (part 1 of 5 of xa-air-rt-core-vec-io-routines).
% local
xa_air_rt_core_vec_io_part_1() ->
    [
        [
            routine,
            "rt_vec_slow",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u>', argc, 33554432], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
            [
                'let*',
                [
                    [av, i64, ['ptr->i64', argv]],
                    [totb, i64, ['+', 16, [shl, argc, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                [store, i64, pp, 8, argc],
                ['if', ['>', argc, 0], [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', av], [shl, argc, 3]]],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_vec",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u>', argc, 33554432], [tailcall, "rt_vec_slow", argc, argv]],
            [
                'let*',
                [
                    [bytes, i64, [shl, argc, 3]],
                    [totb, i64, ['+', 16, bytes]],
                    [cur, i64, ['hp-get']],
                    [nxt, i64, ['+', cur, totb]]
                ],
                ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_vec_slow", argc, argv]],
                ['hp-set', nxt],
                [
                    'let',
                    [[pp, ptr, ['i64->ptr', cur]]],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                    [store, i64, pp, 8, argc],
                    [
                        'if',
                        ['u>=', bytes, 32],
                        [
                            'let',
                            [[dp, ptr, ['ptr+', pp, 16]], [sp, ptr, argv], [end32, i64, ['-', nxt, 32]]],
                            [
                                while,
                                ['u<', ['ptr->i64', dp], end32],
                                [store, val, dp, 0, [load, val, sp, 0]],
                                [store, val, dp, 8, [load, val, sp, 8]],
                                [store, val, dp, 16, [load, val, sp, 16]],
                                [store, val, dp, 24, [load, val, sp, 24]],
                                ['set!', dp, ['ptr+', dp, 32]],
                                ['set!', sp, ['ptr+', sp, 32]]
                            ],
                            [
                                'let',
                                [[ts, ptr, ['ptr+', argv, ['-', bytes, 32]]], [td, ptr, ['i64->ptr', end32]]],
                                [store, val, td, 0, [load, val, ts, 0]],
                                [store, val, td, 8, [load, val, ts, 8]],
                                [store, val, td, 16, [load, val, ts, 16]],
                                [store, val, td, 24, [load, val, ts, 24]]
                            ]
                        ],
                        [
                            'if',
                            ['>', bytes, 0],
                            [
                                progn,
                                [store, val, pp, 16, [load, val, argv, 0]],
                                [
                                    'if',
                                    ['u>=', bytes, 16],
                                    [
                                        progn,
                                        [store, val, pp, 24, [load, val, argv, 8]],
                                        ['if', ['==', bytes, 24], [store, val, pp, 32, [load, val, argv, 16]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', ['or', cur, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let*',
                    [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]], [sub, i64, ['and', hdr, 248]]],
                    ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, ['fix-word', ['-', [shr, hdr, 8], 8]]]],
                    ['if', ['!=', sub, 104], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', w, 5]], 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_f64_box",
            [[x, f64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 16]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 4312],
                            [store, f64, pp, 8, x],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ],
                    [tailcall, "rt_f64_box_slow", x]
                ]
            ]
        ],
        [
            routine,
            "rt_f64_box_slow",
            [[x, f64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[bits, i64, ['f64->bits', x]], [p, i64, [call, "rt_alloc", 16]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 4312],
                [store, i64, pp, 8, bits],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    ['!=', ['and', wv, 7], 5],
                    [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_vref"], wv], [ret, [nil]]]
                ],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248]]],
                    ['if', ['==', sub, 120], [tailcall, "rt_vec_ref_raw", v, idx, 0]],
                    ['if', ['==', sub, 152], [tailcall, "rt_vec_ref_raw", v, idx, 1]],
                    [
                        'if',
                        ['!=', sub, 104],
                        [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_vref"], wv], [ret, [nil]]]
                    ],
                    ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let*',
                        [[n, i64, [load, i64, ['i64->ptr', ['-', wv, 5]], 8]], [i, i64, [sar, wi, 3]]],
                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                        ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                        [ret, [loadx, val, ['i64->ptr', ['-', wv, 5]], i, 8, 16]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_vec_ref_raw",
            [[col, val], [idx, val], [is_i64, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [oc, i64, ['-', ['val->i64', col], 5]],
                    [hdr, i64, [load, i64, ['i64->ptr', oc], 0]],
                    [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                    [wi, i64, ['val->i64', idx]],
                    [i, i64, [sar, wi, 3]]
                ],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                ['if', ['==', i, 0], [ret, [load, val, ['i64->ptr', oc], 8]]],
                [
                    'if',
                    ['!=', is_i64, 0],
                    [tailcall, "rt_i64_to_val", [loadx, i64, ['i64->ptr', oc], i, 8, 8]],
                    [tailcall, "rt_f64_box", [loadx, f64, ['i64->ptr', oc], i, 8, 8]]
                ]
            ]
        ]
    ].

%% Core vector, formatting and printing routines rt_try_unbox_i64 through rt_b_at (part 2 of 5 of xa-air-rt-core-vec-io-routines).
% local
xa_air_rt_core_vec_io_part_2() ->
    [
        [
            routine,
            "rt_try_unbox_i64",
            [[x, val]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tag, i64, ['and', w, 7]]],
                ['if', ['==', tag, 0], [ret, [sar, w, 3], 1]],
                ['if', ['!=', tag, 6], [ret, 0, 0]],
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['-', w, 6]]], [n, i64, [load, i64, p, 16]]],
                    ['if', ['u>', n, 2], [ret, 0, 0]],
                    [
                        'let',
                        [[mag, i64, ['if', ['>', n, 0], [zext, i64, [load, i32, p, 24]], 0]]],
                        ['if', ['==', n, 2], ['set!', mag, ['or', mag, [shl, [zext, i64, [load, i32, p, 28]], 32]]]],
                        [
                            'if',
                            ['<', [load, i64, p, 8], 0],
                            [progn, ['if', ['u>', mag, -9223372036854775808], [ret, 0, 0]], [ret, ['-', 0, mag], 1]]
                        ],
                        ['if', ['<', mag, 0], [ret, 0, 0]],
                        [ret, mag, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_vec_set_raw",
            [[v, val], [idx, val], [replacement, val], [sub, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 0], 8]],
                    [n, i64, [shr, ['-', totb, 8], 3]],
                    [wi, i64, ['val->i64', idx]],
                    [i, i64, [sar, wi, 3]],
                    [raw_bits, i64, 0],
                    [raw_ok, i64, 0]
                ],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'if',
                    ['>', i, 0],
                    [
                        'if',
                        ['==', sub, 152],
                        [
                            'let-mv',
                            [[bits, i64], [ok, i64]],
                            [call, "rt_try_unbox_i64", replacement],
                            ['set!', raw_bits, bits],
                            ['set!', raw_ok, ok]
                        ],
                        [
                            'let',
                            [[w, i64, ['val->i64', replacement]]],
                            [
                                'if',
                                ['==', ['and', w, 7], 5],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', ['-', w, 5]]]],
                                    [
                                        'if',
                                        ['==', ['and', [load, i64, p, 0], 248], 216],
                                        [progn, ['set!', raw_bits, [load, i64, p, 8]], ['set!', raw_ok, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', raw_ok, 0],
                    [
                        'let*',
                        [[p, i64, [call, "rt_alloc", totb]], [src, ptr, ['i64->ptr', ['-', ['val->i64', v], 5]]]],
                        [memcpy, ['i64->ptr', p], src, totb],
                        [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], sub]],
                        [storex, i64, ['i64->ptr', p], i, 8, 8, raw_bits],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ],
                [
                    'let',
                    [[rev, val, [nil]], [j, i64, 0]],
                    [
                        while,
                        ['<', j, n],
                        [
                            'let',
                            [
                                [
                                    el,
                                    val,
                                    [
                                        'if',
                                        ['==', j, i],
                                        replacement,
                                        [call, "rt_vec_ref_raw", v, ['fix-word', [shl, j, 3]], ['if', ['==', sub, 152], 1, 0]]
                                    ]
                                ]
                            ],
                            ['set!', rev, [call, "rt_b_cons", el, rev]]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ],
                    [
                        'let*',
                        [
                            [size, i64, ['+', 16, ['*', n, 8]]],
                            [p, i64, [call, "rt_alloc", size]],
                            [cur, val, rev],
                            [j2, i64, ['-', n, 1]]
                        ],
                        [store, i64, ['i64->ptr', p], 0, ['or', [shl, size, 8], 104]],
                        [store, i64, ['i64->ptr', p], 8, n],
                        [
                            while,
                            ['>=', j2, 0],
                            [
                                'let',
                                [[cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]]],
                                [storex, val, ['i64->ptr', p], j2, 8, 16, [load, val, cp, 8]],
                                ['set!', cur, [load, val, cp, 16]]
                            ],
                            ['set!', j2, ['-', j2, 1]]
                        ],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    ['!=', ['and', wv, 7], 5],
                    [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_vset"], wv], [ret, [nil]]]
                ],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248]]],
                    ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [tailcall, "rt_vec_set_raw", v, idx, val_v, sub]],
                    [
                        'if',
                        ['!=', sub, 104],
                        [progn, ['call-void', "rt_err_expects", [data, "rt_d_ef_vset"], wv], [ret, [nil]]]
                    ]
                ],
                ['if', ['!=', ['and', wi, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let*',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', wv, 5]], 8]], [i, i64, [sar, wi, 3]]],
                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                    ['if', ['or', ['<', i, 0], ['>=', i, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, ['*', n, 8]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [ov, i64, ['-', ['val->i64', v], 5]]
                        ],
                        [memcpy, ['i64->ptr', p], ['i64->ptr', ov], totb],
                        [storex, val, ['i64->ptr', p], i, 8, 16, val_v],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_len",
            [[v, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', w, 7], [ret, ['i64->val', 0]]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_length", v]],
                ['if', ['==', tg, 1], [tailcall, "rt_b_length", v]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]], [tailcall, "rt_b_vec_len", v]]
                    ]
                ],
                ['call-void', "rt_err_len_type", v],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_at",
            [[col, val], [idx, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_char_code_at", col, idx]],
                ['if', ['or', ['==', tg, 1], ['==', w, 7]], [tailcall, "rt_b_nth", idx, col]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        [
                            'if',
                            ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]],
                            [tailcall, "rt_b_vec_ref", col, idx]
                        ]
                    ]
                ],
                ['call-void', "rt_err_user"],
                [ret, [nil]]
            ]
        ]
    ].

%% Core vector, formatting and printing routines rt_b_put through rt_b_print_err (part 3 of 5 of xa-air-rt-core-vec-io-routines).
% local
xa_air_rt_core_vec_io_part_3() ->
    [
        [
            routine,
            "rt_b_put",
            [[col, val], [k, val], [v, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        [
                            'if',
                            ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]],
                            [tailcall, "rt_b_vec_set", col, k, v]
                        ]
                    ]
                ],
                ['call-void', "rt_err_not_vec"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_quote_str",
            [[s, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [os0, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', os0], 8]],
                    [extra, i64, 2],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os0, 16]], i]]]],
                        ['if', ['or', ['==', c, 34], ['==', c, 92]], ['set!', extra, ['+', extra, 1]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", ['+', slen, extra]]],
                        [oo, i64, ['-', ['val->i64', out], 2]],
                        [os, i64, ['-', ['val->i64', s], 2]],
                        [wp, i64, 1],
                        [j, i64, 0]
                    ],
                    [store, i8, ['i64->ptr', ['+', oo, 16]], 0, [trunc, i8, 34]],
                    [
                        while,
                        ['<', j, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', os, 16]], j]]]],
                            [
                                'if',
                                ['or', ['==', c, 34], ['==', c, 92]],
                                [progn, [store, i8, ['i64->ptr', ['+', oo, 16]], wp, [trunc, i8, 92]], ['set!', wp, ['+', wp, 1]]]
                            ],
                            [store, i8, ['i64->ptr', ['+', oo, 16]], wp, [trunc, i8, c]],
                            ['set!', wp, ['+', wp, 1]],
                            ['set!', j, ['+', j, 1]]
                        ]
                    ],
                    [store, i8, ['i64->ptr', ['+', oo, 16]], wp, [trunc, i8, 34]],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_format_sexp",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', w, 7], [ret, [data, "rt_d_nil"]]],
                ['if', ['==', w, ['val->i64', ['$alien:sym:true']]], [ret, [data, "rt_d_t"]]],
                ['if', ['==', tg, 0], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['==', tg, 2], [tailcall, "rt_quote_str", x]],
                ['if', ['==', tg, 3], [tailcall, "rt_b_symbol_to_string", x]],
                ['if', ['==', tg, 4], [ret, [data, "rt_d_clo_str"]]],
                ['if', ['==', tg, 6], [ret, [data, "rt_d_big_str"]]],
                [
                    'if',
                    ['==', tg, 1],
                    [
                        'let*',
                        [
                            [hd, val, [call, "rt_b_car", x]],
                            [hs, val, [call, "rt_b_format_sexp", hd]],
                            [acc, val, [call, "rt_str_append2", [data, "rt_d_lparen"], hs]],
                            [cur, val, [call, "rt_b_cdr", x]]
                        ],
                        [
                            while,
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            [
                                'let*',
                                [
                                    [eh, val, [call, "rt_b_car", cur]],
                                    [es, val, [call, "rt_b_format_sexp", eh]],
                                    [sp, val, [call, "rt_str_append2", acc, [data, "rt_d_sp"]]]
                                ],
                                ['set!', acc, [call, "rt_str_append2", sp, es]],
                                ['set!', cur, [call, "rt_b_cdr", cur]]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['val->i64', cur], 7],
                            [
                                'let*',
                                [
                                    [ds, val, [call, "rt_str_append2", acc, [data, "rt_d_dot"]]],
                                    [ts, val, [call, "rt_b_format_sexp", cur]]
                                ],
                                ['set!', acc, [call, "rt_str_append2", ds, ts]]
                            ]
                        ],
                        [tailcall, "rt_str_append2", acc, [data, "rt_d_rparen"]]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['==', sub, 216], [ret, [data, "rt_d_f64_str"]]],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [
                                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]],
                                    [acc, val, [data, "rt_d_vec_open"]],
                                    [i, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', i, n],
                                    ['if', ['>', i, 0], ['set!', acc, [call, "rt_str_append2", acc, [data, "rt_d_sp"]]]],
                                    [
                                        'let*',
                                        [
                                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', x], 5]], i, 8, 16]],
                                            [es, val, [call, "rt_b_format_sexp", el]]
                                        ],
                                        ['set!', acc, [call, "rt_str_append2", acc, es]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                [tailcall, "rt_str_append2", acc, [data, "rt_d_rparen"]]
                            ]
                        ]
                    ]
                ],
                [ret, [data, "rt_d_obj_str"]]
            ]
        ],
        [
            routine,
            "rt_print_fd",
            [[fd, i64], [argc, i64], [argv, ptr]],
            '->',
            [val],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]], [last, val, [nil]], [i, i64, 0]],
                [
                    'if',
                    ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 1], 0]],
                    ['call-void', "rt_sb_cap_err"]
                ],
                [
                    while,
                    ['<', i, argc],
                    ['if', ['>', i, 0], ['call-void', "rt_write_cstr", fd, [data, "rt_d_sp"]]],
                    [
                        'let',
                        [[arg, val, [loadx, val, ['i64->ptr', av], i, 8, 0]]],
                        ['set!', last, arg],
                        [
                            'if',
                            ['==', ['and', ['val->i64', arg], 7], 2],
                            ['call-void', "rt_write_cstr", fd, arg],
                            ['let', [[s, val, [call, "rt_b_format_sexp", arg]]], ['call-void', "rt_write_cstr", fd, s]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_write_cstr", fd, [data, "rt_d_nl"]],
                [ret, last]
            ]
        ],
        [
            routine,
            "rt_b_print",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [tailcall, "rt_print_fd", 1, argc, argv]
        ],
        [
            routine,
            "rt_b_print_err",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [tailcall, "rt_print_fd", 2, argc, argv]
        ],
        [
            routine,
            "rt_b_print_str",
            [[s, val]],
            '->',
            [val],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 1], 0]],
                ['call-void', "rt_sb_cap_err"]
            ],
            ['if', ['!=', ['and', ['val->i64', s], 7], 2], ['call-void', "rt_err_type"]],
            ['call-void', "rt_write_cstr", 1, s],
            ['call-void', "rt_write_cstr", 1, [data, "rt_d_nl"]],
            [ret, s]
        ],
        [
            routine,
            "rt_b_print_err_str",
            [[s, val]],
            '->',
            [val],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 1], 0]],
                ['call-void', "rt_sb_cap_err"]
            ],
            ['if', ['!=', ['and', ['val->i64', s], 7], 2], ['call-void', "rt_err_type"]],
            ['call-void', "rt_write_cstr", 2, s],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
            [ret, s]
        ]
    ].

%% Core vector, formatting and printing routines rt_b_error through rt_prof_write_u00xx (part 4 of 5 of xa-air-rt-core-vec-io-routines).
% local
xa_air_rt_core_vec_io_part_4() ->
    [
        [
            routine,
            "rt_b_error",
            [[argc, i64], [argv, ptr]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]], [i, i64, 0]],
                ['call-void', "rt_restore_heap_regs"],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
                ['if', ['<=', argc, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_msg_error"]]],
                [
                    while,
                    ['<', i, argc],
                    ['if', ['>', i, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_sp"]]],
                    [
                        'let',
                        [[arg, val, [loadx, val, ['i64->ptr', av], i, 8, 0]]],
                        [
                            'if',
                            ['==', ['and', ['val->i64', arg], 7], 2],
                            ['call-void', "rt_write_cstr", 2, arg],
                            ['let', [[s, val, [call, "rt_b_format_sexp", arg]]], ['call-void', "rt_write_cstr", 2, s]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                ['call-void', "rt_print_backtrace"],
                ['sys-void', exit_group, 1],
                [ret]
            ]
        ],
        [
            routine,
            "rt_b_sys_time_ns",
            nil,
            '->',
            [val],
            [
                'let',
                [[ts, ptr, [alloca, 16]]],
                [store, i64, ts, 0, 0],
                [store, i64, ts, 8, 0],
                [
                    'let*',
                    [
                        ['_rc', i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]],
                        [sec, i64, [load, i64, ts, 0]],
                        [nsec, i64, [load, i64, ts, 8]],
                        [tot, i64, ['+', ['*', sec, 1000000000], nsec]]
                    ],
                    [ret, ['fix-word', [shl, tot, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_wall_seconds",
            nil,
            '->',
            [val],
            [
                'let',
                [[ts, ptr, [alloca, 16]]],
                [store, i64, ts, 0, 0],
                [store, i64, ts, 8, 0],
                [
                    'let',
                    [[rc, i64, [sys, clock_gettime, 0, ['ptr->i64', ts]]]],
                    ['if', ['<', rc, 0], [ret, ['fix-word', -8]]],
                    [
                        'let',
                        [[sec, i64, [load, i64, ts, 0]]],
                        [
                            'if',
                            ['and', ['>=', sec, 0], ['==', [sar, [shl, sec, 3], 3], sec]],
                            [ret, ['fix-word', [shl, sec, 3]]]
                        ],
                        [ret, ['fix-word', -8]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_prof_write_u64",
            [[fd, i64], [v, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[buf, ptr, [alloca, 24]], [pos, i64, 24], [u, i64, v]],
                [
                    'if',
                    ['==', u, 0],
                    [progn, ['set!', pos, 23], [store, i8, buf, 23, [trunc, i8, 48]]],
                    [
                        while,
                        ['!=', u, 0],
                        ['set!', pos, ['-', pos, 1]],
                        [store, i8, buf, pos, [trunc, i8, ['+', [urem, u, 10], 48]]],
                        ['set!', u, [udiv, u, 10]]
                    ]
                ],
                ['call-void', "rt_write_all", fd, ['+', ['ptr->i64', buf], pos], ['-', 24, pos]]
            ]
        ],
        [
            routine,
            "rt_prof_write_cstr_raw",
            [[fd, i64], [cstr, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', cstr, 0], [ret]],
            [
                'let',
                [[p, ptr, ['i64->ptr', cstr]], [n, i64, 0]],
                [while, ['!=', [zext, i64, [load, i8, p, n]], 0], ['set!', n, ['+', n, 1]]],
                ['if', ['>', n, 0], ['call-void', "rt_write_all", fd, cstr, n]]
            ]
        ],
        [
            routine,
            "rt_prof_utf8_len",
            [[p, ptr], [i, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['and', ['>=', b, 194], ['<=', b, 223]],
                [
                    'let',
                    [[b1, i64, [zext, i64, [load, i8, p, ['+', i, 1]]]]],
                    ['if', ['and', ['>=', b1, 128], ['<=', b1, 191]], [ret, 2], [ret, 0]]
                ]
            ],
            [
                'if',
                ['and', ['>=', b, 224], ['<=', b, 239]],
                [
                    'let',
                    [[b1, i64, [zext, i64, [load, i8, p, ['+', i, 1]]]]],
                    ['if', ['==', b1, 0], [ret, 0]],
                    [
                        'let',
                        [[b2, i64, [zext, i64, [load, i8, p, ['+', i, 2]]]]],
                        ['if', ['or', ['<', b2, 128], ['>', b2, 191]], [ret, 0]],
                        [
                            'if',
                            ['==', b, 224],
                            ['if', ['and', ['>=', b1, 160], ['<=', b1, 191]], [ret, 3], [ret, 0]],
                            [
                                'if',
                                ['==', b, 237],
                                ['if', ['and', ['>=', b1, 128], ['<=', b1, 159]], [ret, 3], [ret, 0]],
                                ['if', ['and', ['>=', b1, 128], ['<=', b1, 191]], [ret, 3], [ret, 0]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['and', ['>=', b, 240], ['<=', b, 244]],
                [
                    'let',
                    [[b1, i64, [zext, i64, [load, i8, p, ['+', i, 1]]]]],
                    ['if', ['==', b1, 0], [ret, 0]],
                    [
                        'let',
                        [[b2, i64, [zext, i64, [load, i8, p, ['+', i, 2]]]]],
                        ['if', ['or', ['<', b2, 128], ['>', b2, 191]], [ret, 0]],
                        [
                            'let',
                            [[b3, i64, [zext, i64, [load, i8, p, ['+', i, 3]]]]],
                            ['if', ['or', ['<', b3, 128], ['>', b3, 191]], [ret, 0]],
                            [
                                'if',
                                ['==', b, 240],
                                ['if', ['and', ['>=', b1, 144], ['<=', b1, 191]], [ret, 4], [ret, 0]],
                                [
                                    'if',
                                    ['==', b, 244],
                                    ['if', ['and', ['>=', b1, 128], ['<=', b1, 143]], [ret, 4], [ret, 0]],
                                    ['if', ['and', ['>=', b1, 128], ['<=', b1, 191]], [ret, 4], [ret, 0]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_prof_write_u00xx",
            [[fd, i64], [b, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [buf, ptr, [alloca, 8]],
                    [hi, i64, ['and', [shr, b, 4], 15]],
                    [lo, i64, ['and', b, 15]],
                    [hc, i64, ['if', ['<', hi, 10], ['+', hi, 48], ['+', hi, 87]]],
                    [lc, i64, ['if', ['<', lo, 10], ['+', lo, 48], ['+', lo, 87]]]
                ],
                [store, i8, buf, 0, [trunc, i8, 92]],
                [store, i8, buf, 1, [trunc, i8, 117]],
                [store, i8, buf, 2, [trunc, i8, 48]],
                [store, i8, buf, 3, [trunc, i8, 48]],
                [store, i8, buf, 4, [trunc, i8, hc]],
                [store, i8, buf, 5, [trunc, i8, lc]],
                ['call-void', "rt_write_all", fd, ['ptr->i64', buf], 6]
            ]
        ]
    ].

%% Core vector, formatting and printing routines rt_prof_write_json_cstr through rt_cli_env_telemetry (part 5 of 5 of xa-air-rt-core-vec-io-routines).
% local
xa_air_rt_core_vec_io_part_5() ->
    [
        [
            routine,
            "rt_prof_write_json_cstr",
            [[fd, i64], [cstr, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', cstr, 0], [ret]],
            [
                'let',
                [[p, ptr, ['i64->ptr', cstr]], [start, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[b, i64, [zext, i64, [load, i8, p, i]]]],
                        ['if', ['==', b, 0], [break]],
                        [
                            'if',
                            ['>=', b, 128],
                            [
                                'let',
                                [[k, i64, [call, "rt_prof_utf8_len", p, i, b]]],
                                [
                                    'if',
                                    ['>', k, 0],
                                    ['set!', i, ['+', i, k]],
                                    [
                                        progn,
                                        ['if', ['>', i, start], ['call-void', "rt_write_all", fd, ['+', cstr, start], ['-', i, start]]],
                                        ['call-void', "rt_write_cstr", fd, [data, "rt_d_profj_ufffd"]],
                                        ['set!', i, ['+', i, 1]],
                                        ['set!', start, i]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['or', ['==', b, 34], ['==', b, 92], ['<', b, 32], ['==', b, 127]],
                                [
                                    progn,
                                    ['if', ['>', i, start], ['call-void', "rt_write_all", fd, ['+', cstr, start], ['-', i, start]]],
                                    [
                                        'if',
                                        ['==', b, 34],
                                        ['call-void', "rt_write_cstr", fd, [data, "rt_d_profj_esc_q"]],
                                        [
                                            'if',
                                            ['==', b, 92],
                                            ['call-void', "rt_write_cstr", fd, [data, "rt_d_profj_esc_bs"]],
                                            ['call-void', "rt_prof_write_u00xx", fd, b]
                                        ]
                                    ],
                                    ['set!', i, ['+', i, 1]],
                                    ['set!', start, i]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ]
                ],
                ['if', ['>', i, start], ['call-void', "rt_write_all", fd, ['+', cstr, start], ['-', i, start]]]
            ]
        ],
        [
            routine,
            "rt_print_profile",
            [[json_flag, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, ['sym-addr', "xa_prof_table"]], [emitted, i64, 0], [top, i64, 0]],
                [
                    'if',
                    ['==', json_flag, 0],
                    [
                        progn,
                        ['if', ['==', [load, i64, ['i64->ptr', tab], 0], 0], [ret]],
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_prof_hdr"]]
                    ],
                    [
                        progn,
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_hdr"]],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', tab], 0], 0],
                            [progn, ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_end"]], [ret]]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', top, 25],
                    [
                        'let',
                        [[cur, i64, tab], [best_p, i64, 0], [best_cyc, i64, 0]],
                        [
                            while,
                            ['!=', [load, i64, ['i64->ptr', cur], 0], 0],
                            [
                                'let',
                                [[calls, i64, [load, i64, ['i64->ptr', cur], 8]], [cyc, i64, [load, i64, ['i64->ptr', cur], 16]]],
                                [
                                    'if',
                                    ['and', ['u>', calls, 0], ['or', ['==', best_p, 0], ['u>', cyc, best_cyc]]],
                                    [progn, ['set!', best_p, cur], ['set!', best_cyc, cyc]]
                                ]
                            ],
                            ['set!', cur, ['+', cur, 24]]
                        ],
                        ['if', ['==', best_p, 0], [break]],
                        [
                            'let',
                            [
                                [nm, i64, [load, i64, ['i64->ptr', best_p], 0]],
                                [calls, i64, [load, i64, ['i64->ptr', best_p], 8]],
                                [cyc, i64, [load, i64, ['i64->ptr', best_p], 16]]
                            ],
                            [
                                'if',
                                ['==', json_flag, 0],
                                [
                                    progn,
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_prof_at"]],
                                    ['call-void', "rt_prof_write_cstr_raw", 2, nm],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_prof_calls"]],
                                    ['call-void', "rt_prof_write_u64", 2, calls],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_prof_cyc"]],
                                    ['call-void', "rt_prof_write_u64", 2, cyc],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]]
                                ],
                                [
                                    progn,
                                    ['if', ['>', emitted, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_comma"]]],
                                    ['set!', emitted, ['+', emitted, 1]],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_fn"]],
                                    ['call-void', "rt_prof_write_json_cstr", 2, nm],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_calls"]],
                                    ['call-void', "rt_prof_write_u64", 2, calls],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_cyc"]],
                                    ['call-void', "rt_prof_write_u64", 2, cyc],
                                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_rbrace"]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', best_p], 8, 0],
                            ['set!', top, ['+', top, 1]]
                        ]
                    ]
                ],
                ['if', ['!=', json_flag, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_end"]]]
            ]
        ],
        [
            routine,
            "rt_print_profile_empty",
            [[json_flag, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', json_flag, 0],
                [
                    progn,
                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_hdr"]],
                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_profj_end"]]
                ]
            ]
        ],
        [
            routine,
            "rt_cli_env_prefix_eq1",
            [[ent, i64], [pfx_s, val], [plen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [ep, ptr, ['i64->ptr', ent]],
                    [pp, ptr, ['i64->ptr', ['+', ['-', ['val->i64', pfx_s], 2], 16]]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, plen],
                    ['if', ['!=', [zext, i64, [load, i8, ep, i]], [zext, i64, [load, i8, pp, i]]], [ret, 0]],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', [zext, i64, [load, i8, ep, plen]], 49],
                        ['==', [zext, i64, [load, i8, ep, ['+', plen, 1]]], 0]
                    ],
                    [ret, 1],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_cli_env_telemetry",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]],
                    [flags, i64, 0],
                    [idx, i64, 0]
                ],
                ['if', ['==', envp, 0], [ret, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[ent, i64, [loadx, i64, ['i64->ptr', envp], idx, 8, 0]]],
                        ['if', ['==', ent, 0], [break]],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', ent], 0]], 65],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', [call, "rt_cli_env_prefix_eq1", ent, [data, "rt_d_env_gcstats"], 15], 0],
                                    ['set!', flags, ['or', flags, 1]]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_cli_env_prefix_eq1", ent, [data, "rt_d_env_profjson"], 19], 0],
                                    ['set!', flags, ['or', flags, 2]]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_cli_env_prefix_eq1", ent, [data, "rt_d_env_noavx2"], 14], 0],
                                    ['set!', flags, ['or', flags, 4]]
                                ]
                            ]
                        ],
                        ['set!', idx, ['+', idx, 1]]
                    ]
                ],
                [ret, flags]
            ]
        ]
    ].

%% Returns M4a core vector ops, f64 boxing, polymorphic len/at/put stubs, S-exp formatter, print, and error routines.
xa_air_rt_core_vec_io_routines() ->
    _Th1 = xa_air_rt_core_vec_io_part_5(),
    _Th2 = xa_append_fast(xa_air_rt_core_vec_io_part_4(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_core_vec_io_part_3(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_core_vec_io_part_2(), _Th3),
    xa_append_fast(xa_air_rt_core_vec_io_part_1(), _Th4).

