% [Alien pure view (erlang) | 16 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1n_big_routines/0]).

%% Wave 1 numeric routines rt_err_f64_int through rt_w1n_alloc_big_raw_slow (part 1 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_1() ->
    [
        [
            routine,
            "rt_err_f64_int",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_f64_int"]]
        ],
        [
            routine,
            "rt_w1n_fatal_sb_mem",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [store, i64, ['i64->ptr', ['+', ['tc-load', base], 424]], 0, 1],
            [tailcall, "rt_fatal_str", [data, "rt_d_w1n_sb_mem"]]
        ],
        [
            routine,
            "rt_w1n_ws_prefix",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', buf], i]]]],
                        ['if', ['and', ['!=', c, 32], ['!=', c, 10], ['!=', c, 9], ['!=', c, 13]], [break]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, i]
            ]
        ],
        [
            routine,
            "rt_w1n_s2n_ws_fuel",
            [[buf, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1n_sb_charge", ['+', [call, "rt_w1n_ws_prefix", buf, n], 1]]
        ],
        [
            routine,
            "rt_w1n_sb_charge",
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
            "rt_alloc_big",
            [[nlimbs, i64], [sign, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['u<=', nlimbs, 4], ['u>=', nlimbs, 1], ['!=', ['tc-load', sandbox], 2]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', [shl, nlimbs, 2], 31], -8]],
                        [p, i64, ['hp-get']],
                        ['end', i64, ['+', p, totb]]
                    ],
                    [
                        'if',
                        ['and', ['u>=', 'end', p], ['u<=', 'end', ['hl-get']]],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', p]]],
                            ['hp-set', 'end'],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                            [store, i64, pp, 8, sign],
                            [store, i64, pp, 16, nlimbs],
                            [store, i64, pp, 24, 0],
                            ['if', ['u>', nlimbs, 2], [store, i64, pp, 32, 0]],
                            [ret, ['i64->val', ['or', p, 6]]]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_w1n_alloc_big_slow", nlimbs, sign]
        ],
        [
            routine,
            "rt_w1n_alloc_big_slow",
            [[nlimbs, i64], [sign, i64]],
            '->',
            [val],
            [
                'if',
                ['or', ['<', nlimbs, 0], ['>', nlimbs, 134217720]],
                [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
            ],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['>', nlimbs, 4096]],
                [progn, ['call-void', "rt_w1n_fatal_sb_mem"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [totb, i64, ['and', ['+', [shl, nlimbs, 2], 31], -8]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                [store, i64, pp, 8, sign],
                [store, i64, pp, 16, nlimbs],
                [
                    'let',
                    [[off, i64, 24]],
                    [
                        while,
                        ['u<', off, totb],
                        [store, i64, ['i64->ptr', ['+', p, off]], 0, 0],
                        ['set!', off, ['+', off, 8]]
                    ]
                ],
                [ret, ['i64->val', ['or', p, 6]]]
            ]
        ],
        [
            routine,
            "rt_w1n_alloc_big_raw",
            [[nlimbs, i64], [sign, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['or', ['u<=', nlimbs, 4], ['u>', nlimbs, 134217720], ['==', ['tc-load', sandbox], 2]],
                [tailcall, "rt_alloc_big", nlimbs, sign]
            ],
            [
                'let*',
                [
                    [totb, i64, ['and', ['+', [shl, nlimbs, 2], 31], -8]],
                    [p, i64, ['hp-get']],
                    ['end', i64, ['+', p, totb]]
                ],
                [
                    'if',
                    ['and', ['u>=', 'end', p], ['u<=', 'end', ['hl-get']]],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', p]]],
                        ['hp-set', 'end'],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                        [store, i64, pp, 8, sign],
                        [store, i64, pp, 16, nlimbs],
                        [store, i64, pp, ['-', totb, 8], 0],
                        [ret, ['i64->val', ['or', p, 6]]]
                    ]
                ],
                [tailcall, "rt_w1n_alloc_big_raw_slow", totb, nlimbs, sign]
            ]
        ],
        [
            routine,
            "rt_w1n_alloc_big_raw_slow",
            [[totb, i64], [nlimbs, i64], [sign, i64]],
            '->',
            [val],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                [store, i64, pp, 8, sign],
                [store, i64, pp, 16, nlimbs],
                [store, i64, pp, ['-', totb, 8], 0],
                [ret, ['i64->val', ['or', p, 6]]]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_big_norm through rt_val_to_i64_checked (part 2 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_2() ->
    [
        [
            routine,
            "rt_big_norm",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['==', ['and', w, 7], 0], [ret, x]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 6]],
                        [n, i64, [load, i64, ['i64->ptr', obj], 16]],
                        [limbs_p, ptr, ['i64->ptr', ['+', obj, 24]]]
                    ],
                    [
                        while,
                        ['>', n, 0],
                        [
                            'let',
                            [[top, i64, [zext, i64, [load, i32, limbs_p, ['*', ['-', n, 1], 4]]]]],
                            ['if', ['!=', top, 0], [break], ['set!', n, ['-', n, 1]]]
                        ]
                    ],
                    ['if', ['<=', n, 0], [ret, ['i64->val', 0]]],
                    [store, i64, ['i64->ptr', obj], 16, n],
                    ['if', ['>', n, 2], [ret, x]],
                    [
                        'let',
                        [[u, i64, [zext, i64, [load, i32, limbs_p, 0]]]],
                        ['if', ['==', n, 2], ['set!', u, ['or', u, [shl, [zext, i64, [load, i32, limbs_p, 4]], 32]]]],
                        [
                            'let',
                            [[sign, i64, [load, i64, ['i64->ptr', obj], 8]]],
                            [
                                'if',
                                ['>=', sign, 0],
                                ['if', ['u<=', u, 1152921504606846975], [ret, ['i64->val', [shl, u, 3]]], [ret, x]],
                                ['if', ['u<=', u, 1152921504606846976], [ret, ['i64->val', [shl, ['-', 0, u], 3]]], [ret, x]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_to_big",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 6], [ret, x]],
                ['if', ['!=', tg, 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [v, i64, [sar, w, 3]],
                        [sign, i64, ['if', ['<', v, 0], -1, 1]],
                        [u, i64, ['if', ['<', v, 0], ['-', 0, v], v]],
                        [hi, i64, [shr, u, 32]],
                        [nl, i64, ['if', ['==', hi, 0], 1, 2]],
                        [b, val, [call, "rt_alloc_big", nl, sign]],
                        [bo, i64, ['-', ['val->i64', b], 6]],
                        [lp, ptr, ['i64->ptr', ['+', bo, 24]]]
                    ],
                    [store, i32, lp, 0, [trunc, i32, u]],
                    ['if', ['==', nl, 2], [store, i32, lp, 4, [trunc, i32, hi]]],
                    [ret, b]
                ]
            ]
        ],
        [
            routine,
            "rt_u64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['u<=', x, 1152921504606846975], [ret, ['i64->val', [shl, x, 3]]]],
            [
                'let*',
                [
                    [b, val, [call, "rt_alloc_big", 2, 1]],
                    [bo, i64, ['-', ['val->i64', b], 6]],
                    [lp, ptr, ['i64->ptr', ['+', bo, 24]]]
                ],
                [store, i32, lp, 0, [trunc, i32, x]],
                [store, i32, lp, 4, [trunc, i32, [shr, x, 32]]],
                [ret, b]
            ]
        ],
        [
            routine,
            "rt_i64_to_val",
            [[x, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['>=', x, -1152921504606846976], ['<=', x, 1152921504606846975]],
                [ret, ['i64->val', [shl, x, 3]]]
            ],
            ['if', ['>', x, 1152921504606846975], [tailcall, "rt_u64_to_val", x]],
            [
                'let*',
                [
                    [u, i64, ['-', 0, x]],
                    [b, val, [call, "rt_alloc_big", 2, -1]],
                    [bo, i64, ['-', ['val->i64', b], 6]],
                    [lp, ptr, ['i64->ptr', ['+', bo, 24]]]
                ],
                [store, i32, lp, 0, [trunc, i32, u]],
                [store, i32, lp, 4, [trunc, i32, [shr, u, 32]]],
                [ret, b]
            ]
        ],
        [
            routine,
            "rt_val_to_i64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_val_to_i64_checked", x, 0]
        ],
        [
            routine,
            "rt_val_to_raw_i64",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_val_to_i64_checked", x, 1]
        ],
        [
            routine,
            "rt_val_to_i64_overflow",
            [[raw, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', raw, 0], [tailcall, "rt_prim_oob"]],
            [tailcall, "rt_err_i64raw_ovf"]
        ],
        [
            routine,
            "rt_val_to_i64_checked",
            [[x, val], [raw, i64]],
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
                    [[obj, i64, ['-', w, 6]], [nl, i64, [load, i64, ['i64->ptr', obj], 16]]],
                    ['if', ['u>', nl, 2], [progn, ['call-void', "rt_val_to_i64_overflow", raw], [ret, 0]]],
                    [
                        'let',
                        [[u, i64, 0]],
                        [
                            'if',
                            ['>', nl, 0],
                            [
                                'let',
                                [[lp, ptr, ['i64->ptr', ['+', obj, 24]]]],
                                ['set!', u, [zext, i64, [load, i32, lp, 0]]],
                                ['if', ['==', nl, 2], ['set!', u, ['or', u, [shl, [zext, i64, [load, i32, lp, 4]], 32]]]]
                            ]
                        ],
                        [
                            'let',
                            [[sign, i64, [load, i64, ['i64->ptr', obj], 8]]],
                            [
                                'if',
                                ['>=', sign, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['u>=', u, -9223372036854775808],
                                        [progn, ['call-void', "rt_val_to_i64_overflow", raw], [ret, 0]]
                                    ],
                                    [ret, u]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['u>', u, -9223372036854775808],
                                        [progn, ['call-void', "rt_val_to_i64_overflow", raw], [ret, 0]]
                                    ],
                                    [ret, ['-', 0, u]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_big_cmp_abs through rt_big_sub_abs (part 3 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_3() ->
    [
        [
            routine,
            "rt_big_cmp_abs",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [pa, ptr, ['i64->ptr', ['-', ['val->i64', a], 6]]],
                    [pb, ptr, ['i64->ptr', ['-', ['val->i64', b], 6]]],
                    [na, i64, [load, i64, pa, 16]],
                    [nb, i64, [load, i64, pb, 16]]
                ],
                ['if', ['u<', na, nb], [ret, -1]],
                ['if', ['u>', na, nb], [ret, 1]],
                [
                    'let',
                    [[i, i64, na]],
                    [
                        while,
                        ['>=', i, 2],
                        ['set!', i, ['-', i, 2]],
                        [
                            'let',
                            [[va, i64, [loadx, i64, pa, i, 4, 24]], [vb, i64, [loadx, i64, pb, i, 4, 24]]],
                            ['if', ['!=', va, vb], [ret, [select, ['u<', va, vb], -1, 1]]]
                        ]
                    ],
                    [
                        'if',
                        ['==', i, 1],
                        [
                            'let',
                            [[va, i32, [load, i32, pa, 24]], [vb, i32, [load, i32, pb, 24]]],
                            ['if', ['!=', va, vb], [ret, [select, ['u<', va, vb], -1, 1]]]
                        ]
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_big_add_abs",
            [[a, val], [b, val], [sign, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [na, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', a], 6]], 16]],
                    [nb, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', b], 6]], 16]],
                    [a_long, b1, ['u>=', na, nb]],
                    [n, i64, [select, a_long, na, nb]],
                    [k, i64, [select, a_long, nb, na]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_sb_charge", ['+', n, 2]]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_w1n_alloc_big_raw", ['+', n, 1], sign]],
                        [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                        [lb, ptr, ['i64->ptr', ['+', ['val->i64', b], 18]]],
                        [lo, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                        [i, i64, 0],
                        [carry, i64, 0]
                    ],
                    [
                        'let',
                        [[kp, i64, [shr, k, 1]], [j, i64, 0]],
                        [
                            while,
                            ['u<', j, kp],
                            [
                                'let*',
                                [
                                    [x, i64, [loadx, i64, la, j, 8, 0]],
                                    [y, i64, [loadx, i64, lb, j, 8, 0]],
                                    [true, i64, ['+', ['+', x, y], carry]]
                                ],
                                [storex, i64, lo, j, 8, 0, true],
                                ['set!', carry, [shr, ['or', ['and', x, y], ['and', ['or', x, y], ['xor', true, -1]]], 63]],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        ['set!', i, [shl, kp, 1]]
                    ],
                    [
                        while,
                        ['u<', i, k],
                        [
                            'let',
                            [
                                [
                                    s,
                                    i64,
                                    ['+', ['+', [zext, i64, [loadx, i32, la, i, 4, 0]], [zext, i64, [loadx, i32, lb, i, 4, 0]]], carry]
                                ]
                            ],
                            [storex, i32, lo, i, 4, 0, [trunc, i32, s]],
                            ['set!', carry, [shr, s, 32]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'let',
                        [[rest, ptr, ['if', a_long, la, lb]]],
                        [
                            'let',
                            [
                                [rp, ptr, ['ptr+', rest, [shl, i, 2]]],
                                [op, ptr, ['ptr+', lo, [shl, i, 2]]],
                                [rn, i64, [shr, ['-', n, i], 1]],
                                [j, i64, 0]
                            ],
                            [
                                while,
                                ['u<', j, rn],
                                [
                                    'let*',
                                    [[x, i64, [loadx, i64, rp, j, 8, 0]], [true, i64, ['+', x, carry]]],
                                    [storex, i64, op, j, 8, 0, true],
                                    ['set!', carry, [shr, ['and', x, ['xor', true, -1]], 63]],
                                    ['set!', j, ['+', j, 1]]
                                ]
                            ],
                            ['set!', i, ['+', i, [shl, rn, 1]]]
                        ],
                        [
                            while,
                            ['u<', i, n],
                            [
                                'let',
                                [[s, i64, ['+', [zext, i64, [loadx, i32, rest, i, 4, 0]], carry]]],
                                [storex, i32, lo, i, 4, 0, [trunc, i32, s]],
                                ['set!', carry, [shr, s, 32]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ],
                    [storex, i32, lo, n, 4, 0, [trunc, i32, carry]],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ],
        [
            routine,
            "rt_big_sub_abs",
            [[a, val], [b, val], [sign, i64]],
            '->',
            [val],
            [
                'let*',
                [[na, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', a], 6]], 16]]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_sb_charge", ['+', na, 1]]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_w1n_alloc_big_raw", na, sign]],
                        [nb, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', b], 6]], 16]],
                        [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                        [lb, ptr, ['i64->ptr', ['+', ['val->i64', b], 18]]],
                        [lo, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                        [i, i64, 0],
                        [borrow, i64, 0]
                    ],
                    [
                        'let',
                        [[kp, i64, [shr, nb, 1]], [j, i64, 0]],
                        [
                            while,
                            ['u<', j, kp],
                            [
                                'let*',
                                [
                                    [x, i64, [loadx, i64, la, j, 8, 0]],
                                    [y, i64, [loadx, i64, lb, j, 8, 0]],
                                    [true, i64, ['-', ['-', x, y], borrow]]
                                ],
                                [storex, i64, lo, j, 8, 0, true],
                                [
                                    'set!',
                                    borrow,
                                    [shr, ['or', ['and', ['xor', x, -1], y], ['and', ['xor', ['xor', x, y], -1], true]], 63]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        ['set!', i, [shl, kp, 1]]
                    ],
                    [
                        while,
                        ['u<', i, nb],
                        [
                            'let',
                            [
                                [
                                    d,
                                    i64,
                                    ['-', ['-', [zext, i64, [loadx, i32, la, i, 4, 0]], [zext, i64, [loadx, i32, lb, i, 4, 0]]], borrow]
                                ]
                            ],
                            [storex, i32, lo, i, 4, 0, [trunc, i32, d]],
                            ['set!', borrow, [shr, d, 63]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [rp, ptr, ['ptr+', la, [shl, i, 2]]],
                            [op, ptr, ['ptr+', lo, [shl, i, 2]]],
                            [rn, i64, [shr, ['-', na, i], 1]],
                            [j, i64, 0]
                        ],
                        [
                            while,
                            ['u<', j, rn],
                            [
                                'let*',
                                [[x, i64, [loadx, i64, rp, j, 8, 0]], [true, i64, ['-', x, borrow]]],
                                [storex, i64, op, j, 8, 0, true],
                                ['set!', borrow, [shr, ['and', ['xor', x, -1], true], 63]],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        ['set!', i, ['+', i, [shl, rn, 1]]]
                    ],
                    [
                        while,
                        ['u<', i, na],
                        [
                            'let',
                            [[d, i64, ['-', [zext, i64, [loadx, i32, la, i, 4, 0]], borrow]]],
                            [storex, i32, lo, i, 4, 0, [trunc, i32, d]],
                            ['set!', borrow, [shr, d, 63]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_neg through rt_mul2 (part 4 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_4() ->
    [
        [
            routine,
            "rt_neg",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                [
                    'if',
                    ['==', ['and', w, 7], 0],
                    ['let-mv', [[d, i64], [ov, b1]], ['sub-ovf', 0, w], ['if', ['not', ov], [ret, ['i64->val', d]]]]
                ],
                [
                    'let*',
                    [
                        [bx, val, [call, "rt_to_big", x]],
                        [ob0, i64, ['-', ['val->i64', bx], 6]],
                        [nl, i64, [load, i64, ['i64->ptr', ob0], 16]],
                        [sg, i64, ['-', 0, [load, i64, ['i64->ptr', ob0], 8]]],
                        [out, val, [call, "rt_alloc_big", nl, sg]],
                        [lb, ptr, ['i64->ptr', ['+', ['-', ['val->i64', bx], 6], 24]]],
                        [lo, ptr, ['i64->ptr', ['+', ['-', ['val->i64', out], 6], 24]]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['u<', i, nl],
                        [store, i32, lo, ['*', i, 4], [load, i32, lb, ['*', i, 4]]],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ],
        [
            routine,
            "rt_f64_both",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', wa, 7], 5], [ret, 0]],
                ['if', ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 216], [ret, 0]],
                ['if', ['!=', ['and', wb, 7], 5], [ret, 0]],
                ['if', ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 216], [ret, 0]],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_add2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    ['let-mv', [[s, i64], [ov, b1]], ['add-ovf', wa, wb], ['if', ['not', ov], [ret, ['i64->val', s]]]]
                ],
                [tailcall, "rt_w1n_add_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_add_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['==', ['and', ['or', ['val->i64', a], ['val->i64', b]], 7], 0],
                    ['!=', ['tc-load', sandbox], 2]
                ],
                [tailcall, "rt_i64_to_val", ['+', [sar, ['val->i64', a], 3], [sar, ['val->i64', b], 3]]]
            ],
            [tailcall, "rt_w1n_add_gen", a, b]
        ],
        [
            routine,
            "rt_w1n_add_gen",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', [call, "rt_f64_both", a, b], 1], [tailcall, "rt_b_f64_add", a, b]],
            [
                'let*',
                [
                    [ba, val, [call, "rt_to_big", a]],
                    [bb, val, [call, "rt_to_big", b]],
                    [sa, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', ba], 6]], 8]],
                    [sb, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', bb], 6]], 8]]
                ],
                ['if', ['==', sa, sb], [tailcall, "rt_big_add_abs", ba, bb, sa]],
                [
                    'if',
                    ['<', [call, "rt_big_cmp_abs", ba, bb], 0],
                    [tailcall, "rt_big_sub_abs", bb, ba, sb],
                    [tailcall, "rt_big_sub_abs", ba, bb, sa]
                ]
            ]
        ],
        [
            routine,
            "rt_sub2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    ['let-mv', [[d, i64], [ov, b1]], ['sub-ovf', wa, wb], ['if', ['not', ov], [ret, ['i64->val', d]]]]
                ],
                [tailcall, "rt_w1n_sub_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_sub_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['==', ['and', ['or', ['val->i64', a], ['val->i64', b]], 7], 0],
                    ['!=', ['tc-load', sandbox], 2]
                ],
                [tailcall, "rt_i64_to_val", ['-', [sar, ['val->i64', a], 3], [sar, ['val->i64', b], 3]]]
            ],
            [tailcall, "rt_w1n_sub_gen", a, b]
        ],
        [
            routine,
            "rt_w1n_sub_gen",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', [call, "rt_f64_both", a, b], 1], [tailcall, "rt_b_f64_sub", a, b]],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let*',
                    [
                        [rhs, val, [call, "rt_neg", b]],
                        [ba, val, [call, "rt_to_big", a]],
                        [bb, val, [call, "rt_to_big", rhs]],
                        [sb, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', bb], 6]], 8]]
                    ],
                    [tailcall, "rt_w1n_add_big_signed", ba, bb, sb]
                ]
            ],
            [
                'let*',
                [
                    [bb, val, [call, "rt_to_big", b]],
                    [ba, val, [call, "rt_to_big", a]],
                    [bsign, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', bb], 6]], 8]]
                ],
                [
                    tailcall,
                    "rt_w1n_add_big_signed",
                    ba,
                    bb,
                    [select, ['==', ['val->i64', b], 0], bsign, ['-', 0, bsign]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_add_big_signed",
            [[ba, val], [bb, val], [sb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[sa, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', ba], 6]], 8]]],
                ['if', ['==', sa, sb], [tailcall, "rt_big_add_abs", ba, bb, sa]],
                ['if', ['<', [call, "rt_big_cmp_abs", ba, bb], 0], [tailcall, "rt_big_sub_abs", bb, ba, sb]],
                [tailcall, "rt_big_sub_abs", ba, bb, sa]
            ]
        ],
        [
            routine,
            "rt_mul2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [
                        'let-mv',
                        [[p, i64], [ov, b1]],
                        ['mul-ovf', [sar, wa, 3], wb],
                        ['if', ['not', ov], [ret, ['i64->val', p]]]
                    ]
                ],
                [tailcall, "rt_w1n_mul_slow", a, b]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_mul_slow through rt_w1n_mul_big_fix (part 5 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_5() ->
    [
        [
            routine,
            "rt_w1n_mul_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['!=', ['tc-load', sandbox], 2],
                [
                    'let*',
                    [
                        [wa, i64, ['val->i64', a]],
                        [wb, i64, ['val->i64', b]],
                        [ta, i64, ['and', wa, 7]],
                        [tb, i64, ['and', wb, 7]]
                    ],
                    ['if', ['==', ['or', ta, tb], 0], [tailcall, "rt_w1n_mul_fix", [sar, wa, 3], [sar, wb, 3]]],
                    ['if', ['and', ['==', ta, 6], ['==', tb, 0]], [tailcall, "rt_w1n_mul_big_fix", a, [sar, wb, 3]]],
                    ['if', ['and', ['==', ta, 0], ['==', tb, 6]], [tailcall, "rt_w1n_mul_big_fix", b, [sar, wa, 3]]],
                    [
                        'if',
                        ['and', ['==', ta, 6], ['==', tb, 6]],
                        [
                            'let',
                            [
                                [na, i64, [load, i64, ['i64->ptr', ['-', wa, 6]], 16]],
                                [nb, i64, [load, i64, ['i64->ptr', ['-', wb, 6]], 16]]
                            ],
                            [
                                'if',
                                ['and', ['u<=', na, 4], ['u<=', nb, 4], ['or', ['u>', na, 2], ['u>', nb, 2]]],
                                [tailcall, "rt_w1n_mul_big_small", a, b, na, nb]
                            ],
                            [
                                'if',
                                ['and', ['or', ['u>', na, 2], ['u>', nb, 2]], ['u<=', ['+', na, nb], 134217700]],
                                [tailcall, "rt_w1n_mul_big64", a, b]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_w1n_mul_gen", a, b]
        ],
        [
            routine,
            "rt_w1n_mul_gen",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', [call, "rt_f64_both", a, b], 1], [tailcall, "rt_b_f64_mul", a, b]],
            [
                'let*',
                [
                    [ba, val, [call, "rt_to_big", a]],
                    [bb, val, [call, "rt_to_big", b]],
                    [oa0, i64, ['-', ['val->i64', ba], 6]],
                    [ob0, i64, ['-', ['val->i64', bb], 6]],
                    [na, i64, [load, i64, ['i64->ptr', oa0], 16]],
                    [nb, i64, [load, i64, ['i64->ptr', ob0], 16]],
                    [sa, i64, [load, i64, ['i64->ptr', oa0], 8]],
                    [sb, i64, [load, i64, ['i64->ptr', ob0], 8]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_sb_charge", ['+', ['*', na, nb], 1]]],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_alloc_big", ['+', na, nb], ['*', sa, sb]]],
                        [pa, ptr, ['i64->ptr', ['-', ['val->i64', ba], 6]]],
                        [pb, ptr, ['i64->ptr', ['-', ['val->i64', bb], 6]]],
                        [po, ptr, ['i64->ptr', ['-', ['val->i64', out], 6]]]
                    ],
                    [
                        'if',
                        ['and', ['<=', na, 2], ['<=', nb, 2], ['>=', ['+', na, nb], 2]],
                        [
                            'let*',
                            [
                                [x, i64, [call, "rt_w1n_big_u64", pa, na]],
                                [y, i64, [call, "rt_w1n_big_u64", pb, nb]],
                                [lo, i64, ['*', x, y]]
                            ],
                            [store, i64, po, 24, lo],
                            [
                                'if',
                                ['==', ['+', na, nb], 4],
                                [store, i64, po, 32, [umulh, x, y]],
                                ['if', ['==', ['+', na, nb], 3], [store, i32, po, 32, [trunc, i32, [umulh, x, y]]]]
                            ],
                            [tailcall, "rt_big_norm", out]
                        ]
                    ],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['u<', i, na],
                            [
                                'let',
                                [
                                    [ai, i64, [zext, i64, [loadx, i32, pa, i, 4, 24]]],
                                    [loi, ptr, ['ptr+', po, ['+', [shl, i, 2], 24]]],
                                    [j, i64, 0],
                                    [carry, i64, 0]
                                ],
                                [
                                    while,
                                    ['u<', j, nb],
                                    [
                                        'let*',
                                        [
                                            [bj, i64, [zext, i64, [loadx, i32, pb, j, 4, 24]]],
                                            [cur, i64, [zext, i64, [loadx, i32, loi, j, 4, 0]]],
                                            [prod, i64, ['+', ['+', ['*', ai, bj], cur], carry]]
                                        ],
                                        [storex, i32, loi, j, 4, 0, [trunc, i32, prod]],
                                        ['set!', carry, [shr, prod, 32]],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ],
                                [storex, i32, loi, j, 4, 0, [trunc, i32, carry]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_mul_fix",
            [[x, i64], [y, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [sign, i64, [select, ['<', ['xor', x, y], 0], -1, 1]],
                    [ux, i64, [select, ['<', x, 0], ['-', 0, x], x]],
                    [uy, i64, [select, ['<', y, 0], ['-', 0, y], y]],
                    [lo, i64, ['*', ux, uy]],
                    [hi, i64, [umulh, ux, uy]]
                ],
                ['if', ['==', hi, 0], [tailcall, "rt_w1n_signed_u64", lo, sign]],
                [
                    'let*',
                    [
                        [nl, i64, [select, ['u<', hi, 4294967296], 3, 4]],
                        [out, val, [call, "rt_alloc_big", nl, sign]],
                        [po, ptr, ['i64->ptr', ['-', ['val->i64', out], 6]]]
                    ],
                    [store, i64, po, 24, lo],
                    ['if', ['==', nl, 3], [store, i32, po, 32, [trunc, i32, hi]], [store, i64, po, 32, hi]],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_mul_big_fix",
            [[a, val], [y, i64]],
            '->',
            [val],
            ['if', ['==', y, 0], [ret, ['i64->val', 0]]],
            [
                'let*',
                [
                    [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 6]]],
                    [na, i64, [load, i64, oa, 16]],
                    [sa, i64, [load, i64, oa, 8]],
                    [u, i64, [select, ['<', y, 0], ['-', 0, y], y]],
                    [np, i64, [shr, na, 1]],
                    [out, val, [call, "rt_w1n_alloc_big_raw", ['+', na, 3], [select, ['<', y, 0], ['-', 0, sa], sa]]],
                    [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                    [lo, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                    [j, i64, 0],
                    [carry, i64, 0]
                ],
                [
                    while,
                    ['u<', j, np],
                    [
                        'let*',
                        [
                            [x, i64, [loadx, i64, la, j, 8, 0]],
                            [pl, i64, ['*', x, u]],
                            [ph, i64, [umulh, x, u]],
                            [true, i64, ['+', pl, carry]]
                        ],
                        [storex, i64, lo, j, 8, 0, true],
                        ['set!', carry, ['+', ph, [select, ['u<', true, pl], 1, 0]]],
                        ['set!', j, ['+', j, 1]]
                    ]
                ],
                [
                    'if',
                    ['==', ['and', na, 1], 0],
                    [progn, [storex, i64, lo, np, 8, 0, carry], [storex, i32, lo, ['+', na, 2], 4, 0, [trunc, i32, 0]]],
                    [
                        'let*',
                        [
                            [x, i64, [zext, i64, [loadx, i32, la, ['-', na, 1], 4, 0]]],
                            [pl, i64, ['*', x, u]],
                            [ph, i64, [umulh, x, u]],
                            [true, i64, ['+', pl, carry]]
                        ],
                        [storex, i64, lo, np, 8, 0, true],
                        [storex, i64, lo, ['+', na, 1], 4, 0, ['+', ph, [select, ['u<', true, pl], 1, 0]]]
                    ]
                ],
                [tailcall, "rt_big_norm", out]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_mul_big_small through rt_w1n_signed_u64 (part 6 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_6() ->
    [
        [
            routine,
            "rt_w1n_mul_big_small",
            [[a, val], [b, val], [na, i64], [nb, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [nw, i64, [shr, ['+', ['+', na, nb], 1], 1]],
                    [
                        out,
                        val,
                        [
                            call,
                            "rt_w1n_alloc_big_raw",
                            [shl, nw, 1],
                            [
                                '*',
                                [load, i64, ['i64->ptr', ['-', ['val->i64', a], 6]], 8],
                                [load, i64, ['i64->ptr', ['-', ['val->i64', b], 6]], 8]
                            ]
                        ]
                    ],
                    [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                    [lb, ptr, ['i64->ptr', ['+', ['val->i64', b], 18]]],
                    [lo, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                    [x0, i64, 0],
                    [x1, i64, 0],
                    [y0, i64, 0],
                    [y1, i64, 0]
                ],
                [
                    'if',
                    ['==', na, 1],
                    ['set!', x0, [zext, i64, [load, i32, la, 0]]],
                    ['set!', x0, [load, i64, la, 0]]
                ],
                ['if', ['==', na, 3], ['set!', x1, [zext, i64, [load, i32, la, 8]]]],
                ['if', ['==', na, 4], ['set!', x1, [load, i64, la, 8]]],
                [
                    'if',
                    ['==', nb, 1],
                    ['set!', y0, [zext, i64, [load, i32, lb, 0]]],
                    ['set!', y0, [load, i64, lb, 0]]
                ],
                ['if', ['==', nb, 3], ['set!', y1, [zext, i64, [load, i32, lb, 8]]]],
                ['if', ['==', nb, 4], ['set!', y1, [load, i64, lb, 8]]],
                [
                    'let*',
                    [
                        [p00l, i64, ['*', x0, y0]],
                        [p00h, i64, [umulh, x0, y0]],
                        [p01l, i64, ['*', x0, y1]],
                        [p01h, i64, [umulh, x0, y1]],
                        [p10l, i64, ['*', x1, y0]],
                        [p10h, i64, [umulh, x1, y0]],
                        [p11l, i64, ['*', x1, y1]],
                        [p11h, i64, [umulh, x1, y1]],
                        [t1, i64, ['+', p00h, p01l]],
                        [r1, i64, ['+', t1, p10l]],
                        [c1, i64, ['+', [select, ['u<', t1, p00h], 1, 0], [select, ['u<', r1, t1], 1, 0]]],
                        [t2, i64, ['+', p01h, p10h]],
                        [t3, i64, ['+', t2, c1]],
                        [r2, i64, ['+', t3, p11l]],
                        [
                            r3,
                            i64,
                            [
                                '+',
                                p11h,
                                [
                                    '+',
                                    [select, ['u<', t2, p01h], 1, 0],
                                    ['+', [select, ['u<', t3, t2], 1, 0], [select, ['u<', r2, t3], 1, 0]]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, lo, 0, p00l],
                    [store, i64, lo, 8, r1],
                    ['if', ['u>', nw, 2], [store, i64, lo, 16, r2]],
                    ['if', ['u>', nw, 3], [store, i64, lo, 24, r3]],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_mul_big64",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 6]]],
                    [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 6]]],
                    [na, i64, [load, i64, oa, 16]],
                    [nb, i64, [load, i64, ob, 16]],
                    [pa_n, i64, [shr, ['+', na, 1], 1]],
                    [pb_n, i64, [shr, ['+', nb, 1], 1]],
                    [bf, i64, [shr, nb, 1]],
                    [
                        out,
                        val,
                        [call, "rt_alloc_big", [shl, ['+', pa_n, pb_n], 1], ['*', [load, i64, oa, 8], [load, i64, ob, 8]]]
                    ],
                    [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                    [lb, ptr, ['i64->ptr', ['+', ['val->i64', b], 18]]],
                    [lo, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['u<', i, pa_n],
                    [
                        'let*',
                        [
                            [
                                x,
                                i64,
                                [
                                    select,
                                    ['and', ['==', ['+', i, 1], pa_n], ['!=', ['and', na, 1], 0]],
                                    [zext, i64, [loadx, i32, la, ['-', na, 1], 4, 0]],
                                    [loadx, i64, la, i, 8, 0]
                                ]
                            ],
                            [row, ptr, ['ptr+', lo, [shl, i, 3]]],
                            [j, i64, 0],
                            [carry, i64, 0]
                        ],
                        [
                            while,
                            ['u<', j, bf],
                            [
                                'let*',
                                [
                                    [y, i64, [loadx, i64, lb, j, 8, 0]],
                                    [pl, i64, ['*', x, y]],
                                    [ph, i64, [umulh, x, y]],
                                    [s1, i64, ['+', pl, [loadx, i64, row, j, 8, 0]]],
                                    [s2, i64, ['+', s1, carry]]
                                ],
                                [storex, i64, row, j, 8, 0, s2],
                                ['set!', carry, ['+', ph, ['+', [select, ['u<', s1, pl], 1, 0], [select, ['u<', s2, s1], 1, 0]]]],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['and', nb, 1], 0],
                            [
                                'let*',
                                [
                                    [y, i64, [zext, i64, [loadx, i32, lb, ['-', nb, 1], 4, 0]]],
                                    [pl, i64, ['*', x, y]],
                                    [ph, i64, [umulh, x, y]],
                                    [s1, i64, ['+', pl, [loadx, i64, row, j, 8, 0]]],
                                    [s2, i64, ['+', s1, carry]]
                                ],
                                [storex, i64, row, j, 8, 0, s2],
                                ['set!', carry, ['+', ph, ['+', [select, ['u<', s1, pl], 1, 0], [select, ['u<', s2, s1], 1, 0]]]],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        [storex, i64, row, j, 8, 0, carry],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [tailcall, "rt_big_norm", out]
            ]
        ],
        [
            routine,
            "rt_w1n_big_u64",
            [[p, ptr], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', n, 2], [ret, [load, i64, p, 24]]],
            ['if', ['==', n, 1], [ret, [zext, i64, [load, i32, p, 24]]]],
            [ret, 0]
        ],
        [
            routine,
            "rt_w1n_signed_u64",
            [[u, i64], [sign, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['>=', sign, 0], [tailcall, "rt_u64_to_val", u]],
            ['if', ['u<=', u, 1152921504606846976], [ret, ['i64->val', [shl, ['-', 0, u], 3]]]],
            [
                'let',
                [[out, val, [call, "rt_alloc_big", 2, -1]]],
                [store, i64, ['i64->ptr', ['-', ['val->i64', out], 6]], 24, u],
                [ret, out]
            ]
        ]
    ].

%% Returns the multi-limb branch of rt_divmod_big, spliced into it: Knuth Algorithm D in base 2^32 on normalized
%% scratch copies, writing the quotient and, for mod, the unnormalized remainder.
% local
xa_air_rt_w1n_divmod_knuth_d() ->
    ['let', [[u_buf, val, [nil]], [v_buf, val, [nil]], [lu_i, i64, 0], [lv_i, i64, 0]], [
        'if',
        ['<=', na, 31],
        [progn, ['set!', lu_i, ['ptr->i64', [alloca, 128]]], ['set!', lv_i, ['ptr->i64', [alloca, 128]]]],
        [
            progn,
            ['set!', u_buf, [call, "rt_str_alloc", [shl, ['+', na, 1], 2]]],
            ['set!', v_buf, [call, "rt_str_alloc", [shl, nb, 2]]],
            ['set!', lu_i, ['+', ['-', ['val->i64', u_buf], 2], 16]],
            ['set!', lv_i, ['+', ['-', ['val->i64', v_buf], 2], 16]]
        ]
    ], [
        'let*',
        [
            [la2, ptr, ['i64->ptr', ['+', ['-', ['val->i64', ba], 6], 24]]],
            [lb2, ptr, ['i64->ptr', ['+', ['-', ['val->i64', bb], 6], 24]]],
            [lq2, ptr, ['i64->ptr', ['+', ['-', ['val->i64', q_big], 6], 24]]],
            [lr2, ptr, ['i64->ptr', ['+', ['-', ['val->i64', r_big], 6], 24]]],
            [lu, ptr, ['i64->ptr', lu_i]],
            [lv, ptr, ['i64->ptr', lv_i]],
            [top_b, i64, [zext, i64, [load, i32, lb2, ['*', ['-', nb, 1], 4]]]],
            [s, i64, ['-', [clz, top_b], 32]]
        ],
        [
            'if',
            ['==', s, 0],
            [
                'let',
                [[ki, i64, 0]],
                [
                    while,
                    ['u<', ki, nb],
                    [store, i32, lv, ['*', ki, 4], [load, i32, lb2, ['*', ki, 4]]],
                    ['set!', ki, ['+', ki, 1]]
                ],
                ['set!', ki, 0],
                [
                    while,
                    ['u<', ki, na],
                    [store, i32, lu, ['*', ki, 4], [load, i32, la2, ['*', ki, 4]]],
                    ['set!', ki, ['+', ki, 1]]
                ],
                [store, i32, lu, ['*', na, 4], [trunc, i32, 0]]
            ],
            [
                'let',
                [[rs, i64, ['-', 32, s]], [carry, i64, 0], [ki, i64, 0]],
                [
                    while,
                    ['u<', ki, nb],
                    [
                        'let',
                        [[w, i64, [zext, i64, [load, i32, lb2, ['*', ki, 4]]]]],
                        [store, i32, lv, ['*', ki, 4], [trunc, i32, ['or', [shl, w, s], carry]]],
                        ['set!', carry, [shr, w, rs]],
                        ['set!', ki, ['+', ki, 1]]
                    ]
                ],
                ['set!', carry, 0],
                ['set!', ki, 0],
                [
                    while,
                    ['u<', ki, na],
                    [
                        'let',
                        [[w, i64, [zext, i64, [load, i32, la2, ['*', ki, 4]]]]],
                        [store, i32, lu, ['*', ki, 4], [trunc, i32, ['or', [shl, w, s], carry]]],
                        ['set!', carry, [shr, w, rs]],
                        ['set!', ki, ['+', ki, 1]]
                    ]
                ],
                [store, i32, lu, ['*', na, 4], [trunc, i32, carry]]
            ]
        ],
        [
            'let',
            [
                [vn1, i64, [zext, i64, [load, i32, lv, ['*', ['-', nb, 1], 4]]]],
                [vn2, i64, [zext, i64, [load, i32, lv, ['*', ['-', nb, 2], 4]]]],
                [j, i64, ['-', na, nb]]
            ],
            [
                while,
                ['>=', j, 0],
                [
                    'let*',
                    [
                        [luj, ptr, ['i64->ptr', ['+', lu_i, [shl, j, 2]]]],
                        [u2, i64, [zext, i64, [load, i32, luj, ['*', nb, 4]]]],
                        [u1, i64, [zext, i64, [load, i32, luj, ['*', ['-', nb, 1], 4]]]],
                        [u0, i64, [zext, i64, [load, i32, luj, ['*', ['-', nb, 2], 4]]]],
                        [num, i64, ['or', [shl, u2, 32], u1]],
                        [qhat, i64, [udiv, num, vn1]],
                        [rhat, i64, ['-', num, ['*', qhat, vn1]]]
                    ],
                    [
                        'if',
                        ['u>=', qhat, 4294967296],
                        [progn, ['set!', qhat, 4294967295], ['set!', rhat, ['-', num, ['*', qhat, vn1]]]]
                    ],
                    [
                        while,
                        ['and', ['u<', rhat, 4294967296], ['u>', ['*', qhat, vn2], ['or', [shl, rhat, 32], u0]]],
                        ['set!', qhat, ['-', qhat, 1]],
                        ['set!', rhat, ['+', rhat, vn1]]
                    ],
                    [
                        'let',
                        [[mcarry, i64, 0], [sborrow, i64, 0], [mi, i64, 0]],
                        [
                            'let',
                            [[pn, i64, [shr, nb, 1]], [pj, i64, 0]],
                            [
                                while,
                                ['u<', pj, pn],
                                [
                                    'let*',
                                    [
                                        [vw, i64, [loadx, i64, lv, pj, 8, 0]],
                                        [pl, i64, ['*', qhat, vw]],
                                        [ph, i64, [umulh, qhat, vw]],
                                        [plo, i64, ['+', pl, mcarry]],
                                        [uw, i64, [loadx, i64, luj, pj, 8, 0]],
                                        [dw, i64, ['-', ['-', uw, plo], sborrow]]
                                    ],
                                    ['set!', mcarry, ['+', ph, [select, ['u<', plo, pl], 1, 0]]],
                                    [
                                        'set!',
                                        sborrow,
                                        [shr, ['or', ['and', ['xor', uw, -1], plo], ['and', ['xor', ['xor', uw, plo], -1], dw]], 63]
                                    ],
                                    [storex, i64, luj, pj, 8, 0, dw],
                                    ['set!', pj, ['+', pj, 1]]
                                ]
                            ],
                            ['set!', mi, [shl, pn, 1]]
                        ],
                        [
                            while,
                            ['u<', mi, nb],
                            [
                                'let*',
                                [
                                    [vi, i64, [zext, i64, [load, i32, lv, ['*', mi, 4]]]],
                                    [p, i64, ['+', ['*', qhat, vi], mcarry]],
                                    [plo, i64, ['and', p, 4294967295]],
                                    [uji, i64, [zext, i64, [load, i32, luj, ['*', mi, 4]]]],
                                    [sub, i64, ['-', ['-', uji, plo], sborrow]]
                                ],
                                ['set!', mcarry, [shr, p, 32]],
                                ['set!', sborrow, [select, ['<', sub, 0], 1, 0]],
                                [store, i32, luj, ['*', mi, 4], [trunc, i32, sub]],
                                ['set!', mi, ['+', mi, 1]]
                            ]
                        ],
                        [
                            'let',
                            [[tsub, i64, ['-', ['-', [zext, i64, [load, i32, luj, ['*', nb, 4]]], mcarry], sborrow]]],
                            [store, i32, luj, ['*', nb, 4], [trunc, i32, tsub]],
                            [
                                'if',
                                ['<', tsub, 0],
                                [
                                    'let',
                                    [[ac, i64, 0], [ai, i64, 0]],
                                    ['set!', qhat, ['-', qhat, 1]],
                                    [
                                        while,
                                        ['u<', ai, nb],
                                        [
                                            'let',
                                            [
                                                [
                                                    sm,
                                                    i64,
                                                    [
                                                        '+',
                                                        ['+', [zext, i64, [load, i32, luj, ['*', ai, 4]]], [zext, i64, [load, i32, lv, ['*', ai, 4]]]],
                                                        ac
                                                    ]
                                                ]
                                            ],
                                            [store, i32, luj, ['*', ai, 4], [trunc, i32, sm]],
                                            ['set!', ac, [shr, sm, 32]],
                                            ['set!', ai, ['+', ai, 1]]
                                        ]
                                    ],
                                    [
                                        store,
                                        i32,
                                        luj,
                                        ['*', nb, 4],
                                        [trunc, i32, ['+', [zext, i64, [load, i32, luj, ['*', nb, 4]]], ac]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', is_mod, 0], [store, i32, lq2, ['*', j, 4], [trunc, i32, qhat]]]
                ],
                ['set!', j, ['-', j, 1]]
            ],
            [
                'if',
                ['!=', is_mod, 0],
                [
                    'if',
                    ['==', s, 0],
                    [
                        'let',
                        [[ri, i64, 0]],
                        [
                            while,
                            ['u<', ri, nb],
                            [store, i32, lr2, ['*', ri, 4], [load, i32, lu, ['*', ri, 4]]],
                            ['set!', ri, ['+', ri, 1]]
                        ]
                    ],
                    [
                        'let',
                        [[ls, i64, ['-', 32, s]], [ri, i64, 0], [nbm1, i64, ['-', nb, 1]]],
                        [
                            while,
                            ['u<', ri, nbm1],
                            [
                                'let',
                                [
                                    [w0, i64, [zext, i64, [load, i32, lu, ['*', ri, 4]]]],
                                    [w1, i64, [zext, i64, [load, i32, lu, ['*', ['+', ri, 1], 4]]]]
                                ],
                                [store, i32, lr2, ['*', ri, 4], [trunc, i32, ['or', [shr, w0, s], [shl, w1, ls]]]],
                                ['set!', ri, ['+', ri, 1]]
                            ]
                        ],
                        [
                            'let',
                            [[wlast, i64, [zext, i64, [load, i32, lu, ['*', nbm1, 4]]]]],
                            [store, i32, lr2, ['*', nbm1, 4], [trunc, i32, [shr, wlast, s]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', sa, sb],
                    [
                        'let',
                        [[ri, i64, 0]],
                        [
                            while,
                            ['u<', ri, nb],
                            ['if', ['!=', [zext, i64, [load, i32, lu, ['*', ri, 4]]], 0], [progn, ['set!', rem_nz, 1], [break]]],
                            ['set!', ri, ['+', ri, 1]]
                        ]
                    ]
                ]
            ]
        ]
    ]].

%% Wave 1 numeric routines rt_divmod_big (part 7 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_7() ->
    [[routine, "rt_divmod_big", [[a, val], [b, val], [is_mod, i64]], '->', [val], ['if', ['and', ['==', is_mod, 0], ['==', [call, "rt_f64_both", a, b], 1]], [tailcall, "rt_b_f64_div", a, b]], ['if', ['==', ['val->i64', b], 0], ['let', [[ta, i64, ['and', ['val->i64', a], 7]]], ['if', ['and', ['!=', ta, 0], ['!=', ta, 6]], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]], ['call-void', "rt_div_zero"], [ret, [nil]]]], ['let*', [[ba, val, [call, "rt_to_big", a]], [bb, val, [call, "rt_to_big", b]], [oa0, i64, ['-', ['val->i64', ba], 6]], [ob0, i64, ['-', ['val->i64', bb], 6]], [sa, i64, [load, i64, ['i64->ptr', oa0], 8]], [sb, i64, [load, i64, ['i64->ptr', ob0], 8]], [na, i64, [load, i64, ['i64->ptr', oa0], 16]], [nb, i64, [load, i64, ['i64->ptr', ob0], 16]]], [while, ['and', ['>', na, 1], ['==', [zext, i64, [load, i32, ['i64->ptr', ['+', oa0, 24]], ['*', ['-', na, 1], 4]]], 0]], ['set!', na, ['-', na, 1]]], [while, ['and', ['>', nb, 1], ['==', [zext, i64, [load, i32, ['i64->ptr', ['+', ob0, 24]], ['*', ['-', nb, 1], 4]]], 0]], ['set!', nb, ['-', nb, 1]]], ['if', ['or', ['<=', nb, 0], ['and', ['==', nb, 1], ['==', [zext, i64, [load, i32, ['i64->ptr', ['+', ob0, 24]], 0]], 0]]], [progn, ['call-void', "rt_div_zero"], [ret, [nil]]]], ['if', ['and', ['<=', na, 2], ['<=', nb, 2], ['!=', ['tc-load', sandbox], 2]], ['let*', [[ua, i64, [call, "rt_w1n_big_u64", ['i64->ptr', oa0], na]], [ub, i64, [call, "rt_w1n_big_u64", ['i64->ptr', ob0], nb]], [q, i64, [udiv, ua, ub]], [r, i64, ['-', ua, ['*', q, ub]]]], ['if', ['==', is_mod, 0], ['if', ['==', sa, sb], [tailcall, "rt_u64_to_val", q], [tailcall, "rt_w1n_signed_u64", ['+', q, [select, ['!=', r, 0], 1, 0]], -1]]], ['if', ['and', ['!=', r, 0], ['!=', sa, sb]], ['set!', r, ['-', ub, r]]], [tailcall, "rt_w1n_signed_u64", r, sb]]], ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_sb_charge", ['if', ['or', ['==', nb, 1], ['u<', na, nb]], ['+', na, 1], ['+', ['*', ['-', ['+', na, 1], nb], nb], ['+', na, 1]]]]], ['let', [[q_big, val, ['if', ['==', is_mod, 0], [call, "rt_alloc_big", na, 1], ['i64->val', 0]]], [r_big, val, ['if', ['!=', is_mod, 0], [call, "rt_alloc_big", ['+', nb, 1], 1], ['i64->val', 0]]], [rem_nz, i64, 0]], ['let*', [[la, ptr, ['i64->ptr', ['+', ['-', ['val->i64', ba], 6], 24]]], [lb, ptr, ['i64->ptr', ['+', ['-', ['val->i64', bb], 6], 24]]], [lq, ptr, ['i64->ptr', ['+', ['-', ['val->i64', q_big], 6], 24]]], [lr, ptr, ['i64->ptr', ['+', ['-', ['val->i64', r_big], 6], 24]]]], ['if', ['==', nb, 1], ['let', [[d0, i64, [zext, i64, [load, i32, lb, 0]]], ['rem', i64, 0], [k, i64, na]], [while, ['>', k, 0], ['set!', k, ['-', k, 1]], ['let*', [[cur, i64, ['or', [shl, 'rem', 32], [zext, i64, [load, i32, la, ['*', k, 4]]]]], [qdigit, i64, [udiv, cur, d0]]], ['set!', 'rem', ['-', cur, ['*', qdigit, d0]]], ['if', ['==', is_mod, 0], [store, i32, lq, ['*', k, 4], [trunc, i32, qdigit]]]]], ['if', ['!=', 'rem', 0], ['set!', rem_nz, 1]], ['if', ['!=', is_mod, 0], [store, i32, lr, 0, [trunc, i32, 'rem']]]], ['if', ['u<', na, nb], ['let', [[ci, i64, 0]], [while, ['u<', ci, na], ['let', [[w, i32, [load, i32, la, ['*', ci, 4]]]], ['if', ['!=', [zext, i64, w], 0], ['set!', rem_nz, 1]], ['if', ['!=', is_mod, 0], [store, i32, lr, ['*', ci, 4], w]]], ['set!', ci, ['+', ci, 1]]]], xa_air_rt_w1n_divmod_knuth_d()]], ['if', ['==', is_mod, 0], ['let', [[qv, val, [call, "rt_big_norm", q_big]]], ['if', ['==', sa, sb], [ret, qv]], ['if', ['!=', rem_nz, 0], ['set!', qv, [call, "rt_add2", qv, ['i64->val', 8]]]], [tailcall, "rt_neg", qv]], ['let', [[rv, val, [call, "rt_big_norm", r_big]]], ['if', ['==', ['val->i64', rv], 0], [ret, ['i64->val', 0]]], ['if', ['==', sa, sb], ['if', ['>=', sb, 0], [ret, rv], [tailcall, "rt_neg", rv]], ['let', [[br, val, [call, "rt_to_big", rv]]], [tailcall, "rt_big_sub_abs", bb, br, sb]]]]]]]]]].

%% Wave 1 numeric routines rt_div2 through rt_cmp (part 8 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_8() ->
    [
        [
            routine,
            "rt_div2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wa, wb], 7], 0], ['!=', wb, 0]],
                    [
                        'if',
                        ['not', ['and', ['==', wa, -9223372036854775808], ['==', wb, -8]]],
                        [
                            'let',
                            [[q, i64, [sdiv, wa, wb]]],
                            ['if', ['and', ['<', ['xor', wa, wb], 0], ['!=', wa, ['*', q, wb]]], ['set!', q, ['-', q, 1]]],
                            [ret, ['i64->val', [shl, q, 3]]]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', wa, 7], 6],
                        ['==', ['and', wb, 7], 0],
                        ['!=', wb, 0],
                        ['!=', ['tc-load', sandbox], 2]
                    ],
                    [tailcall, "rt_w1n_div_big_fixnum", a, b]
                ]
            ],
            [tailcall, "rt_divmod_big", a, b, 0]
        ],
        [
            routine,
            "rt_w1n_div_big_fixnum",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [divisor, i64, [sar, ['val->i64', b], 3]],
                    [d, i64, [select, ['<', divisor, 0], ['-', 0, divisor], divisor]]
                ],
                ['if', ['u>', d, 4294967295], [tailcall, "rt_divmod_big", a, b, 0]],
                [
                    'let*',
                    [
                        [na, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', a], 6]], 16]],
                        [
                            neg,
                            i64,
                            [select, ['<', ['xor', [load, i64, ['i64->ptr', ['-', ['val->i64', a], 6]], 8], divisor], 0], 1, 0]
                        ],
                        [out, val, [call, "rt_w1n_alloc_big_raw", na, [select, ['!=', neg, 0], -1, 1]]],
                        [la, ptr, ['i64->ptr', ['+', ['val->i64', a], 18]]],
                        [lq, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                        ['rem', i64, 0],
                        [k, i64, na]
                    ],
                    [
                        while,
                        ['>', k, 0],
                        ['set!', k, ['-', k, 1]],
                        [
                            'let*',
                            [
                                [cur, i64, ['or', [shl, 'rem', 32], [zext, i64, [loadx, i32, la, k, 4, 0]]]],
                                [q, i64, [udiv, cur, d]]
                            ],
                            ['set!', 'rem', ['-', cur, ['*', q, d]]],
                            [storex, i32, lq, k, 4, 0, [trunc, i32, q]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['!=', neg, 0], ['!=', 'rem', 0]],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['u<', i, na],
                                [
                                    'let',
                                    [[v, i64, ['+', [zext, i64, [loadx, i32, lq, i, 4, 0]], 1]]],
                                    [storex, i32, lq, i, 4, 0, [trunc, i32, v]],
                                    ['if', ['u<', v, 4294967296], [break]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ]
                    ],
                    [tailcall, "rt_big_norm", out]
                ]
            ]
        ],
        [
            routine,
            "rt_mod2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['and', ['==', ['and', ['or', wa, wb], 7], 0], ['!=', wb, 0]],
                    [
                        'if',
                        ['not', ['and', ['==', wa, -9223372036854775808], ['==', wb, -8]]],
                        [
                            'let',
                            [[r, i64, [srem, wa, wb]]],
                            ['if', ['and', ['!=', r, 0], ['<', ['xor', r, wb], 0]], ['set!', r, ['+', r, wb]]],
                            [ret, ['i64->val', r]]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', wa, 7], 6],
                        ['==', ['and', wb, 7], 0],
                        ['!=', wb, 0],
                        ['!=', ['tc-load', sandbox], 2]
                    ],
                    [tailcall, "rt_w1n_mod_big_fixnum", a, b]
                ]
            ],
            [tailcall, "rt_divmod_big", a, b, 1]
        ],
        [
            routine,
            "rt_w1n_mod_big_fixnum",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['-', ['val->i64', a], 6]]],
                    [n, i64, [load, i64, p, 16]],
                    [divisor, i64, [sar, ['val->i64', b], 3]],
                    [d, i64, [select, ['<', divisor, 0], ['-', 0, divisor], divisor]],
                    [r, i64, 0]
                ],
                [
                    'if',
                    ['u<=', d, 4294967295],
                    [
                        'let',
                        [[k, i64, n]],
                        [
                            while,
                            ['>', k, 0],
                            ['set!', k, ['-', k, 1]],
                            ['set!', r, [urem, ['or', [shl, r, 32], [zext, i64, [loadx, i32, p, k, 4, 24]]], d]]
                        ]
                    ],
                    [
                        'if',
                        ['==', n, 2],
                        ['set!', r, [urem, [load, i64, p, 24], d]],
                        [tailcall, "rt_divmod_big", a, b, 1]
                    ]
                ],
                [
                    'if',
                    ['!=', r, 0],
                    [
                        'let',
                        [[sa, i64, [load, i64, p, 8]]],
                        ['if', ['<', ['xor', sa, divisor], 0], ['set!', r, ['-', d, r]]],
                        ['if', ['<', divisor, 0], ['set!', r, ['-', 0, r]]]
                    ]
                ],
                [ret, ['i64->val', [shl, r, 3]]]
            ]
        ],
        [
            routine,
            "rt_cmp",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [progn, ['if', ['<', wa, wb], [ret, -1]], ['if', ['>', wa, wb], [ret, 1]], [ret, 0]]
                ],
                [tailcall, "rt_w1n_cmp_slow", a, b]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_cmp_slow through rt_b_fx_sub (part 9 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_9() ->
    [
        [
            routine,
            "rt_w1n_cmp_slow",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [wa, i64, ['val->i64', a]],
                    [wb, i64, ['val->i64', b]],
                    [ta, i64, ['and', wa, 7]],
                    [tb, i64, ['and', wb, 7]]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ta, 5],
                        ['==', tb, 5],
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 216],
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 216]
                    ],
                    [
                        'let',
                        [
                            [fa, f64, [load, f64, ['i64->ptr', ['-', wa, 5]], 8]],
                            [fb, f64, [load, f64, ['i64->ptr', ['-', wb, 5]], 8]]
                        ],
                        ['if', ['not', ['f-ord', fa, fb]], [ret, 2]],
                        ['if', ['f<', fa, fb], [ret, -1]],
                        ['if', ['f>', fa, fb], [ret, 1]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', ta, 6], ['==', tb, 6]],
                    [
                        'let',
                        [
                            [sa, i64, [load, i64, ['i64->ptr', ['-', wa, 6]], 8]],
                            [sb, i64, [load, i64, ['i64->ptr', ['-', wb, 6]], 8]]
                        ],
                        ['if', ['!=', sa, sb], [ret, sa]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            ['call-void', "rt_w1n_sb_charge", ['+', [shr, [load, i64, ['i64->ptr', ['-', wa, 6]], 16], 6], 1]]
                        ],
                        ['if', ['>=', sa, 0], [tailcall, "rt_big_cmp_abs", a, b]],
                        [ret, ['-', 0, [call, "rt_big_cmp_abs", a, b]]]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', ta, 0], ['==', tb, 6]],
                    [ret, ['-', 0, [load, i64, ['i64->ptr', ['-', wb, 6]], 8]]]
                ],
                ['if', ['and', ['==', ta, 6], ['==', tb, 0]], [ret, [load, i64, ['i64->ptr', ['-', wa, 6]], 8]]],
                ['call-void', "rt_err_not_num"],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_cmp_i",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', [call, "rt_f64_both", a, b], 1], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
            [tailcall, "rt_cmp", a, b]
        ],
        [
            routine,
            "rt_w1n_lt_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[c, i64, [call, "rt_cmp", a, b]]],
                [ret, ['if', ['==', c, -1], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_lt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [ret, ['if', ['<', wa, wb], ['$alien:sym:true'], [nil]]]
                ],
                [tailcall, "rt_w1n_lt_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_gt_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[c, i64, [call, "rt_cmp", a, b]]], [ret, ['if', ['==', c, 1], ['$alien:sym:true'], [nil]]]]
        ],
        [
            routine,
            "rt_b_gt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [ret, ['if', ['>', wa, wb], ['$alien:sym:true'], [nil]]]
                ],
                [tailcall, "rt_w1n_gt_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_le_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[c, i64, [call, "rt_cmp_i", a, b]]],
                [ret, ['if', ['or', ['==', c, -1], ['==', c, 0]], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_le",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [ret, ['if', ['<=', wa, wb], ['$alien:sym:true'], [nil]]]
                ],
                [tailcall, "rt_w1n_le_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_ge_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[c, i64, [call, "rt_cmp_i", a, b]]],
                [ret, ['if', ['or', ['==', c, 1], ['==', c, 0]], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_ge",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [ret, ['if', ['>=', wa, wb], ['$alien:sym:true'], [nil]]]
                ],
                [tailcall, "rt_w1n_ge_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_num_eq_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            ['let', [[c, i64, [call, "rt_cmp", a, b]]], [ret, ['if', ['==', c, 0], ['$alien:sym:true'], [nil]]]]
        ],
        [
            routine,
            "rt_b_num_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['==', ['and', ['or', wa, wb], 7], 0],
                    [ret, ['if', ['==', wa, wb], ['$alien:sym:true'], [nil]]]
                ],
                [tailcall, "rt_w1n_num_eq_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1n_div_zero_val",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_div_zero"],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_b_fx_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['i64->val', ['+', wa, wb]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_sub",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['i64->val', ['-', wa, wb]]]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_b_fx_mul through rt_w1n_fmt_bad (part 10 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_10() ->
    [
        [
            routine,
            "rt_b_fx_mul",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['i64->val', ['*', [sar, wa, 3], wb]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_div",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                ['if', ['==', wb, 0], [tailcall, "rt_w1n_div_zero_val"]],
                [
                    'let*',
                    [
                        [ax, i64, [sar, wa, 3]],
                        [bx, i64, [sar, wb, 3]],
                        [q, i64, [sdiv, ax, bx]],
                        [r, i64, [srem, ax, bx]]
                    ],
                    ['if', ['and', ['!=', r, 0], ['<', ['xor', r, bx], 0]], ['set!', q, ['-', q, 1]]],
                    [ret, ['i64->val', [shl, q, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_fx_mod",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                ['if', ['==', wb, 0], [tailcall, "rt_w1n_div_zero_val"]],
                [
                    'let*',
                    [[ax, i64, [sar, wa, 3]], [bx, i64, [sar, wb, 3]], [r, i64, [srem, ax, bx]]],
                    ['if', ['and', ['!=', r, 0], ['<', ['xor', r, bx], 0]], ['set!', r, ['+', r, bx]]],
                    [ret, ['i64->val', [shl, r, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_fx_lt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['if', ['<', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_gt",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['if', ['>', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_le",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['if', ['<=', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_ge",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['if', ['>=', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_eq",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', ['or', wa, wb], 7], 0], [tailcall, "rt_w1n_fmt_bad"]],
                [ret, ['if', ['==', wa, wb], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_fx_sub_v",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]]],
                [
                    'if',
                    ['==', argc, 1],
                    [
                        'let',
                        [[w0, i64, ['val->i64', [loadx, val, ['i64->ptr', av], 0, 8, 0]]]],
                        ['if', ['!=', ['and', w0, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                        [ret, ['i64->val', ['-', 0, w0]]]
                    ]
                ],
                [
                    'if',
                    ['==', argc, 2],
                    [
                        'let',
                        [
                            [w0, i64, ['val->i64', [loadx, val, ['i64->ptr', av], 0, 8, 0]]],
                            [w1, i64, ['val->i64', [loadx, val, ['i64->ptr', av], 1, 8, 0]]]
                        ],
                        [
                            'if',
                            ['!=', ['and', ['or', w0, w1], 7], 0],
                            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                        ],
                        [ret, ['i64->val', ['-', w0, w1]]]
                    ]
                ],
                ['call-void', "rt_err_arity"],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_number_to_string",
            [[n, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', n]]],
                [
                    'if',
                    ['==', ['and', w, 7], 0],
                    [
                        progn,
                        [
                            'if',
                            ['u<=', w, 792],
                            [
                                'let',
                                [[tbl, i64, ['val->i64', [data, "rt_d_w1n_i100_strs"]]]],
                                [ret, ['i64->val', ['or', ['+', tbl, ['*', w, 3]], 2]]]
                            ]
                        ],
                        [
                            'let',
                            [[mask, i64, [sar, w, 63]], [x, i64, [sar, w, 3]]],
                            [tailcall, "rt_w1n_fmt_u64", ['-', ['xor', x, mask], mask], ['and', mask, 1]]
                        ]
                    ]
                ],
                ['if', ['==', ['and', w, 7], 6], [tailcall, "rt_w1n_fmt_big", n]],
                [tailcall, "rt_w1n_fmt_bad"]
            ]
        ],
        [
            routine,
            "rt_w1n_fmt_bad",
            nil,
            '->',
            [val],
            [attrs, noguard, noreturn],
            ['call-void', "rt_err_not_num"],
            [ret, [nil]]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_fmt_u64 through rt_w1n_fmt_big_stack (part 11 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_11() ->
    [
        [
            routine,
            "rt_w1n_fmt_u64",
            [[u, i64], [neg, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u>=', u, 10000],
                [
                    'if',
                    ['u<', u, 100000000],
                    [tailcall, "rt_w1n_fmt_u64_d8", u, neg],
                    [tailcall, "rt_w1n_fmt_u64_long", u, neg]
                ]
            ],
            [
                'if',
                ['u<', u, 10],
                [
                    'let*',
                    [
                        [d1, i64, ['+', u, 48]],
                        [d_out, i64, [select, ['!=', neg, 0], ['or', [shl, d1, 8], 45], d1]],
                        [l_out, i64, ['+', 1, neg]],
                        [hp, i64, ['hp-get']],
                        ['end', i64, ['+', hp, 24]]
                    ],
                    [
                        'if',
                        ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                        [tailcall, "rt_w1n_fmt_short_slow", d_out, l_out]
                    ],
                    ['hp-set', 'end'],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', hp]]],
                        [store, i64, p, 0, 6160],
                        [store, i64, p, 8, l_out],
                        [store, i64, p, 16, d_out],
                        [ret, ['i64->val', ['or', hp, 2]]]
                    ]
                ]
            ],
            [
                'let',
                [[tbl_i, i64, ['+', ['val->i64', [data, "rt_d_digits100"]], 14]], [digits, i64, 0], [len, i64, 0]],
                [
                    'if',
                    ['u<', u, 100],
                    [
                        progn,
                        ['set!', digits, [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, u, 1]]], 0]]],
                        ['set!', len, 2]
                    ],
                    [
                        'let*',
                        [
                            [q, i64, [shr, ['*', u, 5243], 19]],
                            [r, i64, ['-', u, ['*', q, 100]]],
                            [lo, i64, [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, r, 1]]], 0]]]
                        ],
                        [
                            'if',
                            ['u<', q, 10],
                            [progn, ['set!', digits, ['or', ['+', q, 48], [shl, lo, 8]]], ['set!', len, 3]],
                            [
                                progn,
                                [
                                    'set!',
                                    digits,
                                    ['or', [zext, i64, [load, i16, ['i64->ptr', ['+', tbl_i, [shl, q, 1]]], 0]], [shl, lo, 16]]
                                ],
                                ['set!', len, 4]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [d_out, i64, [select, ['!=', neg, 0], ['or', [shl, digits, 8], 45], digits]],
                        [l_out, i64, ['+', len, neg]],
                        [hp, i64, ['hp-get']],
                        ['end', i64, ['+', hp, 24]]
                    ],
                    [
                        'if',
                        ['or', ['u<', 'end', hp], ['u>', 'end', ['hl-get']]],
                        [tailcall, "rt_w1n_fmt_short_slow", d_out, l_out]
                    ],
                    ['hp-set', 'end'],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', hp]]],
                        [store, i64, p, 0, 6160],
                        [store, i64, p, 8, l_out],
                        [store, i64, p, 16, d_out],
                        [ret, ['i64->val', ['or', hp, 2]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_fmt_short_slow",
            [[digits, i64], [len, i64]],
            '->',
            [val],
            [
                'let',
                [[s, val, [call, "rt_str_alloc", len]]],
                [store, i64, ['i64->ptr', ['-', ['val->i64', s], 2]], 16, digits],
                [ret, s]
            ]
        ],
        [
            routine,
            "rt_w1n_fmt_neg8_slow",
            [[digits, i64]],
            '->',
            [val],
            [
                'let*',
                [[s, val, [call, "rt_str_alloc", 9]], [p, ptr, ['i64->ptr', ['-', ['val->i64', s], 2]]]],
                [store, i8, p, 16, [trunc, i8, 45]],
                [store, i64, p, 17, digits],
                [ret, s]
            ]
        ],
        [
            routine,
            "rt_w1n_fmt_big",
            [[n, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [obj, ptr, ['i64->ptr', ['-', ['val->i64', n], 6]]],
                    [sign, i64, [load, i64, obj, 8]],
                    [nl, i64, [load, i64, obj, 16]]
                ],
                ['if', ['<=', nl, 0], [ret, [data, "rt_d_zero_str"]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1n_sb_charge", ['+', ['*', nl, nl], ['+', nl, 1]]]
                ],
                [
                    'if',
                    ['<=', nl, 2],
                    [
                        'let*',
                        [
                            [p, ptr, ['i64->ptr', ['-', ['val->i64', n], 6]]],
                            [lo, i64, [zext, i64, [load, i32, p, 24]]],
                            [hi, i64, ['if', ['==', nl, 2], [zext, i64, [load, i32, p, 28]], 0]],
                            [u, i64, ['or', lo, [shl, hi, 32]]]
                        ],
                        ['if', ['==', u, 0], [ret, [data, "rt_d_zero_str"]]],
                        [tailcall, "rt_w1n_fmt_u64", u, [select, ['<', sign, 0], 1, 0]]
                    ]
                ],
                [
                    'if',
                    ['and', ['>', nl, 32], ['<=', nl, 256], ['!=', ['tc-load', sandbox], 2]],
                    [
                        'let',
                        [[floor, i64, ['tc-load', 'stack-limit']], [fp, i64, ['fp-get']]],
                        [
                            'if',
                            ['and', ['!=', floor, 0], ['u>', fp, floor], ['u>', ['-', fp, floor], 8192]],
                            [tailcall, "rt_w1n_fmt_big_stack", n, nl, sign]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [maxd, i64, ['+', ['*', nl, 10], 16]],
                        [digits, val, [nil]],
                        [use_stk, i64, [select, ['<=', nl, 32], 1, 0]],
                        [work, i64, ['ptr->i64', [alloca, 128]]],
                        [buf, i64, ['ptr->i64', [alloca, 352]]]
                    ],
                    [
                        'if',
                        ['==', use_stk, 0],
                        [
                            'let',
                            [[limbs, val, [call, "rt_alloc_big", nl, 1]]],
                            ['set!', digits, [call, "rt_str_alloc", maxd]],
                            ['set!', work, ['+', ['val->i64', limbs], 18]],
                            ['set!', buf, ['+', ['val->i64', digits], 14]]
                        ]
                    ],
                    [
                        'let',
                        [[wp, i64, [call, "rt_w1n_fmt_big_digits", n, nl, sign, ['i64->ptr', work], ['i64->ptr', buf], maxd]]],
                        ['if', ['<', wp, 0], [ret, [data, "rt_d_zero_str"]]],
                        [
                            'let*',
                            [
                                [out_len, i64, ['-', maxd, wp]],
                                [out, val, [call, "rt_str_alloc", out_len]],
                                [src, i64, ['if', ['!=', use_stk, 0], buf, ['+', ['val->i64', digits], 14]]],
                                [dst, ptr, ['i64->ptr', ['+', ['val->i64', out], 14]]]
                            ],
                            [memcpy, dst, ['i64->ptr', ['+', src, wp]], out_len],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1n_fmt_big_stack",
            [[n, val], [nl, i64], [sign, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [work, ptr, [alloca, 1024]],
                    [buf, i64, ['ptr->i64', [alloca, 2576]]],
                    [cap, i64, ['+', ['*', nl, 10], 16]],
                    [wp, i64, [call, "rt_w1n_fmt_big_digits", n, nl, sign, work, ['i64->ptr', buf], cap]]
                ],
                ['if', ['<', wp, 0], [ret, [data, "rt_d_zero_str"]]],
                [
                    'let*',
                    [[len, i64, ['-', cap, wp]], [out, val, [call, "rt_str_alloc", len]]],
                    [memcpy, ['i64->ptr', ['+', ['val->i64', out], 14]], ['i64->ptr', ['+', buf, wp]], len],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_w1n_fmt_big_digits through rt_cstr_to_num (part 12 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_12() ->
    [
        [
            routine,
            "rt_w1n_fmt_big_digits",
            [[n, val], [nl, i64], [sign, i64], [work, ptr], [digits, ptr], [maxd, i64]],
            '->',
            [i64],
            [memcpy, work, ['i64->ptr', ['+', ['val->i64', n], 18]], [shl, nl, 2]],
            [
                'let',
                [
                    [cur_n, i64, nl],
                    [wp, i64, maxd],
                    [tbl, ptr, ['i64->ptr', ['+', ['val->i64', [data, "rt_d_digits100"]], 14]]],
                    [m1e9, i64, 4835703278458517],
                    [m25, i64, 2951479051793528259]
                ],
                [
                    while,
                    ['>', cur_n, 0],
                    [
                        'if',
                        ['!=', [loadx, i32, work, ['-', cur_n, 1], 4, 0], 0],
                        [break],
                        ['set!', cur_n, ['-', cur_n, 1]]
                    ]
                ],
                ['if', ['<=', cur_n, 0], [ret, -1]],
                [
                    while,
                    ['>', cur_n, 0],
                    [
                        'let',
                        [['rem', i64, 0], [di, i64, cur_n]],
                        [
                            while,
                            ['>', di, 0],
                            ['set!', di, ['-', di, 1]],
                            [
                                'let*',
                                [
                                    [cur, i64, ['or', [shl, 'rem', 32], [zext, i64, [loadx, i32, work, di, 4, 0]]]],
                                    [q, i64, [shr, [umulh, [shr, cur, 9], m1e9], 9]]
                                ],
                                ['set!', 'rem', ['-', cur, ['*', q, 1000000000]]],
                                [storex, i32, work, di, 4, 0, [trunc, i32, q]]
                            ]
                        ],
                        [
                            while,
                            ['>', cur_n, 0],
                            [
                                'if',
                                ['!=', [loadx, i32, work, ['-', cur_n, 1], 4, 0], 0],
                                [break],
                                ['set!', cur_n, ['-', cur_n, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['>', cur_n, 0],
                            [
                                'let',
                                [[k, i64, 0]],
                                ['if', ['<', wp, 9], [progn, ['call-void', "rt_prim_oob"], [ret, -1]]],
                                [
                                    while,
                                    ['<', k, 4],
                                    [
                                        'let*',
                                        [[q, i64, [shr, [umulh, [shr, 'rem', 2], m25], 2]], [r, i64, ['-', 'rem', ['*', q, 100]]]],
                                        ['set!', 'rem', q],
                                        ['set!', wp, ['-', wp, 2]],
                                        [store, i16, digits, wp, [loadx, i16, tbl, r, 2, 0]],
                                        ['set!', k, ['+', k, 1]]
                                    ]
                                ],
                                ['set!', wp, ['-', wp, 1]],
                                [store, i8, digits, wp, [trunc, i8, ['+', 'rem', 48]]]
                            ],
                            [
                                progn,
                                [
                                    while,
                                    ['u>=', 'rem', 100],
                                    ['if', ['<', wp, 2], [progn, ['call-void', "rt_prim_oob"], [ret, -1]]],
                                    [
                                        'let*',
                                        [[q, i64, [shr, [umulh, [shr, 'rem', 2], m25], 2]], [r, i64, ['-', 'rem', ['*', q, 100]]]],
                                        ['set!', 'rem', q],
                                        ['set!', wp, ['-', wp, 2]],
                                        [store, i16, digits, wp, [loadx, i16, tbl, r, 2, 0]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['u>=', 'rem', 10],
                                    [
                                        progn,
                                        ['if', ['<', wp, 2], [progn, ['call-void', "rt_prim_oob"], [ret, -1]]],
                                        ['set!', wp, ['-', wp, 2]],
                                        [store, i16, digits, wp, [loadx, i16, tbl, 'rem', 2, 0]]
                                    ],
                                    [
                                        'if',
                                        ['>', 'rem', 0],
                                        [
                                            progn,
                                            ['if', ['<=', wp, 0], [progn, ['call-void', "rt_prim_oob"], [ret, -1]]],
                                            ['set!', wp, ['-', wp, 1]],
                                            [store, i8, digits, wp, [trunc, i8, ['+', 'rem', 48]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['<', sign, 0],
                    [
                        progn,
                        ['if', ['<=', wp, 0], [progn, ['call-void', "rt_prim_oob"], [ret, -1]]],
                        ['set!', wp, ['-', wp, 1]],
                        [store, i8, digits, wp, [trunc, i8, 45]]
                    ]
                ],
                [ret, wp]
            ]
        ],
        [
            routine,
            "rt_cstr_to_num",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_s2n_ws_fuel", buf, n]],
            [
                'let',
                [[fast, i64, [call, "rt_w1n_parse_fixnum_fast", buf, n]]],
                ['if', ['==', ['and', fast, 7], 0], [ret, ['i64->val', fast]]],
                ['if', ['>', n, 67108864], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [i, i64, [shr, fast, 2]],
                        [neg, i64, ['and', [shr, fast, 1], 1]],
                        [
                            saw_sign,
                            i64,
                            [
                                'if',
                                ['!=', neg, 0],
                                1,
                                [
                                    'if',
                                    ['and', ['>', i, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', buf], ['-', i, 1]]], 43]],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [start, i64, ['-', i, saw_sign]],
                        [sublen, i64, ['-', n, start]],
                        [tmp, val, [call, "rt_str_alloc", sublen]]
                    ],
                    [
                        memcpy,
                        ['i64->ptr', ['+', ['-', ['val->i64', tmp], 2], 16]],
                        ['i64->ptr', ['+', buf, start]],
                        sublen
                    ],
                    [tailcall, "rt_b_string_to_number", tmp]
                ]
            ]
        ]
    ].

%% Wave 1 numeric routines rt_b_string_to_number (part 13 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_13() ->
    [[routine, "rt_b_string_to_number", [[s, val]], '->', [val], [attrs, noguard], ['let', [[ws, i64, ['val->i64', s]]], ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]], [
        'let*',
        [[os0, i64, ['-', ws, 2]], [slen, i64, [load, i64, ['i64->ptr', os0], 8]]],
        [
            'if',
            ['!=', ['tc-load', sandbox], 2],
            [
                progn,
                ['if', ['<=', slen, 0], [ret, ['i64->val', 0]]],
                [
                    'let*',
                    [
                        [sp0, ptr, ['i64->ptr', ['+', os0, 16]]],
                        [c0, i64, [zext, i64, [load, i8, sp0, 0]]],
                        [neg, i64, 0],
                        [i0, i64, 0]
                    ],
                    [
                        'if',
                        ['==', c0, 45],
                        [progn, ['if', ['==', slen, 1], [ret, ['i64->val', 0]]], ['set!', neg, 1], ['set!', i0, 1]]
                    ],
                    [
                        'if',
                        ['or', ['!=', neg, 0], ['u<=', ['-', c0, 48], 9]],
                        [
                            'let',
                            [[rem0, i64, ['-', slen, i0]]],
                            ['if', ['>', rem0, 67108864], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                            [
                                'let*',
                                [
                                    [n18, i64, [select, ['u<', rem0, 18], rem0, 18]],
                                    [lim, i64, ['+', i0, n18]],
                                    [p, i64, i0],
                                    [acc, i64, 0]
                                ],
                                [
                                    while,
                                    ['u<=', ['+', p, 8], lim],
                                    [
                                        'let',
                                        [[v0, i64, ['xor', [load, i64, sp0, p], 3472328296227680304]]],
                                        ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]],
                                        ['set!', v0, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                        ['set!', v0, ['and', [shr, ['*', v0, 6553601], 16], 281470681808895]],
                                        ['set!', acc, ['+', ['*', acc, 100000000], [shr, ['*', v0, 42949672960001], 32]]],
                                        ['set!', p, ['+', p, 8]]
                                    ]
                                ],
                                [
                                    while,
                                    ['u<', p, lim],
                                    [
                                        'let',
                                        [[d, i64, ['-', [zext, i64, [load, i8, sp0, p]], 48]]],
                                        ['if', ['u>', d, 9], [break]],
                                        ['set!', acc, ['+', ['*', acc, 10], d]],
                                        ['set!', p, ['+', p, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['u<=', rem0, 18], ['u<', p, lim], ['u>', ['-', [zext, i64, [load, i8, sp0, p]], 48], 9]],
                                    [ret, ['i64->val', [shl, [select, ['!=', neg, 0], ['-', 0, acc], acc], 3]]]
                                ],
                                [
                                    'let',
                                    [[e, i64, p]],
                                    [
                                        while,
                                        ['<=', ['+', e, 8], slen],
                                        [
                                            'let',
                                            [[v0, i64, ['xor', [load, i64, sp0, e], 3472328296227680304]]],
                                            ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]],
                                            ['set!', e, ['+', e, 8]]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['and', ['<', e, slen], ['u<=', ['-', [zext, i64, [load, i8, sp0, e]], 48], 9]],
                                        ['set!', e, ['+', e, 1]]
                                    ],
                                    [tailcall, "rt_w1n_s2n_big", s, i0, e, neg]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            ['call-void', "rt_w1n_s2n_ws_fuel", ['+', os0, 16], slen]
        ],
        [
            'let',
            [[fast, i64, [call, "rt_w1n_parse_fixnum_fast", ['+', os0, 16], slen]]],
            ['if', ['==', ['and', fast, 7], 0], [ret, ['i64->val', fast]]],
            [
                'let*',
                [[i, i64, [shr, fast, 2]], [neg, i64, ['and', [shr, fast, 1], 1]], ['rem', i64, ['-', slen, i]]],
                ['if', ['>', 'rem', 67108864], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'if',
                    ['and', ['>', 'rem', 18], ['!=', ['tc-load', sandbox], 2]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', os0, 16]]], [e, i64, i]],
                        [
                            while,
                            ['<=', ['+', e, 8], slen],
                            [
                                'let',
                                [[v0, i64, ['xor', [load, i64, sp, e], 3472328296227680304]]],
                                ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]],
                                ['set!', e, ['+', e, 8]]
                            ]
                        ],
                        [
                            while,
                            ['and', ['<', e, slen], ['u<=', ['-', [zext, i64, [load, i8, sp, e]], 48], 9]],
                            ['set!', e, ['+', e, 1]]
                        ],
                        ['if', ['>', ['-', e, i], 18], [tailcall, "rt_w1n_s2n_big", s, i, e, neg]]
                    ]
                ],
                [
                    'let',
                    [[acc, val, ['i64->val', 0]]],
                    [
                        while,
                        ['<', i, slen],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1n_sb_charge", 2]],
                        [
                            'let*',
                            [
                                [sp, ptr, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]]],
                                [start, i64, i],
                                ['end', i64, [select, ['<', ['-', slen, i], 18], slen, ['+', i, 18]]],
                                [chunk, i64, 0]
                            ],
                            [
                                while,
                                ['<=', ['+', i, 8], 'end'],
                                [
                                    'let',
                                    [[v0, i64, ['xor', [load, i64, sp, i], 3472328296227680304]]],
                                    ['if', ['!=', ['and', ['or', v0, ['+', v0, 434041037028460038]], -1085102592571150096], 0], [break]],
                                    [
                                        'let*',
                                        [
                                            [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                            [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]],
                                            [d8, i64, [shr, ['*', v2, 42949672960001], 32]]
                                        ],
                                        ['set!', chunk, ['+', ['*', chunk, 100000000], d8]],
                                        ['set!', i, ['+', i, 8]]
                                    ]
                                ]
                            ],
                            [
                                while,
                                ['<', i, 'end'],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                                    ['if', ['u>', d, 9], [break]],
                                    ['set!', chunk, ['+', ['*', chunk, 10], d]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ],
                            ['if', ['==', i, start], [break]],
                            [
                                'if',
                                ['==', ['val->i64', acc], 0],
                                ['set!', acc, ['i64->val', [shl, chunk, 3]]],
                                [
                                    'let*',
                                    [
                                        [k, i64, ['-', i, start]],
                                        [pow10, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ryu_pow10_u64"]]]],
                                        [power, i64, [loadx, i64, pow10, k, 8, 0]],
                                        [scaled, val, [call, "rt_mul2", acc, ['i64->val', [shl, power, 3]]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', chunk, 0],
                                        ['set!', acc, [call, "rt_add2", scaled, ['i64->val', [shl, chunk, 3]]]],
                                        ['set!', acc, scaled]
                                    ]
                                ]
                            ],
                            ['if', ['<', i, 'end'], [break]]
                        ]
                    ],
                    ['if', ['and', ['!=', neg, 0], ['!=', ['val->i64', acc], 0]], [tailcall, "rt_neg", acc], [ret, acc]]
                ]
            ]
        ]
    ]]]].

%% Wave 1 numeric routines rt_w1n_s2n_big through rt_b_int (part 14 of 14 of xa-air-rt-w1n-big-routines).
% local
xa_air_rt_w1n_big_part_14() ->
    [
        [
            routine,
            "rt_w1n_s2n_big",
            [[s, val], [i0_in, i64], [e, i64], [neg, i64]],
            '->',
            [val],
            [
                'let',
                [[sp0, ptr, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]]], [i0, i64, i0_in]],
                [
                    while,
                    ['and', ['<', i0, e], ['==', [zext, i64, [load, i8, sp0, i0]], 48]],
                    ['set!', i0, ['+', i0, 1]]
                ],
                ['if', ['>=', i0, e], [ret, ['i64->val', 0]]],
                [
                    'let',
                    [[d, i64, ['-', e, i0]]],
                    [
                        'if',
                        ['u<=', d, 20],
                        [
                            'let*',
                            [[n18, i64, [select, ['u<', d, 18], d, 18]], [lim, i64, ['+', i0, n18]], [p, i64, i0], [u, i64, 0]],
                            [
                                while,
                                ['<=', ['+', p, 8], lim],
                                [
                                    'let*',
                                    [
                                        [v0, i64, ['xor', [load, i64, sp0, p], 3472328296227680304]],
                                        [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                        [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]]
                                    ],
                                    ['set!', u, ['+', ['*', u, 100000000], [shr, ['*', v2, 42949672960001], 32]]],
                                    ['set!', p, ['+', p, 8]]
                                ]
                            ],
                            [
                                while,
                                ['<', p, lim],
                                ['set!', u, ['+', ['*', u, 10], ['-', [zext, i64, [load, i8, sp0, p]], 48]]],
                                ['set!', p, ['+', p, 1]]
                            ],
                            ['if', ['u<=', d, 18], [ret, ['i64->val', [shl, [select, ['!=', neg, 0], ['-', 0, u], u], 3]]]],
                            ['set!', u, ['+', ['*', u, 10], ['-', [zext, i64, [load, i8, sp0, p]], 48]]],
                            [
                                'let',
                                [[sign, i64, [select, ['!=', neg, 0], -1, 1]]],
                                ['if', ['==', d, 19], [tailcall, "rt_w1n_signed_u64", u, sign]],
                                [
                                    'let',
                                    [[d19, i64, ['-', [zext, i64, [load, i8, sp0, ['+', p, 1]]], 48]]],
                                    [
                                        'if',
                                        ['or', ['u<', u, 1844674407370955161], ['and', ['==', u, 1844674407370955161], ['u<=', d19, 5]]],
                                        [tailcall, "rt_w1n_signed_u64", ['+', ['*', u, 10], d19], sign]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [np, i64, ['+', [shr, ['*', d, 1701], 15], 3]],
                            [out, val, [call, "rt_alloc_big", [shl, np, 1], [select, ['!=', neg, 0], -1, 1]]],
                            [pow10, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_ryu_pow10_u64"]]]],
                            [cur_p, i64, 0],
                            [i, i64, i0],
                            [k, i64, ['-', d, ['*', 18, [udiv, ['-', d, 1], 18]]]]
                        ],
                        [
                            while,
                            ['<', i, e],
                            [
                                'let*',
                                [
                                    [sp, ptr, ['i64->ptr', ['+', ['-', ['val->i64', s], 2], 16]]],
                                    [lp, ptr, ['i64->ptr', ['+', ['val->i64', out], 18]]],
                                    [cend, i64, ['+', i, k]],
                                    [chunk, i64, 0]
                                ],
                                [
                                    while,
                                    ['<=', ['+', i, 8], cend],
                                    [
                                        'let*',
                                        [
                                            [v0, i64, ['xor', [load, i64, sp, i], 3472328296227680304]],
                                            [v1, i64, ['and', [shr, ['*', v0, 2561], 8], 71777214294589695]],
                                            [v2, i64, ['and', [shr, ['*', v1, 6553601], 16], 281470681808895]]
                                        ],
                                        ['set!', chunk, ['+', ['*', chunk, 100000000], [shr, ['*', v2, 42949672960001], 32]]],
                                        ['set!', i, ['+', i, 8]]
                                    ]
                                ],
                                [
                                    while,
                                    ['<', i, cend],
                                    ['set!', chunk, ['+', ['*', chunk, 10], ['-', [zext, i64, [load, i8, sp, i]], 48]]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [
                                    'let',
                                    [[m, i64, [loadx, i64, pow10, k, 8, 0]], [j, i64, 0], [carry, i64, chunk]],
                                    [
                                        while,
                                        ['u<', j, cur_p],
                                        [
                                            'let*',
                                            [
                                                [x, i64, [loadx, i64, lp, j, 8, 0]],
                                                [pl, i64, ['*', x, m]],
                                                [ph, i64, [umulh, x, m]],
                                                [true, i64, ['+', pl, carry]]
                                            ],
                                            [storex, i64, lp, j, 8, 0, true],
                                            ['set!', carry, ['+', ph, [select, ['u<', true, pl], 1, 0]]],
                                            ['set!', j, ['+', j, 1]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', carry, 0],
                                        [progn, [storex, i64, lp, cur_p, 8, 0, carry], ['set!', cur_p, ['+', cur_p, 1]]]
                                    ]
                                ],
                                ['set!', k, 18]
                            ]
                        ],
                        [tailcall, "rt_big_norm", out]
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
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', tg, 6]], [ret, x]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_to_number", x]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]]],
                        ['if', ['==', ['and', hdr, 248], 216], [tailcall, "rt_b_f64_to_int", x]]
                    ]
                ],
                ['call-void', "rt_err_expects", [data, "rt_d_ef_int"], w],
                [ret, [nil]]
            ]
        ]
    ].

%% Exported shard aggregator for the BigInt half of xa-air-rt-w1n-routines: error/allocation helpers, generic arithmetic,
%% comparisons, unchecked fixnum primitives and number/string conversions, in their canonical runtime order.
xa_air_rt_w1n_big_routines() ->
    _Th1 = xa_air_rt_w1n_big_part_14(),
    _Th2 = xa_append_fast(xa_air_rt_w1n_big_part_13(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_w1n_big_part_12(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_w1n_big_part_11(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_w1n_big_part_10(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_w1n_big_part_9(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_w1n_big_part_8(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_w1n_big_part_7(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_w1n_big_part_6(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_w1n_big_part_5(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_w1n_big_part_4(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_w1n_big_part_3(), _Th11),
    _Th13 = xa_append_fast(xa_air_rt_w1n_big_part_2(), _Th12),
    xa_append_fast(xa_air_rt_w1n_big_part_1(), _Th13).

