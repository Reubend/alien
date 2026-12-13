% [Alien pure view (erlang) | 33 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_poly_routines/0, xa_air_rt_w1d_beam_sort/0, xa_air_rt_w1d_beam_pub/0, xa_air_rt_w1d_beam_step/0]).

%% Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_01() ->
    [
        [
            routine,
            "rt_w1d_eq_bytes",
            [[b1, i64], [b2, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', b1, b2], [ret, 1]],
            [
                'if',
                ['and', ['>', n, 64], ['==', ['tc-load', sandbox], 2]],
                [tailcall, "rt_w1d_eq_bytes_sb", b1, b2, n]
            ],
            [tailcall, "rt_w1d_eq_bytes_raw", b1, n, b2, n]
        ],
        [
            routine,
            "rt_w1d_eq_rec_top",
            [[a, val], [b, val], ['rem', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s0, i64, ['tc-load', 'stack-limit']], [slim, i64, 0]],
                [
                    'if',
                    ['!=', s0, 0],
                    [
                        'let',
                        [[act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                        [
                            'if',
                            ['==', act, 0],
                            ['set!', slim, s0],
                            [
                                'let',
                                [[sb, i64, [load, i64, ['i64->ptr', act], 40]]],
                                ['set!', slim, ['if', ['!=', sb, 0], ['+', sb, 20480], s0]]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_eq_rec", a, b, 'rem', slim]
            ]
        ],
        [
            routine,
            "rt_w1d_eq_cross_struct",
            [[rs, val], [bv, val], [is_i64, i64], [nrem, i64], [slim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [rp_i, i64, ['-', ['val->i64', rs], 5]],
                    [bp_i, i64, ['-', ['val->i64', bv], 5]],
                    [hdr, i64, [load, i64, ['i64->ptr', rp_i], 0]],
                    [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                    [bn, i64, [load, i64, ['i64->ptr', bp_i], 8]]
                ],
                ['if', ['!=', n, bn], [ret, 0]],
                ['if', ['<=', n, 0], [ret, 1]],
                [
                    'if',
                    ['or', ['<', nrem, 0], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]],
                    ['if', ['!=', ['and', nrem, 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
                [
                    'let*',
                    [
                        [s0, val, [load, val, ['i64->ptr', rp_i], 8]],
                        [v0, val, [loadx, val, ['i64->ptr', bp_i], 0, 8, 16]],
                        [r, i64, [call, "rt_w1d_eq_rec", s0, v0, nrem, slim]]
                    ],
                    ['if', ['!=', r, 1], [ret, r]]
                ],
                [
                    'let',
                    [[i, i64, 1]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [rp_c, i64, ['-', ['val->i64', rs], 5]],
                                [bp_c, i64, ['-', ['val->i64', bv], 5]],
                                [vel, val, [loadx, val, ['i64->ptr', bp_c], i, 8, 16]]
                            ],
                            [
                                'if',
                                ['!=', is_i64, 0],
                                [
                                    'let',
                                    [[rw, i64, [loadx, i64, ['i64->ptr', rp_c], i, 8, 8]], [vw, i64, ['val->i64', vel]]],
                                    [
                                        'if',
                                        ['==', ['and', vw, 7], 0],
                                        ['if', ['!=', rw, [sar, vw, 3]], [ret, 0]],
                                        [
                                            'if',
                                            ['==', ['and', vw, 7], 6],
                                            [
                                                'let*',
                                                [
                                                    [qp, ptr, ['i64->ptr', ['-', vw, 6]]],
                                                    [sn, i64, [load, i64, qp, 8]],
                                                    [nl, i64, [load, i64, qp, 16]]
                                                ],
                                                ['if', ['u>', nl, 2], [ret, 0]],
                                                [
                                                    'let',
                                                    [[mg, i64, ['if', ['>', nl, 0], [zext, i64, [load, i32, qp, 24]], 0]]],
                                                    ['if', ['>', nl, 1], ['set!', mg, ['or', mg, [shl, [zext, i64, [load, i32, qp, 28]], 32]]]],
                                                    [
                                                        'if',
                                                        ['>=', sn, 0],
                                                        ['if', ['or', ['<', mg, 0], ['!=', rw, mg]], [ret, 0]],
                                                        ['if', ['or', ['u>', mg, -9223372036854775808], ['!=', rw, ['-', 0, mg]]], [ret, 0]]
                                                    ]
                                                ]
                                            ],
                                            [ret, 0]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[rf, f64, [loadx, f64, ['i64->ptr', rp_c], i, 8, 8]], [vw, i64, ['val->i64', vel]]],
                                    ['if', ['!=', ['and', vw, 7], 5], [ret, 0]],
                                    [
                                        'let',
                                        [[vp, ptr, ['i64->ptr', ['-', vw, 5]]]],
                                        ['if', ['!=', ['and', [load, i64, vp, 0], 248], 216], [ret, 0]],
                                        ['if', ['not', ['f==', rf, [load, f64, vp, 8]]], [ret, 0]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_eq_ieee_obj",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                [ret, ['if', ['or', ['==', sub, 216], ['==', sub, 56], ['==', sub, 88], ['==', sub, 120]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_eq_self_kind",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [ret, 2]],
                ['if', ['!=', tg, 5], [ret, 0]],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                    ['if', ['or', ['==', sub, 104], ['==', sub, 168]], [ret, 2]],
                    [tailcall, "rt_w1d_eq_ieee_obj", w]
                ]
            ]
        ]
    ].

%% Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_02() ->
    [
        [
            routine,
            "rt_w1d_key_eq_rem",
            [[a, val], [b, val], ['rem', i64], [slim_in, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [ta, i64, ['and', wa, 7]]],
                [
                    'if',
                    ['==', wa, wb],
                    [
                        progn,
                        ['if', ['and', ['!=', ta, 1], ['!=', ta, 5]], [ret, 1]],
                        [
                            'if',
                            ['==', ta, 5],
                            [
                                'let',
                                [[sub, i64, ['and', [load, i64, ['i64->ptr', wa], -5], 248]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', sub, 216],
                                        ['!=', sub, 104],
                                        ['!=', sub, 168],
                                        ['!=', sub, 56],
                                        ['!=', sub, 88],
                                        ['!=', sub, 120]
                                    ],
                                    [ret, 1]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', slim_in, 0],
                            [tailcall, "rt_w1d_eq_rec_top", a, b, 'rem'],
                            [tailcall, "rt_w1d_eq_rec", a, b, 'rem', slim_in]
                        ]
                    ]
                ],
                ['if', ['!=', ta, ['and', wb, 7]], [ret, 0]],
                [
                    'if',
                    ['==', ta, 2],
                    [
                        'if',
                        ['!=', ['tc-load', sandbox], 2],
                        [
                            'let',
                            [[la, i64, [load, i64, ['i64->ptr', wa], 6]]],
                            ['if', ['!=', la, [load, i64, ['i64->ptr', wb], 6]], [ret, 0]],
                            [
                                'if',
                                ['u<=', la, 16],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>=', la, 8],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]],
                                                    ['==', [load, i64, ['i64->ptr', ['+', wa, la]], 6], [load, i64, ['i64->ptr', ['+', wb, la]], 6]]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', la, 4],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    [
                                                        '==',
                                                        [zext, i64, [load, i32, ['i64->ptr', wa], 14]],
                                                        [zext, i64, [load, i32, ['i64->ptr', wb], 14]]
                                                    ],
                                                    [
                                                        '==',
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', wa, la]], 10]],
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', wb, la]], 10]]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_eq_bytes_raw", ['+', wa, 14], la, ['+', wb, 14], la]
                        ]
                    ]
                ],
                ['if', ['and', ['!=', ta, 1], ['!=', ta, 5], ['!=', ta, 6], ['!=', ta, 2]], [ret, 0]],
                [
                    'if',
                    ['<', slim_in, 0],
                    [tailcall, "rt_w1d_eq_rec_top", a, b, 'rem'],
                    [tailcall, "rt_w1d_eq_rec", a, b, 'rem', slim_in]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_key_eq",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [ta, i64, ['and', wa, 7]]],
                [
                    'if',
                    ['==', wa, wb],
                    [
                        progn,
                        ['if', ['and', ['!=', ta, 1], ['!=', ta, 5]], [ret, 1]],
                        [
                            'if',
                            ['==', ta, 5],
                            [
                                'let',
                                [[sub, i64, ['and', [load, i64, ['i64->ptr', wa], -5], 248]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', sub, 216],
                                        ['!=', sub, 104],
                                        ['!=', sub, 168],
                                        ['!=', sub, 56],
                                        ['!=', sub, 88],
                                        ['!=', sub, 120]
                                    ],
                                    [ret, 1]
                                ]
                            ]
                        ],
                        [tailcall, "rt_equal_bool", a, b]
                    ]
                ],
                ['if', ['!=', ta, ['and', wb, 7]], [ret, 0]],
                [
                    'if',
                    ['==', ta, 2],
                    [
                        'if',
                        ['!=', ['tc-load', sandbox], 2],
                        [
                            'let',
                            [[la, i64, [load, i64, ['i64->ptr', wa], 6]]],
                            ['if', ['!=', la, [load, i64, ['i64->ptr', wb], 6]], [ret, 0]],
                            [
                                'if',
                                ['u<=', la, 16],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>=', la, 8],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]],
                                                    ['==', [load, i64, ['i64->ptr', ['+', wa, la]], 6], [load, i64, ['i64->ptr', ['+', wb, la]], 6]]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', la, 4],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    [
                                                        '==',
                                                        [zext, i64, [load, i32, ['i64->ptr', wa], 14]],
                                                        [zext, i64, [load, i32, ['i64->ptr', wb], 14]]
                                                    ],
                                                    [
                                                        '==',
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', wa, la]], 10]],
                                                        [zext, i64, [load, i32, ['i64->ptr', ['+', wb, la]], 10]]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_eq_bytes_raw", ['+', wa, 14], la, ['+', wb, 14], la]
                        ]
                    ]
                ],
                ['if', ['and', ['!=', ta, 1], ['!=', ta, 5], ['!=', ta, 6], ['!=', ta, 2]], [ret, 0]],
                [tailcall, "rt_equal_bool", a, b]
            ]
        ],
        [
            routine,
            "rt_w1d_nan_cand",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [ret, 1]],
                ['if', ['!=', tg, 5], [ret, 0]],
                [
                    'let*',
                    [[op, ptr, ['i64->ptr', ['-', w, 5]]], [sub, i64, ['and', [load, i64, op, 0], 248]]],
                    [
                        'if',
                        ['==', sub, 216],
                        ['let', [[fv, f64, [load, f64, op, 8]]], [ret, ['if', ['f-ord', fv, fv], 0, 2]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['==', sub, 56],
                            ['==', sub, 88],
                            ['==', sub, 104],
                            ['==', sub, 120],
                            ['==', sub, 168],
                            ['==', sub, 232]
                        ],
                        [ret, 1]
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sb_try_charge",
            [[tc, i64], [cost, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]]],
                    ['if', ['<', cur, cost], [progn, [store, i64, ['i64->ptr', ['+', tc, 328]], 0, -1], [ret, 0]]],
                    [store, i64, ['i64->ptr', ['+', tc, 328]], 0, ['-', cur, cost]]
                ]
            ],
            [ret, 1]
        ],
        [
            routine,
            "rt_w1d_has_nan_mmap",
            [[tc, i64], [nbytes, i64], [other_bytes, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[sb, i64, [load, i64, ['i64->ptr', ['+', tc, 320]], 0]]],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [total, i64, ['+', nbytes, other_bytes]],
                            [cur_hp, i64, ['hp-get']],
                            [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]],
                            [used, i64, ['if', ['u>', cur_hp, sbhp], ['-', cur_hp, sbhp], 0]],
                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                        ],
                        [
                            'if',
                            ['or', ['u>', total, 67108864], ['u>', used, mlft], ['u>', total, ['-', mlft, used]]],
                            [ret, 0, 3]
                        ]
                    ]
                ],
                [
                    'let',
                    [[m, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0, ['if', ['==', sb, 2], 3, 4]]],
                    [ret, m, 0]
                ]
            ]
        ]
    ].

%% Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_03() ->
    [
        [
            routine,
            "rt_w1d_has_nan_v_grow",
            [[tc, i64], [v_ptr, i64], [v_cap, i64], [other_bytes, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'if',
                ['u>=', v_cap, 67108864],
                [ret, 0, ['if', ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2], 3, 4]]
            ],
            [
                'let*',
                [
                    [ncap, i64, ['if', ['==', v_cap, 64], 512, [shl, v_cap, 1]]],
                    [nbytes, i64, [shl, ncap, 3]],
                    [old_b, i64, ['if', ['==', v_cap, 64], 0, [shl, v_cap, 3]]]
                ],
                [
                    'let-mv',
                    [[nv, i64], [err, i64]],
                    [call, "rt_w1d_has_nan_mmap", tc, nbytes, ['+', other_bytes, old_b]],
                    ['if', ['!=', err, 0], [ret, 0, err]],
                    [
                        'let',
                        [[nmask, i64, ['-', ncap, 1]], [ri, i64, 0]],
                        [
                            while,
                            ['<', ri, v_cap],
                            [
                                'let',
                                [[ek, i64, [loadx, i64, ['i64->ptr', v_ptr], ri, 8, 0]]],
                                [
                                    'if',
                                    ['!=', ek, 0],
                                    [
                                        'let*',
                                        [
                                            [rk, i64, [shr, ek, 3]],
                                            [rj, i64, ['and', ['*', ['xor', rk, [shr, rk, 30]], -7046029254386353131], nmask]]
                                        ],
                                        [
                                            while,
                                            ['!=', [loadx, i64, ['i64->ptr', nv], rj, 8, 0], 0],
                                            ['set!', rj, ['and', ['+', rj, 1], nmask]]
                                        ],
                                        [storex, i64, ['i64->ptr', nv], rj, 8, 0, ek]
                                    ]
                                ]
                            ],
                            ['set!', ri, ['+', ri, 1]]
                        ]
                    ],
                    ['if', ['!=', v_cap, 64], ['sys-void', munmap, v_ptr, [shl, v_cap, 3]]],
                    [ret, nv, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_has_nan_s_grow",
            [[tc, i64], [s_ptr, i64], [s_cap, i64], [s_len, i64], [other_bytes, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'if',
                ['u>=', s_cap, 67108864],
                [ret, 0, ['if', ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2], 3, 4]]
            ],
            [
                'let*',
                [
                    [ncap, i64, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]],
                    [nbytes, i64, [shl, ncap, 3]],
                    [old_b, i64, ['if', ['==', s_cap, 64], 0, [shl, s_cap, 3]]]
                ],
                [
                    'let-mv',
                    [[ns, i64], [err, i64]],
                    [call, "rt_w1d_has_nan_mmap", tc, nbytes, ['+', other_bytes, old_b]],
                    ['if', ['!=', err, 0], [ret, 0, err]],
                    [memcpy, ['i64->ptr', ns], ['i64->ptr', s_ptr], [shl, s_len, 3]],
                    ['if', ['!=', s_cap, 64], ['sys-void', munmap, s_ptr, [shl, s_cap, 3]]],
                    [ret, ns, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_has_nan_eq",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['if', ['==', [call, "rt_w1d_has_nan", w], 0], 1, 0]]
        ],
        [
            routine,
            "rt_w1d_eq_self_fast",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_has_nan_eq", w]],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let*',
                        [[op, ptr, ['i64->ptr', ['-', w, 5]]], [sub, i64, ['and', [load, i64, op, 0], 248]]],
                        [
                            'if',
                            ['==', sub, 216],
                            ['let', [[fv, f64, [load, f64, op, 8]]], [ret, ['if', ['f-ord', fv, fv], 1, 0]]]
                        ],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [[n, i64, [load, i64, op, 8]]],
                                ['if', ['==', n, 0], [ret, 1]],
                                ['if', ['u>', n, 16], [tailcall, "rt_w1d_has_nan_eq", w]],
                                [
                                    'let',
                                    [[k, i64, 0]],
                                    [
                                        while,
                                        ['<', k, n],
                                        [
                                            'let*',
                                            [[el, i64, [loadx, i64, op, k, 8, 16]], [et, i64, ['and', el, 7]]],
                                            ['if', ['==', et, 1], [tailcall, "rt_w1d_has_nan_eq", w]],
                                            [
                                                'if',
                                                ['==', et, 5],
                                                [
                                                    'let*',
                                                    [[ep, ptr, ['i64->ptr', ['-', el, 5]]], [esub, i64, ['and', [load, i64, ep, 0], 248]]],
                                                    [
                                                        'if',
                                                        ['==', esub, 216],
                                                        ['let', [[fv, f64, [load, f64, ep, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                                        [
                                                            'if',
                                                            [
                                                                'or',
                                                                ['==', esub, 56],
                                                                ['==', esub, 88],
                                                                ['==', esub, 104],
                                                                ['==', esub, 120],
                                                                ['==', esub, 168],
                                                                ['==', esub, 232]
                                                            ],
                                                            [tailcall, "rt_w1d_has_nan_eq", w]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    [ret, 1]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 168],
                            [
                                'if',
                                ['==', [load, i64, op, 8], 0],
                                [ret, 1],
                                [
                                    'let',
                                    [[r, i64, [call, "rt_w1d_hnode_no_nan", [load, val, op, 16]]]],
                                    ['if', ['!=', r, 2], [ret, r]],
                                    [tailcall, "rt_w1d_has_nan_eq", w]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 56], ['==', sub, 88], ['==', sub, 120], ['==', sub, 232]],
                            [tailcall, "rt_w1d_has_nan_eq", w]
                        ],
                        [ret, 1]
                    ]
                ],
                [
                    'let',
                    [[cur, i64, w], ['rem', i64, 16]],
                    [
                        while,
                        ['>', 'rem', 0],
                        [
                            'let*',
                            [[pp, ptr, ['i64->ptr', ['-', cur, 1]]], [hd, i64, [load, i64, pp, 8]], [ht, i64, ['and', hd, 7]]],
                            ['if', ['==', ht, 1], [tailcall, "rt_w1d_has_nan_eq", w]],
                            [
                                'if',
                                ['==', ht, 5],
                                [
                                    'let*',
                                    [[hp, ptr, ['i64->ptr', ['-', hd, 5]]], [hsub, i64, ['and', [load, i64, hp, 0], 248]]],
                                    [
                                        'if',
                                        ['==', hsub, 216],
                                        ['let', [[fv, f64, [load, f64, hp, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['==', hsub, 56],
                                                ['==', hsub, 88],
                                                ['==', hsub, 104],
                                                ['==', hsub, 120],
                                                ['==', hsub, 168],
                                                ['==', hsub, 232]
                                            ],
                                            [tailcall, "rt_w1d_has_nan_eq", w]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [[tl, i64, [load, i64, pp, 16]], [tt, i64, ['and', tl, 7]]],
                                [
                                    'if',
                                    ['==', tt, 1],
                                    [progn, ['set!', cur, tl], ['set!', 'rem', ['-', 'rem', 1]]],
                                    [
                                        progn,
                                        ['if', ['!=', tt, 5], [ret, 1]],
                                        [
                                            'let*',
                                            [[tp, ptr, ['i64->ptr', ['-', tl, 5]]], [tsub, i64, ['and', [load, i64, tp, 0], 248]]],
                                            [
                                                'if',
                                                ['==', tsub, 216],
                                                ['let', [[fv, f64, [load, f64, tp, 8]]], [ret, ['if', ['f-ord', fv, fv], 1, 0]]]
                                            ],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['==', tsub, 56],
                                                    ['==', tsub, 88],
                                                    ['==', tsub, 104],
                                                    ['==', tsub, 120],
                                                    ['==', tsub, 168],
                                                    ['==', tsub, 232]
                                                ],
                                                [tailcall, "rt_w1d_has_nan_eq", w]
                                            ],
                                            [ret, 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [tailcall, "rt_w1d_has_nan_eq", w]
                ]
            ]
        ]
    ].

%% Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
% local
xa_air_rt_w1d_has_nan_piece_1() ->
    [
        'let*',
        [
            [v_ptr, i64, ['ptr->i64', [alloca, 512]]],
            [s_ptr, i64, ['ptr->i64', [alloca, 512]]],
            [v_cap, i64, 64],
            [v_len, i64, 0],
            [s_cap, i64, 64],
            [s_len, i64, 0],
            [cur, i64, root_w],
            [res, i64, 0],
            [zi, i64, 0]
        ],
        [
            impl,
            [
                'x86-64',
                [
                    'let',
                    [[vz, [vec, i8, 16], [vbcast, [vec, i8, 16], 0]]],
                    [
                        while,
                        ['<', zi, 512],
                        [vstore, [vec, i8, 16], ['i64->ptr', v_ptr], zi, vz],
                        [vstore, [vec, i8, 16], ['i64->ptr', v_ptr], ['+', zi, 16], vz],
                        ['set!', zi, ['+', zi, 32]]
                    ]
                ]
            ],
            [
                aarch64,
                [
                    'let',
                    [[vz, [vec, i8, 16], [vbcast, [vec, i8, 16], 0]]],
                    [
                        while,
                        ['<', zi, 512],
                        [vstore, [vec, i8, 16], ['i64->ptr', v_ptr], zi, vz],
                        [vstore, [vec, i8, 16], ['i64->ptr', v_ptr], ['+', zi, 16], vz],
                        ['set!', zi, ['+', zi, 32]]
                    ]
                ]
            ],
            [
                portable,
                [while, ['<', zi, 64], [storex, i64, ['i64->ptr', v_ptr], zi, 8, 0, 0], ['set!', zi, ['+', zi, 1]]]
            ]
        ]
    ].

%% Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
% local
xa_air_rt_w1d_has_nan_piece_2() ->
    [
        while,
        ['==', 1, 1],
        [
            'if',
            ['==', cur, 0],
            [
                progn,
                ['if', ['==', s_len, 0], [break]],
                ['set!', s_len, ['-', s_len, 1]],
                ['set!', cur, [loadx, i64, ['i64->ptr', s_ptr], s_len, 8, 0]]
            ]
        ],
        [
            'if',
            ['!=', is_sb, 0],
            ['if', ['==', [call, "rt_w1d_sb_try_charge", tc, 1], 0], [progn, ['set!', res, 2], [break]]]
        ],
        [
            'let*',
            [
                [mask, i64, ['-', v_cap, 1]],
                [hk, i64, [shr, cur, 3]],
                [idx, i64, ['and', ['*', ['xor', hk, [shr, hk, 30]], -7046029254386353131], mask]],
                [seen, i64, 0]
            ],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[ek, i64, [loadx, i64, ['i64->ptr', v_ptr], idx, 8, 0]]],
                    ['if', ['==', ek, cur], [progn, ['set!', seen, 1], [break]]],
                    ['if', ['==', ek, 0], [break]],
                    ['set!', idx, ['and', ['+', idx, 1], mask]]
                ]
            ],
            ['if', ['!=', seen, 0], [progn, ['set!', cur, 0], [continue]]],
            [
                'if',
                ['>=', [shl, v_len, 1], v_cap],
                [
                    'let',
                    [[other_b, i64, ['if', ['==', s_cap, 64], 0, [shl, s_cap, 3]]]],
                    [
                        'let-mv',
                        [[nv, i64], [err, i64]],
                        [call, "rt_w1d_has_nan_v_grow", tc, v_ptr, v_cap, other_b],
                        ['if', ['!=', err, 0], [progn, ['set!', res, err], [break]]],
                        ['set!', v_ptr, nv],
                        ['set!', v_cap, ['if', ['==', v_cap, 64], 512, [shl, v_cap, 1]]],
                        [
                            'let',
                            [[nmask, i64, ['-', v_cap, 1]]],
                            ['set!', idx, ['and', ['*', ['xor', hk, [shr, hk, 30]], -7046029254386353131], nmask]],
                            [
                                while,
                                ['!=', [loadx, i64, ['i64->ptr', v_ptr], idx, 8, 0], 0],
                                ['set!', idx, ['and', ['+', idx, 1], nmask]]
                            ]
                        ]
                    ]
                ]
            ],
            [storex, i64, ['i64->ptr', v_ptr], idx, 8, 0, cur],
            ['set!', v_len, ['+', v_len, 1]]
        ]
    ].

%% Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
% local
xa_air_rt_w1d_has_nan_piece_3() ->
    [
        [
            'let',
            [[tg, i64, ['and', cur, 7]]],
            [
                'if',
                ['==', tg, 1],
                [
                    'let*',
                    [
                        [op, ptr, ['i64->ptr', ['-', cur, 1]]],
                        [hd, i64, [load, i64, op, 8]],
                        [tl, i64, [load, i64, op, 16]],
                        [ht, i64, ['and', hd, 7]]
                    ],
                    [
                        'if',
                        ['or', ['==', ht, 1], ['==', ht, 5]],
                        [
                            'let',
                            [[hc, i64, ['if', ['==', ht, 1], 1, [call, "rt_w1d_nan_cand", hd]]]],
                            ['if', ['==', hc, 2], [progn, ['set!', res, 1], [break]]],
                            [
                                'if',
                                ['==', hc, 1],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>=', s_len, s_cap],
                                        [
                                            'let',
                                            [[other_b, i64, ['if', ['==', v_cap, 64], 0, [shl, v_cap, 3]]]],
                                            [
                                                'let-mv',
                                                [[ns, i64], [err, i64]],
                                                [call, "rt_w1d_has_nan_s_grow", tc, s_ptr, s_cap, s_len, other_b],
                                                ['if', ['!=', err, 0], [progn, ['set!', res, err], [break]]],
                                                ['set!', s_ptr, ns],
                                                ['set!', s_cap, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]]
                                            ]
                                        ]
                                    ],
                                    [storex, i64, ['i64->ptr', s_ptr], s_len, 8, 0, hd],
                                    ['set!', s_len, ['+', s_len, 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[tt, i64, ['and', tl, 7]]],
                        ['if', ['==', tt, 1], [progn, ['set!', cur, tl], [continue]]],
                        [
                            'if',
                            ['==', tt, 5],
                            [
                                'let',
                                [[tc_c, i64, [call, "rt_w1d_nan_cand", tl]]],
                                ['if', ['==', tc_c, 2], [progn, ['set!', res, 1], [break]]],
                                ['if', ['==', tc_c, 1], [progn, ['set!', cur, tl], [continue]]]
                            ]
                        ]
                    ],
                    ['set!', cur, 0],
                    [continue]
                ]
            ],
            [
                'if',
                ['==', tg, 5],
                [
                    'let*',
                    [
                        [op, ptr, ['i64->ptr', ['-', cur, 5]]],
                        [hdr, i64, [load, i64, op, 0]],
                        [sub, i64, ['and', hdr, 248]]
                    ],
                    [
                        'if',
                        ['==', sub, 216],
                        [
                            'let',
                            [[fv, f64, [load, f64, op, 8]]],
                            ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]],
                            ['set!', cur, 0],
                            [continue]
                        ]
                    ],
                    [
                        'if',
                        ['==', sub, 56],
                        [
                            'let',
                            [[n, i64, [load, i64, op, 8]]],
                            [
                                'if',
                                ['!=', is_sb, 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1d_sb_try_charge", tc, ['+', [shr, n, 3], 1]], 0],
                                    [progn, ['set!', res, 2], [break]]
                                ]
                            ],
                            [
                                'let',
                                [[k, i64, 0]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        'let',
                                        [[fv, f64, [loadx, f64, op, k, 8, 16]]],
                                        ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            ['if', ['!=', res, 0], [break]],
                            ['set!', cur, 0],
                            [continue]
                        ]
                    ],
                    [
                        'if',
                        ['==', sub, 88],
                        [
                            'let',
                            [[n, i64, [load, i64, op, 8]]],
                            [
                                'if',
                                ['!=', is_sb, 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1d_sb_try_charge", tc, ['+', [shr, n, 3], 1]], 0],
                                    [progn, ['set!', res, 2], [break]]
                                ]
                            ],
                            [
                                'let',
                                [[k, i64, 0]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        'let',
                                        [[fv, f64, ['f32->f64', [loadx, f32, op, k, 4, 16]]]],
                                        ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            ['if', ['!=', res, 0], [break]],
                            ['set!', cur, 0],
                            [continue]
                        ]
                    ],
                    [
                        'if',
                        ['==', sub, 120],
                        [
                            'let',
                            [[n, i64, [shr, ['-', [shr, hdr, 8], 16], 3]]],
                            [
                                'if',
                                ['!=', is_sb, 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1d_sb_try_charge", tc, ['+', [shr, n, 3], 1]], 0],
                                    [progn, ['set!', res, 2], [break]]
                                ]
                            ],
                            [
                                'let*',
                                [[s0, i64, [load, i64, op, 8]], [sc, i64, [call, "rt_w1d_nan_cand", s0]]],
                                ['if', ['==', sc, 2], [progn, ['set!', res, 1], [break]]],
                                [
                                    'if',
                                    ['==', sc, 1],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['>=', s_len, s_cap],
                                            [
                                                'let',
                                                [[other_b, i64, ['if', ['==', v_cap, 64], 0, [shl, v_cap, 3]]]],
                                                [
                                                    'let-mv',
                                                    [[ns, i64], [err, i64]],
                                                    [call, "rt_w1d_has_nan_s_grow", tc, s_ptr, s_cap, s_len, other_b],
                                                    ['if', ['!=', err, 0], [progn, ['set!', res, err], [break]]],
                                                    ['set!', s_ptr, ns],
                                                    ['set!', s_cap, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]]
                                                ]
                                            ]
                                        ],
                                        [storex, i64, ['i64->ptr', s_ptr], s_len, 8, 0, s0],
                                        ['set!', s_len, ['+', s_len, 1]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[k, i64, 0]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        'let',
                                        [[fv, f64, [loadx, f64, op, k, 8, 16]]],
                                        ['if', ['not', ['f-ord', fv, fv]], [progn, ['set!', res, 1], [break]]]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            ['if', ['!=', res, 0], [break]],
                            ['set!', cur, 0],
                            [continue]
                        ]
                    ],
                    [
                        'if',
                        ['==', sub, 168],
                        [
                            'let',
                            [[cnt, i64, [load, i64, op, 8]]],
                            ['if', ['<=', cnt, 0], [progn, ['set!', cur, 0], [continue]]],
                            [
                                'let',
                                [[rh, i64, [load, i64, op, 16]]],
                                ['if', ['==', rh, 7], [progn, ['set!', cur, 0], [continue]]],
                                ['set!', cur, rh],
                                [continue]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['or', ['==', sub, 104], ['==', sub, 232]],
                        [
                            'let',
                            [[n, i64, ['if', ['==', sub, 104], [load, i64, op, 8], [shr, ['-', [shr, hdr, 8], 16], 3]]]],
                            [
                                'if',
                                ['!=', is_sb, 0],
                                [
                                    'if',
                                    ['==', [call, "rt_w1d_sb_try_charge", tc, ['+', n, 1]], 0],
                                    [progn, ['set!', res, 2], [break]]
                                ]
                            ],
                            [
                                'let',
                                [[k, i64, 0]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        'let*',
                                        [[el, i64, [loadx, i64, op, k, 8, 16]], [et, i64, ['and', el, 7]]],
                                        [
                                            'if',
                                            ['or', ['==', et, 1], ['==', et, 5]],
                                            [
                                                'let',
                                                [[ec, i64, ['if', ['==', et, 1], 1, [call, "rt_w1d_nan_cand", el]]]],
                                                ['if', ['==', ec, 2], [progn, ['set!', res, 1], [break]]],
                                                [
                                                    'if',
                                                    ['==', ec, 1],
                                                    [
                                                        progn,
                                                        [
                                                            'if',
                                                            ['>=', s_len, s_cap],
                                                            [
                                                                'let',
                                                                [[other_b, i64, ['if', ['==', v_cap, 64], 0, [shl, v_cap, 3]]]],
                                                                [
                                                                    'let-mv',
                                                                    [[ns, i64], [err, i64]],
                                                                    [call, "rt_w1d_has_nan_s_grow", tc, s_ptr, s_cap, s_len, other_b],
                                                                    ['if', ['!=', err, 0], [progn, ['set!', res, err], [break]]],
                                                                    ['set!', s_ptr, ns],
                                                                    ['set!', s_cap, ['if', ['==', s_cap, 64], 512, [shl, s_cap, 1]]]
                                                                ]
                                                            ]
                                                        ],
                                                        [storex, i64, ['i64->ptr', s_ptr], s_len, 8, 0, el],
                                                        ['set!', s_len, ['+', s_len, 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            ['if', ['!=', res, 0], [break]],
                            ['set!', cur, 0],
                            [continue]
                        ]
                    ]
                ]
            ],
            ['set!', cur, 0]
        ]
    ].

%% Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
%% pieces so no helper exceeds the function size cap; the result is `equal` to the original.
% local
xa_air_rt_w1d_has_nan_form() ->
    xa_air_rt_w1d_concat(
        [
            [routine, "rt_w1d_has_nan", [[root_w, i64]], '->', [i64], [attrs, noguard]],
            [
                xa_air_rt_w1d_concat(
                    [
                        [
                            'let*',
                            [
                                [tc, i64, ['tc-load', base]],
                                [slim, i64, [load, i64, ['i64->ptr', ['+', tc, 504]], 0]],
                                [is_sb, i64, ['if', ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2], 1, 0]]
                            ],
                            [
                                'if',
                                ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]],
                                [progn, ['call-void', "rt_sb_stack_err"], [ret, 0]]
                            ]
                        ],
                        [
                            xa_air_rt_w1d_concat(
                                [
                                    xa_air_rt_w1d_has_nan_piece_1(),
                                    [xa_air_rt_w1d_concat([xa_air_rt_w1d_has_nan_piece_2(), xa_air_rt_w1d_has_nan_piece_3()])],
                                    [
                                        ['if', ['!=', v_cap, 64], ['sys-void', munmap, v_ptr, [shl, v_cap, 3]]],
                                        ['if', ['!=', s_cap, 64], ['sys-void', munmap, s_ptr, [shl, s_cap, 3]]],
                                        ['if', ['==', res, 2], [progn, ['call-void', "rt_sandbox_fuel_err"], [ret, 0]]],
                                        ['if', ['==', res, 3], [progn, ['call-void', "rt_sandbox_mem_err"], [ret, 0]]],
                                        ['if', ['==', res, 4], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
                                        [ret, res]
                                    ]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    ).

%% Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
% local
xa_air_rt_w1d_eq_rec_piece_1() ->
    [
        while,
        ['==', 1, 1],
        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
        [
            'if',
            ['and', ['==', ta, 1], ['or', ['<', 'rem', 2], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]]],
            ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
        ],
        [
            'if',
            ['==', ta, 1],
            [
                'let*',
                [
                    [pa_i, i64, ['-', wa, 1]],
                    [pb_i, i64, ['-', wb, 1]],
                    [ha, val, [load, val, ['i64->ptr', pa_i], 8]],
                    [hb, val, [load, val, ['i64->ptr', pb_i], 8]],
                    [haw, i64, ['val->i64', ha]],
                    [hbw, i64, ['val->i64', hb]],
                    [ht, i64, ['and', haw, 7]]
                ],
                [
                    'if',
                    ['==', haw, hbw],
                    [
                        'if',
                        ['or', ['==', ht, 1], ['==', ht, 5]],
                        [
                            'let',
                            [
                                [
                                    r,
                                    i64,
                                    [
                                        'if',
                                        ['!=', ['tc-load', sandbox], 2],
                                        [call, "rt_w1d_eq_self_fast", haw],
                                        [call, "rt_w1d_eq_rec", ha, hb, nrem, slim]
                                    ]
                                ]
                            ],
                            ['if', ['!=', r, 1], [ret, r]]
                        ]
                    ],
                    [
                        progn,
                        [
                            'if',
                            ['or', ['!=', ht, ['and', hbw, 7]], ['==', ht, 0], ['==', ht, 3], ['==', ht, 4], ['==', ht, 7]],
                            [ret, 0]
                        ],
                        [
                            'if',
                            ['and', ['==', ht, 2], ['!=', ['tc-load', sandbox], 2]],
                            [
                                'let',
                                [[la, i64, [load, i64, ['i64->ptr', haw], 6]]],
                                ['if', ['!=', la, [load, i64, ['i64->ptr', hbw], 6]], [ret, 0]],
                                ['if', ['==', [call, "rt_w1d_eq_bytes_raw", ['+', haw, 14], la, ['+', hbw, 14], la], 0], [ret, 0]]
                            ],
                            ['let', [[r, i64, [call, "rt_w1d_eq_rec", ha, hb, nrem, slim]]], ['if', ['!=', r, 1], [ret, r]]]
                        ]
                    ]
                ],
                ['set!', ca, [load, val, ['i64->ptr', ['-', ['val->i64', ca], 1]], 16]],
                ['set!', cb, [load, val, ['i64->ptr', ['-', ['val->i64', cb], 1]], 16]],
                ['set!', wa, ['val->i64', ca]],
                ['set!', wb, ['val->i64', cb]],
                ['set!', ta, ['and', wa, 7]],
                [
                    'if',
                    ['==', wa, wb],
                    [
                        progn,
                        ['if', ['and', ['!=', ta, 1], ['!=', ta, 5]], [ret, 1]],
                        ['if', ['!=', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_eq_self_fast", wa]],
                        [
                            'let',
                            [[sk, i64, [call, "rt_w1d_eq_self_kind", wa]]],
                            ['if', ['==', sk, 0], [ret, 1]],
                            ['if', ['==', sk, 2], [ret, ['if', ['==', [call, "rt_w1d_has_nan", wa], 0], 1, 0]]]
                        ]
                    ]
                ],
                ['if', ['or', ['!=', ta, ['and', wb, 7]], ['==', ta, 0]], [ret, 0]],
                [continue]
            ]
        ]
    ].

%% Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
% local
xa_air_rt_w1d_eq_rec_piece_2() ->
    [
        'let*',
        [
            [pa_i, i64, ['-', wa, 5]],
            [pb_i, i64, ['-', wb, 5]],
            [hdra, i64, [load, i64, ['i64->ptr', pa_i], 0]],
            [hdrb, i64, [load, i64, ['i64->ptr', pb_i], 0]],
            [suba, i64, ['and', hdra, 248]],
            [subb, i64, ['and', hdrb, 248]]
        ],
        [
            'if',
            ['!=', suba, subb],
            [
                progn,
                [
                    'if',
                    ['and', ['==', suba, 152], ['==', subb, 104]],
                    [tailcall, "rt_w1d_eq_cross_struct", ca, cb, 1, nrem, slim]
                ],
                [
                    'if',
                    ['and', ['==', suba, 104], ['==', subb, 152]],
                    [tailcall, "rt_w1d_eq_cross_struct", cb, ca, 1, nrem, slim]
                ],
                [
                    'if',
                    ['and', ['==', suba, 120], ['==', subb, 104]],
                    [tailcall, "rt_w1d_eq_cross_struct", ca, cb, 0, nrem, slim]
                ],
                [
                    'if',
                    ['and', ['==', suba, 104], ['==', subb, 120]],
                    [tailcall, "rt_w1d_eq_cross_struct", cb, ca, 0, nrem, slim]
                ],
                [ret, 0]
            ]
        ],
        [
            'if',
            ['==', suba, 72],
            [ret, ['if', ['==', [load, i64, ['i64->ptr', pa_i], 8], [load, i64, ['i64->ptr', pb_i], 8]], 1, 0]]
        ],
        [
            'if',
            ['==', suba, 216],
            [ret, ['if', ['f==', [load, f64, ['i64->ptr', pa_i], 8], [load, f64, ['i64->ptr', pb_i], 8]], 1, 0]]
        ],
        [
            'if',
            ['==', suba, 200],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 24]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 24]]],
                ['if', ['!=', la, lb], [ret, 0]],
                [
                    'let*',
                    [
                        [bsa, val, [load, val, ['i64->ptr', pa_i], 8]],
                        [bsb, val, [load, val, ['i64->ptr', pb_i], 8]],
                        [oa, i64, ['+', ['+', ['-', ['val->i64', bsa], 2], 16], [load, i64, ['i64->ptr', pa_i], 16]]],
                        [ob, i64, ['+', ['+', ['-', ['val->i64', bsb], 2], 16], [load, i64, ['i64->ptr', pb_i], 16]]]
                    ],
                    [tailcall, "rt_w1d_eq_bytes", oa, ob, la]
                ]
            ]
        ],
        [
            'if',
            ['==', suba, 168],
            [
                'let',
                [
                    [ca_cnt, i64, [load, i64, ['i64->ptr', pa_i], 8]],
                    [cb_cnt, i64, [load, i64, ['i64->ptr', pb_i], 8]]
                ],
                ['if', ['!=', ca_cnt, cb_cnt], [ret, 0]],
                ['if', ['==', ca_cnt, 0], [ret, 1]],
                [
                    'if',
                    ['or', ['<', 'rem', 2], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        tailcall,
                        "rt_w1d_hnode_eq_sb",
                        [load, val, ['i64->ptr', pa_i], 16],
                        [load, val, ['i64->ptr', pb_i], 16],
                        nrem,
                        slim
                    ]
                ],
                [
                    tailcall,
                    "rt_w1d_hnode_eq",
                    [load, val, ['i64->ptr', pa_i], 16],
                    [load, val, ['i64->ptr', pb_i], 16],
                    nrem,
                    slim
                ]
            ]
        ],
        [
            'if',
            ['==', suba, 104],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                ['if', ['==', la, 0], [ret, 1]],
                [
                    'if',
                    ['or', ['<', 'rem', 2], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', la, 1]]],
                [
                    'let',
                    [[k, i64, 0]],
                    [
                        while,
                        ['<', k, la],
                        [
                            'let*',
                            [
                                [ea, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', ca], 5]], k, 8, 16]],
                                [eb, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cb], 5]], k, 8, 16]],
                                [eaw, i64, ['val->i64', ea]],
                                [ebw, i64, ['val->i64', eb]],
                                [et, i64, ['and', eaw, 7]]
                            ],
                            [
                                'if',
                                ['==', eaw, ebw],
                                [
                                    'if',
                                    ['or', ['==', et, 1], ['==', et, 5]],
                                    [
                                        'let',
                                        [
                                            [
                                                r,
                                                i64,
                                                [
                                                    'if',
                                                    ['!=', ['tc-load', sandbox], 2],
                                                    [call, "rt_w1d_eq_self_fast", eaw],
                                                    [call, "rt_w1d_eq_rec", ea, eb, nrem, slim]
                                                ]
                                            ]
                                        ],
                                        ['if', ['!=', r, 1], [ret, r]]
                                    ]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['or', ['!=', et, ['and', ebw, 7]], ['==', et, 0], ['==', et, 3], ['==', et, 4], ['==', et, 7]],
                                        [ret, 0]
                                    ],
                                    [
                                        'if',
                                        ['and', ['==', et, 2], ['!=', ['tc-load', sandbox], 2]],
                                        [
                                            'let',
                                            [[la, i64, [load, i64, ['i64->ptr', eaw], 6]]],
                                            ['if', ['!=', la, [load, i64, ['i64->ptr', ebw], 6]], [ret, 0]],
                                            ['if', ['==', [call, "rt_w1d_eq_bytes_raw", ['+', eaw, 14], la, ['+', ebw, 14], la], 0], [ret, 0]]
                                        ],
                                        ['let', [[r, i64, [call, "rt_w1d_eq_rec", ea, eb, nrem, slim]]], ['if', ['!=', r, 1], [ret, r]]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            'if',
            ['==', suba, 136],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                [tailcall, "rt_w1d_eq_bytes", ['+', pa_i, 16], ['+', pb_i, 16], [shl, la, 3]]
            ]
        ],
        [
            'if',
            ['==', suba, 56],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', la, 1]]],
                [
                    'let',
                    [[k, i64, 0]],
                    [
                        while,
                        ['<', k, la],
                        [
                            'if',
                            [
                                'not',
                                ['f==', [loadx, f64, ['i64->ptr', pa_i], k, 8, 16], [loadx, f64, ['i64->ptr', pb_i], k, 8, 16]]
                            ],
                            [ret, 0]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            'if',
            ['==', suba, 88],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', la, 1]]],
                [
                    'let',
                    [[k, i64, 0]],
                    [
                        while,
                        ['<', k, la],
                        [
                            'if',
                            [
                                'not',
                                [
                                    'f==',
                                    ['f32->f64', [loadx, f32, ['i64->ptr', pa_i], k, 4, 16]],
                                    ['f32->f64', [loadx, f32, ['i64->ptr', pb_i], k, 4, 16]]
                                ]
                            ],
                            [ret, 0]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            'if',
            ['==', suba, 184],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                [tailcall, "rt_w1d_eq_bytes", ['+', ['-', wa, 5], 16], ['+', ['-', wb, 5], 16], ['*', la, 4]]
            ]
        ],
        [
            'if',
            ['==', suba, 248],
            [
                'let',
                [[la, i64, [load, i64, ['i64->ptr', pa_i], 8]], [lb, i64, [load, i64, ['i64->ptr', pb_i], 8]]],
                ['if', ['!=', la, lb], [ret, 0]],
                [tailcall, "rt_w1d_eq_bytes", ['+', ['-', wa, 5], 16], ['+', ['-', wb, 5], 16], la]
            ]
        ]
    ].

%% Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
% local
xa_air_rt_w1d_eq_rec_piece_3() ->
    [
        [
            'if',
            ['or', ['==', suba, 120], ['==', suba, 152]],
            [
                progn,
                ['if', ['!=', hdra, hdrb], [ret, 0]],
                [
                    'if',
                    [
                        'and',
                        ['!=', wa, wb],
                        ['or', ['<', 'rem', 2], ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]]]
                    ],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2], [progn, ['call-void', "rt_err_depth"], [ret, 0]]]
                ],
                [
                    'let',
                    [[n, i64, [shr, ['-', [shr, hdra, 8], 16], 3]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
                    [
                        'let',
                        [
                            [s0a, val, [load, val, ['i64->ptr', ['-', ['val->i64', ca], 5]], 8]],
                            [s0b, val, [load, val, ['i64->ptr', ['-', ['val->i64', cb], 5]], 8]]
                        ],
                        [
                            'if',
                            ['!=', ['val->i64', s0a], ['val->i64', s0b]],
                            ['let', [[r, i64, [call, "rt_w1d_eq_rec", s0a, s0b, nrem, slim]]], ['if', ['!=', r, 1], [ret, r]]]
                        ]
                    ],
                    [
                        'let',
                        [[k, i64, 0]],
                        [
                            while,
                            ['<', k, n],
                            [
                                'let',
                                [[pa_c, i64, ['-', ['val->i64', ca], 5]], [pb_c, i64, ['-', ['val->i64', cb], 5]]],
                                [
                                    'if',
                                    ['==', suba, 120],
                                    [
                                        'if',
                                        [
                                            'not',
                                            ['f==', [loadx, f64, ['i64->ptr', pa_c], k, 8, 16], [loadx, f64, ['i64->ptr', pb_c], k, 8, 16]]
                                        ],
                                        [ret, 0]
                                    ],
                                    [
                                        'if',
                                        ['!=', [loadx, i64, ['i64->ptr', pa_c], k, 8, 16], [loadx, i64, ['i64->ptr', pb_c], k, 8, 16]],
                                        [ret, 0]
                                    ]
                                ]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ]
    ].

%% Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
% local
xa_air_rt_w1d_eq_rec_piece_4() ->
    [
        [
            'if',
            ['==', ta, 2],
            [
                'let*',
                [
                    [oa, i64, ['-', wa, 2]],
                    [ob, i64, ['-', wb, 2]],
                    [la, i64, [load, i64, ['i64->ptr', oa], 8]],
                    [lb, i64, [load, i64, ['i64->ptr', ob], 8]]
                ],
                ['if', ['!=', la, lb], [ret, 0]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [tailcall, "rt_w1d_eq_bytes", ['+', oa, 16], ['+', ob, 16], la],
                    [tailcall, "rt_w1d_eq_bytes_raw", ['+', oa, 16], la, ['+', ob, 16], lb]
                ]
            ]
        ],
        [
            'if',
            ['==', ta, 6],
            [
                'let*',
                [
                    [pa_i, i64, ['-', wa, 6]],
                    [pb_i, i64, ['-', wb, 6]],
                    [sa, i64, [load, i64, ['i64->ptr', pa_i], 8]],
                    [sb, i64, [load, i64, ['i64->ptr', pb_i], 8]],
                    [na, i64, [load, i64, ['i64->ptr', pa_i], 16]],
                    [nb, i64, [load, i64, ['i64->ptr', pb_i], 16]]
                ],
                ['if', ['or', ['!=', sa, sb], ['!=', na, nb]], [ret, 0]],
                [
                    'if',
                    ['>', na, 8],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", [shr, na, 3]]]
                ],
                [
                    'let',
                    [[k, i64, 0]],
                    [
                        while,
                        ['<', k, na],
                        [
                            'if',
                            [
                                '!=',
                                [zext, i64, [loadx, i32, ['i64->ptr', pa_i], k, 4, 24]],
                                [zext, i64, [loadx, i32, ['i64->ptr', pb_i], k, 4, 24]]
                            ],
                            [ret, 0]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [ret, 0]
    ].

%% Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
%% pieces so no helper exceeds the function size cap; the result is `equal` to the original.
% local
xa_air_rt_w1d_eq_rec_form() ->
    xa_air_rt_w1d_concat(
        [
            [
                routine,
                "rt_w1d_eq_rec",
                [[a, val], [b, val], ['rem', i64], [slim, i64]],
                '->',
                [i64],
                [attrs, noguard]
            ],
            [
                xa_air_rt_w1d_concat(
                    [
                        [
                            'let*',
                            [[wa0, i64, ['val->i64', a]], [wb0, i64, ['val->i64', b]], [ta0, i64, ['and', wa0, 7]]],
                            [
                                'if',
                                ['==', wa0, wb0],
                                [
                                    progn,
                                    ['if', ['and', ['!=', ta0, 1], ['!=', ta0, 5]], [ret, 1]],
                                    ['if', ['!=', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_eq_self_fast", wa0]],
                                    [
                                        'let',
                                        [[sk, i64, [call, "rt_w1d_eq_self_kind", wa0]]],
                                        ['if', ['==', sk, 0], [ret, 1]],
                                        ['if', ['==', sk, 2], [ret, ['if', ['==', [call, "rt_w1d_has_nan", wa0], 0], 1, 0]]]
                                    ]
                                ]
                            ],
                            ['if', ['or', ['!=', ta0, ['and', wb0, 7]], ['==', ta0, 0]], [ret, 0]]
                        ],
                        [
                            xa_air_rt_w1d_concat(
                                [
                                    [
                                        'let',
                                        [
                                            [ca, val, a],
                                            [cb, val, b],
                                            [wa, i64, wa0],
                                            [wb, i64, wb0],
                                            [ta, i64, ta0],
                                            [nrem, i64, ['-', 'rem', 2]]
                                        ]
                                    ],
                                    [
                                        xa_air_rt_w1d_concat(
                                            [
                                                xa_air_rt_w1d_eq_rec_piece_1(),
                                                [
                                                    xa_air_rt_w1d_concat(
                                                        [
                                                            ['if', ['==', ta, 5]],
                                                            [xa_air_rt_w1d_concat([xa_air_rt_w1d_eq_rec_piece_2(), xa_air_rt_w1d_eq_rec_piece_3()])]
                                                        ]
                                                    )
                                                ],
                                                xa_air_rt_w1d_eq_rec_piece_4()
                                            ]
                                        )
                                    ],
                                    [[ret, 0]]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    ).

%% Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_04() ->
    [
        [
            routine,
            "rt_w1d_equal_slow",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s0, i64, ['tc-load', 'stack-limit']], [slim, i64, 0]],
                [
                    'if',
                    ['!=', s0, 0],
                    [
                        'let',
                        [[act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                        [
                            'if',
                            ['==', act, 0],
                            ['set!', slim, s0],
                            [
                                'let',
                                [[sb, i64, [load, i64, ['i64->ptr', act], 40]]],
                                ['set!', slim, ['if', ['!=', sb, 0], ['+', sb, 20480], s0]]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_eq_rec", a, b, 1024, slim]
            ]
        ],
        [
            routine,
            "rt_equal_bool",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [ta, i64, ['and', wa, 7]]],
                [
                    'if',
                    ['==', wa, wb],
                    [
                        progn,
                        ['if', ['and', ['!=', ta, 1], ['!=', ta, 5]], [ret, 1]],
                        ['if', ['!=', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_eq_self_fast", wa]],
                        [
                            'if',
                            ['==', ta, 5],
                            [
                                'let',
                                [[sub, i64, ['and', [load, i64, ['i64->ptr', wa], -5], 248]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', sub, 216],
                                        ['!=', sub, 104],
                                        ['!=', sub, 168],
                                        ['!=', sub, 56],
                                        ['!=', sub, 88],
                                        ['!=', sub, 120]
                                    ],
                                    [ret, 1]
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1d_equal_slow", a, b]
                    ]
                ],
                ['if', ['or', ['!=', ta, ['and', wb, 7]], ['==', ta, 0]], [ret, 0]],
                [
                    'if',
                    ['==', ta, 2],
                    [
                        'if',
                        ['!=', ['tc-load', sandbox], 2],
                        [
                            'let',
                            [[la, i64, [load, i64, ['i64->ptr', wa], 6]]],
                            ['if', ['!=', la, [load, i64, ['i64->ptr', wb], 6]], [ret, 0]],
                            [
                                'if',
                                ['u<=', la, 16],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['>=', la, 8],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        ['xor', [load, i64, ['i64->ptr', wa], 14], [load, i64, ['i64->ptr', wb], 14]],
                                                        ['xor', [load, i64, ['i64->ptr', ['+', wa, la]], 6], [load, i64, ['i64->ptr', ['+', wb, la]], 6]]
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
                                        ['>=', la, 4],
                                        [
                                            ret,
                                            [
                                                'if',
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        [
                                                            'xor',
                                                            [zext, i64, [load, i32, ['i64->ptr', wa], 14]],
                                                            [zext, i64, [load, i32, ['i64->ptr', wb], 14]]
                                                        ],
                                                        [
                                                            'xor',
                                                            [zext, i64, [load, i32, ['i64->ptr', ['+', wa, la]], 10]],
                                                            [zext, i64, [load, i32, ['i64->ptr', ['+', wb, la]], 10]]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    ['if', ['==', la, 0], [ret, 1]],
                                    [
                                        'if',
                                        ['!=', [zext, i64, [load, i8, ['i64->ptr', wa], 14]], [zext, i64, [load, i8, ['i64->ptr', wb], 14]]],
                                        [ret, 0]
                                    ],
                                    [
                                        'if',
                                        [
                                            '!=',
                                            [zext, i64, [load, i8, ['i64->ptr', ['+', wa, la]], 13]],
                                            [zext, i64, [load, i8, ['i64->ptr', ['+', wb, la]], 13]]
                                        ],
                                        [ret, 0]
                                    ],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', la, 3],
                                            ['!=', [zext, i64, [load, i8, ['i64->ptr', wa], 15]], [zext, i64, [load, i8, ['i64->ptr', wb], 15]]]
                                        ],
                                        [ret, 0]
                                    ],
                                    [ret, 1]
                                ]
                            ],
                            [tailcall, "rt_w1d_eq_bytes_raw", ['+', wa, 14], la, ['+', wb, 14], la]
                        ]
                    ]
                ],
                ['if', ['or', ['==', ta, 3], ['==', ta, 4], ['==', ta, 7]], [ret, 0]],
                [tailcall, "rt_w1d_equal_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_b_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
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
                        'let*',
                        [
                            [vp, ptr, ['i64->ptr', ['-', w, 5]]],
                            [hdr, i64, [load, i64, vp, 0]],
                            [sub, i64, ['and', hdr, 248]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['==', sub, 104],
                                ['==', sub, 168],
                                ['==', sub, 136],
                                ['==', sub, 56],
                                ['==', sub, 88],
                                ['==', sub, 184],
                                ['==', sub, 248]
                            ],
                            [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                        ],
                        ['if', ['==', sub, 200], [ret, ['fix-word', [shl, [load, i64, vp, 24], 3]]]],
                        ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, ['fix-word', ['-', [shr, hdr, 8], 8]]]]
                    ]
                ],
                [tailcall, "rt_w1d_err_len_type_val", v]
            ]
        ],
        [
            routine,
            "rt_w1d_raws_at",
            [[col, val], [idx, val], [is_i64, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [hdr, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', col], 5]], 0]],
                    [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                    [i, i64, [call, "rt_w1d_idx_bounds", idx, n]],
                    [oc, i64, ['-', ['val->i64', col], 5]]
                ],
                ['if', ['==', i, 0], [ret, [load, val, ['i64->ptr', oc], 8]]],
                [
                    'if',
                    ['!=', is_i64, 0],
                    [tailcall, "rt_w1d_i64_to_val", [loadx, i64, ['i64->ptr', oc], i, 8, 8]],
                    [tailcall, "rt_f64_box", [loadx, f64, ['i64->ptr', oc], i, 8, 8]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_at",
            [[col, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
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
                        ['if', ['==', sub, 104], [tailcall, "rt_b_vec_ref", col, idx]],
                        ['if', ['==', sub, 120], [tailcall, "rt_w1d_raws_at", col, idx, 0]],
                        ['if', ['==', sub, 152], [tailcall, "rt_w1d_raws_at", col, idx, 1]],
                        ['if', ['==', sub, 200], [tailcall, "rt_b_slice_ref", col, idx]],
                        ['if', ['==', sub, 136], [tailcall, "rt_b_i64_vec_ref", col, idx]],
                        ['if', ['==', sub, 56], [tailcall, "rt_b_f64_vec_ref", col, idx]],
                        ['if', ['==', sub, 88], [tailcall, "rt_b_f32_vec_ref", col, idx]],
                        ['if', ['==', sub, 184], [tailcall, "rt_b_i32_vec_ref", col, idx]],
                        ['if', ['==', sub, 248], [tailcall, "rt_b_u8_vec_ref", col, idx]]
                    ]
                ],
                [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_at"], w]
            ]
        ],
        [
            routine,
            "rt_b_put",
            [[col, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', col]], [tg, i64, ['and', w, 7]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['==', sub, 168], [tailcall, "rt_w1d_map_put_unchecked", col, k, v]],
                        [
                            'if',
                            ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]],
                            [tailcall, "rt_b_vec_set", col, k, v]
                        ],
                        ['if', ['==', sub, 136], [tailcall, "rt_b_i64_vec_set", col, k, v]],
                        ['if', ['==', sub, 56], [tailcall, "rt_b_f64_vec_set", col, k, v]],
                        ['if', ['==', sub, 88], [tailcall, "rt_b_f32_vec_set", col, k, v]],
                        ['if', ['==', sub, 184], [tailcall, "rt_b_i32_vec_set", col, k, v]],
                        ['if', ['==', sub, 248], [tailcall, "rt_b_u8_vec_set", col, k, v]]
                    ]
                ],
                [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_put"], w]
            ]
        ]
    ].

%% Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_05() ->
    [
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
                ['if', ['!=', ['and', wv, 7], 5], [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_vref"], wv]],
                [
                    'let',
                    [[sub, i64, ['and', [load, i64, ['i64->ptr', wv], -5], 248]]],
                    [
                        'if',
                        ['==', sub, 104],
                        [
                            progn,
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', wv], 3]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [ret, [loadx, val, ['i64->ptr', wv], i, 8, 11]]
                            ]
                        ]
                    ],
                    ['if', ['==', sub, 120], [tailcall, "rt_vec_ref_raw", v, idx, 0]],
                    ['if', ['==', sub, 152], [tailcall, "rt_vec_ref_raw", v, idx, 1]],
                    [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_vref"], wv]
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
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [[hdr, i64, [load, i64, ['i64->ptr', w], -5]], [sub, i64, ['and', hdr, 248]]],
                    ['if', ['==', sub, 104], [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', w], 3], 3]]]],
                    ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, ['fix-word', ['-', [shr, hdr, 8], 8]]]],
                    [tailcall, "rt_prim_oob_val"]
                ]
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
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ws], 6]], [i, i64, [sar, wi, 3]]],
                    [
                        'if',
                        ['u>=', i, slen],
                        [
                            progn,
                            ['if', ['<', i, 0], ['set!', i, ['+', i, slen]]],
                            ['if', ['u>=', i, slen], [tailcall, "rt_prim_oob_val"]]
                        ]
                    ],
                    [ret, ['fix-word', [shl, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', 14, i]]], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_string_ref",
            [[s, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ws], 6]], [i, i64, [sar, wi, 3]]],
                    [
                        'if',
                        ['u>=', i, slen],
                        [
                            progn,
                            ['if', ['<', i, 0], ['set!', i, ['+', i, slen]]],
                            ['if', ['u>=', i, slen], [tailcall, "rt_prim_oob_val"]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [b, i64, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', 14, i]]]],
                            [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                        ],
                        [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_str_copy_finish",
            [[cur, i64], [src, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['u>=', n, 64],
                [
                    impl,
                    ['x86-64', ['call-void', "rt_w1f_u8_copy_avx", ['+', cur, 16], src, n]],
                    [aarch64, ['call-void', "rt_w1f_u8_copy_avx", ['+', cur, 16], src, n]],
                    [portable, [memcpy, ['i64->ptr', ['+', cur, 16]], ['i64->ptr', src], n]]
                ],
                [memcpy, ['i64->ptr', ['+', cur, 16]], ['i64->ptr', src], n]
            ],
            [ret, ['i64->val', ['or', cur, 2]]]
        ],
        [
            routine,
            "rt_w1d_substring_slow",
            [[s, val], [si, i64], [sub_len, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc_any", sub_len]],
                    [oo, i64, ['-', ['val->i64', out], 2]],
                    [os, i64, ['-', ['val->i64', s], 2]]
                ],
                [
                    'if',
                    ['u>=', sub_len, 64],
                    [
                        impl,
                        ['x86-64', ['call-void', "rt_w1f_u8_copy_avx", ['+', oo, 16], ['+', ['+', os, 16], si], sub_len]],
                        [aarch64, ['call-void', "rt_w1f_u8_copy_avx", ['+', oo, 16], ['+', ['+', os, 16], si], sub_len]],
                        [portable, [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', ['+', os, 16], si]], sub_len]]
                    ],
                    [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', ['+', os, 16], si]], sub_len]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_substring_sb",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [
                'let*',
                [
                    [ws, i64, ['val->i64', s]],
                    [slen, i64, [load, i64, ['i64->ptr', ws], 6]],
                    [si, i64, [sar, ['val->i64', start], 3]],
                    [ei, i64, [sar, ['val->i64', 'end'], 3]]
                ],
                ['if', ['<', si, 0], [progn, ['set!', si, ['+', si, slen]], ['if', ['<', si, 0], ['set!', si, 0]]]],
                ['if', ['>', si, slen], ['set!', si, slen]],
                ['if', ['<', ei, 0], [progn, ['set!', ei, ['+', ei, slen]], ['if', ['<', ei, 0], ['set!', ei, 0]]]],
                ['if', ['>', ei, slen], ['set!', ei, slen]],
                [
                    'let',
                    [[sub_len, i64, ['-', ei, si]]],
                    [
                        'if',
                        ['<=', sub_len, 0],
                        [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, [data, "rt_d_empty"]]]
                    ],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, sub_len, 6]]],
                    [
                        'if',
                        ['==', sub_len, 1],
                        [
                            'let',
                            [
                                [b, i64, [zext, i64, [load, i8, ['i64->ptr', ['val->i64', s]], ['+', 14, si]]]],
                                [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                            ],
                            [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                        ]
                    ],
                    ['if', ['and', ['==', si, 0], ['==', sub_len, slen]], [ret, s]],
                    [tailcall, "rt_w1d_substring_slow", s, si, sub_len]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_str_copy_med",
            [[cur, i64], [src, i64], [len, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dp, ptr, ['i64->ptr', ['+', cur, 16]]], [sp, ptr, ['i64->ptr', src]]],
                [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                [vstore, [vec, i8, 16], dp, ['-', len, 32], [vload, [vec, i8, 16], sp, ['-', len, 32]]],
                [vstore, [vec, i8, 16], dp, ['-', len, 16], [vload, [vec, i8, 16], sp, ['-', len, 16]]],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_substring_clamp",
            [[ws, i64], [si_in, i64], [ei_in, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[si, i64, si_in], [ei, i64, ei_in]],
                ['if', ['<', si, 0], [progn, ['set!', si, ['+', si, slen]], ['if', ['<', si, 0], ['set!', si, 0]]]],
                ['if', ['>', si, slen], ['set!', si, slen]],
                ['if', ['<', ei, 0], [progn, ['set!', ei, ['+', ei, slen]], ['if', ['<', ei, 0], ['set!', ei, 0]]]],
                ['if', ['>', ei, slen], ['set!', ei, slen]],
                [
                    'let',
                    [[sub_len, i64, ['-', ei, si]]],
                    ['if', ['<=', sub_len, 0], [ret, [data, "rt_d_empty"]]],
                    [
                        'if',
                        ['==', sub_len, 1],
                        [
                            'let',
                            [
                                [b, i64, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', 14, si]]]],
                                [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                            ],
                            [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                        ]
                    ],
                    ['if', ['and', ['==', si, 0], ['==', sub_len, slen]], [ret, ['i64->val', ws]]],
                    [tailcall, "rt_w1d_substring_alloc", ws, si, sub_len]
                ]
            ]
        ]
    ].

%% Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_06() ->
    [
        [
            routine,
            "rt_w1d_substring_alloc",
            [[ws, i64], [si, i64], [sub_len, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[totb, i64, ['and', ['+', sub_len, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_substring_slow", ['i64->val', ws], si, sub_len]],
                ['hp-set', nxt],
                [store, i64, ['i64->ptr', nxt], -8, 0],
                [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 16]],
                [store, i64, ['i64->ptr', cur], 8, sub_len],
                [
                    'let',
                    [[w, i64, ['+', ws, si]]],
                    [
                        'if',
                        ['u<=', sub_len, 16],
                        [
                            'if',
                            ['u>=', sub_len, 8],
                            [
                                progn,
                                [store, i64, ['i64->ptr', cur], 16, [load, i64, ['i64->ptr', w], 14]],
                                [store, i64, ['i64->ptr', ['+', cur, sub_len]], 8, [load, i64, ['i64->ptr', ['+', w, sub_len]], 6]],
                                [ret, ['i64->val', ['or', cur, 2]]]
                            ],
                            [
                                'if',
                                ['u>=', sub_len, 4],
                                [
                                    progn,
                                    [store, i32, ['i64->ptr', cur], 16, [load, i32, ['i64->ptr', w], 14]],
                                    [
                                        store,
                                        i32,
                                        ['i64->ptr', ['+', cur, sub_len]],
                                        12,
                                        [load, i32, ['i64->ptr', ['+', w, sub_len]], 10]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 2]]]
                                ],
                                [
                                    progn,
                                    [store, i16, ['i64->ptr', cur], 16, [load, i16, ['i64->ptr', w], 14]],
                                    [
                                        store,
                                        i16,
                                        ['i64->ptr', ['+', cur, sub_len]],
                                        14,
                                        [load, i16, ['i64->ptr', ['+', w, sub_len]], 12]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 2]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u<=', sub_len, 32],
                        [
                            progn,
                            [vstore, [vec, i8, 16], ['i64->ptr', cur], 16, [vload, [vec, i8, 16], ['i64->ptr', w], 14]],
                            [
                                vstore,
                                [vec, i8, 16],
                                ['i64->ptr', ['+', cur, sub_len]],
                                0,
                                [vload, [vec, i8, 16], ['i64->ptr', ['+', w, sub_len]], -2]
                            ],
                            [ret, ['i64->val', ['or', cur, 2]]]
                        ]
                    ],
                    [
                        'if',
                        ['u>', sub_len, 64],
                        [tailcall, "rt_w1d_str_copy_finish", cur, ['+', w, 14], sub_len],
                        [tailcall, "rt_w1d_str_copy_med", cur, ['+', w, 14], sub_len]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_substring",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [w1, i64, ['val->i64', start]], [w2, i64, ['val->i64', 'end']]],
                [
                    'if',
                    ['!=', ['and', ['or', ['xor', ws, 2], ['or', w1, w2]], 7], 0],
                    [
                        'if',
                        ['!=', ['and', ws, 7], 2],
                        [tailcall, "rt_w1d_err_not_str_val"],
                        [tailcall, "rt_w1d_err_not_num_val"]
                    ]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [tailcall, "rt_w1d_substring_sb", ['i64->val', ws], ['i64->val', w1], ['i64->val', w2]]
                ],
                [
                    'let*',
                    [[slen, i64, [load, i64, ['i64->ptr', ws], 6]], [si, i64, [sar, w1, 3]], [ei, i64, [sar, w2, 3]]],
                    [
                        'if',
                        ['or', ['u>', si, slen], ['u>', ei, slen]],
                        [tailcall, "rt_w1d_substring_clamp", ws, si, ei, slen]
                    ],
                    [
                        'let',
                        [[sub_len, i64, ['-', ei, si]]],
                        ['if', ['<=', sub_len, 0], [ret, [data, "rt_d_empty"]]],
                        [
                            'if',
                            ['==', sub_len, 1],
                            [
                                'let',
                                [
                                    [b, i64, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', 14, si]]]],
                                    [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                                ],
                                [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                            ]
                        ],
                        ['if', ['==', sub_len, slen], [ret, ['i64->val', ws]]],
                        ['if', ['u>', sub_len, 32], [tailcall, "rt_w1d_substring_alloc", ws, si, sub_len]],
                        [
                            'let*',
                            [[totb, i64, ['and', ['+', sub_len, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                            ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_substring_slow", ['i64->val', ws], si, sub_len]],
                            ['hp-set', nxt],
                            [store, i64, ['i64->ptr', nxt], -8, 0],
                            [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, ['i64->ptr', cur], 8, sub_len],
                            [
                                'let',
                                [[w, i64, ['+', ws, si]]],
                                [
                                    'if',
                                    ['u<=', sub_len, 16],
                                    [
                                        'if',
                                        ['u>=', sub_len, 8],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', cur], 16, [load, i64, ['i64->ptr', w], 14]],
                                            [store, i64, ['i64->ptr', ['+', cur, sub_len]], 8, [load, i64, ['i64->ptr', ['+', w, sub_len]], 6]],
                                            [ret, ['i64->val', ['or', cur, 2]]]
                                        ],
                                        [
                                            'if',
                                            ['u>=', sub_len, 4],
                                            [
                                                progn,
                                                [store, i32, ['i64->ptr', cur], 16, [load, i32, ['i64->ptr', w], 14]],
                                                [
                                                    store,
                                                    i32,
                                                    ['i64->ptr', ['+', cur, sub_len]],
                                                    12,
                                                    [load, i32, ['i64->ptr', ['+', w, sub_len]], 10]
                                                ],
                                                [ret, ['i64->val', ['or', cur, 2]]]
                                            ],
                                            [
                                                progn,
                                                [store, i16, ['i64->ptr', cur], 16, [load, i16, ['i64->ptr', w], 14]],
                                                [
                                                    store,
                                                    i16,
                                                    ['i64->ptr', ['+', cur, sub_len]],
                                                    14,
                                                    [load, i16, ['i64->ptr', ['+', w, sub_len]], 12]
                                                ],
                                                [ret, ['i64->val', ['or', cur, 2]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [vstore, [vec, i8, 16], ['i64->ptr', cur], 16, [vload, [vec, i8, 16], ['i64->ptr', w], 14]],
                                [
                                    vstore,
                                    [vec, i8, 16],
                                    ['i64->ptr', ['+', cur, sub_len]],
                                    0,
                                    [vload, [vec, i8, 16], ['i64->ptr', ['+', w, sub_len]], -2]
                                ],
                                [ret, ['i64->val', ['or', cur, 2]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_str_append2_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [la, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 6]],
                    [lb, i64, [load, i64, ['i64->ptr', ['val->i64', b]], 6]],
                    [out, val, [call, "rt_str_alloc", ['+', la, lb]]],
                    [oo, i64, ['-', ['val->i64', out], 2]],
                    [oa, i64, ['-', ['val->i64', a], 2]],
                    [ob, i64, ['-', ['val->i64', b], 2]]
                ],
                [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', oa, 16]], la],
                [memcpy, ['i64->ptr', ['+', ['+', oo, 16], la]], ['i64->ptr', ['+', ob, 16]], lb],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_str_append2_sb",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [
                    [la, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 6]],
                    [lb, i64, [load, i64, ['i64->ptr', ['val->i64', b]], 6]]
                ],
                ['if', ['==', la, 0], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, b]]],
                ['if', ['==', lb, 0], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, a]]],
                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', la, lb], 6]]],
                [tailcall, "rt_w1d_str_append2_slow", a, b]
            ]
        ],
        [
            routine,
            "rt_w1d_str_append2_copy_long",
            [[cur, i64], [wa, i64], [wb, i64], [la, i64], [lb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [memcpy, ['i64->ptr', ['+', cur, 16]], ['i64->ptr', ['+', wa, 14]], la],
            [memcpy, ['i64->ptr', ['+', ['+', cur, 16], la]], ['i64->ptr', ['+', wb, 14]], lb],
            [ret, ['i64->val', ['or', cur, 2]]]
        ]
    ].

%% Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_07() ->
    [
        [
            routine,
            "rt_w1d_str_append2_fill",
            [[cur, i64], [wa, i64], [wb, i64], [la, i64], [lb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[da, ptr, ['i64->ptr', ['+', cur, 16]]], [sa, ptr, ['i64->ptr', ['+', wa, 14]]]],
                [
                    'if',
                    ['>=', la, 8],
                    [
                        'if',
                        ['<=', la, 16],
                        [
                            progn,
                            [store, i64, da, 0, [load, i64, sa, 0]],
                            [store, i64, da, ['-', la, 8], [load, i64, sa, ['-', la, 8]]]
                        ],
                        [
                            progn,
                            [store, i64, da, 0, [load, i64, sa, 0]],
                            [store, i64, da, 8, [load, i64, sa, 8]],
                            [store, i64, da, ['-', la, 16], [load, i64, sa, ['-', la, 16]]],
                            [store, i64, da, ['-', la, 8], [load, i64, sa, ['-', la, 8]]]
                        ]
                    ],
                    [
                        'if',
                        ['>=', la, 4],
                        [
                            progn,
                            [store, i32, da, 0, [load, i32, sa, 0]],
                            [store, i32, da, ['-', la, 4], [load, i32, sa, ['-', la, 4]]]
                        ],
                        [
                            progn,
                            [store, i8, da, 0, [load, i8, sa, 0]],
                            ['if', ['>', la, 1], [store, i8, da, 1, [load, i8, sa, 1]]],
                            ['if', ['>', la, 2], [store, i8, da, 2, [load, i8, sa, 2]]]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[db, ptr, ['i64->ptr', ['+', ['+', cur, 16], la]]], [sb, ptr, ['i64->ptr', ['+', wb, 14]]]],
                [
                    'if',
                    ['>=', lb, 8],
                    [
                        'if',
                        ['<=', lb, 16],
                        [
                            progn,
                            [store, i64, db, 0, [load, i64, sb, 0]],
                            [store, i64, db, ['-', lb, 8], [load, i64, sb, ['-', lb, 8]]]
                        ],
                        [
                            progn,
                            [store, i64, db, 0, [load, i64, sb, 0]],
                            [store, i64, db, 8, [load, i64, sb, 8]],
                            [store, i64, db, ['-', lb, 16], [load, i64, sb, ['-', lb, 16]]],
                            [store, i64, db, ['-', lb, 8], [load, i64, sb, ['-', lb, 8]]]
                        ]
                    ],
                    [
                        'if',
                        ['>=', lb, 4],
                        [
                            progn,
                            [store, i32, db, 0, [load, i32, sb, 0]],
                            [store, i32, db, ['-', lb, 4], [load, i32, sb, ['-', lb, 4]]]
                        ],
                        [
                            progn,
                            [store, i8, db, 0, [load, i8, sb, 0]],
                            ['if', ['>', lb, 1], [store, i8, db, 1, [load, i8, sb, 1]]],
                            ['if', ['>', lb, 2], [store, i8, db, 2, [load, i8, sb, 2]]]
                        ]
                    ]
                ]
            ],
            [ret, ['i64->val', ['or', cur, 2]]]
        ],
        [
            routine,
            "rt_str_append2",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 2], ['!=', ['and', wb, 7], 2]],
                    [tailcall, "rt_w1d_err_not_str_val"]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [tailcall, "rt_w1d_str_append2_sb", ['i64->val', wa], ['i64->val', wb]]
                ],
                [
                    'let',
                    [[la, i64, [load, i64, ['i64->ptr', wa], 6]], [lb, i64, [load, i64, ['i64->ptr', wb], 6]]],
                    ['if', ['==', la, 0], [ret, ['i64->val', wb]]],
                    ['if', ['==', lb, 0], [ret, ['i64->val', wa]]],
                    ['if', ['or', ['u>', la, 67108864], ['u>', lb, 67108864]], [tailcall, "rt_err_str_big_val"]],
                    [
                        'let',
                        [[tot, i64, ['+', la, lb]]],
                        ['if', ['u>', tot, 67108864], [tailcall, "rt_err_str_big_val"]],
                        [
                            'let*',
                            [[totb, i64, ['and', ['+', tot, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                            [
                                'if',
                                ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                                [tailcall, "rt_w1d_str_append2_slow", ['i64->val', wa], ['i64->val', wb]]
                            ],
                            ['hp-set', nxt],
                            [
                                'let',
                                [[pp, ptr, ['i64->ptr', cur]]],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                                [store, i64, pp, 8, tot],
                                [store, i8, pp, ['+', 16, tot], [trunc, i8, 0]]
                            ],
                            [
                                'let',
                                [[lb2, i64, ['-', tot, la]]],
                                [
                                    'if',
                                    ['or', ['u>', la, 32], ['u>', lb2, 32]],
                                    [tailcall, "rt_w1d_str_append2_copy_long", cur, wa, wb, la, lb2]
                                ],
                                [tailcall, "rt_w1d_str_append2_fill", cur, wa, wb, la, lb2]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_str_append_copy_long",
            [[cur, i64], [argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dst, i64, ['+', cur, 16]], [j, i64, 0]],
                [
                    while,
                    ['<', j, argc],
                    [
                        'let*',
                        [
                            [ws, i64, ['val->i64', [loadx, val, argv, j, 8, 0]]],
                            [slen, i64, [load, i64, ['i64->ptr', ws], 6]]
                        ],
                        [
                            'if',
                            ['>', slen, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', ws, 14]], slen],
                                ['set!', dst, ['+', dst, slen]]
                            ]
                        ]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_str_append_fill",
            [[cur, i64], [argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dst, ptr, ['i64->ptr', ['+', cur, 16]]], [j, i64, 0]],
                [
                    while,
                    ['<', j, argc],
                    [
                        'let*',
                        [
                            [ws, i64, ['val->i64', [loadx, val, argv, j, 8, 0]]],
                            [slen, i64, [load, i64, ['i64->ptr', ws], 6]]
                        ],
                        [
                            'if',
                            ['>', slen, 0],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', ws, 14]]]],
                                [
                                    'if',
                                    ['>=', slen, 8],
                                    [
                                        'if',
                                        ['<=', slen, 16],
                                        [
                                            'let',
                                            [[o8, i64, ['-', slen, 8]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ],
                                        [
                                            'let',
                                            [[o8, i64, ['-', slen, 8]], [o16, i64, ['-', slen, 16]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, 8, [load, i64, sp, 8]],
                                            [store, i64, dst, o16, [load, i64, sp, o16]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', slen, 4],
                                        [
                                            'let',
                                            [[o4, i64, ['-', slen, 4]]],
                                            [store, i32, dst, 0, [load, i32, sp, 0]],
                                            [store, i32, dst, o4, [load, i32, sp, o4]]
                                        ],
                                        [
                                            progn,
                                            [store, i8, dst, 0, [load, i8, sp, 0]],
                                            ['if', ['>', slen, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                            ['if', ['>', slen, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                        ]
                                    ]
                                ],
                                ['set!', dst, ['ptr+', dst, slen]]
                            ]
                        ]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ]
    ].

%% Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_08() ->
    [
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
            ['if', ['<=', argc, 0], [ret, [data, "rt_d_empty"]]],
            [
                'if',
                ['==', argc, 1],
                [
                    'let*',
                    [[s, val, [load, val, argv, 0]], [ws, i64, ['val->i64', s]]],
                    ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                    [ret, s]
                ]
            ],
            [
                'let',
                [[tot, i64, 0], [big, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [[ws, i64, ['val->i64', [loadx, val, argv, i, 8, 0]]]],
                        [
                            'if',
                            ['!=', ['and', ws, 7], 2],
                            [
                                'if',
                                ['>', argc, 1030],
                                [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_efs_sapp"], ws],
                                [tailcall, "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        [
                            'let',
                            [[slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                            ['if', ['u>', slen, 67108864], [tailcall, "rt_err_str_big_val"]],
                            ['if', ['u>', slen, 32], ['set!', big, 1]],
                            ['set!', tot, ['+', tot, slen]],
                            ['if', ['u>', tot, 67108864], [tailcall, "rt_err_str_big_val"]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let*',
                    [[totb, i64, ['and', ['+', tot, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                    [
                        'if',
                        ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                        [tailcall, "rt_variadic_string_append", [nil], argc, ['ptr->i64', argv]]
                    ],
                    ['hp-set', nxt],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                        [store, i64, pp, 8, tot],
                        [store, i8, pp, ['+', 16, tot], [trunc, i8, 0]]
                    ],
                    [
                        'if',
                        ['or', ['!=', big, 0], ['u>', tot, 256]],
                        [tailcall, "rt_w1d_str_append_copy_long", cur, argc, argv]
                    ],
                    [tailcall, "rt_w1d_str_append_fill", cur, argc, argv]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_string_join_slow",
            [[lst, val], [sep, val], [tot, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", tot]],
                    [dst, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                    [c2, val, lst],
                    [seplen, i64, [load, i64, ['i64->ptr', ['val->i64', sep]], 6]],
                    [fst, i64, 1]
                ],
                [
                    while,
                    ['==', ['and', ['val->i64', c2], 7], 1],
                    [
                        'if',
                        ['and', ['==', fst, 0], ['>', seplen, 0]],
                        [
                            progn,
                            [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', ['val->i64', sep], 14]], seplen],
                            ['set!', dst, ['+', dst, seplen]]
                        ]
                    ],
                    ['set!', fst, 0],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                            [el, val, [load, val, cp, 8]],
                            [tl, val, [load, val, cp, 16]],
                            [we, i64, ['val->i64', el]],
                            [elen, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['>', elen, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', we, 14]], elen],
                                ['set!', dst, ['+', dst, elen]]
                            ]
                        ],
                        ['set!', c2, tl]
                    ]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_string_join_sb",
            [[lst, val], [sep, val]],
            '->',
            [val],
            ['call-void', "rt_w1d_sb_charge", 1],
            [
                'let',
                [[cur, val, lst], [cnt, i64, 0], [sum, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['call-void', "rt_w1d_sb_charge", 1],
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
                            [[elen, i64, [load, i64, ['i64->ptr', we], 6]]],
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
                        [seplen, i64, [load, i64, ['i64->ptr', ['val->i64', sep]], 6]],
                        [tot, i64, ['+', sum, ['*', ['-', cnt, 1], seplen]]]
                    ],
                    ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                    ['call-void', "rt_w1d_sb_charge", [shr, ['if', ['u>', tot, 67108864], 67108864, tot], 6]],
                    [tailcall, "rt_w1d_string_join_slow", lst, sep, tot]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_join_copy_long",
            [[cur, i64], [lst, val], [sep, val], [seplen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dst, i64, ['+', cur, 16]], [c2, i64, ['val->i64', lst]], [fst, i64, 1]],
                [
                    while,
                    ['==', ['and', c2, 7], 1],
                    [
                        'if',
                        ['and', ['==', fst, 0], ['>', seplen, 0]],
                        [
                            progn,
                            [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', ['val->i64', sep], 14]], seplen],
                            ['set!', dst, ['+', dst, seplen]]
                        ]
                    ],
                    ['set!', fst, 0],
                    [
                        'let*',
                        [
                            [we, i64, ['val->i64', [load, val, ['i64->ptr', c2], 7]]],
                            [elen, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['>', elen, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', we, 14]], elen],
                                ['set!', dst, ['+', dst, elen]]
                            ]
                        ],
                        ['set!', c2, ['val->i64', [load, val, ['i64->ptr', c2], 15]]]
                    ]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ]
    ].

%% Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_join_fill_nosep` .. `rt_w1d_join_nosep` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_09() ->
    [
        [
            routine,
            "rt_w1d_join_fill_nosep",
            [[cur, i64], [lw, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dst, ptr, ['i64->ptr', ['+', cur, 16]]], [c2, i64, lw]],
                [
                    while,
                    ['!=', c2, 7],
                    [
                        'let*',
                        [
                            [we, i64, ['val->i64', [load, val, ['i64->ptr', c2], 7]]],
                            [elen, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['>', elen, 0],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', we, 14]]]],
                                [
                                    'if',
                                    ['>=', elen, 8],
                                    [
                                        'if',
                                        ['<=', elen, 16],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]], [o16, i64, ['-', elen, 16]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, 8, [load, i64, sp, 8]],
                                            [store, i64, dst, o16, [load, i64, sp, o16]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', elen, 4],
                                        [
                                            'let',
                                            [[o4, i64, ['-', elen, 4]]],
                                            [store, i32, dst, 0, [load, i32, sp, 0]],
                                            [store, i32, dst, o4, [load, i32, sp, o4]]
                                        ],
                                        [
                                            progn,
                                            [store, i8, dst, 0, [load, i8, sp, 0]],
                                            ['if', ['>', elen, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                            ['if', ['>', elen, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                        ]
                                    ]
                                ],
                                ['set!', dst, ['ptr+', dst, elen]]
                            ]
                        ]
                    ],
                    ['set!', c2, ['val->i64', [load, val, ['i64->ptr', c2], 15]]]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_join_nosep",
            [[lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[lw, i64, ['val->i64', lst]]],
                ['if', ['==', lw, 7], [ret, [data, "rt_d_empty"]]],
                ['if', ['!=', ['and', lw, 7], 1], [tailcall, "rt_err_pair_val"]],
                [
                    'let',
                    [[tl0, i64, ['val->i64', [load, val, ['i64->ptr', lw], 15]]]],
                    [
                        'if',
                        ['==', tl0, 7],
                        [
                            'let',
                            [[el0, val, [load, val, ['i64->ptr', lw], 7]]],
                            ['if', ['!=', ['and', ['val->i64', el0], 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [ret, el0]
                        ]
                    ]
                ],
                [
                    'let',
                    [[c, i64, lw], [tot, i64, 0], [big, i64, 0]],
                    [
                        while,
                        ['==', ['and', c, 7], 1],
                        [
                            'let',
                            [[we, i64, ['val->i64', [load, val, ['i64->ptr', c], 7]]]],
                            ['if', ['!=', ['and', we, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [
                                'let',
                                [[elen, i64, [load, i64, ['i64->ptr', we], 6]]],
                                ['if', ['u>', elen, 67108864], [tailcall, "rt_err_str_big_val"]],
                                ['if', ['u>', elen, 32], ['set!', big, 1]],
                                ['set!', tot, ['+', tot, elen]],
                                ['if', ['u>', tot, 67108864], [tailcall, "rt_err_str_big_val"]]
                            ]
                        ],
                        ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]]
                    ],
                    ['if', ['!=', c, 7], [tailcall, "rt_err_pair_val"]],
                    ['if', ['==', tot, 0], [ret, [data, "rt_d_empty"]]],
                    [
                        'let*',
                        [[totb, i64, ['and', ['+', tot, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_string_join_slow", ['i64->val', lw], [data, "rt_d_empty"], tot]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, pp, 8, tot],
                            [store, i8, pp, ['+', 16, tot], [trunc, i8, 0]]
                        ],
                        [
                            'if',
                            ['or', ['!=', big, 0], ['u>', tot, 1024]],
                            [tailcall, "rt_w1d_join_copy_long", cur, ['i64->val', lw], [data, "rt_d_empty"], 0]
                        ],
                        [tailcall, "rt_w1d_join_fill_nosep", cur, lw]
                    ]
                ]
            ]
        ]
    ].

%% Part 10 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_join_fill_sep1` .. `rt_w1d_join_sep1` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_10() ->
    [
        [
            routine,
            "rt_w1d_join_fill_sep1",
            [[cur, i64], [lw, i64], [sepb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [dst, ptr, ['i64->ptr', ['+', cur, 16]]],
                    [w0, i64, ['val->i64', [load, val, ['i64->ptr', lw], 7]]],
                    [e0, i64, [load, i64, ['i64->ptr', w0], 6]],
                    [c2, i64, ['val->i64', [load, val, ['i64->ptr', lw], 15]]]
                ],
                [
                    'if',
                    ['>', e0, 0],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', w0, 14]]]],
                        [
                            'if',
                            ['>=', e0, 8],
                            [
                                'if',
                                ['<=', e0, 16],
                                [
                                    'let',
                                    [[o8, i64, ['-', e0, 8]]],
                                    [store, i64, dst, 0, [load, i64, sp, 0]],
                                    [store, i64, dst, o8, [load, i64, sp, o8]]
                                ],
                                [
                                    'let',
                                    [[o8, i64, ['-', e0, 8]], [o16, i64, ['-', e0, 16]]],
                                    [store, i64, dst, 0, [load, i64, sp, 0]],
                                    [store, i64, dst, 8, [load, i64, sp, 8]],
                                    [store, i64, dst, o16, [load, i64, sp, o16]],
                                    [store, i64, dst, o8, [load, i64, sp, o8]]
                                ]
                            ],
                            [
                                'if',
                                ['>=', e0, 4],
                                [
                                    'let',
                                    [[o4, i64, ['-', e0, 4]]],
                                    [store, i32, dst, 0, [load, i32, sp, 0]],
                                    [store, i32, dst, o4, [load, i32, sp, o4]]
                                ],
                                [
                                    progn,
                                    [store, i8, dst, 0, [load, i8, sp, 0]],
                                    ['if', ['>', e0, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                    ['if', ['>', e0, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                ]
                            ]
                        ],
                        ['set!', dst, ['ptr+', dst, e0]]
                    ]
                ],
                [
                    while,
                    ['!=', c2, 7],
                    [store, i8, dst, 0, [trunc, i8, sepb]],
                    ['set!', dst, ['ptr+', dst, 1]],
                    [
                        'let*',
                        [
                            [we, i64, ['val->i64', [load, val, ['i64->ptr', c2], 7]]],
                            [elen, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['>', elen, 0],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', we, 14]]]],
                                [
                                    'if',
                                    ['>=', elen, 8],
                                    [
                                        'if',
                                        ['<=', elen, 16],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]], [o16, i64, ['-', elen, 16]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, 8, [load, i64, sp, 8]],
                                            [store, i64, dst, o16, [load, i64, sp, o16]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', elen, 4],
                                        [
                                            'let',
                                            [[o4, i64, ['-', elen, 4]]],
                                            [store, i32, dst, 0, [load, i32, sp, 0]],
                                            [store, i32, dst, o4, [load, i32, sp, o4]]
                                        ],
                                        [
                                            progn,
                                            [store, i8, dst, 0, [load, i8, sp, 0]],
                                            ['if', ['>', elen, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                            ['if', ['>', elen, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                        ]
                                    ]
                                ],
                                ['set!', dst, ['ptr+', dst, elen]]
                            ]
                        ]
                    ],
                    ['set!', c2, ['val->i64', [load, val, ['i64->ptr', c2], 15]]]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_join_sep1",
            [[lst, val], [sepb, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[lw, i64, ['val->i64', lst]]],
                ['if', ['==', lw, 7], [ret, [data, "rt_d_empty"]]],
                ['if', ['!=', ['and', lw, 7], 1], [tailcall, "rt_err_pair_val"]],
                [
                    'let',
                    [[tl0, i64, ['val->i64', [load, val, ['i64->ptr', lw], 15]]]],
                    [
                        'if',
                        ['==', tl0, 7],
                        [
                            'let',
                            [[el0, val, [load, val, ['i64->ptr', lw], 7]]],
                            ['if', ['!=', ['and', ['val->i64', el0], 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [ret, el0]
                        ]
                    ]
                ],
                [
                    'let',
                    [[c, i64, lw], [tot, i64, -1], [big, i64, 0]],
                    [
                        while,
                        ['==', ['and', c, 7], 1],
                        [
                            'let',
                            [[we, i64, ['val->i64', [load, val, ['i64->ptr', c], 7]]]],
                            ['if', ['!=', ['and', we, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [
                                'let',
                                [[elen, i64, [load, i64, ['i64->ptr', we], 6]]],
                                ['if', ['u>', elen, 67108864], [tailcall, "rt_err_str_big_val"]],
                                ['if', ['u>', elen, 32], ['set!', big, 1]],
                                ['set!', tot, ['+', ['+', tot, elen], 1]],
                                ['if', ['u>', tot, 67108864], [tailcall, "rt_err_str_big_val"]]
                            ]
                        ],
                        ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]]
                    ],
                    ['if', ['!=', c, 7], [tailcall, "rt_err_pair_val"]],
                    [
                        'let*',
                        [[totb, i64, ['and', ['+', tot, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [
                                'let',
                                [[sep1, val, ['i64->val', ['or', ['+', ['val->i64', [data, "rt_d_byte_strs"]], ['*', sepb, 24]], 2]]]],
                                [tailcall, "rt_w1d_string_join_slow", ['i64->val', lw], sep1, tot]
                            ]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, pp, 8, tot],
                            [store, i8, pp, ['+', 16, tot], [trunc, i8, 0]]
                        ],
                        [
                            'if',
                            ['or', ['!=', big, 0], ['u>', tot, 1024]],
                            [
                                'let',
                                [[sep1, val, ['i64->val', ['or', ['+', ['val->i64', [data, "rt_d_byte_strs"]], ['*', sepb, 24]], 2]]]],
                                [tailcall, "rt_w1d_join_copy_long", cur, ['i64->val', lw], sep1, 1]
                            ]
                        ],
                        [tailcall, "rt_w1d_join_fill_sep1", cur, lw, sepb]
                    ]
                ]
            ]
        ]
    ].

%% Part 11 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_join_fill_sepN` .. `rt_b_string_join` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_11() ->
    [
        [
            routine,
            "rt_w1d_join_fill_sepN",
            [[cur, i64], [lw, i64], [wsep, i64], [seplen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [dst, ptr, ['i64->ptr', ['+', cur, 16]]],
                    [w0, i64, ['val->i64', [load, val, ['i64->ptr', lw], 7]]],
                    [e0, i64, [load, i64, ['i64->ptr', w0], 6]],
                    [c2, i64, ['val->i64', [load, val, ['i64->ptr', lw], 15]]]
                ],
                [
                    'if',
                    ['>', e0, 0],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', w0, 14]]]],
                        [
                            'if',
                            ['>=', e0, 8],
                            [
                                'if',
                                ['<=', e0, 16],
                                [
                                    'let',
                                    [[o8, i64, ['-', e0, 8]]],
                                    [store, i64, dst, 0, [load, i64, sp, 0]],
                                    [store, i64, dst, o8, [load, i64, sp, o8]]
                                ],
                                [
                                    'let',
                                    [[o8, i64, ['-', e0, 8]], [o16, i64, ['-', e0, 16]]],
                                    [store, i64, dst, 0, [load, i64, sp, 0]],
                                    [store, i64, dst, 8, [load, i64, sp, 8]],
                                    [store, i64, dst, o16, [load, i64, sp, o16]],
                                    [store, i64, dst, o8, [load, i64, sp, o8]]
                                ]
                            ],
                            [
                                'if',
                                ['>=', e0, 4],
                                [
                                    'let',
                                    [[o4, i64, ['-', e0, 4]]],
                                    [store, i32, dst, 0, [load, i32, sp, 0]],
                                    [store, i32, dst, o4, [load, i32, sp, o4]]
                                ],
                                [
                                    progn,
                                    [store, i8, dst, 0, [load, i8, sp, 0]],
                                    ['if', ['>', e0, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                    ['if', ['>', e0, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                ]
                            ]
                        ],
                        ['set!', dst, ['ptr+', dst, e0]]
                    ]
                ],
                [
                    while,
                    ['!=', c2, 7],
                    [
                        'let',
                        [[ssp, ptr, ['i64->ptr', ['+', wsep, 14]]]],
                        [
                            'if',
                            ['>=', seplen, 8],
                            [
                                'let',
                                [[so8, i64, ['-', seplen, 8]]],
                                [store, i64, dst, 0, [load, i64, ssp, 0]],
                                [store, i64, dst, so8, [load, i64, ssp, so8]]
                            ],
                            [
                                'if',
                                ['>=', seplen, 4],
                                [
                                    'let',
                                    [[so4, i64, ['-', seplen, 4]]],
                                    [store, i32, dst, 0, [load, i32, ssp, 0]],
                                    [store, i32, dst, so4, [load, i32, ssp, so4]]
                                ],
                                [
                                    progn,
                                    [store, i8, dst, 0, [load, i8, ssp, 0]],
                                    [store, i8, dst, 1, [load, i8, ssp, 1]],
                                    ['if', ['>', seplen, 2], [store, i8, dst, 2, [load, i8, ssp, 2]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', dst, ['ptr+', dst, seplen]],
                    [
                        'let*',
                        [
                            [we, i64, ['val->i64', [load, val, ['i64->ptr', c2], 7]]],
                            [elen, i64, [load, i64, ['i64->ptr', we], 6]]
                        ],
                        [
                            'if',
                            ['>', elen, 0],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', we, 14]]]],
                                [
                                    'if',
                                    ['>=', elen, 8],
                                    [
                                        'if',
                                        ['<=', elen, 16],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ],
                                        [
                                            'let',
                                            [[o8, i64, ['-', elen, 8]], [o16, i64, ['-', elen, 16]]],
                                            [store, i64, dst, 0, [load, i64, sp, 0]],
                                            [store, i64, dst, 8, [load, i64, sp, 8]],
                                            [store, i64, dst, o16, [load, i64, sp, o16]],
                                            [store, i64, dst, o8, [load, i64, sp, o8]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['>=', elen, 4],
                                        [
                                            'let',
                                            [[o4, i64, ['-', elen, 4]]],
                                            [store, i32, dst, 0, [load, i32, sp, 0]],
                                            [store, i32, dst, o4, [load, i32, sp, o4]]
                                        ],
                                        [
                                            progn,
                                            [store, i8, dst, 0, [load, i8, sp, 0]],
                                            ['if', ['>', elen, 1], [store, i8, dst, 1, [load, i8, sp, 1]]],
                                            ['if', ['>', elen, 2], [store, i8, dst, 2, [load, i8, sp, 2]]]
                                        ]
                                    ]
                                ],
                                ['set!', dst, ['ptr+', dst, elen]]
                            ]
                        ]
                    ],
                    ['set!', c2, ['val->i64', [load, val, ['i64->ptr', c2], 15]]]
                ],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1d_join_sepN",
            [[lst, val], [sep, val], [seplen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[lw, i64, ['val->i64', lst]], [wsep, i64, ['val->i64', sep]]],
                ['if', ['==', lw, 7], [ret, [data, "rt_d_empty"]]],
                ['if', ['!=', ['and', lw, 7], 1], [tailcall, "rt_err_pair_val"]],
                [
                    'let',
                    [[tl0, i64, ['val->i64', [load, val, ['i64->ptr', lw], 15]]]],
                    [
                        'if',
                        ['==', tl0, 7],
                        [
                            'let',
                            [[el0, val, [load, val, ['i64->ptr', lw], 7]]],
                            ['if', ['!=', ['and', ['val->i64', el0], 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [ret, el0]
                        ]
                    ]
                ],
                ['if', ['u>', seplen, 67108864], [tailcall, "rt_err_str_big_val"]],
                [
                    'let',
                    [[c, i64, lw], [tot, i64, ['-', 0, seplen]], [big, i64, 0]],
                    [
                        while,
                        ['==', ['and', c, 7], 1],
                        [
                            'let',
                            [[we, i64, ['val->i64', [load, val, ['i64->ptr', c], 7]]]],
                            ['if', ['!=', ['and', we, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                            [
                                'let',
                                [[elen, i64, [load, i64, ['i64->ptr', we], 6]]],
                                ['if', ['u>', elen, 67108864], [tailcall, "rt_err_str_big_val"]],
                                ['if', ['u>', elen, 32], ['set!', big, 1]],
                                ['set!', tot, ['+', ['+', tot, elen], seplen]],
                                ['if', ['>', tot, 67108864], [tailcall, "rt_err_str_big_val"]]
                            ]
                        ],
                        ['set!', c, ['val->i64', [load, val, ['i64->ptr', c], 15]]]
                    ],
                    ['if', ['!=', c, 7], [tailcall, "rt_err_pair_val"]],
                    [
                        'let*',
                        [[totb, i64, ['and', ['+', tot, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_string_join_slow", ['i64->val', lw], ['i64->val', wsep], tot]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, pp, 8, tot],
                            [store, i8, pp, ['+', 16, tot], [trunc, i8, 0]]
                        ],
                        [
                            'if',
                            ['or', ['!=', big, 0], ['u>', tot, 1024], ['u>', seplen, 16]],
                            [tailcall, "rt_w1d_join_copy_long", cur, ['i64->val', lw], ['i64->val', wsep], seplen]
                        ],
                        [tailcall, "rt_w1d_join_fill_sepN", cur, lw, wsep, seplen]
                    ]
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
                'let',
                [[wsep, i64, ['val->i64', sep]]],
                ['if', ['!=', ['and', wsep, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_string_join_sb", lst, sep]],
                [
                    'let',
                    [[seplen, i64, [load, i64, ['i64->ptr', wsep], 6]]],
                    ['if', ['==', seplen, 0], [tailcall, "rt_w1d_join_nosep", lst]],
                    [
                        'if',
                        ['==', seplen, 1],
                        [tailcall, "rt_w1d_join_sep1", lst, [zext, i64, [load, i8, ['i64->ptr', wsep], 14]]]
                    ],
                    [tailcall, "rt_w1d_join_sepN", lst, sep, seplen]
                ]
            ]
        ]
    ].

%% Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_12() ->
    [
        [
            routine,
            "rt_w1d_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]],
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [ov, i64, ['-', ['val->i64', v], 5]]
                ],
                [memcpy, ['i64->ptr', p], ['i64->ptr', ov], totb],
                [storex, val, ['i64->ptr', p], i, 8, 16, val_v],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_vec_set_long",
            [[cur, i64], [ov, i64], [totb, i64], [i, i64], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [memcpy, ['i64->ptr', cur], ['i64->ptr', ov], totb],
            [storex, val, ['i64->ptr', cur], i, 8, 16, val_v],
            [ret, ['i64->val', ['or', cur, 5]]]
        ],
        [
            routine,
            "rt_b_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [wi, i64, ['val->i64', idx]]],
                ['if', ['!=', ['and', wv, 7], 5], [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_vset"], wv]],
                [
                    'let*',
                    [[ov, i64, ['-', wv, 5]], [sub, i64, ['and', [load, i64, ['i64->ptr', ov], 0], 248]]],
                    ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [tailcall, "rt_vec_set_raw", v, idx, val_v, sub]],
                    ['if', ['!=', sub, 104], [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_vset"], wv]],
                    ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[totb, i64, ['+', 16, [shl, n, 3]]]],
                            ['if', ['u>', ['+', ['hp-get'], totb], ['hl-get']], [tailcall, "rt_w1d_vec_set_slow", v, i, val_v]],
                            [
                                'let',
                                [[cur, i64, ['hp-get']]],
                                ['hp-set', ['+', cur, totb]],
                                [
                                    'if',
                                    ['u>', totb, 64],
                                    [tailcall, "rt_w1d_vec_set_long", cur, ['-', ['val->i64', v], 5], totb, i, val_v]
                                ],
                                [
                                    'let',
                                    [[dp, ptr, ['i64->ptr', cur]], [sp, ptr, ['i64->ptr', ['-', ['val->i64', v], 5]]]],
                                    [
                                        'if',
                                        ['u<=', totb, 32],
                                        [
                                            progn,
                                            [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                            [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                        ],
                                        [
                                            progn,
                                            [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                            [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                            [vstore, [vec, i8, 16], dp, ['-', totb, 32], [vload, [vec, i8, 16], sp, ['-', totb, 32]]],
                                            [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                        ]
                                    ]
                                ],
                                [storex, val, ['i64->ptr', cur], i, 8, 16, val_v],
                                [ret, ['i64->val', ['+', cur, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_append",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['<=', argc, 0], [ret, [nil]]],
            ['if', ['==', argc, 1], [ret, [load, val, argv, 0]]],
            [
                'if',
                ['and', ['==', argc, 2], ['!=', ['tc-load', sandbox], 2]],
                [
                    'let*',
                    [[a, val, [load, val, argv, 0]], [b, val, [load, val, argv, 8]], [c0, i64, ['val->i64', a]]],
                    ['if', ['!=', ['and', c0, 7], 1], [ret, b]],
                    [
                        'let',
                        [[n, i64, 0]],
                        [
                            while,
                            ['and', ['==', ['and', c0, 7], 1], ['<=', n, 33554432]],
                            ['set!', n, ['+', n, 1]],
                            ['set!', c0, ['val->i64', [load, val, ['i64->ptr', ['-', c0, 1]], 16]]]
                        ],
                        [
                            'if',
                            ['<=', n, 33554432],
                            [
                                'let*',
                                [
                                    [totb, i64, ['*', n, 24]],
                                    [hp0, i64, ['hp-get']],
                                    [hlim, i64, ['hl-get']],
                                    [nxt, i64, ['+', hp0, totb]]
                                ],
                                [
                                    'if',
                                    ['and', ['u>=', nxt, hp0], ['u<=', nxt, hlim]],
                                    [
                                        progn,
                                        ['hp-set', nxt],
                                        [
                                            'let',
                                            [[wp, i64, hp0], [c1, i64, ['val->i64', a]]],
                                            [
                                                while,
                                                ['u<', wp, nxt],
                                                [
                                                    'let*',
                                                    [
                                                        [cp, ptr, ['i64->ptr', ['-', c1, 1]]],
                                                        [hd, val, [load, val, cp, 8]],
                                                        [tl, i64, ['val->i64', [load, val, cp, 16]]],
                                                        [wpp, ptr, ['i64->ptr', wp]],
                                                        [nwp, i64, ['+', wp, 24]]
                                                    ],
                                                    [store, i64, wpp, 0, 6152],
                                                    [store, val, wpp, 8, hd],
                                                    [store, val, wpp, 16, ['i64->val', ['or', nwp, 1]]],
                                                    ['set!', wp, nwp],
                                                    ['set!', c1, tl]
                                                ]
                                            ],
                                            [store, val, ['i64->ptr', ['-', wp, 24]], 16, b],
                                            [ret, ['i64->val', ['or', hp0, 1]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_variadic_append", [nil], argc, ['ptr->i64', argv]]
        ],
        [
            routine,
            "rt_w1d_nth_sb",
            [[i, i64], [lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['val->i64', lst]], ['rem', i64, i]],
                [
                    while,
                    ['and', ['>', 'rem', 0], ['==', ['and', cur, 7], 1]],
                    ['if', ['==', ['and', 'rem', 63], 0], ['call-void', "rt_sb_charge", 1]],
                    ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]],
                    ['set!', 'rem', ['-', 'rem', 1]]
                ],
                ['if', ['==', ['and', cur, 7], 1], [ret, [load, val, ['i64->ptr', ['-', cur, 1]], 8]], [ret, [nil]]]
            ]
        ]
    ].

%% Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_13() ->
    [
        [
            routine,
            "rt_b_nth",
            [[idx, val], [lst, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', idx]], [cur, i64, ['val->i64', lst]]],
                ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'if',
                    ['u>=', wi, 512],
                    [
                        'if',
                        ['<', wi, 0],
                        [ret, [nil]],
                        ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_nth_sb", [sar, wi, 3], lst]]
                    ]
                ],
                ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                ['if', ['==', wi, 0], [ret, [load, val, ['i64->ptr', cur], 7]]],
                ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                ['if', ['==', wi, 8], [ret, [load, val, ['i64->ptr', cur], 7]]],
                ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                ['if', ['==', wi, 16], [ret, [load, val, ['i64->ptr', cur], 7]]],
                ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                ['if', ['==', wi, 24], [ret, [load, val, ['i64->ptr', cur], 7]]],
                [
                    'let',
                    [[i, i64, ['-', [sar, wi, 3], 3]]],
                    [
                        while,
                        ['and', ['>=', i, 4], ['==', ['and', ['-', cur, 1], 7], 0]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [ret, [nil]]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', i, ['-', i, 4]]
                    ],
                    [
                        while,
                        ['and', ['>', i, 0], ['==', ['and', ['-', cur, 1], 7], 0]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', i, ['-', i, 1]]
                    ],
                    ['if', ['==', ['and', ['-', cur, 1], 7], 0], [ret, [load, val, ['i64->ptr', cur], 7]], [ret, [nil]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_length_sb",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, ['val->i64', v]], [cnt, i64, 0]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['if', ['==', ['and', cnt, 63], 0], ['call-void', "rt_sb_charge", 1]],
                    ['set!', cur, ['val->i64', [load, val, ['i64->ptr', ['-', cur, 1]], 16]]]
                ],
                [ret, ['fix-word', [shl, cnt, 3]]]
            ]
        ],
        [
            routine,
            "rt_b_length",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', w, 2]], 8], 3]]]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let*',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]], [sub, i64, ['and', hdr, 248]]],
                        ['if', ['==', sub, 104], [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', ['-', w, 5]], 8], 3]]]],
                        ['if', ['or', ['==', sub, 120], ['==', sub, 152]], [ret, ['fix-word', ['-', [shr, hdr, 8], 8]]]]
                    ]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_length_sb", v]],
                [
                    'let',
                    [[cur, i64, w], [cnt, i64, 0]],
                    [
                        while,
                        ['==', ['and', ['-', cur, 1], 7], 0],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [break]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [break]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', cnt, ['+', cnt, 1]],
                        ['if', ['!=', ['and', ['-', cur, 1], 7], 0], [break]],
                        ['set!', cur, ['val->i64', [load, val, ['i64->ptr', cur], 15]]],
                        ['set!', cnt, ['+', cnt, 1]]
                    ],
                    [ret, ['fix-word', [shl, cnt, 3]]]
                ]
            ]
        ]
    ].

%% Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_b_reverse`, verbatim in template order.
% local
xa_air_rt_w1d_poly_part_14() ->
    [
        [
            routine,
            "rt_b_reverse",
            [[lst, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_reverse_onto", lst, [nil]]],
            [
                'let',
                [[c1, i64, ['val->i64', lst]]],
                ['if', ['!=', ['and', ['-', c1, 1], 7], 0], [ret, [nil]]],
                [
                    'let',
                    [[t1, i64, ['val->i64', [load, val, ['i64->ptr', c1], 15]]]],
                    [
                        'if',
                        ['!=', ['and', ['-', t1, 1], 7], 0],
                        [
                            'let*',
                            [[hp0, i64, ['hp-get']], [nxt, i64, ['+', hp0, 24]]],
                            ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_reverse_onto", lst, [nil]]],
                            ['hp-set', nxt],
                            [
                                'let',
                                [[wpp, ptr, ['i64->ptr', hp0]]],
                                [store, i64, wpp, 0, 6152],
                                [store, val, wpp, 8, [load, val, ['i64->ptr', c1], 7]],
                                [store, i64, wpp, 16, 7],
                                [ret, ['i64->val', ['+', hp0, 1]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[t2, i64, ['val->i64', [load, val, ['i64->ptr', t1], 15]]]],
                        [
                            'if',
                            ['!=', ['and', ['-', t2, 1], 7], 0],
                            [
                                'let*',
                                [[hp0, i64, ['hp-get']], [nxt, i64, ['+', hp0, 48]]],
                                ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_reverse_onto", lst, [nil]]],
                                ['hp-set', nxt],
                                [
                                    'let',
                                    [[wpp, ptr, ['i64->ptr', hp0]]],
                                    [store, i64, wpp, 0, 6152],
                                    [store, val, wpp, 8, [load, val, ['i64->ptr', c1], 7]],
                                    [store, i64, wpp, 16, 7],
                                    [store, i64, wpp, 24, 6152],
                                    [store, val, wpp, 32, [load, val, ['i64->ptr', t1], 7]],
                                    [store, i64, wpp, 40, ['+', hp0, 1]],
                                    [ret, ['i64->val', ['+', hp0, 25]]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[hp0, i64, ['hp-get']], [lim, i64, ['hl-get']], [wp, i64, ['+', hp0, 48]]],
                            ['if', ['u>', wp, lim], [tailcall, "rt_reverse_onto", lst, [nil]]],
                            [
                                'let',
                                [[wpp, ptr, ['i64->ptr', hp0]], [hdr, i64, 6152]],
                                [store, i64, wpp, 0, hdr],
                                [store, val, wpp, 8, [load, val, ['i64->ptr', c1], 7]],
                                [store, i64, wpp, 16, 7],
                                [store, i64, wpp, 24, hdr],
                                [store, val, wpp, 32, [load, val, ['i64->ptr', t1], 7]],
                                [store, i64, wpp, 40, ['+', hp0, 1]],
                                [
                                    'let',
                                    [[c, i64, t2]],
                                    [
                                        while,
                                        ['u<=', ['+', wp, 96], lim],
                                        [
                                            'let*',
                                            [
                                                [w, ptr, ['i64->ptr', wp]],
                                                [cn1, i64, ['val->i64', [load, val, ['i64->ptr', c], 15]]],
                                                [v0, val, [load, val, ['i64->ptr', c], 7]]
                                            ],
                                            [store, i64, w, 0, hdr],
                                            [store, val, w, 8, v0],
                                            [store, i64, w, 16, ['-', wp, 23]],
                                            [
                                                'if',
                                                ['!=', ['and', ['-', cn1, 1], 7], 0],
                                                [progn, ['hp-set', ['+', wp, 24]], [ret, ['i64->val', ['+', wp, 1]]]]
                                            ],
                                            [
                                                'let',
                                                [
                                                    [cn2, i64, ['val->i64', [load, val, ['i64->ptr', cn1], 15]]],
                                                    [v1, val, [load, val, ['i64->ptr', cn1], 7]]
                                                ],
                                                [store, i64, w, 24, hdr],
                                                [store, val, w, 32, v1],
                                                [store, i64, w, 40, ['+', wp, 1]],
                                                [
                                                    'if',
                                                    ['!=', ['and', ['-', cn2, 1], 7], 0],
                                                    [progn, ['hp-set', ['+', wp, 48]], [ret, ['i64->val', ['+', wp, 25]]]]
                                                ],
                                                [
                                                    'let',
                                                    [
                                                        [cn3, i64, ['val->i64', [load, val, ['i64->ptr', cn2], 15]]],
                                                        [v2, val, [load, val, ['i64->ptr', cn2], 7]]
                                                    ],
                                                    [store, i64, w, 48, hdr],
                                                    [store, val, w, 56, v2],
                                                    [store, i64, w, 64, ['+', wp, 25]],
                                                    [
                                                        'if',
                                                        ['!=', ['and', ['-', cn3, 1], 7], 0],
                                                        [progn, ['hp-set', ['+', wp, 72]], [ret, ['i64->val', ['+', wp, 49]]]]
                                                    ],
                                                    [
                                                        'let',
                                                        [
                                                            [cn4, i64, ['val->i64', [load, val, ['i64->ptr', cn3], 15]]],
                                                            [v3, val, [load, val, ['i64->ptr', cn3], 7]]
                                                        ],
                                                        [store, i64, w, 72, hdr],
                                                        [store, val, w, 80, v3],
                                                        [store, i64, w, 88, ['+', wp, 49]],
                                                        ['set!', wp, ['+', wp, 96]],
                                                        ['set!', c, cn4],
                                                        [
                                                            'if',
                                                            ['!=', ['and', ['-', c, 1], 7], 0],
                                                            [progn, ['hp-set', wp], [ret, ['i64->val', ['-', wp, 23]]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let',
                                            [[nxt1, i64, ['+', wp, 24]]],
                                            [
                                                'if',
                                                ['u>', nxt1, lim],
                                                [progn, ['hp-set', wp], [tailcall, "rt_reverse_onto", ['i64->val', c], ['i64->val', ['-', wp, 23]]]]
                                            ],
                                            [
                                                'let*',
                                                [
                                                    [w, ptr, ['i64->ptr', wp]],
                                                    [cn, i64, ['val->i64', [load, val, ['i64->ptr', c], 15]]],
                                                    [v, val, [load, val, ['i64->ptr', c], 7]]
                                                ],
                                                [store, i64, w, 0, hdr],
                                                [store, val, w, 8, v],
                                                [store, i64, w, 16, ['-', wp, 23]],
                                                ['set!', wp, nxt1],
                                                ['set!', c, cn],
                                                [
                                                    'if',
                                                    ['!=', ['and', ['-', c, 1], 7], 0],
                                                    [progn, ['hp-set', wp], [ret, ['i64->val', ['-', wp, 23]]]]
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

%% Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_15() ->
    [
        [
            routine,
            "rt_w1d_big_to_str",
            [[x, val]],
            '->',
            [val],
            [
                'let',
                [[nl, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', x], 6]], 16]]],
                ['if', ['<=', nl, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let*',
                    [
                        [max_dig, i64, ['+', ['*', nl, 10], 2]],
                        [wstr, val, ['if', ['>', nl, 256], [call, "rt_str_alloc", [shl, nl, 2]], [nil]]],
                        [out, val, [call, "rt_str_alloc", max_dig]],
                        [sbuf, i64, ['if', ['<=', nl, 256], ['ptr->i64', [alloca, 1024]], 0]],
                        [wbuf_i, i64, ['if', ['<=', nl, 256], sbuf, ['+', ['-', ['val->i64', wstr], 2], 16]]],
                        [src_i, i64, ['-', ['val->i64', x], 6]],
                        [sign2, i64, [load, i64, ['i64->ptr', src_i], 8]],
                        [wp, i64, max_dig],
                        [rem_nl, i64, nl],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, rem_nl],
                        [storex, i32, ['i64->ptr', wbuf_i], i, 4, 0, [loadx, i32, ['i64->ptr', src_i], i, 4, 24]],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        while,
                        ['>', rem_nl, 0],
                        [
                            'if',
                            ['>', rem_nl, 64],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", [shr, rem_nl, 5]]]
                        ],
                        [
                            'let',
                            [['rem', i64, 0], [k, i64, ['-', rem_nl, 1]]],
                            [
                                while,
                                ['>=', k, 0],
                                [
                                    'let*',
                                    [
                                        [cur, i64, ['or', [shl, 'rem', 32], [zext, i64, [loadx, i32, ['i64->ptr', wbuf_i], k, 4, 0]]]],
                                        [q, i64, [udiv, cur, 10]]
                                    ],
                                    ['set!', 'rem', [urem, cur, 10]],
                                    [storex, i32, ['i64->ptr', wbuf_i], k, 4, 0, [trunc, i32, q]]
                                ],
                                ['set!', k, ['-', k, 1]]
                            ],
                            [
                                while,
                                ['and', ['>', rem_nl, 0], ['==', [loadx, i32, ['i64->ptr', wbuf_i], ['-', rem_nl, 1], 4, 0], 0]],
                                ['set!', rem_nl, ['-', rem_nl, 1]]
                            ],
                            ['set!', wp, ['-', wp, 1]],
                            [store, i8, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], wp, [trunc, i8, ['+', 'rem', 48]]]
                        ]
                    ],
                    [
                        'if',
                        ['<', sign2, 0],
                        [
                            progn,
                            ['set!', wp, ['-', wp, 1]],
                            [store, i8, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], wp, [trunc, i8, 45]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [dlen, i64, ['-', max_dig, wp]],
                            [res, val, [call, "rt_str_alloc", dlen]],
                            [ro, i64, ['-', ['val->i64', res], 2]],
                            [oo, i64, ['-', ['val->i64', out], 2]]
                        ],
                        [memcpy, ['i64->ptr', ['+', ro, 16]], ['i64->ptr', ['+', ['+', oo, 16], wp]], dlen],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_quote_bytes",
            [[s_or_sl, val], [is_slice, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [
                        slen,
                        i64,
                        [
                            'if',
                            ['==', is_slice, 0],
                            [load, i64, ['i64->ptr', ['-', ['val->i64', s_or_sl], 2]], 8],
                            [load, i64, ['i64->ptr', ['-', ['val->i64', s_or_sl], 5]], 24]
                        ]
                    ],
                    [extra, i64, 2],
                    [src0, i64, 0]
                ],
                [
                    'if',
                    ['==', is_slice, 0],
                    ['set!', src0, ['+', ['-', ['val->i64', s_or_sl], 2], 16]],
                    [
                        'let*',
                        [[sp, ptr, ['i64->ptr', ['-', ['val->i64', s_or_sl], 5]]], [bs, val, [load, val, sp, 8]]],
                        ['set!', src0, ['+', ['-', ['val->i64', bs], 2], ['+', 16, [load, i64, sp, 16]]]]
                    ]
                ],
                [
                    'let',
                    [[p0, ptr, ['i64->ptr', src0]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, p0, i]]]],
                            [
                                'if',
                                ['or', ['==', c, 34], ['==', c, 92], ['==', c, 10], ['==', c, 9], ['==', c, 13]],
                                ['set!', extra, ['+', extra, 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [out, val, [call, "rt_str_alloc", ['+', slen, extra]]],
                        [oo, i64, ['-', ['val->i64', out], 2]],
                        [src1, i64, 0]
                    ],
                    [
                        'if',
                        ['==', is_slice, 0],
                        ['set!', src1, ['+', ['-', ['val->i64', s_or_sl], 2], 16]],
                        [
                            'let*',
                            [[sp, ptr, ['i64->ptr', ['-', ['val->i64', s_or_sl], 5]]], [bs, val, [load, val, sp, 8]]],
                            ['set!', src1, ['+', ['-', ['val->i64', bs], 2], ['+', 16, [load, i64, sp, 16]]]]
                        ]
                    ],
                    [
                        'let',
                        [[p1, ptr, ['i64->ptr', src1]], [op, ptr, ['i64->ptr', ['+', oo, 16]]], [wp, i64, 1], [j, i64, 0]],
                        [store, i8, op, 0, [trunc, i8, 34]],
                        [
                            while,
                            ['<', j, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, p1, j]]]],
                                [
                                    'if',
                                    ['or', ['==', c, 34], ['==', c, 92]],
                                    [
                                        progn,
                                        [store, i8, op, wp, [trunc, i8, 92]],
                                        [store, i8, op, ['+', wp, 1], [trunc, i8, c]],
                                        ['set!', wp, ['+', wp, 2]]
                                    ],
                                    [
                                        'if',
                                        ['==', c, 10],
                                        [
                                            progn,
                                            [store, i8, op, wp, [trunc, i8, 92]],
                                            [store, i8, op, ['+', wp, 1], [trunc, i8, 110]],
                                            ['set!', wp, ['+', wp, 2]]
                                        ],
                                        [
                                            'if',
                                            ['==', c, 9],
                                            [
                                                progn,
                                                [store, i8, op, wp, [trunc, i8, 92]],
                                                [store, i8, op, ['+', wp, 1], [trunc, i8, 116]],
                                                ['set!', wp, ['+', wp, 2]]
                                            ],
                                            [
                                                'if',
                                                ['==', c, 13],
                                                [
                                                    progn,
                                                    [store, i8, op, wp, [trunc, i8, 92]],
                                                    [store, i8, op, ['+', wp, 1], [trunc, i8, 114]],
                                                    ['set!', wp, ['+', wp, 2]]
                                                ],
                                                [progn, [store, i8, op, wp, [trunc, i8, c]], ['set!', wp, ['+', wp, 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [store, i8, op, wp, [trunc, i8, 34]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_16() ->
    [
        [
            routine,
            "rt_w1d_fmt_sym",
            [[sym, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [sn, val, [call, "rt_b_symbol_to_string", sym]],
                    [os, i64, ['-', ['val->i64', sn], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', os], 8]]
                ],
                [
                    'if',
                    ['==', slen, 0],
                    [ret, [call, "rt_str_append2", [data, "rt_d_fmt_bar"], [data, "rt_d_fmt_bar"]]]
                ],
                [
                    'let*',
                    [
                        [sp_i, i64, ['+', os, 16]],
                        [lut_i, i64, ['val->i64', [data, "rt_d_lut_delim"]]],
                        [needs_bar, i64, 0],
                        [esc_extra, i64, 0],
                        [c0, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], 0]]],
                        [i, i64, 0]
                    ],
                    ['if', ['==', c0, 35], ['set!', needs_bar, 1]],
                    ['if', ['and', ['==', slen, 1], ['==', c0, 46]], ['set!', needs_bar, 1]],
                    [
                        'if',
                        [
                            'and',
                            ['==', slen, 3],
                            ['==', c0, 110],
                            ['==', [zext, i64, [load, i8, ['i64->ptr', sp_i], 1]], 105],
                            ['==', [zext, i64, [load, i8, ['i64->ptr', sp_i], 2]], 108]
                        ],
                        ['set!', needs_bar, 1]
                    ],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], i]]]],
                            [
                                'if',
                                ['or', ['==', c, 124], ['==', c, 92]],
                                [progn, ['set!', needs_bar, 1], ['set!', esc_extra, ['+', esc_extra, 1]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', [zext, i64, [load, i8, ['i64->ptr', lut_i], c]], 0],
                                        ['and', ['>=', c, 65], ['<=', c, 90]]
                                    ],
                                    ['set!', needs_bar, 1]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['==', needs_bar, 0],
                        [
                            'let',
                            [[k0, i64, ['if', ['and', ['==', c0, 45], ['>', slen, 1]], 1, 0]]],
                            [
                                while,
                                ['<', k0, slen],
                                [
                                    'let',
                                    [[dk, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], k0]]]],
                                    ['if', ['or', ['<', dk, 48], ['>', dk, 57]], [break]]
                                ],
                                ['set!', k0, ['+', k0, 1]]
                            ],
                            [
                                'if',
                                ['==', k0, slen],
                                ['set!', needs_bar, 1],
                                [
                                    'let',
                                    [[p1, i64, ['if', ['or', ['==', c0, 45], ['==', c0, 43]], 1, 0]], [e1, i64, 0]],
                                    ['set!', e1, p1],
                                    [
                                        while,
                                        ['<', e1, slen],
                                        [
                                            'let',
                                            [[d1, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], e1]]]],
                                            ['if', ['or', ['<', d1, 48], ['>', d1, 57]], [break]]
                                        ],
                                        ['set!', e1, ['+', e1, 1]]
                                    ],
                                    [
                                        'if',
                                        ['>', e1, p1],
                                        [
                                            'let',
                                            [[e2, i64, e1], [has_dot, i64, 0], [bad_dot, i64, 0]],
                                            [
                                                'if',
                                                ['and', ['<', e1, slen], ['==', [zext, i64, [load, i8, ['i64->ptr', sp_i], e1]], 46]],
                                                [
                                                    progn,
                                                    ['set!', e2, ['+', e1, 1]],
                                                    [
                                                        while,
                                                        ['<', e2, slen],
                                                        [
                                                            'let',
                                                            [[d2, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], e2]]]],
                                                            ['if', ['or', ['<', d2, 48], ['>', d2, 57]], [break]]
                                                        ],
                                                        ['set!', e2, ['+', e2, 1]]
                                                    ],
                                                    ['if', ['==', e2, ['+', e1, 1]], ['set!', bad_dot, 1], ['set!', has_dot, 1]]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['==', bad_dot, 0],
                                                [
                                                    'let',
                                                    [[e3, i64, e2], [has_exp, i64, 0]],
                                                    [
                                                        'if',
                                                        ['<', e2, slen],
                                                        [
                                                            'let',
                                                            [[ce, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], e2]]]],
                                                            [
                                                                'if',
                                                                ['or', ['==', ce, 101], ['==', ce, 69]],
                                                                [
                                                                    'let',
                                                                    [[j, i64, ['+', e2, 1]]],
                                                                    [
                                                                        'if',
                                                                        ['<', j, slen],
                                                                        [
                                                                            'let',
                                                                            [[cs, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], j]]]],
                                                                            ['if', ['or', ['==', cs, 45], ['==', cs, 43]], ['set!', j, ['+', j, 1]]]
                                                                        ]
                                                                    ],
                                                                    ['set!', e3, j],
                                                                    [
                                                                        while,
                                                                        ['<', e3, slen],
                                                                        [
                                                                            'let',
                                                                            [[d3, i64, [zext, i64, [load, i8, ['i64->ptr', sp_i], e3]]]],
                                                                            ['if', ['or', ['<', d3, 48], ['>', d3, 57]], [break]]
                                                                        ],
                                                                        ['set!', e3, ['+', e3, 1]]
                                                                    ],
                                                                    ['if', ['>', e3, j], ['set!', has_exp, 1], ['set!', e3, -1]]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', e3, slen], ['or', ['!=', has_dot, 0], ['!=', has_exp, 0]]],
                                                        ['set!', needs_bar, 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['==', needs_bar, 0], [ret, sn]],
                    [
                        'let*',
                        [
                            [out, val, [call, "rt_str_alloc", ['+', ['+', slen, esc_extra], 2]]],
                            [sp2, i64, ['+', ['-', ['val->i64', sn], 2], 16]],
                            [op2, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                            [wp, i64, 1],
                            [j, i64, 0]
                        ],
                        [store, i8, ['i64->ptr', op2], 0, [trunc, i8, 124]],
                        [
                            while,
                            ['<', j, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, ['i64->ptr', sp2], j]]]],
                                [
                                    'if',
                                    ['or', ['==', c, 124], ['==', c, 92]],
                                    [
                                        progn,
                                        [store, i8, ['i64->ptr', op2], wp, [trunc, i8, 92]],
                                        [store, i8, ['i64->ptr', op2], ['+', wp, 1], [trunc, i8, c]],
                                        ['set!', wp, ['+', wp, 2]]
                                    ],
                                    [progn, [store, i8, ['i64->ptr', op2], wp, [trunc, i8, c]], ['set!', wp, ['+', wp, 1]]]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        [store, i8, ['i64->ptr', op2], wp, [trunc, i8, 124]],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fmt_tag_len",
            [[pfx, val], [n, i64]],
            '->',
            [val],
            [
                'let*',
                [[ns, val, [call, "rt_w1d_u64_to_str", n]], [s1, val, [call, "rt_str_append2", pfx, ns]]],
                [tailcall, "rt_str_append2", s1, [data, "rt_d_fmt_gt"]]
            ]
        ],
        [
            routine,
            "rt_w1d_join_rev_chunks",
            [[rchunks, val], [tot_len, i64]],
            '->',
            [val],
            ['if', ['<=', tot_len, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", tot_len]],
                    [oo, i64, ['-', ['val->i64', out], 2]],
                    [pos, i64, tot_len],
                    [cur, val, rchunks]
                ],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]],
                            [s, val, [load, val, cp, 8]],
                            [tl, val, [load, val, cp, 16]],
                            [os, i64, ['-', ['val->i64', s], 2]],
                            [slen, i64, [load, i64, ['i64->ptr', os], 8]]
                        ],
                        [
                            'if',
                            ['>', slen, 0],
                            [
                                progn,
                                ['set!', pos, ['-', pos, slen]],
                                [memcpy, ['i64->ptr', ['+', ['+', oo, 16], pos]], ['i64->ptr', ['+', os, 16]], slen]
                            ]
                        ],
                        ['set!', cur, tl]
                    ]
                ],
                [ret, out]
            ]
        ]
    ].

%% Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_fmt_list`, verbatim in template order.
% local
xa_air_rt_w1d_poly_part_17() ->
    [
        [
            routine,
            "rt_w1d_fmt_list",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [stk, val, [call, "rt_b_cons", [call, "rt_b_cons", ['fix-word', 8], x], [nil]]],
                    [out, val, [nil]],
                    [tot, i64, 0]
                ],
                [
                    while,
                    ['==', ['and', ['val->i64', stk], 7], 1],
                    [
                        'let*',
                        [
                            [ent, val, [load, val, ['i64->ptr', ['-', ['val->i64', stk], 1]], 8]],
                            [rest, val, [load, val, ['i64->ptr', ['-', ['val->i64', stk], 1]], 16]],
                            [tag, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', ent], 1]], 8]],
                            [item, val, [load, val, ['i64->ptr', ['-', ['val->i64', ent], 1]], 16]]
                        ],
                        ['set!', stk, rest],
                        [
                            'if',
                            ['==', tag, 0],
                            [
                                progn,
                                ['set!', out, [call, "rt_b_cons", item, out]],
                                ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', item], 2]], 8]]]
                            ],
                            [
                                'if',
                                ['!=', ['and', ['val->i64', item], 7], 1],
                                [
                                    'let',
                                    [[s, val, [call, "rt_w1d_fmt_inner", item]]],
                                    ['set!', out, [call, "rt_b_cons", s, out]],
                                    ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', s], 2]], 8]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', item], 1]], 8]],
                                        [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', item], 1]], 16]],
                                        [isq, i64, 0]
                                    ],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', ['and', ['val->i64', hd], 7], 3],
                                            ['==', ['and', ['val->i64', tl], 7], 1],
                                            ['==', ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', tl], 1]], 16]], 7]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [sn, val, [load, val, ['i64->ptr', ['-', ['val->i64', hd], 3]], 8]],
                                                [sn_i, i64, ['-', ['val->i64', sn], 2]]
                                            ],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', [load, i64, ['i64->ptr', sn_i], 8], 5],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sn_i, 16]], 0]], 113],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sn_i, 16]], 1]], 117],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sn_i, 16]], 2]], 111],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sn_i, 16]], 3]], 116],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', sn_i, 16]], 4]], 101]
                                                ],
                                                ['set!', isq, 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', isq, 1],
                                        [
                                            progn,
                                            ['set!', out, [call, "rt_b_cons", [data, "rt_d_fmt_squote"], out]],
                                            ['set!', tot, ['+', tot, 1]],
                                            [
                                                'set!',
                                                stk,
                                                [
                                                    call,
                                                    "rt_b_cons",
                                                    [call, "rt_b_cons", ['fix-word', 8], [load, val, ['i64->ptr', ['-', ['val->i64', tl], 1]], 8]],
                                                    stk
                                                ]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[rl, val, [nil]], [cur, val, item], [fst, i64, 1]],
                                            ['set!', out, [call, "rt_b_cons", [data, "rt_d_lparen"], out]],
                                            ['set!', tot, ['+', tot, 1]],
                                            [
                                                while,
                                                ['==', ['and', ['val->i64', cur], 7], 1],
                                                [
                                                    'let',
                                                    [[el, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                                                    ['set!', rl, [call, "rt_b_cons", el, rl]],
                                                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                                ]
                                            ],
                                            ['set!', stk, [call, "rt_b_cons", [call, "rt_b_cons", ['fix-word', 0], [data, "rt_d_rparen"]], stk]],
                                            [
                                                'if',
                                                ['!=', ['val->i64', cur], 7],
                                                [
                                                    progn,
                                                    ['set!', stk, [call, "rt_b_cons", [call, "rt_b_cons", ['fix-word', 8], cur], stk]],
                                                    ['set!', stk, [call, "rt_b_cons", [call, "rt_b_cons", ['fix-word', 0], [data, "rt_d_dot"]], stk]]
                                                ]
                                            ],
                                            [
                                                while,
                                                ['==', ['and', ['val->i64', rl], 7], 1],
                                                [
                                                    'if',
                                                    ['==', fst, 0],
                                                    ['set!', stk, [call, "rt_b_cons", [call, "rt_b_cons", ['fix-word', 0], [data, "rt_d_sp"]], stk]]
                                                ],
                                                [
                                                    'set!',
                                                    stk,
                                                    [
                                                        call,
                                                        "rt_b_cons",
                                                        [call, "rt_b_cons", ['fix-word', 8], [load, val, ['i64->ptr', ['-', ['val->i64', rl], 1]], 8]],
                                                        stk
                                                    ]
                                                ],
                                                ['set!', fst, 0],
                                                ['set!', rl, [load, val, ['i64->ptr', ['-', ['val->i64', rl], 1]], 16]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_join_rev_chunks", out, tot]
            ]
        ]
    ].

%% Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
%% `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_poly_part_18() ->
    [
        [
            routine,
            "rt_w1d_fmt_inner",
            [[x, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', w, 7], [ret, [data, "rt_d_nil"]]],
                ['if', ['==', w, ['val->i64', ['$alien:sym:true']]], [ret, [data, "rt_d_t"]]],
                ['if', ['==', tg, 0], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['==', tg, 6], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['==', tg, 2], [tailcall, "rt_w1d_quote_bytes", x, 0]],
                ['if', ['==', tg, 3], [tailcall, "rt_w1d_fmt_sym", x]],
                ['if', ['==', tg, 4], [ret, [data, "rt_d_clo_str"]]],
                ['if', ['==', tg, 1], [tailcall, "rt_w1d_fmt_list", x]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let*',
                        [
                            [op_i, i64, ['-', w, 5]],
                            [hdr, i64, [load, i64, ['i64->ptr', op_i], 0]],
                            [sub, i64, ['and', hdr, 248]]
                        ],
                        ['if', ['==', sub, 216], [ret, ['call-rt', "rt_b_f64_to_str", x]]],
                        ['if', ['==', sub, 200], [tailcall, "rt_w1d_quote_bytes", x, 1]],
                        [
                            'if',
                            ['==', sub, 168],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_map_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 136],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_i64v_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 56],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_f64v_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 88],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_f32v_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 184],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_i32v_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 248],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_u8v_pfx"], [load, i64, ['i64->ptr', op_i], 8]]
                        ],
                        ['if', ['==', sub, 176], [ret, [data, "rt_d_fmt_fut"]]],
                        [
                            'if',
                            ['==', sub, 64],
                            [tailcall, "rt_w1d_fmt_tag_len", [data, "rt_d_fmt_eb_pfx"], [load, i64, ['i64->ptr', op_i], 24]]
                        ],
                        ['if', ['==', sub, 96], [ret, [data, "rt_d_fmt_mb"]]],
                        [
                            'if',
                            ['==', sub, 72],
                            [
                                'let*',
                                [
                                    [pv, i64, [load, i64, ['i64->ptr', op_i], 8]],
                                    [ns, val, [call, "rt_w1d_u64_to_str", [shr, pv, 32]]],
                                    [ls, val, [call, "rt_w1d_u64_to_str", ['and', pv, 4294967295]]],
                                    [s1, val, [call, "rt_str_append2", [data, "rt_d_fmt_pid_pfx"], ns]],
                                    [s2, val, [call, "rt_str_append2", s1, [data, "rt_d_fmt_dotch"]]],
                                    [s3, val, [call, "rt_str_append2", s2, ls]]
                                ],
                                [tailcall, "rt_str_append2", s3, [data, "rt_d_fmt_gt"]]
                            ]
                        ],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [
                                    [n, i64, [load, i64, ['i64->ptr', op_i], 8]],
                                    [rchunks, val, [call, "rt_b_cons", [data, "rt_d_vec_open"], [nil]]],
                                    [tot, i64, 2],
                                    [i, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'if',
                                        ['>', i, 0],
                                        [
                                            progn,
                                            ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_sp"], rchunks]],
                                            ['set!', tot, ['+', tot, 1]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', x], 5]], i, 8, 16]],
                                            [es, val, [call, "rt_b_format_sexp", el]]
                                        ],
                                        ['set!', rchunks, [call, "rt_b_cons", es, rchunks]],
                                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', es], 2]], 8]]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_rparen"], rchunks]],
                                [tailcall, "rt_w1d_join_rev_chunks", rchunks, ['+', tot, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 120], ['==', sub, 152]],
                            [
                                'let',
                                [
                                    [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                                    [rchunks, val, [call, "rt_b_cons", [data, "rt_d_vec_open"], [nil]]],
                                    [tot, i64, 2],
                                    [i, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'if',
                                        ['>', i, 0],
                                        [
                                            progn,
                                            ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_sp"], rchunks]],
                                            ['set!', tot, ['+', tot, 1]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [oc, i64, ['-', ['val->i64', x], 5]],
                                            [
                                                el,
                                                val,
                                                [
                                                    'if',
                                                    ['==', i, 0],
                                                    [load, val, ['i64->ptr', oc], 8],
                                                    [
                                                        'if',
                                                        ['==', sub, 120],
                                                        [call, "rt_f64_box", [loadx, f64, ['i64->ptr', oc], i, 8, 8]],
                                                        [call, "rt_w1d_i64_to_val", [loadx, i64, ['i64->ptr', oc], i, 8, 8]]
                                                    ]
                                                ]
                                            ],
                                            [es, val, [call, "rt_b_format_sexp", el]]
                                        ],
                                        ['set!', rchunks, [call, "rt_b_cons", es, rchunks]],
                                        ['set!', tot, ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', es], 2]], 8]]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                ['set!', rchunks, [call, "rt_b_cons", [data, "rt_d_rparen"], rchunks]],
                                [tailcall, "rt_w1d_join_rev_chunks", rchunks, ['+', tot, 1]]
                            ]
                        ]
                    ]
                ],
                [ret, [data, "rt_d_obj_str"]]
            ]
        ],
        [
            routine,
            "rt_b_format_sexp",
            [[x, val]],
            '->',
            [val],
            ['if', ['==', ['and', ['val->i64', x], 7], 1], [tailcall, "rt_w1d_fmt_list", x]],
            [tailcall, "rt_w1d_fmt_inner", x]
        ],
        [
            routine,
            "rt_b_str",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 2], [ret, x]],
                ['if', ['==', tg, 0], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['==', tg, 6], [tailcall, "rt_b_number_to_string", x]],
                ['if', ['or', ['==', tg, 3], ['==', w, 7]], [tailcall, "rt_b_symbol_to_string", x]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['==', sub, 200], [tailcall, "rt_b_slice_to_string", x]],
                        ['if', ['==', sub, 216], [tailcall, "rt_b_f64_to_str", x]]
                    ]
                ],
                [tailcall, "rt_b_format_sexp", x]
            ]
        ],
        [
            routine,
            "rt_b_sym",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', ['val->i64', x], 7]]],
                ['if', ['==', tg, 3], [ret, x]],
                ['if', ['==', tg, 2], [tailcall, "rt_b_string_to_symbol", x]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', ['val->i64', x], 5]], 0], 248]]],
                        ['if', ['==', sub, 200], [tailcall, "rt_b_slice_to_symbol", x]]
                    ]
                ],
                [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_sym"], ['val->i64', x]]
            ]
        ]
    ].

%% Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers.
% local
xa_air_rt_w1d_poly_part_19() ->
    [
        [
            routine,
            "rt_w1d_eq_bytes_sb",
            [[b1, i64], [b2, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_w1d_sb_charge", [shr, n, 6]],
            [tailcall, "rt_w1d_eq_bytes_raw", b1, n, b2, n]
        ],
        [
            routine,
            "rt_w1d_strbuf_copy_long",
            [[sb, val], [src_i, i64], [dst_i, i64], [count, i64], [new_n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dp, ptr, ['i64->ptr', dst_i]], [sp, ptr, ['i64->ptr', src_i]]],
                [
                    'if',
                    ['u>=', count, 2048],
                    [
                        impl,
                        ['x86-64', ['call-void', "rt_w1f_u8_copy_avx", dst_i, src_i, count]],
                        [aarch64, ['call-void', "rt_w1f_u8_copy_avx", dst_i, src_i, count]],
                        [portable, [memcpy, dp, sp, count]]
                    ],
                    [
                        'let',
                        [[off, i64, 0], [lim, i64, ['-', count, 32]]],
                        [
                            while,
                            ['u<', off, lim],
                            [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], sp, off]],
                            [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], sp, ['+', off, 16]]],
                            ['set!', off, ['+', off, 32]]
                        ],
                        [vstore, [vec, i8, 16], dp, lim, [vload, [vec, i8, 16], sp, lim]],
                        [vstore, [vec, i8, 16], dp, ['-', count, 16], [vload, [vec, i8, 16], sp, ['-', count, 16]]]
                    ]
                ]
            ],
            [store, i64, ['i64->ptr', ['val->i64', sb]], 3, new_n],
            [ret, sb]
        ],
        [
            routine,
            "rt_w1d_strbuf_to_str_slow",
            [[sb, val], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, n, 6]]]],
            ['if', ['==', n, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc_any", n]],
                    [dst, ptr, ['i64->ptr', ['+', ['val->i64', out], 14]]],
                    [src, ptr, ['i64->ptr', ['+', ['val->i64', sb], 19]]]
                ],
                [
                    'if',
                    ['u>=', n, 512],
                    [memcpy, dst, src, n],
                    [
                        'if',
                        ['u>', n, 32],
                        [
                            'let',
                            [[off, i64, 0], [lim, i64, ['-', n, 32]]],
                            [
                                while,
                                ['u<', off, lim],
                                [vstore, [vec, i8, 16], dst, off, [vload, [vec, i8, 16], src, off]],
                                [vstore, [vec, i8, 16], dst, ['+', off, 16], [vload, [vec, i8, 16], src, ['+', off, 16]]],
                                ['set!', off, ['+', off, 32]]
                            ],
                            [vstore, [vec, i8, 16], dst, lim, [vload, [vec, i8, 16], src, lim]],
                            [vstore, [vec, i8, 16], dst, ['-', n, 16], [vload, [vec, i8, 16], src, ['-', n, 16]]]
                        ],
                        [
                            'if',
                            ['>=', n, 16],
                            [
                                progn,
                                [vstore, [vec, i8, 16], dst, 0, [vload, [vec, i8, 16], src, 0]],
                                [vstore, [vec, i8, 16], dst, ['-', n, 16], [vload, [vec, i8, 16], src, ['-', n, 16]]]
                            ],
                            [
                                'if',
                                ['>=', n, 8],
                                [
                                    progn,
                                    [store, i64, dst, 0, [load, i64, src, 0]],
                                    [store, i64, dst, ['-', n, 8], [load, i64, src, ['-', n, 8]]]
                                ],
                                [
                                    'if',
                                    ['>=', n, 4],
                                    [
                                        progn,
                                        [store, i32, dst, 0, [load, i32, src, 0]],
                                        [store, i32, dst, ['-', n, 4], [load, i32, src, ['-', n, 4]]]
                                    ],
                                    [
                                        'if',
                                        ['>=', n, 2],
                                        [
                                            progn,
                                            [store, i16, dst, 0, [load, i16, src, 0]],
                                            [store, i8, dst, ['-', n, 1], [load, i8, src, ['-', n, 1]]]
                                        ],
                                        [store, i8, dst, 0, [load, i8, src, 0]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_str_fill_long",
            [[dst, i64], [src_i, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[dp, ptr, ['i64->ptr', ['+', dst, 16]]], [sp, ptr, ['i64->ptr', src_i]]],
                [
                    'if',
                    ['u>=', n, 512],
                    [memcpy, dp, sp, n],
                    [
                        'let',
                        [[off, i64, 0], [lim, i64, ['-', n, 32]]],
                        [
                            while,
                            ['u<', off, lim],
                            [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], sp, off]],
                            [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], sp, ['+', off, 16]]],
                            ['set!', off, ['+', off, 32]]
                        ],
                        [vstore, [vec, i8, 16], dp, lim, [vload, [vec, i8, 16], sp, lim]],
                        [vstore, [vec, i8, 16], dp, ['-', n, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                    ]
                ]
            ],
            [ret, ['i64->val', ['or', dst, 2]]]
        ],
        [
            routine,
            "rt_w1d_strbuf_clear_slow",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['!=', [call, "rt_w1d_strbuf_writable", sb], 0],
                [progn, [store, i64, ['i64->ptr', ['val->i64', sb]], 3, 0], [ret, sb]]
            ],
            [tailcall, "rt_b_strbuf_clear", sb]
        ]
    ].

%% Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
%% and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
% local
xa_air_rt_w1d_poly_part_20() ->
    [
        [
            routine,
            "rt_w1d_bounded_scan",
            [[s, val], [start, val], ['end', val], [mode, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [a, i64, ['val->i64', start]], [b, i64, ['val->i64', 'end']]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', ['or', a, b], 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [[n, i64, [load, i64, ['i64->ptr', ws], 6]], [lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                    ['if', ['<', hi, 0], ['set!', hi, 0]],
                    ['if', ['>', hi, n], ['set!', hi, n]],
                    ['if', ['<', lo, 0], ['set!', lo, 0]],
                    ['if', ['>', lo, hi], ['set!', lo, hi]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', hi, lo], 6]]]
                    ],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ws, 14]]]],
                        ['if', ['==', mode, 0], [tailcall, "rt_w1d_find_byte_words", sp, lo, hi, target]],
                        ['if', ['==', mode, 1], [tailcall, "rt_w1d_json_special", ['+', ws, 14], lo, hi]],
                        [tailcall, "rt_w1d_skip_ws_rest", ['+', ws, 14], lo, hi]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_find_byte_in",
            [[s, val], [start, val], ['end', val], [ch, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [ws, i64, ['val->i64', s]],
                    [a, i64, ['val->i64', start]],
                    [b, i64, ['val->i64', 'end']],
                    [wch, i64, ['val->i64', ch]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ['xor', ws, 2], a], ['or', b, wch]], 7], 0],
                    [
                        progn,
                        ['if', ['!=', ['and', wch, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                        [tailcall, "rt_prim_oob_val"]
                    ]
                ],
                [
                    'let',
                    [[target, i64, ['and', [sar, wch, 3], 255]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [tailcall, "rt_w1d_bounded_scan", s, start, 'end', 0, target]
                    ],
                    [
                        'let*',
                        [[n, i64, [load, i64, ['i64->ptr', ws], 6]], [lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                        [
                            'if',
                            ['or', ['u>', hi, n], ['u>', lo, hi]],
                            [
                                progn,
                                ['if', ['<', hi, 0], ['set!', hi, 0]],
                                ['if', ['>', hi, n], ['set!', hi, n]],
                                ['if', ['<', lo, 0], ['set!', lo, 0]],
                                ['if', ['>', lo, hi], ['set!', lo, hi]]
                            ]
                        ],
                        ['if', ['==', lo, hi], [ret, ['i64->val', -8]]],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['+', ws, 14]]]],
                            [
                                impl,
                                [
                                    'x86-64',
                                    [
                                        'if',
                                        ['>=', n, 16],
                                        [
                                            'let',
                                            [[vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['>=', ['-', hi, lo], 64],
                                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                                                ],
                                                [tailcall, "rt_w1d_find_byte_words", sp, lo, hi, target]
                                            ],
                                            [
                                                'if',
                                                ['<=', ['+', lo, 16], hi],
                                                [
                                                    'let',
                                                    [[m0, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, lo], vt]]]],
                                                    ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', lo, [ctz, m0]], 3]]]],
                                                    [
                                                        'let',
                                                        [[p, i64, ['+', lo, 16]], [cap, i64, ['+', lo, 272]]],
                                                        ['if', ['>', cap, hi], ['set!', cap, hi]],
                                                        [
                                                            while,
                                                            ['<=', ['+', p, 32], cap],
                                                            [
                                                                'let',
                                                                [
                                                                    [v0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, p], vt]],
                                                                    [v1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, ['+', p, 16]], vt]]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['!=', [vmask, [vor, v0, v1]], 0],
                                                                    [
                                                                        'let',
                                                                        [[ma, i64, [vmask, v0]]],
                                                                        [
                                                                            'if',
                                                                            ['!=', ma, 0],
                                                                            [ret, ['fix-word', [shl, ['+', p, [ctz, ma]], 3]]],
                                                                            [ret, ['fix-word', [shl, ['+', ['+', p, 16], [ctz, [vmask, v1]]], 3]]]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['set!', p, ['+', p, 32]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['<=', ['+', p, 16], cap],
                                                            [
                                                                'let',
                                                                [[m1, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, p], vt]]]],
                                                                ['if', ['!=', m1, 0], [ret, ['fix-word', [shl, ['+', p, [ctz, m1]], 3]]]],
                                                                ['set!', p, ['+', p, 16]]
                                                            ]
                                                        ],
                                                        ['if', ['==', p, hi], [ret, ['i64->val', -8]]],
                                                        [
                                                            'if',
                                                            ['<', ['-', hi, p], 16],
                                                            [
                                                                'let*',
                                                                [
                                                                    [base, i64, [select, ['<=', ['+', p, 16], n], p, ['-', n, 16]]],
                                                                    [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, base], vt]], ['-', p, base]]]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['!=', mt, 0],
                                                                    [
                                                                        'let',
                                                                        [[idx, i64, ['+', p, [ctz, mt]]]],
                                                                        ['if', ['<', idx, hi], [ret, ['fix-word', [shl, idx, 3]]]]
                                                                    ]
                                                                ],
                                                                [ret, ['i64->val', -8]]
                                                            ]
                                                        ],
                                                        [tailcall, "rt_w1d_find_byte_words", sp, p, hi, target]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'let*',
                                                [
                                                    [base, i64, [select, ['<=', ['+', lo, 16], n], lo, ['-', n, 16]]],
                                                    [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, base], vt]], ['-', lo, base]]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', mt, 0],
                                                    [
                                                        'let',
                                                        [[idx, i64, ['+', lo, [ctz, mt]]]],
                                                        ['if', ['<', idx, hi], [ret, ['fix-word', [shl, idx, 3]]]]
                                                    ]
                                                ],
                                                [ret, ['i64->val', -8]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    portable,
                                    ['if', ['>=', ['-', hi, lo], 16], [tailcall, "rt_w1d_find_byte_words", sp, lo, hi, target]]
                                ]
                            ],
                            [
                                while,
                                ['<', lo, hi],
                                ['if', ['==', [zext, i64, [load, i8, sp, lo]], target], [ret, ['fix-word', [shl, lo, 3]]]],
                                ['set!', lo, ['+', lo, 1]]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sfind_tail8",
            [[hp, ptr], [np, ptr], [si, i64], [lim, i64], [nlen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [ones, i64, 72340172838076673],
                    [highs, i64, -9187201950435737472],
                    [pat0, i64, ['*', [zext, i64, [load, i8, np, 0]], ones]],
                    [x0, i64, ['xor', [load, i64, hp, si], pat0]],
                    [hz0, i64, ['and', ['and', ['-', x0, ones], ['xor', x0, -1]], highs]]
                ],
                [
                    'if',
                    ['!=', hz0, 0],
                    [tailcall, "rt_w1d_sfind_tail", hp, np, ['+', si, [shr, [ctz, hz0], 3]], lim, nlen]
                ],
                [
                    'let*',
                    [
                        [last8, i64, ['-', lim, 7]],
                        [y0, i64, ['xor', [load, i64, hp, last8], pat0]],
                        [hy0, i64, ['and', ['and', ['-', y0, ones], ['xor', y0, -1]], highs]]
                    ],
                    [
                        'if',
                        ['!=', hy0, 0],
                        [
                            'let',
                            [[cand, i64, ['+', last8, [shr, [ctz, hy0], 3]]], [lo, i64, ['+', si, 8]]],
                            [tailcall, "rt_w1d_sfind_tail", hp, np, [select, ['<', cand, lo], lo, cand], lim, nlen]
                        ]
                    ],
                    [ret, ['i64->val', -8]]
                ]
            ]
        ]
    ].

%% Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
%% that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
xa_air_rt_w1d_poly_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_poly_part_01(),
            xa_air_rt_w1d_poly_part_02(),
            xa_air_rt_w1d_poly_part_03(),
            [xa_air_rt_w1d_has_nan_form()],
            [xa_air_rt_w1d_eq_rec_form()],
            xa_air_rt_w1d_poly_part_04(),
            xa_air_rt_w1d_poly_part_05(),
            xa_air_rt_w1d_poly_part_06(),
            xa_air_rt_w1d_poly_part_07(),
            xa_air_rt_w1d_poly_part_08(),
            xa_air_rt_w1d_poly_part_09(),
            xa_air_rt_w1d_poly_part_10(),
            xa_air_rt_w1d_poly_part_11(),
            xa_air_rt_w1d_poly_part_12(),
            xa_air_rt_w1d_poly_part_13(),
            xa_air_rt_w1d_poly_part_14(),
            xa_air_rt_w1d_poly_part_15(),
            xa_air_rt_w1d_poly_part_16(),
            xa_air_rt_w1d_poly_part_17(),
            xa_air_rt_w1d_poly_part_18(),
            xa_air_rt_w1d_poly_part_19(),
            xa_air_rt_w1d_poly_part_20()
        ]
    ).

%% The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search.
xa_air_rt_w1d_beam_sort() ->
    [
        [
            routine,
            "rt_w1d_pairs_order",
            [[h, i64], [n, i64], [wh, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pe, i64, ['+', h, [shl, n, 4]]], [p, i64, ['+', h, 16]], [q, i64, h]],
                [
                    while,
                    ['and', ['<', p, pe], ['f<', [load, f64, ['i64->ptr', p], 0], [load, f64, ['i64->ptr', p], -16]]],
                    ['set!', p, ['+', p, 16]]
                ],
                ['if', ['or', ['>=', p, pe], ['==', wh, 0]], [ret, [select, ['>=', p, pe], 2, 0]]],
                ['set!', p, ['+', h, 16]],
                [
                    while,
                    [
                        'and',
                        ['<', p, pe],
                        ['f<', [load, f64, ['i64->ptr', p], 0], [load, f64, ['i64->ptr', q], 0]],
                        [
                            'or',
                            ['>=', ['+', p, 16], pe],
                            ['f<', [load, f64, ['i64->ptr', p], 16], [load, f64, ['i64->ptr', q], 0]]
                        ]
                    ],
                    ['set!', p, ['+', p, 32]],
                    ['set!', q, ['+', q, 16]]
                ],
                [ret, [select, ['>=', p, pe], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w1d_pairs_select",
            [[h, i64], [n, i64], [m, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [pe, i64, ['+', h, [shl, n, 4]]],
                    [pm, i64, ['+', h, [shl, ['-', [select, ['<', m, n], m, n], 1], 4]]],
                    [pt, i64, ['+', h, 16]]
                ],
                [
                    while,
                    ['<', pt, pe],
                    [
                        'let',
                        [[key, f64, [load, f64, ['i64->ptr', pt], 0]]],
                        [
                            'if',
                            ['or', ['<=', pt, pm], ['f<', key, [load, f64, ['i64->ptr', pm], 0]]],
                            [
                                'let',
                                [[pay, f64, [load, f64, ['i64->ptr', pt], 8]], [pj, i64, [select, ['<=', pt, pm], pt, pm]]],
                                [
                                    'if',
                                    ['>', pt, pm],
                                    [
                                        progn,
                                        [store, f64, ['i64->ptr', pt], 0, [load, f64, ['i64->ptr', pm], 0]],
                                        [store, f64, ['i64->ptr', pt], 8, [load, f64, ['i64->ptr', pm], 8]]
                                    ]
                                ],
                                [
                                    while,
                                    ['and', ['>', pj, h], ['f<', key, [load, f64, ['i64->ptr', pj], -16]]],
                                    [store, f64, ['i64->ptr', pj], 0, [load, f64, ['i64->ptr', pj], -16]],
                                    [store, f64, ['i64->ptr', pj], 8, [load, f64, ['i64->ptr', pj], -8]],
                                    ['set!', pj, ['-', pj, 16]]
                                ],
                                [store, f64, ['i64->ptr', pj], 0, key],
                                [store, f64, ['i64->ptr', pj], 8, pay],
                                ['if', ['and', ['>', pj, h], ['not', ['f<', [load, f64, ['i64->ptr', pj], -16], key]]], [ret, 0]]
                            ],
                            ['if', ['not', ['f<', [load, f64, ['i64->ptr', pm], 0], key]], [ret, 0]]
                        ]
                    ],
                    ['set!', pt, ['+', pt, 16]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_sort_run",
            [[ws, i64], [b, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [k, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                    [rn0, i64, ['f64->i64', [loadx, f64, sp, b, 8, 24]]],
                    [rn, i64, [select, ['and', ['>=', rn0, 0], ['<=', rn0, k]], rn0, k]],
                    [rb, i64, ['+', ['+', ws, 11], [shl, ['+', b, 4], 3]]],
                    [sel, i64, [select, ['and', ['>', m, 0], ['<=', [shl, m, 2], k]], 1, 0]],
                    [o, i64, [call, "rt_w1d_pairs_order", rb, rn, ['-', 1, sel]]],
                    [j, i64, ['-', [shr, rn, 1], 1]]
                ],
                ['if', ['or', ['==', o, 2], ['!=', sel, 0]], ['call-void', "rt_w1d_pairs_reverse", rb, rn]],
                [
                    'if',
                    ['or', ['==', o, 2], ['and', ['!=', sel, 0], ['!=', [call, "rt_w1d_pairs_select", rb, rn, m], 0]]],
                    [ret]
                ],
                [
                    'if',
                    ['==', o, 0],
                    [
                        while,
                        ['>=', j, 0],
                        [
                            'call-void',
                            "rt_w1d_heap_down_max",
                            rb,
                            rn,
                            j,
                            [loadx, f64, ['i64->ptr', rb], j, 16, 0],
                            [loadx, f64, ['i64->ptr', rb], j, 16, 8],
                            0
                        ],
                        ['set!', j, ['-', j, 1]]
                    ]
                ],
                [
                    'if',
                    ['>', rn, 1],
                    [
                        'call-void',
                        "rt_w1d_heap_down_max",
                        rb,
                        rn,
                        0,
                        [load, f64, ['i64->ptr', rb], 0],
                        [load, f64, ['i64->ptr', rb], 8],
                        ['-', rn, 1]
                    ]
                ],
                [ret]
            ]
        ]
    ].

%% Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory).
xa_air_rt_w1d_beam_pub() ->
    [
        [
            routine,
            "rt_b_f64_beam_reset",
            [[s, val], [beam_v, val], [k_v, val], [a_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_beam_reset_chk", s, beam_v, k_v, a_v], 0], [ret, [nil]]],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                [
                    'call-void',
                    "rt_w1d_beam_reset_run",
                    ['val->i64', c],
                    [sar, ['val->i64', beam_v], 3],
                    [sar, ['val->i64', k_v], 3],
                    [sar, ['val->i64', a_v], 3]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_reset",
            [[s, val], [beam_v, val], [k_v, val], [a_v, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", s], 0],
                [tailcall, "rt_b_f64_beam_reset", s, beam_v, k_v, a_v]
            ],
            ['if', ['==', [call, "rt_w1d_beam_reset_chk", s, beam_v, k_v, a_v], 0], [ret, [nil]]],
            [
                'call-void',
                "rt_w1d_beam_reset_run",
                ['val->i64', s],
                [sar, ['val->i64', beam_v], 3],
                [sar, ['val->i64', k_v], 3],
                [sar, ['val->i64', a_v], 3]
            ],
            [ret, s]
        ],
        [
            routine,
            "rt_b_f64_beam_merge",
            [[s, val], [ko_v, val], [ids, val], [io_v, val], [cnt_v, val], [beam_v, val], [skip, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_beam_merge_chk", s, ko_v, ids, io_v, cnt_v, beam_v, skip], 0],
                [ret, [nil]]
            ],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                [
                    'call-void',
                    "rt_w1d_beam_merge_run",
                    ['val->i64', c],
                    [sar, ['val->i64', ko_v], 3],
                    ['val->i64', ids],
                    [sar, ['val->i64', io_v], 3],
                    [sar, ['val->i64', cnt_v], 3],
                    [sar, ['val->i64', beam_v], 3],
                    ['val->i64', skip]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_merge",
            [[s, val], [ko_v, val], [ids, val], [io_v, val], [cnt_v, val], [beam_v, val], [skip, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", s], 0],
                [tailcall, "rt_b_f64_beam_merge", s, ko_v, ids, io_v, cnt_v, beam_v, skip]
            ],
            [
                'if',
                ['==', [call, "rt_w1d_beam_merge_chk", s, ko_v, ids, io_v, cnt_v, beam_v, skip], 0],
                [ret, [nil]]
            ],
            [
                'call-void',
                "rt_w1d_beam_merge_run",
                ['val->i64', s],
                [sar, ['val->i64', ko_v], 3],
                ['val->i64', ids],
                [sar, ['val->i64', io_v], 3],
                [sar, ['val->i64', cnt_v], 3],
                [sar, ['val->i64', beam_v], 3],
                ['val->i64', skip]
            ],
            [ret, s]
        ],
        [
            routine,
            "rt_b_f64_beam_pop",
            [[s, val], [beam_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, [nil]]],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                ['call-void', "rt_w1d_beam_pop_run", ['val->i64', c], [sar, ['val->i64', beam_v], 3]],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_pop",
            [[s, val], [beam_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_f64v_inplace", s], 0], [tailcall, "rt_b_f64_beam_pop", s, beam_v]],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, [nil]]],
            ['call-void', "rt_w1d_beam_pop_run", ['val->i64', s], [sar, ['val->i64', beam_v], 3]],
            [ret, s]
        ],
        [
            routine,
            "rt_b_f64_beam_sort",
            [[s, val], [beam_v, val], [m_v, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, [nil]]],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', m_v], 7], 0], ['<', ['val->i64', m_v], 0]],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                [
                    'call-void',
                    "rt_w1d_beam_sort_run",
                    ['val->i64', c],
                    [sar, ['val->i64', beam_v], 3],
                    [sar, ['val->i64', m_v], 3]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_f64_beam_sort",
            [[s, val], [beam_v, val], [m_v, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", s], 0],
                [tailcall, "rt_b_f64_beam_sort", s, beam_v, m_v]
            ],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, beam_v], 0], [ret, [nil]]],
            [
                'if',
                ['or', ['!=', ['and', ['val->i64', m_v], 7], 0], ['<', ['val->i64', m_v], 0]],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'call-void',
                "rt_w1d_beam_sort_run",
                ['val->i64', s],
                [sar, ['val->i64', beam_v], 3],
                [sar, ['val->i64', m_v], 3]
            ],
            [ret, s]
        ]
    ].

%% One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms.
xa_air_rt_w1d_beam_step() ->
    [
        [
            routine,
            "rt_w1d_beam_step_chk",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [v, val],
                [off_v, val],
                [cnt_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [i64],
            ['if', ['==', [call, "rt_w1d_beam_chk", s, b_v], 0], [ret, -1]],
            [
                'let',
                [
                    [wq, i64, ['val->i64', q]],
                    [wf, i64, ['val->i64', fl]],
                    [wv, i64, ['val->i64', v]],
                    [wk, i64, ['val->i64', skip]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wq], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wf, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wf], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wf], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wv], [ret, -1]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 248]],
                    [progn, ['call-void', "rt_err_not_u8v", wk], [ret, -1]]
                ],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', rs_v],
                                ['or', ['val->i64', off_v], ['or', ['val->i64', cnt_v], ['val->i64', sl_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [progn, ['call-void', "rt_err_not_num"], [ret, -1]]
                ],
                [
                    'let*',
                    [
                        [b, i64, [sar, ['val->i64', b_v], 3]],
                        [rs, i64, [sar, ['val->i64', rs_v], 3]],
                        [off, i64, [sar, ['val->i64', off_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [sl, i64, [sar, ['val->i64', sl_v], 3]],
                        [ns, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 3]],
                        [nf, i64, [load, i64, ['i64->ptr', wf], 3]],
                        [nv, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                        [sp, ptr, ['i64->ptr', ['+', ['val->i64', s], 11]]],
                        [bk, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                        [ba, i64, ['f64->i64', [loadx, f64, sp, b, 8, 16]]],
                        [bend, i64, ['+', ['+', b, 4], [shl, ['+', bk, ba], 1]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', b, 1],
                            ['<', rs, 1],
                            ['>', rs, [load, i64, ['i64->ptr', wq], 3]],
                            ['>', rs, nf],
                            ['<', off, 0],
                            ['<', cnt, 0],
                            ['>', cnt, 512],
                            ['>', off, nv],
                            ['>', ['+', off, cnt], nv],
                            ['<=', sl, bend],
                            ['>', sl, ns]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, -1]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', cnt, ['+', rs, 1]]]]
                    ],
                    [
                        'let',
                        [[ip, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]], [nrow, i64, [udiv, nf, rs]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [[x, i64, [sext, i64, [loadx, i32, ip, ['+', off, i], 4, 0]]]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['<', x, 0],
                                        ['>=', x, nrow],
                                        ['>=', x, [shl, ['-', ns, sl], 1]],
                                        ['and', ['>', nk, 0], ['>=', x, nk]]
                                    ],
                                    [progn, ['call-void', "rt_prim_oob"], [ret, -1]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_beam_step_run",
            [
                [ws, i64],
                [b, i64],
                [wq, i64],
                [wf, i64],
                [rs, i64],
                [wv, i64],
                [off, i64],
                [cnt, i64],
                [wk, i64],
                [sl, i64]
            ],
            '->',
            nil,
            [
                'let*',
                [
                    [buf, ptr, [alloca, 4096]],
                    [ids, ptr, [alloca, 2048]],
                    [vp, ptr, ['i64->ptr', ['+', ['+', wv, 11], [shl, off, 2]]]],
                    [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                    [st, ptr, ['i64->ptr', ['+', ['+', ws, 11], [shl, sl, 3]]]],
                    [gen, i64, ['f64->i64', [loadx, f64, sp, ['-', sl, 1], 8, 0]]],
                    [g32, i32, [trunc, i32, gen]],
                    [w, i64, 0],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let*',
                        [
                            [x, i64, [sext, i64, [loadx, i32, vp, i, 4, 0]]],
                            [nw, i64, [select, ['!=', [sext, i64, [loadx, i32, st, x, 4, 0]], [sext, i64, g32]], 1, 0]]
                        ],
                        [storex, i32, st, x, 4, 0, g32],
                        [storex, i32, ids, w, 4, 0, [trunc, i32, x]],
                        ['set!', w, ['+', w, nw]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['>', w, 0],
                    [
                        progn,
                        [
                            'call-void',
                            "rt_w1d_f32_dots",
                            ['+', wq, 11],
                            ['+', wf, 11],
                            rs,
                            rs,
                            ['ptr->i64', ids],
                            0,
                            w,
                            ['ptr->i64', buf]
                        ],
                        ['call-void', "rt_w1d_beam_merge_core", ws, ['ptr->i64', buf], ['ptr->i64', ids], 0, w, b, wk]
                    ]
                ],
                [
                    'let*',
                    [
                        [k, i64, ['f64->i64', [loadx, f64, sp, b, 8, 0]]],
                        [cn, i64, ['f64->i64', [loadx, f64, sp, b, 8, 8]]],
                        [rn, i64, ['f64->i64', [loadx, f64, sp, b, 8, 24]]],
                        [rp, ptr, ['i64->ptr', ['+', ['+', ws, 11], [shl, ['+', b, 4], 3]]]],
                        [cp, ptr, ['i64->ptr', ['+', ['+', ws, 11], [shl, ['+', ['+', b, 4], [shl, k, 1]], 3]]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<=', cn, 0],
                            ['and', ['>=', rn, k], ['>', k, 0], ['f>', [load, f64, cp, 0], [load, f64, rp, 0]]]
                        ],
                        [storex, f64, sp, ['-', b, 1], 8, 0, [f, -1.0]],
                        [
                            progn,
                            [storex, f64, sp, ['-', b, 1], 8, 0, [load, f64, cp, 8]],
                            ['call-void', "rt_w1d_beam_pop_run", ws, b]
                        ]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_b_f32_beam_step",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [v, val],
                [off_v, val],
                [cnt_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [val],
            [
                'let',
                [[lim, i64, [call, "rt_w1d_beam_step_chk", s, b_v, q, fl, rs_v, v, off_v, cnt_v, skip, sl_v]]],
                ['if', ['<', lim, 0], [ret, [nil]]],
                [
                    'let',
                    [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                    [
                        'call-void',
                        "rt_w1d_beam_step_run",
                        ['val->i64', c],
                        [sar, ['val->i64', b_v], 3],
                        ['val->i64', q],
                        ['val->i64', fl],
                        [sar, ['val->i64', rs_v], 3],
                        ['val->i64', v],
                        [sar, ['val->i64', off_v], 3],
                        [sar, ['val->i64', cnt_v], 3],
                        ['val->i64', skip],
                        [sar, ['val->i64', sl_v], 3]
                    ],
                    [ret, c]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_beam_step",
            [
                [s, val],
                [b_v, val],
                [q, val],
                [fl, val],
                [rs_v, val],
                [v, val],
                [off_v, val],
                [cnt_v, val],
                [skip, val],
                [sl_v, val]
            ],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", s], 0],
                [tailcall, "rt_b_f32_beam_step", s, b_v, q, fl, rs_v, v, off_v, cnt_v, skip, sl_v]
            ],
            [
                'let',
                [[lim, i64, [call, "rt_w1d_beam_step_chk", s, b_v, q, fl, rs_v, v, off_v, cnt_v, skip, sl_v]]],
                ['if', ['<', lim, 0], [ret, [nil]]],
                [
                    'call-void',
                    "rt_w1d_beam_step_run",
                    ['val->i64', s],
                    [sar, ['val->i64', b_v], 3],
                    ['val->i64', q],
                    ['val->i64', fl],
                    [sar, ['val->i64', rs_v], 3],
                    ['val->i64', v],
                    [sar, ['val->i64', off_v], 3],
                    [sar, ['val->i64', cnt_v], 3],
                    ['val->i64', skip],
                    [sar, ['val->i64', sl_v], 3]
                ],
                [ret, s]
            ]
        ]
    ].

