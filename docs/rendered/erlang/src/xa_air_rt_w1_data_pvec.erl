% [Alien pure view (erlang) | 29 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_find_byte_raw_routine/0, xa_air_rt_w1d_pvec_routines/0]).

%% Typed Alien-S raw byte-scan leaf (`rt_w1d_find_byte_raw`, flattened slice + start + target -> i64, noguard).
%% Scans from `max(0, start)` 8 bytes at a time (SWAR zero-byte test of `word xor target*0x01..01`: borrows
%% only mark lanes above a match, so the lowest marked lane is the first match), then byte by byte; a target
%% outside 0..255 can never match a byte, so it returns -1 at once. All reads are checked and proven in bounds.
xa_air_rt_w1d_find_byte_raw_routine() ->
    xa_air_rt_s_expand(
        [
            def,
            rt_w1d_find_byte_raw,
            [[bytes, [slice, u8]], [start, i64], [target, i64]],
            '->',
            i64,
            [
                'let*',
                [[n, i64, [len, bytes]], [i, i64, ['if', ['<', start, 0], 0, start]]],
                ['if', ['u>', target, 255], [return, -1]],
                [
                    'if',
                    ['>=', n, 8],
                    [
                        'let*',
                        [
                            [last, i64, ['-', n, 8]],
                            [ones, i64, 72340172838076673],
                            [highs, i64, -9187201950435737472],
                            [pat, i64, ['*', target, ones]]
                        ],
                        [
                            while,
                            ['<=', i, last],
                            [
                                'let*',
                                [
                                    [x, i64, ['bit-xor', ['load-u64', bytes, i], pat]],
                                    [hit, i64, ['bit-and', ['bit-and', ['-', x, ones], ['bit-xor', x, -1]], highs]]
                                ],
                                ['if', ['!=', hit, 0], [return, ['+', i, [shr, [ctz, hit], 3]]]]
                            ],
                            ['set!', i, ['+', i, 8]]
                        ]
                    ]
                ],
                [while, ['<', i, n], ['if', ['=', [at, bytes, i], target], [return, i]], ['set!', i, ['+', i, 1]]],
                [return, -1]
            ]
        ]
    ).

%% Part 1 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_i64_vecp` .. `rt_w1d_i64_vec_set_slow` (7 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_01() ->
    [
        [
            routine,
            "rt_b_i64_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 136],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                [
                    'let',
                    [[vp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, vp, 0], 248], 136], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                    [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i64_vec_make_slow",
            [[n, i64], [init, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
            [
                'let*',
                [
                    [iv, i64, [call, "rt_w1d_val_to_i64", init]],
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 136]],
                [store, i64, pp, 8, n],
                [tailcall, "rt_w1x_fill64", ['i64->ptr', ['+', p, 16]], n, iv, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_make",
            [[n_v, val], [init, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wn, i64, ['val->i64', n_v]]],
                ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    ['if', ['u>', n, 33554432], [tailcall, "rt_w1d_err_vsz_val", 33554432]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', init]]],
                        [
                            'if',
                            ['or', ['!=', ['and', wi, 7], 0], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1d_i64_vec_make_slow", n, init]
                        ],
                        [
                            'let*',
                            [
                                [totb, i64, ['+', 16, [shl, n, 3]]],
                                [cur, i64, ['hp-get']],
                                [lim, i64, ['hl-get']],
                                [nxt, i64, ['+', cur, totb]]
                            ],
                            ['if', ['or', ['u<', nxt, cur], ['u>', nxt, lim]], [tailcall, "rt_w1d_i64_vec_make_slow", n, init]],
                            ['hp-set', nxt],
                            [
                                'let',
                                [[pp, ptr, ['i64->ptr', cur]], [iv, i64, [sar, wi, 3]], [dp, ptr, ['i64->ptr', ['+', cur, 16]]]],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], 136]],
                                [store, i64, pp, 8, n],
                                ['if', ['>=', n, 24], [tailcall, "rt_w1x_fill64", dp, n, iv, ['i64->val', ['or', cur, 5]]]],
                                [
                                    'let',
                                    [[k, i64, n]],
                                    [
                                        while,
                                        ['>=', k, 8],
                                        [store, i64, dp, 0, iv],
                                        [store, i64, dp, 8, iv],
                                        [store, i64, dp, 16, iv],
                                        [store, i64, dp, 24, iv],
                                        [store, i64, dp, 32, iv],
                                        [store, i64, dp, 40, iv],
                                        [store, i64, dp, 48, iv],
                                        [store, i64, dp, 56, iv],
                                        ['set!', dp, ['ptr+', dp, 64]],
                                        ['set!', k, ['-', k, 8]]
                                    ],
                                    [
                                        'if',
                                        ['>=', k, 4],
                                        [
                                            progn,
                                            [store, i64, dp, 0, iv],
                                            [store, i64, dp, 8, iv],
                                            [store, i64, dp, 16, iv],
                                            [store, i64, dp, 24, iv],
                                            ['set!', dp, ['ptr+', dp, 32]],
                                            ['set!', k, ['-', k, 4]]
                                        ]
                                    ],
                                    [
                                        while,
                                        ['>', k, 0],
                                        [store, i64, dp, 0, iv],
                                        ['set!', dp, ['ptr+', dp, 8]],
                                        ['set!', k, ['-', k, 1]]
                                    ]
                                ],
                                [ret, ['i64->val', ['or', cur, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_from_list",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['if', ['>', n, 33554432], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, ['*', n, 8]]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [c2, val, lst],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 136]],
                    [store, i64, pp, 8, n],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [tl, val, [load, val, cp, 16]],
                                [ev, i64, [call, "rt_w1d_val_to_i64", el]]
                            ],
                            [storex, i64, ['i64->ptr', p], i, 8, 16, ev],
                            ['set!', c2, tl],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                [
                    'let',
                    [[ov, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, ov, -5], 248], 136], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ov, 3]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'let*',
                                [[x, i64, [loadx, i64, ov, i, 8, 11]], [sx, i64, [shl, x, 3]]],
                                ['if', ['==', [sar, sx, 3], x], [ret, ['fix-word', sx]]],
                                [tailcall, "rt_w1d_i64_to_val", x]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i64_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]],
                    [nv, i64, [call, "rt_w1d_val_to_i64", val_v]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [ov, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [memcpy, ['i64->ptr', ['+', p, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 136]],
                    [storex, i64, ['i64->ptr', p], i, 8, 16, nv],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ]
    ].

%% Part 2 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_i64_vec_set` .. `rt_b_i64_vec_sum` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_02() ->
    [
        [
            routine,
            "rt_b_i64_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 136],
                        [tailcall, "rt_w1d_err_not_i64v_val", w]
                    ],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'let',
                                [[wv, i64, ['val->i64', val_v]]],
                                [
                                    'if',
                                    ['and', ['==', ['and', wv, 7], 0], ['!=', ['tc-load', sandbox], 2]],
                                    [
                                        'let*',
                                        [[totb, i64, ['+', 16, [shl, n, 3]]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                                        [
                                            'if',
                                            ['and', ['u>=', nxt, cur], ['u<=', nxt, ['hl-get']]],
                                            [
                                                progn,
                                                ['hp-set', nxt],
                                                [memcpy, ['i64->ptr', ['+', cur, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                                                [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 136]],
                                                [storex, i64, ['i64->ptr', cur], i, 8, 16, [sar, wv, 3]],
                                                [ret, ['i64->val', ['or', cur, 5]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [tailcall, "rt_w1d_i64_vec_set_slow", v, i, val_v]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_i64_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let',
                [[nv, i64, [call, "rt_w1d_val_to_i64", val_v]]],
                [storex, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16, nv],
                [ret, v]
            ]
        ],
        [
            routine,
            "rt_fbip_i64_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_i64_vec_set", v, idx, val_v]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i64v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 136],
                        [tailcall, "rt_w1d_err_not_i64v_val", w]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', ov, ['tc-load', 'old-start']],
                                    ['u>=', ov, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_b_i64_vec_set", v, idx, val_v]
                        ],
                        [
                            'let',
                            [[wi, i64, ['val->i64', idx]]],
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[wv, i64, ['val->i64', val_v]]],
                                    [
                                        'if',
                                        ['==', ['and', wv, 7], 0],
                                        [progn, [storex, i64, ['i64->ptr', ov], i, 8, 16, [sar, wv, 3]], [ret, v]]
                                    ],
                                    [tailcall, "rt_w1d_fbip_i64_vec_set_slow", v, i, val_v]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i64_sum_lanes",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['and', ['>=', n, 8], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                        [tailcall, "rt_w1x_i64_sum_avx", p, n]
                    ]
                ]
            ],
            [
                'let',
                [[c, ptr, ['i64->ptr', p]], [k, i64, [shr, n, 2]], [sh, i64, 0], [sl, i64, 0]],
                [
                    while,
                    ['>', k, 0],
                    [
                        'set!',
                        sl,
                        [
                            '+',
                            sl,
                            [
                                '+',
                                ['+', [zext, i64, [load, i32, c, 0]], [zext, i64, [load, i32, c, 8]]],
                                ['+', [zext, i64, [load, i32, c, 16]], [zext, i64, [load, i32, c, 24]]]
                            ]
                        ]
                    ],
                    [
                        'set!',
                        sh,
                        [
                            '+',
                            sh,
                            [
                                '+',
                                ['+', [sext, i64, [load, i32, c, 4]], [sext, i64, [load, i32, c, 12]]],
                                ['+', [sext, i64, [load, i32, c, 20]], [sext, i64, [load, i32, c, 28]]]
                            ]
                        ]
                    ],
                    ['set!', c, ['ptr+', c, 32]],
                    ['set!', k, ['-', k, 1]]
                ],
                ['set!', k, ['and', n, 3]],
                [
                    while,
                    ['>', k, 0],
                    ['set!', sl, ['+', sl, [zext, i64, [load, i32, c, 0]]]],
                    ['set!', sh, ['+', sh, [sext, i64, [load, i32, c, 4]]]],
                    ['set!', c, ['ptr+', c, 8]],
                    ['set!', k, ['-', k, 1]]
                ],
                [
                    'let*',
                    [
                        [l1, i64, [shl, sh, 32]],
                        [lo, i64, ['+', l1, sl]],
                        [hi, i64, ['+', [sar, sh, 32], ['if', ['u<', lo, l1], 1, 0]]]
                    ],
                    [
                        'if',
                        ['==', hi, [sar, lo, 63]],
                        ['let', [[sx, i64, [shl, lo, 3]]], ['if', ['==', [sar, sx, 3], lo], [ret, ['fix-word', sx]]]]
                    ],
                    [tailcall, "rt_w1d_i128_to_val", lo, hi]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i64_vec_sum_sb",
            [[v, val]],
            '->',
            [val],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]]],
                ['call-void', "rt_w1d_sb_charge", ['+', n, 1]],
                [tailcall, "rt_w1d_i64_sum_lanes", ['+', ['val->i64', v], 11], n]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_sum",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 136]],
                    [tailcall, "rt_w1d_err_not_i64v_val", w]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_i64_vec_sum_sb", v]],
                [tailcall, "rt_w1d_i64_sum_lanes", ['+', w, 11], [load, i64, ['i64->ptr', w], 3]]
            ]
        ]
    ].

%% Part 3 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_f64_vecp` .. `rt_w1d_fbip_f64_vec_set_slow` (7 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_03() ->
    [
        [
            routine,
            "rt_b_f64_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 56],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                [
                    'let',
                    [[vp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, vp, 0], 248], 56], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                    [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_from_list",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['if', ['>', n, 33554432], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, ['*', n, 8]]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [c2, val, lst],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                    [store, i64, pp, 8, n],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [tl, val, [load, val, cp, 16]],
                                [fv, f64, [call, "rt_w1d_val_to_f64", el]]
                            ],
                            [storex, f64, ['i64->ptr', p], i, 8, 16, fv],
                            ['set!', c2, tl],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                [
                    'let',
                    [[ov, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, ov, -5], 248], 56], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ov, 3]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [tailcall, "rt_f64_box", [loadx, f64, ov, i, 8, 11]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f64_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]],
                    [fv, f64, [call, "rt_w1d_val_to_f64", val_v]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [ov, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [memcpy, ['i64->ptr', ['+', p, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 56]],
                    [storex, f64, ['i64->ptr', p], i, 8, 16, fv],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 56],
                        [tailcall, "rt_w1d_err_not_f64v_val", w]
                    ],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'if',
                                ['!=', ['tc-load', sandbox], 2],
                                [
                                    'let*',
                                    [[wv, i64, ['val->i64', val_v]], [tg, i64, ['and', wv, 7]]],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', tg, 0],
                                            ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 216]]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [
                                                    fv,
                                                    f64,
                                                    ['if', ['==', tg, 0], ['i64->f64', [sar, wv, 3]], [load, f64, ['i64->ptr', ['-', wv, 5]], 8]]
                                                ],
                                                [totb, i64, ['+', 16, [shl, n, 3]]],
                                                [cur, i64, ['hp-get']],
                                                [lim, i64, ['hl-get']],
                                                [nxt, i64, ['+', cur, totb]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', nxt, cur], ['u<=', nxt, lim]],
                                                [
                                                    progn,
                                                    ['hp-set', nxt],
                                                    [memcpy, ['i64->ptr', ['+', cur, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                                                    [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 56]],
                                                    [storex, f64, ['i64->ptr', cur], i, 8, 16, fv],
                                                    [ret, ['i64->val', ['or', cur, 5]]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_f64_vec_set_slow", v, i, val_v]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_f64_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let',
                [[fv, f64, [call, "rt_w1d_val_to_f64", val_v]]],
                [storex, f64, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16, fv],
                [ret, v]
            ]
        ]
    ].

%% Part 4 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_fbip_f64_vec_set`, verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_04() ->
    [
        [
            routine,
            "rt_fbip_f64_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_f64_vec_set", v, idx, val_v]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f64v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 56],
                        [tailcall, "rt_w1d_err_not_f64v_val", w]
                    ],
                    [
                        'let*',
                        [
                            [oh, i64, [load, i64, ['i64->ptr', ov], 0]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    [
                                        'and',
                                        ['or', ['u<', ov, ['tc-load', 'old-start']], ['u>=', ov, ['tc-load', 'old-bump']]],
                                        [
                                            'not',
                                            [
                                                'and',
                                                ['==', ['and', ov, 4095], 16],
                                                ['!=', ['and', oh, 4], 0],
                                                ['==', ['load-acq', i64, ['i64->ptr', ov], -8], 1],
                                                ['==', [load, i64, ['i64->ptr', ['+', ov, [shr, oh, 8]]], 0], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_b_f64_vec_set", v, idx, val_v]
                        ],
                        [
                            'let',
                            [[wi, i64, ['val->i64', idx]]],
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [[wv, i64, ['val->i64', val_v]], [tg, i64, ['and', wv, 7]]],
                                    [
                                        'if',
                                        ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 216]],
                                        [
                                            progn,
                                            [storex, f64, ['i64->ptr', ov], i, 8, 16, [load, f64, ['i64->ptr', ['-', wv, 5]], 8]],
                                            [ret, v]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', tg, 0],
                                        [progn, [storex, f64, ['i64->ptr', ov], i, 8, 16, ['i64->f64', [sar, wv, 3]]], [ret, v]]
                                    ],
                                    [tailcall, "rt_w1d_fbip_f64_vec_set_slow", v, i, val_v]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 5 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f64_sum_chunk`, verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_05() ->
    [
        [
            routine,
            "rt_w1d_f64_sum_chunk",
            [[v, val], [start, i64], [m, i64], [has_avx, i64]],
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
                            [cur, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', v], 5], 16], [shl, start, 3]]]],
                            [avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]
                        ],
                        ['if', ['and', ['!=', avx, 0], ['>=', m, 4]], [tailcall, "rt_w1x_f64_sum_avx", cur, m]],
                        [tailcall, "rt_w1x_f64_sum_sse", cur, m]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [[cur, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', v], 5], 16], [shl, start, 3]]]]],
                        ['if', ['or', ['==', has_avx, 0], ['<', m, 4]], [tailcall, "rt_w1x_f64_sum_sse", cur, m]],
                        [tailcall, "rt_w1x_f64_sum_avx", cur, m]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [
                            [cur, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', v], 5], 16], [shl, start, 3]]]],
                            [k, i64, 0],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            'if',
                            ['and', ['!=', has_avx, 0], ['>=', m, 4]],
                            [
                                'let',
                                [
                                    [y00, f64, [f, 0.0]],
                                    [y01, f64, [f, 0.0]],
                                    [y02, f64, [f, 0.0]],
                                    [y03, f64, [f, 0.0]],
                                    [y10, f64, [f, 0.0]],
                                    [y11, f64, [f, 0.0]],
                                    [y12, f64, [f, 0.0]],
                                    [y13, f64, [f, 0.0]],
                                    [y20, f64, [f, 0.0]],
                                    [y21, f64, [f, 0.0]],
                                    [y22, f64, [f, 0.0]],
                                    [y23, f64, [f, 0.0]],
                                    [y30, f64, [f, 0.0]],
                                    [y31, f64, [f, 0.0]],
                                    [y32, f64, [f, 0.0]],
                                    [y33, f64, [f, 0.0]],
                                    [lim16, i64, ['and', m, -16]]
                                ],
                                [
                                    while,
                                    ['<', k, lim16],
                                    ['set!', y00, [fadd, y00, [load, f64, cur, 0]]],
                                    ['set!', y01, [fadd, y01, [load, f64, cur, 8]]],
                                    ['set!', y02, [fadd, y02, [load, f64, cur, 16]]],
                                    ['set!', y03, [fadd, y03, [load, f64, cur, 24]]],
                                    ['set!', y10, [fadd, y10, [load, f64, cur, 32]]],
                                    ['set!', y11, [fadd, y11, [load, f64, cur, 40]]],
                                    ['set!', y12, [fadd, y12, [load, f64, cur, 48]]],
                                    ['set!', y13, [fadd, y13, [load, f64, cur, 56]]],
                                    ['set!', y20, [fadd, y20, [load, f64, cur, 64]]],
                                    ['set!', y21, [fadd, y21, [load, f64, cur, 72]]],
                                    ['set!', y22, [fadd, y22, [load, f64, cur, 80]]],
                                    ['set!', y23, [fadd, y23, [load, f64, cur, 88]]],
                                    ['set!', y30, [fadd, y30, [load, f64, cur, 96]]],
                                    ['set!', y31, [fadd, y31, [load, f64, cur, 104]]],
                                    ['set!', y32, [fadd, y32, [load, f64, cur, 112]]],
                                    ['set!', y33, [fadd, y33, [load, f64, cur, 120]]],
                                    ['set!', cur, ['ptr+', cur, 128]],
                                    ['set!', k, ['+', k, 16]]
                                ],
                                ['set!', y00, [fadd, y00, y10]],
                                ['set!', y01, [fadd, y01, y11]],
                                ['set!', y02, [fadd, y02, y12]],
                                ['set!', y03, [fadd, y03, y13]],
                                ['set!', y20, [fadd, y20, y30]],
                                ['set!', y21, [fadd, y21, y31]],
                                ['set!', y22, [fadd, y22, y32]],
                                ['set!', y23, [fadd, y23, y33]],
                                ['set!', y00, [fadd, y00, y20]],
                                ['set!', y01, [fadd, y01, y21]],
                                ['set!', y02, [fadd, y02, y22]],
                                ['set!', y03, [fadd, y03, y23]],
                                [
                                    while,
                                    ['<=', ['+', k, 4], m],
                                    ['set!', y00, [fadd, y00, [load, f64, cur, 0]]],
                                    ['set!', y01, [fadd, y01, [load, f64, cur, 8]]],
                                    ['set!', y02, [fadd, y02, [load, f64, cur, 16]]],
                                    ['set!', y03, [fadd, y03, [load, f64, cur, 24]]],
                                    ['set!', cur, ['ptr+', cur, 32]],
                                    ['set!', k, ['+', k, 4]]
                                ],
                                [
                                    'let',
                                    [[x0, f64, [fadd, y00, y02]], [x1, f64, [fadd, y01, y03]]],
                                    [
                                        while,
                                        ['<=', ['+', k, 2], m],
                                        ['set!', x0, [fadd, x0, [load, f64, cur, 0]]],
                                        ['set!', x1, [fadd, x1, [load, f64, cur, 8]]],
                                        ['set!', cur, ['ptr+', cur, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ],
                                    ['set!', res, [fadd, x0, x1]],
                                    ['if', ['<', k, m], ['set!', res, [fadd, res, [load, f64, cur, 0]]]]
                                ]
                            ],
                            [
                                'let',
                                [
                                    [x00, f64, [f, 0.0]],
                                    [x01, f64, [f, 0.0]],
                                    [x10, f64, [f, 0.0]],
                                    [x11, f64, [f, 0.0]],
                                    [x20, f64, [f, 0.0]],
                                    [x21, f64, [f, 0.0]],
                                    [x30, f64, [f, 0.0]],
                                    [x31, f64, [f, 0.0]],
                                    [lim8, i64, ['and', m, -8]]
                                ],
                                [
                                    while,
                                    ['<', k, lim8],
                                    ['set!', x00, [fadd, x00, [load, f64, cur, 0]]],
                                    ['set!', x01, [fadd, x01, [load, f64, cur, 8]]],
                                    ['set!', x10, [fadd, x10, [load, f64, cur, 16]]],
                                    ['set!', x11, [fadd, x11, [load, f64, cur, 24]]],
                                    ['set!', x20, [fadd, x20, [load, f64, cur, 32]]],
                                    ['set!', x21, [fadd, x21, [load, f64, cur, 40]]],
                                    ['set!', x30, [fadd, x30, [load, f64, cur, 48]]],
                                    ['set!', x31, [fadd, x31, [load, f64, cur, 56]]],
                                    ['set!', cur, ['ptr+', cur, 64]],
                                    ['set!', k, ['+', k, 8]]
                                ],
                                ['set!', x00, [fadd, x00, x10]],
                                ['set!', x01, [fadd, x01, x11]],
                                ['set!', x20, [fadd, x20, x30]],
                                ['set!', x21, [fadd, x21, x31]],
                                ['set!', x00, [fadd, x00, x20]],
                                ['set!', x01, [fadd, x01, x21]],
                                [
                                    while,
                                    ['<=', ['+', k, 2], m],
                                    ['set!', x00, [fadd, x00, [load, f64, cur, 0]]],
                                    ['set!', x01, [fadd, x01, [load, f64, cur, 8]]],
                                    ['set!', cur, ['ptr+', cur, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ],
                                ['set!', res, [fadd, x00, x01]],
                                ['if', ['<', k, m], ['set!', res, [fadd, res, [load, f64, cur, 0]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% Part 6 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f64_dot_chunk` .. `rt_b_f64_vec_sum` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_06() ->
    [
        [
            routine,
            "rt_w1d_f64_dot_chunk",
            [[a, val], [b, val], [start, i64], [m, i64], [has_avx, i64]],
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
                            [ca, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 3]]]],
                            [cb, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 3]]]],
                            [avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]
                        ],
                        ['if', ['!=', avx, 0], ['if', ['>=', m, 4], [tailcall, "rt_w1x_f64_dot_avx", ca, cb, m]]],
                        [tailcall, "rt_w1x_f64_dot_sse", ca, cb, m]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [ca, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 3]]]],
                            [cb, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 3]]]]
                        ],
                        ['if', ['or', ['==', has_avx, 0], ['<', m, 4]], [tailcall, "rt_w1x_f64_dot_sse", ca, cb, m]],
                        [tailcall, "rt_w1x_f64_dot_avx", ca, cb, m]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [
                            [ca, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 3]]]],
                            [cb, ptr, ['i64->ptr', ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 3]]]],
                            [k, i64, 0],
                            [res, f64, [f, 0.0]]
                        ],
                        [
                            'if',
                            ['and', ['!=', has_avx, 0], ['>=', m, 4]],
                            [
                                'let',
                                [
                                    [y00, f64, [f, 0.0]],
                                    [y01, f64, [f, 0.0]],
                                    [y02, f64, [f, 0.0]],
                                    [y03, f64, [f, 0.0]],
                                    [y10, f64, [f, 0.0]],
                                    [y11, f64, [f, 0.0]],
                                    [y12, f64, [f, 0.0]],
                                    [y13, f64, [f, 0.0]],
                                    [y20, f64, [f, 0.0]],
                                    [y21, f64, [f, 0.0]],
                                    [y22, f64, [f, 0.0]],
                                    [y23, f64, [f, 0.0]],
                                    [y30, f64, [f, 0.0]],
                                    [y31, f64, [f, 0.0]],
                                    [y32, f64, [f, 0.0]],
                                    [y33, f64, [f, 0.0]],
                                    [lim16, i64, ['and', m, -16]]
                                ],
                                [
                                    while,
                                    ['<', k, lim16],
                                    ['set!', y00, [fma, [load, f64, ca, 0], [load, f64, cb, 0], y00]],
                                    ['set!', y01, [fma, [load, f64, ca, 8], [load, f64, cb, 8], y01]],
                                    ['set!', y02, [fma, [load, f64, ca, 16], [load, f64, cb, 16], y02]],
                                    ['set!', y03, [fma, [load, f64, ca, 24], [load, f64, cb, 24], y03]],
                                    ['set!', y10, [fma, [load, f64, ca, 32], [load, f64, cb, 32], y10]],
                                    ['set!', y11, [fma, [load, f64, ca, 40], [load, f64, cb, 40], y11]],
                                    ['set!', y12, [fma, [load, f64, ca, 48], [load, f64, cb, 48], y12]],
                                    ['set!', y13, [fma, [load, f64, ca, 56], [load, f64, cb, 56], y13]],
                                    ['set!', y20, [fma, [load, f64, ca, 64], [load, f64, cb, 64], y20]],
                                    ['set!', y21, [fma, [load, f64, ca, 72], [load, f64, cb, 72], y21]],
                                    ['set!', y22, [fma, [load, f64, ca, 80], [load, f64, cb, 80], y22]],
                                    ['set!', y23, [fma, [load, f64, ca, 88], [load, f64, cb, 88], y23]],
                                    ['set!', y30, [fma, [load, f64, ca, 96], [load, f64, cb, 96], y30]],
                                    ['set!', y31, [fma, [load, f64, ca, 104], [load, f64, cb, 104], y31]],
                                    ['set!', y32, [fma, [load, f64, ca, 112], [load, f64, cb, 112], y32]],
                                    ['set!', y33, [fma, [load, f64, ca, 120], [load, f64, cb, 120], y33]],
                                    ['set!', ca, ['ptr+', ca, 128]],
                                    ['set!', cb, ['ptr+', cb, 128]],
                                    ['set!', k, ['+', k, 16]]
                                ],
                                ['set!', y00, [fadd, y00, y10]],
                                ['set!', y01, [fadd, y01, y11]],
                                ['set!', y02, [fadd, y02, y12]],
                                ['set!', y03, [fadd, y03, y13]],
                                ['set!', y20, [fadd, y20, y30]],
                                ['set!', y21, [fadd, y21, y31]],
                                ['set!', y22, [fadd, y22, y32]],
                                ['set!', y23, [fadd, y23, y33]],
                                ['set!', y00, [fadd, y00, y20]],
                                ['set!', y01, [fadd, y01, y21]],
                                ['set!', y02, [fadd, y02, y22]],
                                ['set!', y03, [fadd, y03, y23]],
                                [
                                    while,
                                    ['<=', ['+', k, 4], m],
                                    ['set!', y00, [fma, [load, f64, ca, 0], [load, f64, cb, 0], y00]],
                                    ['set!', y01, [fma, [load, f64, ca, 8], [load, f64, cb, 8], y01]],
                                    ['set!', y02, [fma, [load, f64, ca, 16], [load, f64, cb, 16], y02]],
                                    ['set!', y03, [fma, [load, f64, ca, 24], [load, f64, cb, 24], y03]],
                                    ['set!', ca, ['ptr+', ca, 32]],
                                    ['set!', cb, ['ptr+', cb, 32]],
                                    ['set!', k, ['+', k, 4]]
                                ],
                                [
                                    'let',
                                    [[x0, f64, [fadd, y00, y02]], [x1, f64, [fadd, y01, y03]]],
                                    [
                                        while,
                                        ['<=', ['+', k, 2], m],
                                        ['set!', x0, [fadd, x0, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]],
                                        ['set!', x1, [fadd, x1, [fmul, [load, f64, ca, 8], [load, f64, cb, 8]]]],
                                        ['set!', ca, ['ptr+', ca, 16]],
                                        ['set!', cb, ['ptr+', cb, 16]],
                                        ['set!', k, ['+', k, 2]]
                                    ],
                                    ['set!', res, [fadd, x0, x1]],
                                    ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                                ]
                            ],
                            [
                                'let',
                                [
                                    [x00, f64, [f, 0.0]],
                                    [x01, f64, [f, 0.0]],
                                    [x10, f64, [f, 0.0]],
                                    [x11, f64, [f, 0.0]],
                                    [x20, f64, [f, 0.0]],
                                    [x21, f64, [f, 0.0]],
                                    [x30, f64, [f, 0.0]],
                                    [x31, f64, [f, 0.0]],
                                    [lim8, i64, ['and', m, -8]]
                                ],
                                [
                                    while,
                                    ['<', k, lim8],
                                    ['set!', x00, [fadd, x00, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]],
                                    ['set!', x01, [fadd, x01, [fmul, [load, f64, ca, 8], [load, f64, cb, 8]]]],
                                    ['set!', x10, [fadd, x10, [fmul, [load, f64, ca, 16], [load, f64, cb, 16]]]],
                                    ['set!', x11, [fadd, x11, [fmul, [load, f64, ca, 24], [load, f64, cb, 24]]]],
                                    ['set!', x20, [fadd, x20, [fmul, [load, f64, ca, 32], [load, f64, cb, 32]]]],
                                    ['set!', x21, [fadd, x21, [fmul, [load, f64, ca, 40], [load, f64, cb, 40]]]],
                                    ['set!', x30, [fadd, x30, [fmul, [load, f64, ca, 48], [load, f64, cb, 48]]]],
                                    ['set!', x31, [fadd, x31, [fmul, [load, f64, ca, 56], [load, f64, cb, 56]]]],
                                    ['set!', ca, ['ptr+', ca, 64]],
                                    ['set!', cb, ['ptr+', cb, 64]],
                                    ['set!', k, ['+', k, 8]]
                                ],
                                ['set!', x00, [fadd, x00, x10]],
                                ['set!', x01, [fadd, x01, x11]],
                                ['set!', x20, [fadd, x20, x30]],
                                ['set!', x21, [fadd, x21, x31]],
                                ['set!', x00, [fadd, x00, x20]],
                                ['set!', x01, [fadd, x01, x21]],
                                [
                                    while,
                                    ['<=', ['+', k, 2], m],
                                    ['set!', x00, [fadd, x00, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]],
                                    ['set!', x01, [fadd, x01, [fmul, [load, f64, ca, 8], [load, f64, cb, 8]]]],
                                    ['set!', ca, ['ptr+', ca, 16]],
                                    ['set!', cb, ['ptr+', cb, 16]],
                                    ['set!', k, ['+', k, 2]]
                                ],
                                ['set!', res, [fadd, x00, x01]],
                                ['if', ['<', k, m], ['set!', res, [fadd, res, [fmul, [load, f64, ca, 0], [load, f64, cb, 0]]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_sum",
            [[v, val]],
            '->',
            [val],
            ['let', [[s, f64, [call, "rt_b_f64_vec_sum_u", v]]], [tailcall, "rt_f64_box", s]]
        ]
    ].

%% Part 7 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f64_add_lanes` .. `rt_b_f64_vec_mul` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_07() ->
    [
        [
            routine,
            "rt_w1d_f64_add_lanes",
            [[dp, i64], [pa, i64], [pb, i64], [n, i64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_f64_add_sse", dp, pa, pb, n, res]
                    ],
                    [tailcall, "rt_w1x_f64_add_avx", dp, pa, pb, n, res]
                ],
                [aarch64, [tailcall, "rt_w1x_f64_add_sse", dp, pa, pb, n, res]],
                [
                    portable,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', pa]],
                            [y, ptr, ['i64->ptr', pb]],
                            [k, i64, [shr, n, 2]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fadd, [load, f64, x, 0], [load, f64, y, 0]]],
                            [store, f64, d, 8, [fadd, [load, f64, x, 8], [load, f64, y, 8]]],
                            [store, f64, d, 16, [fadd, [load, f64, x, 16], [load, f64, y, 16]]],
                            [store, f64, d, 24, [fadd, [load, f64, x, 24], [load, f64, y, 24]]],
                            ['set!', d, ['ptr+', d, 32]],
                            ['set!', x, ['ptr+', x, 32]],
                            ['set!', y, ['ptr+', y, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fadd, [load, f64, x, 0], [load, f64, y, 0]]],
                            ['set!', d, ['ptr+', d, 8]],
                            ['set!', x, ['ptr+', x, 8]],
                            ['set!', y, ['ptr+', y, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f64_ew_slow",
            [[a, val], [b, val], [na, i64], [is_mul, i64]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
            [
                'let*',
                [
                    [totb, i64, ['+', 16, [shl, na, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                [store, i64, pp, 8, na],
                [
                    'if',
                    ['==', is_mul, 0],
                    [
                        tailcall,
                        "rt_w1d_f64_add_lanes",
                        ['+', p, 16],
                        ['+', ['val->i64', a], 11],
                        ['+', ['val->i64', b], 11],
                        na,
                        ['i64->val', ['or', p, 5]]
                    ],
                    [
                        tailcall,
                        "rt_w1d_f64_mul_lanes",
                        ['+', p, 16],
                        ['+', ['val->i64', a], 11],
                        ['+', ['val->i64', b], 11],
                        na,
                        ['i64->val', ['or', p, 5]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wb]
                ],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', wa], 3]]],
                    ['if', ['!=', na, [load, i64, ['i64->ptr', wb], 3]], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_f64_ew_slow", a, b, na, 0]],
                    [
                        'let*',
                        [[totb, i64, ['+', 16, [shl, na, 3]]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_f64_ew_slow", a, b, na, 0]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, ['i64->ptr', cur], 8, na],
                        [
                            tailcall,
                            "rt_w1d_f64_add_lanes",
                            ['+', cur, 16],
                            ['+', wa, 11],
                            ['+', wb, 11],
                            na,
                            ['i64->val', ['or', cur, 5]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f64_mul_lanes",
            [[dp, i64], [pa, i64], [pb, i64], [n, i64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_f64_mul_sse", dp, pa, pb, n, res]
                    ],
                    [tailcall, "rt_w1x_f64_mul_avx", dp, pa, pb, n, res]
                ],
                [aarch64, [tailcall, "rt_w1x_f64_mul_sse", dp, pa, pb, n, res]],
                [
                    portable,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', pa]],
                            [y, ptr, ['i64->ptr', pb]],
                            [k, i64, [shr, n, 2]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fmul, [load, f64, x, 0], [load, f64, y, 0]]],
                            [store, f64, d, 8, [fmul, [load, f64, x, 8], [load, f64, y, 8]]],
                            [store, f64, d, 16, [fmul, [load, f64, x, 16], [load, f64, y, 16]]],
                            [store, f64, d, 24, [fmul, [load, f64, x, 24], [load, f64, y, 24]]],
                            ['set!', d, ['ptr+', d, 32]],
                            ['set!', x, ['ptr+', x, 32]],
                            ['set!', y, ['ptr+', y, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fmul, [load, f64, x, 0], [load, f64, y, 0]]],
                            ['set!', d, ['ptr+', d, 8]],
                            ['set!', x, ['ptr+', x, 8]],
                            ['set!', y, ['ptr+', y, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_mul",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wb]
                ],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', wa], 3]]],
                    ['if', ['!=', na, [load, i64, ['i64->ptr', wb], 3]], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_f64_ew_slow", a, b, na, 1]],
                    [
                        'let*',
                        [[totb, i64, ['+', 16, [shl, na, 3]]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_f64_ew_slow", a, b, na, 1]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, ['i64->ptr', cur], 8, na],
                        [
                            tailcall,
                            "rt_w1d_f64_mul_lanes",
                            ['+', cur, 16],
                            ['+', wa, 11],
                            ['+', wb, 11],
                            na,
                            ['i64->val', ['or', cur, 5]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 8 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f64_scale_lanes` .. `rt_b_f64_vec_axpy` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_08() ->
    [
        [
            routine,
            "rt_w1d_f64_scale_lanes",
            [[dp, i64], [pv, i64], [n, i64], [sc, f64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_f64_scale_sse", dp, pv, n, sc]
                    ],
                    [tailcall, "rt_w1x_f64_scale_avx", dp, pv, n, sc]
                ],
                [aarch64, [tailcall, "rt_w1x_f64_scale_sse", dp, pv, n, sc]],
                [
                    portable,
                    [
                        'let',
                        [[d, ptr, ['i64->ptr', dp]], [x, ptr, ['i64->ptr', pv]], [k, i64, [shr, n, 2]]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fmul, [load, f64, x, 0], sc]],
                            [store, f64, d, 8, [fmul, [load, f64, x, 8], sc]],
                            [store, f64, d, 16, [fmul, [load, f64, x, 16], sc]],
                            [store, f64, d, 24, [fmul, [load, f64, x, 24], sc]],
                            ['set!', d, ['ptr+', d, 32]],
                            ['set!', x, ['ptr+', x, 32]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fmul, [load, f64, x, 0], sc]],
                            ['set!', d, ['ptr+', d, 8]],
                            ['set!', x, ['ptr+', x, 8]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_scale",
            [[v, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [ws, i64, ['val->i64', s]]],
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
                    'if',
                    [
                        'or',
                        ['!=', ['and', ws, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 216]
                    ],
                    [tailcall, "rt_w1n_err_not_f64_val", ws]
                ],
                [tailcall, "rt_b_f64_vec_scale_u", v, [load, f64, ['i64->ptr', ['-', ws, 5]], 8]]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_dot",
            [[a, val], [b, val]],
            '->',
            [val],
            ['let', [[s, f64, [call, "rt_b_f64_vec_dot_u", a, b]]], [tailcall, "rt_f64_box", s]]
        ],
        [
            routine,
            "rt_w1d_f64_axpy_lanes",
            [[dp, i64], [px, i64], [py, i64], [nf, i64], [nu, i64], [sc, f64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        ['if', ['>', nf, 0], [tailcall, "rt_w1x_f64_axpy_avx", dp, px, py, nf, nu, sc, res]]
                    ],
                    [tailcall, "rt_w1x_f64_axpy_sse", dp, px, py, ['+', [shl, nf, 2], nu], sc, res]
                ],
                [
                    aarch64,
                    ['if', ['>', nf, 0], [tailcall, "rt_w1x_f64_axpy_avx", dp, px, py, nf, nu, sc, res]],
                    [tailcall, "rt_w1x_f64_axpy_sse", dp, px, py, nu, sc, res]
                ],
                [
                    portable,
                    [
                        'let',
                        [[d, ptr, ['i64->ptr', dp]], [x, ptr, ['i64->ptr', px]], [y, ptr, ['i64->ptr', py]], [k, i64, nf]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f64, d, 0, [fma, sc, [load, f64, x, 0], [load, f64, y, 0]]],
                            [store, f64, d, 8, [fma, sc, [load, f64, x, 8], [load, f64, y, 8]]],
                            [store, f64, d, 16, [fma, sc, [load, f64, x, 16], [load, f64, y, 16]]],
                            [store, f64, d, 24, [fma, sc, [load, f64, x, 24], [load, f64, y, 24]]],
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
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_axpy",
            [[a, val], [x, val], [y, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 216]
                    ],
                    [tailcall, "rt_w1n_err_not_f64_val", wa]
                ],
                [tailcall, "rt_b_f64_vec_axpy_u", [load, f64, ['i64->ptr', ['-', wa, 5]], 8], x, y]
            ]
        ]
    ].

%% Part 9 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_fbip_f64_vec_axpy` .. `rt_b_f32_vec_from_list` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_09() ->
    [
        [
            routine,
            "rt_fbip_f64_vec_axpy",
            [[a, val], [x, val], [y, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 216]
                    ],
                    [tailcall, "rt_w1n_err_not_f64_val", wa]
                ],
                [tailcall, "rt_fbip_f64_vec_axpy_u", [load, f64, ['i64->ptr', ['-', wa, 5]], 8], x, y]
            ]
        ],
        [
            routine,
            "rt_b_f32_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 88],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                [
                    'let',
                    [[vp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, vp, 0], 248], 88], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                    [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_vec_make_slow",
            [[n, i64], [init, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
            [
                'let*',
                [
                    [u32, i64, [zext, i64, [call, "rt_w1d_val_to_f32_bits", init]]],
                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [nw, i64, [shr, n, 1]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                [store, i64, pp, 8, n],
                ['if', ['!=', ['and', n, 1], 0], [store, i64, pp, ['+', 16, [shl, nw, 3]], u32]],
                [
                    tailcall,
                    "rt_w1x_fill64",
                    ['i64->ptr', ['+', p, 16]],
                    nw,
                    ['or', u32, [shl, u32, 32]],
                    ['i64->val', ['or', p, 5]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_make",
            [[n_v, val], [init, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wn, i64, ['val->i64', n_v]]],
                ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    ['if', ['u>', n, 134217724], [tailcall, "rt_w1d_err_vsz_val", 134217724]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_f32_vec_make_slow", n, init]],
                    [
                        'let*',
                        [[wi, i64, ['val->i64', init]], [tg, i64, ['and', wi, 7]], [u32, i64, 0]],
                        [
                            'if',
                            ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 216]],
                            ['set!', u32, [zext, i64, ['f32->bits', ['f64->f32', [load, f64, ['i64->ptr', wi], 3]]]]],
                            [
                                'if',
                                ['==', tg, 0],
                                [
                                    'let',
                                    [[iv, i64, [sar, wi, 3]]],
                                    [
                                        'if',
                                        ['u>', ['+', iv, 16777216], 33554432],
                                        [tailcall, "rt_w1d_f32_vec_make_slow", n, ['i64->val', wi]]
                                    ],
                                    ['set!', u32, [zext, i64, ['f32->bits', ['f64->f32', ['i64->f64', iv]]]]]
                                ],
                                [tailcall, "rt_w1d_f32_vec_make_slow", n, ['i64->val', wi]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                                [cur, i64, ['hp-get']],
                                [lim, i64, ['hl-get']],
                                [nxt, i64, ['+', cur, totb]]
                            ],
                            [
                                'if',
                                ['or', ['u<', nxt, cur], ['u>', nxt, lim]],
                                [tailcall, "rt_w1d_f32_vec_make_slow", n, ['i64->val', wi]]
                            ],
                            ['hp-set', nxt],
                            [
                                'let',
                                [
                                    [pp, ptr, ['i64->ptr', cur]],
                                    [w64, i64, ['or', u32, [shl, u32, 32]]],
                                    [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                                    [nw, i64, [shr, n, 1]]
                                ],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                                [store, i64, pp, 8, n],
                                ['if', ['!=', ['and', n, 1], 0], [store, i64, dp, [shl, nw, 3], u32]],
                                ['if', ['>=', nw, 24], [tailcall, "rt_w1x_fill64", dp, nw, w64, ['i64->val', ['or', cur, 5]]]],
                                [
                                    'let',
                                    [[q, i64, nw]],
                                    [
                                        while,
                                        ['>=', q, 4],
                                        [store, i64, dp, 0, w64],
                                        [store, i64, dp, 8, w64],
                                        [store, i64, dp, 16, w64],
                                        [store, i64, dp, 24, w64],
                                        ['set!', dp, ['ptr+', dp, 32]],
                                        ['set!', q, ['-', q, 4]]
                                    ],
                                    [
                                        while,
                                        ['>', q, 0],
                                        [store, i64, dp, 0, w64],
                                        ['set!', dp, ['ptr+', dp, 8]],
                                        ['set!', q, ['-', q, 1]]
                                    ]
                                ],
                                [ret, ['i64->val', ['or', cur, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_from_list",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['if', ['>', n, 134217724], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, ['*', n, 4]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [c2, val, lst],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                    [store, i64, pp, 8, n],
                    ['if', ['>', n, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [tl, val, [load, val, cp, 16]],
                                [fb, i32, [call, "rt_w1d_val_to_f32_bits", el]]
                            ],
                            [storex, i32, ['i64->ptr', p], i, 4, 16, fb],
                            ['set!', c2, tl],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ]
    ].

%% Part 10 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_f32_vec_ref` .. `rt_w1d_f32_sum4_lanes` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_10() ->
    [
        [
            routine,
            "rt_b_f32_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                [
                    'let',
                    [[ov, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, ov, -5], 248], 88], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ov, 3]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [tailcall, "rt_f64_box", ['f32->f64', [loadx, f32, ov, i, 4, 11]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]],
                    [fb, i32, [call, "rt_w1d_val_to_f32_bits", val_v]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [ov, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [memcpy, ['i64->ptr', ['+', p, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 88]],
                    [storex, i32, ['i64->ptr', p], i, 4, 16, fb],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 88],
                        [tailcall, "rt_w1d_err_not_f32v_val", w]
                    ],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'let',
                                [[wv, i64, ['val->i64', val_v]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', ['tc-load', sandbox], 2],
                                        ['==', ['and', wv, 7], 5],
                                        ['==', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 216]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [fb, i32, ['f32->bits', ['f64->f32', [load, f64, ['i64->ptr', ['-', wv, 5]], 8]]]],
                                            [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                                            [cur, i64, ['hp-get']],
                                            [lim, i64, ['hl-get']],
                                            [nxt, i64, ['+', cur, totb]]
                                        ],
                                        [
                                            'if',
                                            ['and', ['u>=', nxt, cur], ['u<=', nxt, lim]],
                                            [
                                                progn,
                                                ['hp-set', nxt],
                                                [memcpy, ['i64->ptr', ['+', cur, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                                                [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 88]],
                                                [storex, i32, ['i64->ptr', cur], i, 4, 16, fb],
                                                [ret, ['i64->val', ['or', cur, 5]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [tailcall, "rt_w1d_f32_vec_set_slow", v, i, val_v]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_f32_vec_set_slow",
            [[v, val], [i, i64], [val_v, val]],
            '->',
            [val],
            [
                'let',
                [[fb, i32, [call, "rt_w1d_val_to_f32_bits", val_v]]],
                [storex, i32, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 4, 16, fb],
                [ret, v]
            ]
        ],
        [
            routine,
            "rt_fbip_f32_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_f32_vec_set", v, idx, val_v]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_f32v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 88],
                        [tailcall, "rt_w1d_err_not_f32v_val", w]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', ov, ['tc-load', 'old-start']],
                                    ['u>=', ov, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_b_f32_vec_set", v, idx, val_v]
                        ],
                        [
                            'let',
                            [[wi, i64, ['val->i64', idx]]],
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[wv, i64, ['val->i64', val_v]]],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', ['and', wv, 7], 5],
                                            ['==', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 216]
                                        ],
                                        [
                                            progn,
                                            [
                                                storex,
                                                i32,
                                                ['i64->ptr', ov],
                                                i,
                                                4,
                                                16,
                                                ['f32->bits', ['f64->f32', [load, f64, ['i64->ptr', ['-', wv, 5]], 8]]]
                                            ],
                                            [ret, v]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_fbip_f32_vec_set_slow", v, i, val_v]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_sum4_lanes",
            [[p, i64], [nb, i64], [out, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [c, ptr, ['i64->ptr', p]],
                    [k, i64, nb],
                    [s0, f64, [load, f64, ['i64->ptr', out], 0]],
                    [s1, f64, [load, f64, ['i64->ptr', out], 8]],
                    [s2, f64, [load, f64, ['i64->ptr', out], 16]],
                    [s3, f64, [load, f64, ['i64->ptr', out], 24]]
                ],
                [
                    while,
                    ['>', k, 0],
                    ['set!', s0, [fadd, s0, ['f32->f64', [load, f32, c, 0]]]],
                    ['set!', s1, [fadd, s1, ['f32->f64', [load, f32, c, 4]]]],
                    ['set!', s2, [fadd, s2, ['f32->f64', [load, f32, c, 8]]]],
                    ['set!', s3, [fadd, s3, ['f32->f64', [load, f32, c, 12]]]],
                    ['set!', c, ['ptr+', c, 64]],
                    ['set!', k, ['-', k, 1]]
                ],
                [
                    'let',
                    [[o, ptr, ['i64->ptr', out]]],
                    [store, f64, o, 0, s0],
                    [store, f64, o, 8, s1],
                    [store, f64, o, 16, s2],
                    [store, f64, o, 24, s3]
                ],
                [ret]
            ]
        ]
    ].

%% Part 11 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f32_dot4_lanes` .. `rt_w1d_f32_red_tiled` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_11() ->
    [
        [
            routine,
            "rt_w1d_f32_dot4_lanes",
            [[pa, i64], [pb, i64], [nb, i64], [out, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [ca, ptr, ['i64->ptr', pa]],
                    [cb, ptr, ['i64->ptr', pb]],
                    [k, i64, nb],
                    [s0, f64, [load, f64, ['i64->ptr', out], 0]],
                    [s1, f64, [load, f64, ['i64->ptr', out], 8]],
                    [s2, f64, [load, f64, ['i64->ptr', out], 16]],
                    [s3, f64, [load, f64, ['i64->ptr', out], 24]]
                ],
                [
                    while,
                    ['>', k, 0],
                    ['set!', s0, [fma, ['f32->f64', [load, f32, ca, 0]], ['f32->f64', [load, f32, cb, 0]], s0]],
                    ['set!', s1, [fma, ['f32->f64', [load, f32, ca, 4]], ['f32->f64', [load, f32, cb, 4]], s1]],
                    ['set!', s2, [fma, ['f32->f64', [load, f32, ca, 8]], ['f32->f64', [load, f32, cb, 8]], s2]],
                    ['set!', s3, [fma, ['f32->f64', [load, f32, ca, 12]], ['f32->f64', [load, f32, cb, 12]], s3]],
                    ['set!', ca, ['ptr+', ca, 64]],
                    ['set!', cb, ['ptr+', cb, 64]],
                    ['set!', k, ['-', k, 1]]
                ],
                [
                    'let',
                    [[o, ptr, ['i64->ptr', out]]],
                    [store, f64, o, 0, s0],
                    [store, f64, o, 8, s1],
                    [store, f64, o, 16, s2],
                    [store, f64, o, 24, s3]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_red_tiled",
            [[ca, i64], [cb, i64], [nb, i64], [dot, i64], [yi, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[y, ptr, ['i64->ptr', yi]], [j, i64, 0], [true, i64, 0]],
                [while, ['<', j, 16], [storex, i64, y, j, 8, 0, 0], ['set!', j, ['+', j, 1]]],
                [
                    while,
                    ['<', true, nb],
                    [
                        'let*',
                        [[tb, i64, ['if', ['<', ['-', nb, true], 128], ['-', nb, true], 128]], [off, i64, [shl, true, 6]]],
                        [
                            'if',
                            ['!=', dot, 0],
                            [
                                progn,
                                ['call-void', "rt_w1d_f32_dot4_lanes", ['+', ca, off], ['+', cb, off], tb, yi],
                                [
                                    'call-void',
                                    "rt_w1d_f32_dot4_lanes",
                                    ['+', ca, ['+', off, 16]],
                                    ['+', cb, ['+', off, 16]],
                                    tb,
                                    ['+', yi, 32]
                                ],
                                [
                                    'call-void',
                                    "rt_w1d_f32_dot4_lanes",
                                    ['+', ca, ['+', off, 32]],
                                    ['+', cb, ['+', off, 32]],
                                    tb,
                                    ['+', yi, 64]
                                ],
                                [
                                    'call-void',
                                    "rt_w1d_f32_dot4_lanes",
                                    ['+', ca, ['+', off, 48]],
                                    ['+', cb, ['+', off, 48]],
                                    tb,
                                    ['+', yi, 96]
                                ]
                            ],
                            [
                                progn,
                                ['call-void', "rt_w1d_f32_sum4_lanes", ['+', ca, off], tb, yi],
                                ['call-void', "rt_w1d_f32_sum4_lanes", ['+', ca, ['+', off, 16]], tb, ['+', yi, 32]],
                                ['call-void', "rt_w1d_f32_sum4_lanes", ['+', ca, ['+', off, 32]], tb, ['+', yi, 64]],
                                ['call-void', "rt_w1d_f32_sum4_lanes", ['+', ca, ['+', off, 48]], tb, ['+', yi, 96]]
                            ]
                        ],
                        ['set!', true, ['+', true, tb]]
                    ]
                ],
                [ret]
            ]
        ]
    ].

%% Part 12 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_f32_red_chunk`, verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_12() ->
    [
        [
            routine,
            "rt_w1d_f32_red_chunk",
            [[a, val], [b, val], [start, i64], [m, i64], [has_avx, i64], [dot, i64]],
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
                            [ca, i64, ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 2]]],
                            [cb, i64, ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 2]]],
                            [avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]
                        ],
                        [
                            'if',
                            ['!=', avx, 0],
                            [
                                'if',
                                ['>=', m, 8],
                                [
                                    progn,
                                    ['if', ['!=', dot, 0], [tailcall, "rt_w1x_f32_dot_avx", ca, cb, m]],
                                    [tailcall, "rt_w1x_f32_sum_avx", ca, m]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[pa, ptr, ['i64->ptr', ca]], [pb, ptr, ['i64->ptr', cb]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                            [
                                'if',
                                ['!=', dot, 0],
                                [
                                    while,
                                    ['<', k, m],
                                    [
                                        'set!',
                                        acc,
                                        [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                                    ],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', pb, ['ptr+', pb, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    while,
                                    ['<', k, m],
                                    ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, pa, 0]]]],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            [ret, acc]
                        ]
                    ]
                ],
                [
                    aarch64,
                    [
                        'let',
                        [
                            [ca, i64, ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 2]]],
                            [cb, i64, ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 2]]]
                        ],
                        [
                            'if',
                            ['and', ['!=', has_avx, 0], ['>=', m, 8]],
                            [
                                progn,
                                ['if', ['!=', dot, 0], [tailcall, "rt_w1x_f32_dot_avx", ca, cb, m]],
                                [tailcall, "rt_w1x_f32_sum_avx", ca, m]
                            ]
                        ],
                        [
                            'let',
                            [[pa, ptr, ['i64->ptr', ca]], [pb, ptr, ['i64->ptr', cb]], [k, i64, 0], [acc, f64, [f, 0.0]]],
                            [
                                'if',
                                ['!=', dot, 0],
                                [
                                    while,
                                    ['<', k, m],
                                    [
                                        'set!',
                                        acc,
                                        [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                                    ],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', pb, ['ptr+', pb, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    while,
                                    ['<', k, m],
                                    ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, pa, 0]]]],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ],
                            [ret, acc]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [
                            [ca, i64, ['+', ['+', ['-', ['val->i64', a], 5], 16], [shl, start, 2]]],
                            [cb, i64, ['+', ['+', ['-', ['val->i64', b], 5], 16], [shl, start, 2]]],
                            [k, i64, 0],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            'if',
                            ['and', ['!=', has_avx, 0], ['>=', m, 8]],
                            [
                                'let',
                                [[ys, ptr, [alloca, 128]], [nb, i64, [shr, m, 4]]],
                                ['call-void', "rt_w1d_f32_red_tiled", ca, cb, nb, dot, ['ptr->i64', ys]],
                                ['set!', k, ['and', m, -16]],
                                [
                                    'let',
                                    [
                                        [pa, ptr, ['i64->ptr', ['+', ca, [shl, k, 2]]]],
                                        [pb, ptr, ['i64->ptr', ['+', cb, [shl, k, 2]]]],
                                        [y0, f64, [fadd, [load, f64, ys, 0], [load, f64, ys, 32]]],
                                        [y1, f64, [fadd, [load, f64, ys, 8], [load, f64, ys, 40]]],
                                        [y2, f64, [fadd, [load, f64, ys, 16], [load, f64, ys, 48]]],
                                        [y3, f64, [fadd, [load, f64, ys, 24], [load, f64, ys, 56]]],
                                        [z0, f64, [fadd, [load, f64, ys, 64], [load, f64, ys, 96]]],
                                        [z1, f64, [fadd, [load, f64, ys, 72], [load, f64, ys, 104]]],
                                        [z2, f64, [fadd, [load, f64, ys, 80], [load, f64, ys, 112]]],
                                        [z3, f64, [fadd, [load, f64, ys, 88], [load, f64, ys, 120]]]
                                    ],
                                    ['set!', y0, [fadd, y0, z0]],
                                    ['set!', y1, [fadd, y1, z1]],
                                    ['set!', y2, [fadd, y2, z2]],
                                    ['set!', y3, [fadd, y3, z3]],
                                    [
                                        'if',
                                        ['!=', dot, 0],
                                        [
                                            while,
                                            ['<=', ['+', k, 4], m],
                                            ['set!', y0, [fma, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]], y0]],
                                            ['set!', y1, [fma, ['f32->f64', [load, f32, pa, 4]], ['f32->f64', [load, f32, pb, 4]], y1]],
                                            ['set!', y2, [fma, ['f32->f64', [load, f32, pa, 8]], ['f32->f64', [load, f32, pb, 8]], y2]],
                                            ['set!', y3, [fma, ['f32->f64', [load, f32, pa, 12]], ['f32->f64', [load, f32, pb, 12]], y3]],
                                            ['set!', pa, ['ptr+', pa, 16]],
                                            ['set!', pb, ['ptr+', pb, 16]],
                                            ['set!', k, ['+', k, 4]]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', k, 4], m],
                                            ['set!', y0, [fadd, y0, ['f32->f64', [load, f32, pa, 0]]]],
                                            ['set!', y1, [fadd, y1, ['f32->f64', [load, f32, pa, 4]]]],
                                            ['set!', y2, [fadd, y2, ['f32->f64', [load, f32, pa, 8]]]],
                                            ['set!', y3, [fadd, y3, ['f32->f64', [load, f32, pa, 12]]]],
                                            ['set!', pa, ['ptr+', pa, 16]],
                                            ['set!', k, ['+', k, 4]]
                                        ]
                                    ],
                                    ['set!', acc, [fadd, [fadd, [fadd, [fadd, acc, y0], y1], y2], y3]],
                                    ['set!', ca, ['ptr->i64', pa]],
                                    ['set!', cb, ['ptr->i64', pb]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[pa, ptr, ['i64->ptr', ca]], [pb, ptr, ['i64->ptr', cb]]],
                            [
                                'if',
                                ['!=', dot, 0],
                                [
                                    while,
                                    ['<', k, m],
                                    [
                                        'set!',
                                        acc,
                                        [fadd, acc, [fmul, ['f32->f64', [load, f32, pa, 0]], ['f32->f64', [load, f32, pb, 0]]]]
                                    ],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', pb, ['ptr+', pb, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    while,
                                    ['<', k, m],
                                    ['set!', acc, [fadd, acc, ['f32->f64', [load, f32, pa, 0]]]],
                                    ['set!', pa, ['ptr+', pa, 4]],
                                    ['set!', k, ['+', k, 1]]
                                ]
                            ]
                        ],
                        [ret, acc]
                    ]
                ]
            ]
        ]
    ].

%% Part 13 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_f32_vec_sum` .. `rt_b_f32_vec_scale` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_13() ->
    [
        [
            routine,
            "rt_b_f32_vec_sum",
            [[v, val]],
            '->',
            [val],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_f32v", w], [ret, [nil]]]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 88],
                        [progn, ['call-void', "rt_err_not_f32v", w], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [acc, f64, [f, 0.0]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
                        [
                            'let',
                            [[has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]]],
                            [
                                'if',
                                ['>=', n, 32768],
                                [
                                    'let*',
                                    [
                                        [ch, i64, ['and', [shr, n, 2], -16]],
                                        [c0, f64, [call, "rt_w1d_f32_red_chunk", v, v, 0, ch, has_avx, 0]],
                                        [c1, f64, [call, "rt_w1d_f32_red_chunk", v, v, ch, ch, has_avx, 0]],
                                        [c2, f64, [call, "rt_w1d_f32_red_chunk", v, v, ['*', ch, 2], ch, has_avx, 0]],
                                        [s3, i64, ['*', ch, 3]],
                                        [c3, f64, [call, "rt_w1d_f32_red_chunk", v, v, s3, ['-', n, s3], has_avx, 0]]
                                    ],
                                    ['set!', acc, [fadd, [fadd, c0, c1], [fadd, c2, c3]]]
                                ],
                                ['set!', acc, [call, "rt_w1d_f32_red_chunk", v, v, 0, n, has_avx, 0]]
                            ]
                        ],
                        [tailcall, "rt_f64_box", acc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_add_lanes",
            [[dp, i64], [pa, i64], [pb, i64], [n, i64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_f32_add_sse", dp, pa, pb, n, res]
                    ],
                    [tailcall, "rt_w1x_f32_add_avx", dp, pa, pb, n, res]
                ],
                [aarch64, [tailcall, "rt_w1x_f32_add_sse", dp, pa, pb, n, res]],
                [
                    portable,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', pa]],
                            [y, ptr, ['i64->ptr', pb]],
                            [k, i64, [shr, n, 2]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [store, f32, d, 0, ['f32-add', [load, f32, x, 0], [load, f32, y, 0]]],
                            [store, f32, d, 4, ['f32-add', [load, f32, x, 4], [load, f32, y, 4]]],
                            [store, f32, d, 8, ['f32-add', [load, f32, x, 8], [load, f32, y, 8]]],
                            [store, f32, d, 12, ['f32-add', [load, f32, x, 12], [load, f32, y, 12]]],
                            ['set!', d, ['ptr+', d, 16]],
                            ['set!', x, ['ptr+', x, 16]],
                            ['set!', y, ['ptr+', y, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f32, d, 0, ['f32-add', [load, f32, x, 0], [load, f32, y, 0]]],
                            ['set!', d, ['ptr+', d, 4]],
                            ['set!', x, ['ptr+', x, 4]],
                            ['set!', y, ['ptr+', y, 4]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_vec_add_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [[na, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 3]]],
                [
                    'if',
                    ['!=', na, [load, i64, ['i64->ptr', ['val->i64', b]], 3]],
                    [progn, ['call-void', "rt_err_f32add_len"], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, [shl, na, 2]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                    [store, i64, pp, 8, na],
                    ['if', ['>', na, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        tailcall,
                        "rt_w1d_f32_add_lanes",
                        ['+', p, 16],
                        ['+', ['val->i64', a], 11],
                        ['+', ['val->i64', b], 11],
                        na,
                        ['i64->val', ['or', p, 5]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 88]],
                    [tailcall, "rt_w1d_err_not_f32v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 88]],
                    [tailcall, "rt_w1d_err_not_f32v_val", wb]
                ],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', wa], 3]]],
                    [
                        'if',
                        ['or', ['!=', na, [load, i64, ['i64->ptr', wb], 3]], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_f32_vec_add_slow", a, b]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['and', ['+', ['+', 16, [shl, na, 2]], 7], -8]],
                            [cur, i64, ['hp-get']],
                            [nxt, i64, ['+', cur, totb]]
                        ],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_f32_vec_add_slow", a, b]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                            [store, i64, pp, 8, na],
                            ['if', ['>', na, 0], [store, i64, pp, ['-', totb, 8], 0]]
                        ],
                        [
                            tailcall,
                            "rt_w1d_f32_add_lanes",
                            ['+', cur, 16],
                            ['+', wa, 11],
                            ['+', wb, 11],
                            na,
                            ['i64->val', ['or', cur, 5]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_scale_lanes",
            [[dp, i64], [pv, i64], [n, i64], [sc64, f64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_f32_scale_sse", dp, pv, n, sc64, res]
                    ],
                    [tailcall, "rt_w1x_f32_scale_avx", dp, pv, n, sc64, res]
                ],
                [aarch64, [tailcall, "rt_w1x_f32_scale_sse", dp, pv, n, sc64, res]],
                [
                    portable,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', pv]],
                            [sc, f32, ['f64->f32', sc64]],
                            [k, i64, [shr, n, 2]]
                        ],
                        [
                            while,
                            ['>', k, 0],
                            [store, f32, d, 0, ['f32-mul', [load, f32, x, 0], sc]],
                            [store, f32, d, 4, ['f32-mul', [load, f32, x, 4], sc]],
                            [store, f32, d, 8, ['f32-mul', [load, f32, x, 8], sc]],
                            [store, f32, d, 12, ['f32-mul', [load, f32, x, 12], sc]],
                            ['set!', d, ['ptr+', d, 16]],
                            ['set!', x, ['ptr+', x, 16]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        ['set!', k, ['and', n, 3]],
                        [
                            while,
                            ['>', k, 0],
                            [store, f32, d, 0, ['f32-mul', [load, f32, x, 0], sc]],
                            ['set!', d, ['ptr+', d, 4]],
                            ['set!', x, ['ptr+', x, 4]],
                            ['set!', k, ['-', k, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_vec_scale_slow",
            [[v, val], [s, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [sc, f32, ['bits->f32', [call, "rt_w1d_val_to_f32_bits", s]]],
                    [n, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]],
                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
                [
                    'let*',
                    [[p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                    [store, i64, pp, 8, n],
                    ['if', ['>', n, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        tailcall,
                        "rt_w1d_f32_scale_lanes",
                        ['+', p, 16],
                        ['+', ['val->i64', v], 11],
                        n,
                        ['f32->f64', sc],
                        ['i64->val', ['or', p, 5]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f32_vec_scale",
            [[v, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [ws, i64, ['val->i64', s]]],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 88]],
                    [tailcall, "rt_w1d_err_not_f32v_val", wv]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ws, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 216],
                        ['==', ['tc-load', sandbox], 2]
                    ],
                    [tailcall, "rt_w1d_f32_vec_scale_slow", v, s]
                ],
                [
                    'let*',
                    [
                        [n, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                        [cur, i64, ['hp-get']],
                        [nxt, i64, ['+', cur, totb]]
                    ],
                    [
                        'if',
                        ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                        [tailcall, "rt_w1d_f32_vec_scale_slow", v, s]
                    ],
                    ['hp-set', nxt],
                    [
                        'let',
                        [
                            [pp, ptr, ['i64->ptr', cur]],
                            [sc64, f64, ['f32->f64', ['f64->f32', [load, f64, ['i64->ptr', ws], 3]]]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 88]],
                        [store, i64, pp, 8, n],
                        ['if', ['>', n, 0], [store, i64, pp, ['-', totb, 8], 0]],
                        [
                            tailcall,
                            "rt_w1d_f32_scale_lanes",
                            ['+', cur, 16],
                            ['+', wv, 11],
                            n,
                            sc64,
                            ['i64->val', ['or', cur, 5]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 14 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_f32_vec_dot` .. `rt_b_i32_vec_from_list` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_14() ->
    [
        [
            routine,
            "rt_b_f32_vec_dot",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 88]
                    ],
                    [progn, ['call-void', "rt_err_not_f32v", wa], [ret, [nil]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wb, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 88]
                    ],
                    [progn, ['call-void', "rt_err_not_f32v", wb], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [na, i64, [load, i64, ['i64->ptr', ['-', wa, 5]], 8]],
                        [nb, i64, [load, i64, ['i64->ptr', ['-', wb, 5]], 8]]
                    ],
                    ['if', ['!=', na, nb], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
                    [
                        'let',
                        [
                            [has_avx, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]],
                            [acc, f64, [f, 0.0]]
                        ],
                        [
                            'if',
                            ['>=', na, 32768],
                            [
                                'let*',
                                [
                                    [ch, i64, ['and', [shr, na, 2], -16]],
                                    [c0, f64, [call, "rt_w1d_f32_red_chunk", a, b, 0, ch, has_avx, 1]],
                                    [c1, f64, [call, "rt_w1d_f32_red_chunk", a, b, ch, ch, has_avx, 1]],
                                    [c2, f64, [call, "rt_w1d_f32_red_chunk", a, b, ['*', ch, 2], ch, has_avx, 1]],
                                    [s3, i64, ['*', ch, 3]],
                                    [c3, f64, [call, "rt_w1d_f32_red_chunk", a, b, s3, ['-', na, s3], has_avx, 1]]
                                ],
                                ['set!', acc, [fadd, [fadd, c0, c1], [fadd, c2, c3]]]
                            ],
                            ['set!', acc, [call, "rt_w1d_f32_red_chunk", a, b, 0, na, has_avx, 1]]
                        ],
                        [tailcall, "rt_f64_box", acc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 184],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                [
                    'let',
                    [[vp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, vp, 0], 248], 184], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                    [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i32_vec_make_slow",
            [[n, i64], [init, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
            [
                'let*',
                [
                    [u32, i64, ['and', [call, "rt_w1d_val_to_i32", init], 4294967295]],
                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [nw, i64, [shr, n, 1]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                [store, i64, pp, 8, n],
                ['if', ['!=', ['and', n, 1], 0], [store, i64, pp, ['+', 16, [shl, nw, 3]], u32]],
                [
                    tailcall,
                    "rt_w1x_fill64",
                    ['i64->ptr', ['+', p, 16]],
                    nw,
                    ['or', u32, [shl, u32, 32]],
                    ['i64->val', ['or', p, 5]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_make",
            [[n_v, val], [init, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wn, i64, ['val->i64', n_v]]],
                ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    ['if', ['u>', n, 134217724], [tailcall, "rt_w1d_err_vsz_val", 134217724]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', init]]],
                        ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_i32_vec_make_slow", n, ['i64->val', wi]]],
                        [
                            'if',
                            ['!=', ['and', wi, 7], 0],
                            [
                                'if',
                                ['==', ['and', wi, 7], 6],
                                [tailcall, "rt_w1d_err_i32_rng_val"],
                                [tailcall, "rt_w1d_err_not_num_val"]
                            ]
                        ],
                        [
                            'let',
                            [[iv, i64, [sar, wi, 3]]],
                            ['if', ['or', ['<', iv, -2147483648], ['>', iv, 2147483647]], [tailcall, "rt_w1d_err_i32_rng_val"]],
                            [
                                'let*',
                                [
                                    [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                                    [cur, i64, ['hp-get']],
                                    [lim, i64, ['hl-get']],
                                    [nxt, i64, ['+', cur, totb]]
                                ],
                                [
                                    'if',
                                    ['or', ['u<', nxt, cur], ['u>', nxt, lim]],
                                    [tailcall, "rt_w1d_i32_vec_make_slow", n, ['i64->val', wi]]
                                ],
                                ['hp-set', nxt],
                                [
                                    'let*',
                                    [
                                        [pp, ptr, ['i64->ptr', cur]],
                                        [u32, i64, ['and', iv, 4294967295]],
                                        [w64, i64, ['or', u32, [shl, u32, 32]]],
                                        [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                                        [nw, i64, [shr, n, 1]]
                                    ],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                                    [store, i64, pp, 8, n],
                                    ['if', ['!=', ['and', n, 1], 0], [store, i64, dp, [shl, nw, 3], u32]],
                                    ['if', ['>=', nw, 24], [tailcall, "rt_w1x_fill64", dp, nw, w64, ['i64->val', ['or', cur, 5]]]],
                                    [
                                        'let',
                                        [[q, i64, nw]],
                                        [
                                            while,
                                            ['>=', q, 4],
                                            [store, i64, dp, 0, w64],
                                            [store, i64, dp, 8, w64],
                                            [store, i64, dp, 16, w64],
                                            [store, i64, dp, 24, w64],
                                            ['set!', dp, ['ptr+', dp, 32]],
                                            ['set!', q, ['-', q, 4]]
                                        ],
                                        [
                                            while,
                                            ['>', q, 0],
                                            [store, i64, dp, 0, w64],
                                            ['set!', dp, ['ptr+', dp, 8]],
                                            ['set!', q, ['-', q, 1]]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_from_list",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['if', ['>', n, 134217724], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, ['*', n, 4]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [c2, val, lst],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                    [store, i64, pp, 8, n],
                    ['if', ['>', n, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [tl, val, [load, val, cp, 16]],
                                [iv, i32, [trunc, i32, [call, "rt_w1d_val_to_i32", el]]]
                            ],
                            [storex, i32, ['i64->ptr', p], i, 4, 16, iv],
                            ['set!', c2, tl],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ]
    ].

%% Part 15 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_i32_vec_ref` .. `rt_fbip_i32_vec_set` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_15() ->
    [
        [
            routine,
            "rt_b_i32_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                [
                    'let',
                    [[ov, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, ov, -5], 248], 184], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ov, 3]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [ret, ['fix-word', [shl, [sext, i64, [loadx, i32, ov, i, 4, 11]], 3]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i32_vec_set_slow",
            [[v, val], [i, i64], [iv, i32]],
            '->',
            [val],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [ov, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [memcpy, ['i64->ptr', ['+', p, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 184]],
                    [storex, i32, ['i64->ptr', p], i, 4, 16, iv],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 184],
                        [tailcall, "rt_w1d_err_not_i32v_val", w]
                    ],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'let',
                                [[wv, i64, ['val->i64', val_v]]],
                                [
                                    'if',
                                    ['!=', ['and', wv, 7], 0],
                                    [
                                        'if',
                                        ['==', ['and', wv, 7], 6],
                                        [tailcall, "rt_w1d_err_i32_rng_val"],
                                        [tailcall, "rt_w1d_err_not_num_val"]
                                    ]
                                ],
                                [
                                    'let',
                                    [[iv, i64, [sar, wv, 3]]],
                                    ['if', ['!=', [sext, i64, [trunc, i32, iv]], iv], [tailcall, "rt_w1d_err_i32_rng_val"]],
                                    [
                                        'if',
                                        ['!=', ['tc-load', sandbox], 2],
                                        [
                                            'let*',
                                            [
                                                [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                                                [cur, i64, ['hp-get']],
                                                [lim, i64, ['hl-get']],
                                                [nxt, i64, ['+', cur, totb]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', nxt, cur], ['u<=', nxt, lim]],
                                                [
                                                    progn,
                                                    ['hp-set', nxt],
                                                    [memcpy, ['i64->ptr', ['+', cur, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                                                    [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 184]],
                                                    [storex, i32, ['i64->ptr', cur], i, 4, 16, [trunc, i32, iv]],
                                                    [ret, ['i64->val', ['or', cur, 5]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_i32_vec_set_slow", v, i, [trunc, i32, iv]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_i32_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_i32_vec_set", v, idx, val_v]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_i32v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 184],
                        [tailcall, "rt_w1d_err_not_i32v_val", w]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', ov, ['tc-load', 'old-start']],
                                    ['u>=', ov, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_b_i32_vec_set", v, idx, val_v]
                        ],
                        [
                            'let',
                            [[wi, i64, ['val->i64', idx]]],
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[wv, i64, ['val->i64', val_v]]],
                                    [
                                        'if',
                                        ['!=', ['and', wv, 7], 0],
                                        [
                                            'if',
                                            ['==', ['and', wv, 7], 6],
                                            [tailcall, "rt_w1d_err_i32_rng_val"],
                                            [tailcall, "rt_w1d_err_not_num_val"]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[iv, i64, [sar, wv, 3]]],
                                        ['if', ['!=', [sext, i64, [trunc, i32, iv]], iv], [tailcall, "rt_w1d_err_i32_rng_val"]],
                                        [storex, i32, ['i64->ptr', ov], i, 4, 16, [trunc, i32, iv]],
                                        [ret, v]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 16 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_i32_sum_lanes` .. `rt_b_i32_vec_add` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_16() ->
    [
        [
            routine,
            "rt_w1d_i32_sum_lanes",
            [[p, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_i32_sum_avx", p, n]
                    ],
                    [
                        'let',
                        [[c, ptr, ['i64->ptr', p]], [i, i64, 0], [n4, i64, ['and', n, -4]], [s, i64, 0]],
                        [
                            while,
                            ['<', i, n4],
                            [
                                'set!',
                                s,
                                [
                                    '+',
                                    s,
                                    [
                                        '+',
                                        ['+', [sext, i64, [loadx, i32, c, i, 4, 0]], [sext, i64, [loadx, i32, c, i, 4, 4]]],
                                        ['+', [sext, i64, [loadx, i32, c, i, 4, 8]], [sext, i64, [loadx, i32, c, i, 4, 12]]]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 4]]
                        ],
                        [
                            while,
                            ['<', i, n],
                            ['set!', s, ['+', s, [sext, i64, [loadx, i32, c, i, 4, 0]]]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, s]
                    ]
                ],
                [aarch64, [tailcall, "rt_w1x_i32_sum_avx", p, n]],
                [
                    portable,
                    [
                        'let',
                        [[c, ptr, ['i64->ptr', p]], [i, i64, 0], [n4, i64, ['and', n, -4]], [s, i64, 0]],
                        [
                            while,
                            ['<', i, n4],
                            [
                                'set!',
                                s,
                                [
                                    '+',
                                    s,
                                    [
                                        '+',
                                        ['+', [sext, i64, [loadx, i32, c, i, 4, 0]], [sext, i64, [loadx, i32, c, i, 4, 4]]],
                                        ['+', [sext, i64, [loadx, i32, c, i, 4, 8]], [sext, i64, [loadx, i32, c, i, 4, 12]]]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 4]]
                        ],
                        [
                            while,
                            ['<', i, n],
                            ['set!', s, ['+', s, [sext, i64, [loadx, i32, c, i, 4, 0]]]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, s]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_sum",
            [[v, val]],
            '->',
            [val],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_i32v", w], [ret, [nil]]]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 184],
                        [progn, ['call-void', "rt_err_not_i32v", w], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[n, i64, [load, i64, ['i64->ptr', ov], 8]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', n, 1]]],
                        [tailcall, "rt_w1d_i64_to_val", [call, "rt_w1d_i32_sum_lanes", ['+', ['val->i64', v], 11], n]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i32_add_lanes",
            [[dp, i64], [pa, i64], [pb, i64], [n, i64], [res, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_i32_add_sse", dp, pa, pb, n, res]
                    ],
                    [tailcall, "rt_w1x_i32_add_avx", dp, pa, pb, n, res]
                ],
                [aarch64, [tailcall, "rt_w1x_i32_add_sse", dp, pa, pb, n, res]],
                [
                    portable,
                    [
                        'let',
                        [
                            [d, ptr, ['i64->ptr', dp]],
                            [x, ptr, ['i64->ptr', pa]],
                            [y, ptr, ['i64->ptr', pb]],
                            [i, i64, 0],
                            [n2, i64, ['and', n, -2]]
                        ],
                        [
                            while,
                            ['<', i, n2],
                            [
                                storex,
                                i32,
                                d,
                                i,
                                4,
                                0,
                                [trunc, i32, ['+', [sext, i64, [loadx, i32, x, i, 4, 0]], [sext, i64, [loadx, i32, y, i, 4, 0]]]]
                            ],
                            [
                                storex,
                                i32,
                                d,
                                i,
                                4,
                                4,
                                [trunc, i32, ['+', [sext, i64, [loadx, i32, x, i, 4, 4]], [sext, i64, [loadx, i32, y, i, 4, 4]]]]
                            ],
                            ['set!', i, ['+', i, 2]]
                        ],
                        [
                            'if',
                            ['<', i, n],
                            [
                                storex,
                                i32,
                                d,
                                i,
                                4,
                                0,
                                [trunc, i32, ['+', [sext, i64, [loadx, i32, x, i, 4, 0]], [sext, i64, [loadx, i32, y, i, 4, 0]]]]
                            ]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_i32_vec_add_slow",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [[na, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 3]]],
                [
                    'if',
                    ['!=', na, [load, i64, ['i64->ptr', ['val->i64', b]], 3]],
                    [progn, ['call-void', "rt_err_i32add_len"], [ret, [nil]]]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, [shl, na, 2]], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                    [store, i64, pp, 8, na],
                    ['if', ['>', na, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        tailcall,
                        "rt_w1d_i32_add_lanes",
                        ['+', p, 16],
                        ['+', ['val->i64', a], 11],
                        ['+', ['val->i64', b], 11],
                        na,
                        ['i64->val', ['or', p, 5]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_add",
            [[a, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wb]
                ],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', wa], 3]]],
                    [
                        'if',
                        ['or', ['!=', na, [load, i64, ['i64->ptr', wb], 3]], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_i32_vec_add_slow", a, b]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['and', ['+', ['+', 16, [shl, na, 2]], 7], -8]],
                            [cur, i64, ['hp-get']],
                            [nxt, i64, ['+', cur, totb]]
                        ],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_i32_vec_add_slow", a, b]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                            [store, i64, pp, 8, na],
                            ['if', ['>', na, 0], [store, i64, pp, ['-', totb, 8], 0]]
                        ],
                        [
                            tailcall,
                            "rt_w1d_i32_add_lanes",
                            ['+', cur, 16],
                            ['+', wa, 11],
                            ['+', wb, 11],
                            na,
                            ['i64->val', ['or', cur, 5]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 17 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_i32_dot_lanes` .. `rt_b_i32_vec_dot` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_17() ->
    [
        [
            routine,
            "rt_w1d_i32_dot_lanes",
            [[pa, i64], [pb, i64], [n, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [
                    [x, ptr, ['i64->ptr', pa]],
                    [y, ptr, ['i64->ptr', pb]],
                    [i, i64, 0],
                    [n8, i64, ['and', n, -8]],
                    [sh, i64, 0],
                    [sl, i64, 0],
                    [rsum, i64, 0]
                ],
                [
                    while,
                    ['<', i, n8],
                    [
                        'let',
                        [
                            [q, i64, 0],
                            [p, i64, ['*', [sext, i64, [loadx, i32, x, i, 4, 0]], [sext, i64, [loadx, i32, y, i, 4, 0]]]]
                        ],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 4]], [sext, i64, [loadx, i32, y, i, 4, 4]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 8]], [sext, i64, [loadx, i32, y, i, 4, 8]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 12]], [sext, i64, [loadx, i32, y, i, 4, 12]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 16]], [sext, i64, [loadx, i32, y, i, 4, 16]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 20]], [sext, i64, [loadx, i32, y, i, 4, 20]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 24]], [sext, i64, [loadx, i32, y, i, 4, 24]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', p, ['*', [sext, i64, [loadx, i32, x, i, 4, 28]], [sext, i64, [loadx, i32, y, i, 4, 28]]]],
                        ['set!', q, ['+', q, [sar, p, 3]]],
                        ['set!', rsum, ['+', rsum, ['and', p, 7]]],
                        ['set!', sh, ['+', sh, [sar, q, 29]]],
                        ['set!', sl, ['+', sl, [shl, ['and', q, 536870911], 3]]]
                    ],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'let',
                    [[qt, i64, 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let',
                            [[p, i64, ['*', [sext, i64, [loadx, i32, x, i, 4, 0]], [sext, i64, [loadx, i32, y, i, 4, 0]]]]],
                            ['set!', qt, ['+', qt, [sar, p, 3]]],
                            ['set!', rsum, ['+', rsum, ['and', p, 7]]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['set!', sh, ['+', sh, [sar, qt, 29]]],
                    ['set!', sl, ['+', sl, ['+', [shl, ['and', qt, 536870911], 3], rsum]]]
                ],
                [ret, sh, sl]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_dot",
            [[a, val], [b, val]],
            '->',
            [val],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wa, 5]], 0], 248], 184]
                    ],
                    [progn, ['call-void', "rt_err_not_i32v", wa], [ret, [nil]]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wb, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wb, 5]], 0], 248], 184]
                    ],
                    [progn, ['call-void', "rt_err_not_i32v", wb], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [na, i64, [load, i64, ['i64->ptr', ['-', wa, 5]], 8]],
                        [nb, i64, [load, i64, ['i64->ptr', ['-', wb, 5]], 8]]
                    ],
                    ['if', ['!=', na, nb], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', na, 1]]],
                    [
                        'let-mv',
                        [[sh, i64], [sl, i64]],
                        [call, "rt_w1d_i32_dot_lanes", ['+', ['val->i64', a], 11], ['+', ['val->i64', b], 11], na],
                        [
                            'let*',
                            [[lo, i64, ['+', [shl, sh, 32], sl]], [hi, i64, ['+', [sar, sh, 32], ['if', ['u<', lo, sl], 1, 0]]]],
                            [tailcall, "rt_w1d_i128_to_val", lo, hi]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 18 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_b_u8_vecp` .. `rt_b_u8_vec_ref` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_18() ->
    [
        [
            routine,
            "rt_b_u8_vecp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    [
                        'if',
                        ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 248],
                        ['$alien:sym:true'],
                        [nil]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_len",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                [
                    'let',
                    [[vp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', ['and', [load, i64, vp, 0], 248], 248], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                    [ret, ['fix-word', [shl, [load, i64, vp, 8], 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_u8_vec_make_slow",
            [[n, i64], [init, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 3], 1]]],
            [
                'let*',
                [
                    [bv, i8, [trunc, i8, [call, "rt_w1d_val_to_u8", init]]],
                    [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                    [ap, i64, ['if', ['and', ['>=', n, 256], ['!=', ['tc-load', sandbox], 2]], 1, 0]],
                    [p0, i64, [call, "rt_alloc", ['if', ['!=', ap, 0], ['+', totb, 40], totb]]],
                    [r32, i64, ['if', ['and', ['!=', ap, 0], ['==', ['and', p0, 7], 0]], ['and', ['+', p0, 16], 31], 0]],
                    [pad, i64, ['if', ['==', r32, 0], 0, ['if', ['==', r32, 24], 40, ['-', 32, r32]]]],
                    [tail, i64, ['if', ['!=', ap, 0], ['-', 40, pad], 0]],
                    [p, i64, ['+', p0, pad]],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [
                    'if',
                    ['!=', pad, 0],
                    [
                        'let',
                        [[fp, ptr, ['i64->ptr', p0]]],
                        [store, i64, fp, 0, ['or', [shl, pad, 8], 248]],
                        [store, i64, fp, 8, 0]
                    ]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                [store, i64, pp, 8, n],
                [
                    'if',
                    ['!=', tail, 0],
                    [
                        'let',
                        [[tp, ptr, ['i64->ptr', ['+', p, totb]]]],
                        [store, i64, tp, 0, ['or', [shl, tail, 8], 248]],
                        [store, i64, tp, 8, 0]
                    ]
                ],
                [
                    'if',
                    ['>', n, 0],
                    [
                        'let*',
                        [
                            [w64, i64, ['*', [zext, i64, bv], 72340172838076673]],
                            [dp, ptr, ['i64->ptr', ['+', p, 16]]],
                            [nw, i64, [shr, n, 3]],
                            ['rem', i64, ['and', n, 7]]
                        ],
                        [store, i64, pp, ['-', totb, 8], 0],
                        [
                            'if',
                            ['!=', 'rem', 0],
                            [store, i64, dp, [shl, nw, 3], ['and', w64, ['-', [shl, 1, [shl, 'rem', 3]], 1]]]
                        ],
                        ['if', ['>=', nw, 24], [tailcall, "rt_w1x_fill64", dp, nw, w64, ['i64->val', ['or', p, 5]]]],
                        [memset, dp, bv, n]
                    ]
                ],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_make",
            [[n_v, val], [init, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wn, i64, ['val->i64', n_v]]],
                ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    ['if', ['u>', n, 268435456], [tailcall, "rt_w1d_err_vsz_val", 268435456]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', init]]],
                        ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_u8_vec_make_slow", n, ['i64->val', wi]]],
                        [
                            'if',
                            ['!=', ['and', wi, 7], 0],
                            [
                                'if',
                                ['==', ['and', wi, 7], 6],
                                [tailcall, "rt_w1d_err_u8_rng_val"],
                                [tailcall, "rt_w1d_err_not_num_val"]
                            ]
                        ],
                        [
                            'let',
                            [[bv, i64, [sar, wi, 3]]],
                            ['if', ['u>', bv, 255], [tailcall, "rt_w1d_err_u8_rng_val"]],
                            [
                                'let*',
                                [
                                    [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                                    [cur0, i64, ['hp-get']],
                                    [lim, i64, ['hl-get']],
                                    [
                                        r32,
                                        i64,
                                        ['if', ['and', ['>=', n, 256], ['==', ['and', cur0, 7], 0]], ['and', ['+', cur0, 16], 31], 0]
                                    ],
                                    [pad, i64, ['if', ['==', r32, 0], 0, ['if', ['==', r32, 24], 40, ['-', 32, r32]]]],
                                    [cur, i64, ['+', cur0, pad]],
                                    [nxt, i64, ['+', cur, totb]]
                                ],
                                [
                                    'if',
                                    ['or', ['u<', cur, cur0], ['u<', nxt, cur], ['u>', nxt, lim]],
                                    [tailcall, "rt_w1d_u8_vec_make_slow", n, ['i64->val', wi]]
                                ],
                                ['hp-set', nxt],
                                [
                                    'if',
                                    ['!=', pad, 0],
                                    [
                                        'let',
                                        [[fp, ptr, ['i64->ptr', cur0]]],
                                        [store, i64, fp, 0, ['or', [shl, pad, 8], 248]],
                                        [store, i64, fp, 8, 0]
                                    ]
                                ],
                                [
                                    'let',
                                    [[pp, ptr, ['i64->ptr', cur]]],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                                    [store, i64, pp, 8, n],
                                    [
                                        'if',
                                        ['>', n, 0],
                                        [
                                            'let*',
                                            [
                                                [w64, i64, ['*', bv, 72340172838076673]],
                                                [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                                                [nw, i64, [shr, n, 3]],
                                                ['rem', i64, ['and', n, 7]]
                                            ],
                                            [
                                                'if',
                                                ['!=', 'rem', 0],
                                                [store, i64, dp, [shl, nw, 3], ['and', w64, ['-', [shl, 1, [shl, 'rem', 3]], 1]]]
                                            ],
                                            ['if', ['>=', nw, 24], [tailcall, "rt_w1x_fill64", dp, nw, w64, ['i64->val', ['or', cur, 5]]]],
                                            [
                                                'let',
                                                [[q, i64, nw]],
                                                [
                                                    while,
                                                    ['>=', q, 4],
                                                    [store, i64, dp, 0, w64],
                                                    [store, i64, dp, 8, w64],
                                                    [store, i64, dp, 16, w64],
                                                    [store, i64, dp, 24, w64],
                                                    ['set!', dp, ['ptr+', dp, 32]],
                                                    ['set!', q, ['-', q, 4]]
                                                ],
                                                [
                                                    while,
                                                    ['>', q, 0],
                                                    [store, i64, dp, 0, w64],
                                                    ['set!', dp, ['ptr+', dp, 8]],
                                                    ['set!', q, ['-', q, 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_from_list",
            [[lst, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, lst], [n, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                    ['set!', n, ['+', n, 1]],
                    ['if', ['>', n, 268435456], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [c2, val, lst],
                        [i, i64, 0]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                    [store, i64, pp, 8, n],
                    ['if', ['>', n, 0], [store, i64, pp, ['-', totb, 8], 0]],
                    [
                        while,
                        ['<', i, n],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', c2], 1]]],
                                [el, val, [load, val, cp, 8]],
                                [tl, val, [load, val, cp, 16]],
                                [bv, i8, [trunc, i8, [call, "rt_w1d_val_to_u8", el]]]
                            ],
                            [storex, i8, ['i64->ptr', p], i, 1, 16, bv],
                            ['set!', c2, tl],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_ref",
            [[v, val], [idx, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                [
                    'let',
                    [[ov, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, ov, -5], 248], 248], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ov, 3]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [ret, ['fix-word', [shl, [zext, i64, [loadx, i8, ov, i, 1, 11]], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 19 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_u8_vec_set_slow` .. `rt_fbip_u8_vec_copy_str` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_19() ->
    [
        [
            routine,
            "rt_w1d_u8_vec_set_slow",
            [[v, val], [i, i64], [bv, i8]],
            '->',
            [val],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [ov, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [memcpy, ['i64->ptr', ['+', p, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 248]],
                    [storex, i8, ['i64->ptr', p], i, 1, 16, bv],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 248],
                        [tailcall, "rt_w1d_err_not_u8v_val", w]
                    ],
                    [
                        'let',
                        [[wi, i64, ['val->i64', idx]]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                            [
                                'if',
                                ['u>=', i, n],
                                [
                                    progn,
                                    ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                    ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                ]
                            ],
                            [
                                'let',
                                [[wv, i64, ['val->i64', val_v]]],
                                [
                                    'if',
                                    ['!=', ['and', wv, 7], 0],
                                    [
                                        'if',
                                        ['==', ['and', wv, 7], 6],
                                        [tailcall, "rt_w1d_err_u8_rng_val"],
                                        [tailcall, "rt_w1d_err_not_num_val"]
                                    ]
                                ],
                                [
                                    'let',
                                    [[bv, i64, [sar, wv, 3]]],
                                    ['if', ['u>', bv, 255], [tailcall, "rt_w1d_err_u8_rng_val"]],
                                    [
                                        'if',
                                        ['!=', ['tc-load', sandbox], 2],
                                        [
                                            'let*',
                                            [
                                                [totb, i64, ['and', ['+', ['+', 16, n], 7], -8]],
                                                [cur, i64, ['hp-get']],
                                                [lim, i64, ['hl-get']],
                                                [nxt, i64, ['+', cur, totb]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', nxt, cur], ['u<=', nxt, lim]],
                                                [
                                                    progn,
                                                    ['hp-set', nxt],
                                                    [memcpy, ['i64->ptr', ['+', cur, 8]], ['i64->ptr', ['+', ov, 8]], ['-', totb, 8]],
                                                    [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 248]],
                                                    [storex, i8, ['i64->ptr', cur], i, 1, 16, [trunc, i8, bv]],
                                                    [ret, ['i64->val', ['or', cur, 5]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_u8_vec_set_slow", v, i, [trunc, i8, bv]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_u8_vec_set",
            [[v, val], [idx, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_u8_vec_set", v, idx, val_v]],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 248],
                        [tailcall, "rt_w1d_err_not_u8v_val", w]
                    ],
                    [
                        'let*',
                        [
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', ov, lo], ['u>=', ov, ne]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', ov, ['tc-load', 'old-start']],
                                    ['u>=', ov, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_b_u8_vec_set", v, idx, val_v]
                        ],
                        [
                            'let',
                            [[wi, i64, ['val->i64', idx]]],
                            ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ov], 8]], [i, i64, [sar, wi, 3]]],
                                [
                                    'if',
                                    ['u>=', i, n],
                                    [
                                        progn,
                                        ['if', ['<', i, 0], ['set!', i, ['+', i, n]]],
                                        ['if', ['u>=', i, n], [tailcall, "rt_prim_oob_val"]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[wv, i64, ['val->i64', val_v]]],
                                    [
                                        'if',
                                        ['!=', ['and', wv, 7], 0],
                                        [
                                            'if',
                                            ['==', ['and', wv, 7], 6],
                                            [tailcall, "rt_w1d_err_u8_rng_val"],
                                            [tailcall, "rt_w1d_err_not_num_val"]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[bv, i64, [sar, wv, 3]]],
                                        ['if', ['u>', bv, 255], [tailcall, "rt_w1d_err_u8_rng_val"]],
                                        [storex, i8, ['i64->ptr', ov], i, 1, 16, [trunc, i8, bv]],
                                        [ret, v]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_u8_copy_str_alloc",
            [[v, val], [i, i64], [s, val], [n, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [len, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]],
                    [total, i64, ['and', ['+', len, 23], -8]]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, total, 6]]]
                ],
                [
                    'let*',
                    [[obj, i64, [call, "rt_alloc", total]], [src, i64, ['-', ['val->i64', v], 5]]],
                    [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', src, 8]], ['-', total, 8]],
                    [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]],
                    [memcpy, ['i64->ptr', ['+', ['+', obj, 16], i]], ['i64->ptr', ['+', ['val->i64', s], 14]], n],
                    [ret, ['i64->val', ['or', obj, 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_u8_copy_str",
            [[v, val], [off, val], [s, val], [affine, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[vw, i64, ['val->i64', v]], [ws, i64, ['val->i64', s]], [wo, i64, ['val->i64', off]]],
                [
                    'if',
                    ['or', ['!=', ['and', vw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', vw], -5], 248], 248]],
                    [tailcall, "rt_w1d_err_not_u8v_val", vw]
                ],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [
                        [i, i64, [sar, wo, 3]],
                        [len, i64, [load, i64, ['i64->ptr', vw], 3]],
                        [n, i64, [load, i64, ['i64->ptr', ws], 6]]
                    ],
                    ['if', ['or', ['u>', i, len], ['u>', n, ['-', len, i]]], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', n, 0], [ret, ['i64->val', vw]]],
                    [
                        'if',
                        ['or', ['==', affine, 0], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_u8_copy_str_alloc", ['i64->val', vw], i, ['i64->val', ws], n]
                    ],
                    [
                        'let*',
                        [
                            [obj, i64, ['-', vw, 5]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['or', ['u<', obj, lo], ['u>=', obj, ['tc-load', 'nursery-end']]],
                                [
                                    'or',
                                    ['!=', ab, 0],
                                    ['!=', ['tc-load', 'arena-depth'], 0],
                                    ['and', ['!=', ['tc-load', sandbox], 0], ['!=', ['tc-load', sandbox], 3]],
                                    ['u<', obj, ['tc-load', 'old-start']],
                                    ['u>=', obj, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [tailcall, "rt_w1d_u8_copy_str_alloc", ['i64->val', vw], i, ['i64->val', ws], n]
                        ]
                    ],
                    [
                        impl,
                        [
                            'x86-64',
                            [
                                'if',
                                ['u<=', n, 64],
                                [tailcall, "rt_w1f_u8_copy_short", ['i64->val', vw], ['+', ['+', vw, 11], i], ['+', ws, 14], n]
                            ]
                        ],
                        [portable, [progn]]
                    ],
                    [memcpy, ['i64->ptr', ['+', ['+', vw, 11], i]], ['i64->ptr', ['+', ws, 14]], n],
                    [ret, ['i64->val', vw]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_copy_str",
            [[v, val], [off, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u8_copy_str", v, off, s, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_copy_str",
            [[v, val], [off, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_u8_copy_str", v, off, s, 1]
        ]
    ].

%% Part 20 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
%% `rt_w1d_u8_sum_lanes` .. `rt_w1d_u8_vec_find_full` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_pvec_part_20() ->
    [
        [
            routine,
            "rt_w1d_u8_sum_lanes",
            [[p, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [c, ptr, ['i64->ptr', p]],
                    [m0f, i64, ['or', 71777214294589695, ['and', n, 0]]],
                    [nq, i64, [shr, n, 5]],
                    [tot, i64, 0]
                ],
                [
                    while,
                    ['>', nq, 0],
                    [
                        'let',
                        [[blk, i64, ['if', ['u<', nq, 64], nq, 64]], [ln0, i64, 0], [ln1, i64, 0]],
                        ['set!', nq, ['-', nq, blk]],
                        [
                            while,
                            ['>', blk, 0],
                            [
                                'let',
                                [[w, i64, [load, i64, c, 0]]],
                                ['set!', ln0, ['+', ln0, ['+', ['and', w, m0f], ['and', [shr, w, 8], m0f]]]]
                            ],
                            [
                                'let',
                                [[w, i64, [load, i64, c, 8]]],
                                ['set!', ln0, ['+', ln0, ['+', ['and', w, m0f], ['and', [shr, w, 8], m0f]]]]
                            ],
                            [
                                'let',
                                [[w, i64, [load, i64, c, 16]]],
                                ['set!', ln1, ['+', ln1, ['+', ['and', w, m0f], ['and', [shr, w, 8], m0f]]]]
                            ],
                            [
                                'let',
                                [[w, i64, [load, i64, c, 24]]],
                                ['set!', ln1, ['+', ln1, ['+', ['and', w, m0f], ['and', [shr, w, 8], m0f]]]]
                            ],
                            ['set!', c, ['ptr+', c, 32]],
                            ['set!', blk, ['-', blk, 1]]
                        ],
                        [
                            'let*',
                            [
                                [a0, i64, ['+', ['and', ln0, 281470681808895], ['and', [shr, ln0, 16], 281470681808895]]],
                                [a1, i64, ['+', ['and', ln1, 281470681808895], ['and', [shr, ln1, 16], 281470681808895]]],
                                [aa, i64, ['+', a0, a1]]
                            ],
                            ['set!', tot, ['+', tot, ['+', ['and', aa, 4294967295], [shr, aa, 32]]]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[nw, i64, ['and', [shr, n, 3], 3]], [ln, i64, 0]],
                    [
                        while,
                        ['>', nw, 0],
                        [
                            'let',
                            [[w, i64, [load, i64, c, 0]]],
                            ['set!', ln, ['+', ln, ['+', ['and', w, m0f], ['and', [shr, w, 8], m0f]]]]
                        ],
                        ['set!', c, ['ptr+', c, 8]],
                        ['set!', nw, ['-', nw, 1]]
                    ],
                    [
                        'let',
                        [[l2, i64, ['+', ['and', ln, 281470681808895], ['and', [shr, ln, 16], 281470681808895]]]],
                        ['set!', tot, ['+', tot, ['+', ['and', l2, 4294967295], [shr, l2, 32]]]]
                    ]
                ],
                [
                    'let',
                    [[r, i64, ['and', n, 7]]],
                    [
                        while,
                        ['>', r, 0],
                        ['set!', tot, ['+', tot, [zext, i64, [load, i8, c, 0]]]],
                        ['set!', c, ['ptr+', c, 1]],
                        ['set!', r, ['-', r, 1]]
                    ]
                ],
                [ret, ['fix-word', [shl, tot, 3]]]
            ]
        ],
        [
            routine,
            "rt_w1d_u8_vec_sum_sb",
            [[v, val]],
            '->',
            [val],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]]],
                ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 3], 1]],
                [tailcall, "rt_w1d_u8_sum_lanes", ['+', ['val->i64', v], 11], n]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_sum",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 248]],
                    [tailcall, "rt_w1d_err_not_u8v_val", w]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_u8_vec_sum_sb", v]],
                [tailcall, "rt_w1d_u8_sum_lanes", ['+', w, 11], [load, i64, ['i64->ptr', w], 3]]
            ]
        ],
        [
            routine,
            "rt_b_u8_vec_find",
            [[v, val], [bv, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]], [wb, i64, ['val->i64', bv]], [ws, i64, ['val->i64', start]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', w, 7], 5],
                        ['!=', ['and', wb, 7], 0],
                        ['!=', ['and', ws, 7], 0],
                        ['==', ['tc-load', sandbox], 2]
                    ],
                    [tailcall, "rt_w1d_u8_vec_find_full", v, bv, start]
                ],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]], [target, i64, [sar, wb, 3]], [si, i64, [sar, ws, 3]]],
                    [
                        'if',
                        ['or', ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 248], ['u>', target, 255]],
                        [tailcall, "rt_w1d_u8_vec_find_full", v, bv, start]
                    ],
                    [
                        'let',
                        [[n, i64, [load, i64, ['i64->ptr', ov], 8]]],
                        ['if', ['or', ['<', si, 0], ['>', si, n]], [tailcall, "rt_w1d_u8_vec_find_full", v, bv, start]],
                        [tailcall, "rt_w1d_find_byte_words", ['i64->ptr', ['+', ov, 16]], si, n, target]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_u8_vec_find_full",
            [[v, val], [bv, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_u8v", w], [ret, [nil]]]],
                [
                    'let',
                    [[ov, i64, ['-', w, 5]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', ov], 0], 248], 248],
                        [progn, ['call-void', "rt_err_not_u8v", w], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[target, i64, [call, "rt_w1d_val_to_u8", bv]], [ws, i64, ['val->i64', start]]],
                        ['if', ['!=', ['and', ws, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', v], 5]], 8]], [si, i64, [sar, ws, 3]]],
                            ['if', ['or', ['<', si, 0], ['>', si, n]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                            [
                                'if',
                                ['==', ['tc-load', sandbox], 2],
                                ['call-void', "rt_w1d_sb_charge", ['+', [shr, ['-', n, si], 3], 1]]
                            ],
                            [
                                'let',
                                [[idx, i64, [call, "rt_w1d_find_byte_raw", ['+', ['-', ['val->i64', v], 5], 16], n, si, target]]],
                                [ret, ['fix-word', [shl, idx, 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Branchless 8-way bitmask+ctz range-filter & scatter-add/histogram kernels over packed vectors (pure, portable).
% local
xa_air_rt_w1d_pvec_filter() ->
    [
        [
            routine,
            "rt_w1d_i32_filter_write",
            [[vp, ptr], [dst, ptr], [lo, i64], [hi, i64], [min_v, i64], [span, i64], [k_lim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_i32_filter_write_avx", vp, dst, lo, hi, min_v, ['+', min_v, span], k_lim]
                    ]
                ]
            ],
            [
                'let',
                [[i, i64, lo], [lim4, i64, ['-', hi, 3]], [k, i64, 0]],
                [
                    while,
                    ['<', i, lim4],
                    [
                        'let*',
                        [
                            [m0, i64, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 0]], min_v], span], 1, 0]],
                            [m1, i64, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 4]], min_v], span], 1, 0]],
                            [m2, i64, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 8]], min_v], span], 1, 0]],
                            [m3, i64, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 12]], min_v], span], 1, 0]]
                        ],
                        [
                            'if',
                            ['u<=', ['+', k, 4], k_lim],
                            [
                                progn,
                                [storex, i32, dst, k, 4, 0, [trunc, i32, i]],
                                ['set!', k, ['+', k, m0]],
                                [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 1]]],
                                ['set!', k, ['+', k, m1]],
                                [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 2]]],
                                ['set!', k, ['+', k, m2]],
                                [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 3]]],
                                ['set!', k, ['+', k, m3]]
                            ],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', m0, 0],
                                    [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, i]], ['set!', k, ['+', k, 1]]]
                                ],
                                [
                                    'if',
                                    ['!=', m1, 0],
                                    [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 1]]], ['set!', k, ['+', k, 1]]]
                                ],
                                [
                                    'if',
                                    ['!=', m2, 0],
                                    [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 2]]], ['set!', k, ['+', k, 1]]]
                                ],
                                [
                                    'if',
                                    ['!=', m3, 0],
                                    [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, ['+', i, 3]]], ['set!', k, ['+', k, 1]]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 4]]
                    ]
                ],
                [
                    while,
                    ['<', i, hi],
                    [
                        'if',
                        ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 0]], min_v], span],
                        [progn, [storex, i32, dst, k, 4, 0, [trunc, i32, i]], ['set!', k, ['+', k, 1]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, k]
            ]
        ],
        [
            routine,
            "rt_w1d_i32_filter_count",
            [[vp, ptr], [lo, i64], [hi, i64], [min_v, i64], [span, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                        [tailcall, "rt_w1x_i32_filter_count_avx", vp, lo, hi, min_v, ['+', min_v, span]]
                    ]
                ]
            ],
            [
                'let',
                [[i, i64, lo], [lim8, i64, ['-', hi, 7]], [k, i64, 0]],
                [
                    while,
                    ['<', i, lim8],
                    [
                        'let*',
                        [
                            [
                                c0,
                                i64,
                                [
                                    '+',
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 0]], min_v], span], 1, 0],
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 4]], min_v], span], 1, 0]
                                ]
                            ],
                            [
                                c1,
                                i64,
                                [
                                    '+',
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 8]], min_v], span], 1, 0],
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 12]], min_v], span], 1, 0]
                                ]
                            ],
                            [
                                c2,
                                i64,
                                [
                                    '+',
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 16]], min_v], span], 1, 0],
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 20]], min_v], span], 1, 0]
                                ]
                            ],
                            [
                                c3,
                                i64,
                                [
                                    '+',
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 24]], min_v], span], 1, 0],
                                    [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp, i, 4, 28]], min_v], span], 1, 0]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, ['+', ['+', c0, c1], ['+', c2, c3]]]],
                        ['set!', i, ['+', i, 8]]
                    ]
                ],
                [
                    while,
                    ['<', i, hi],
                    [
                        'let',
                        [[d0, i64, [sext, i64, [loadx, i32, vp, i, 4, 0]]]],
                        ['set!', k, ['+', k, [select, ['u<=', ['-', d0, min_v], span], 1, 0]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, k]
            ]
        ],
        [
            routine,
            "rt_b_i32_vec_filter_range",
            [[v, val], [lo_v, val], [hi_v, val], [min_val, val], [max_val, val]],
            '->',
            [val],
            [
                'let',
                [[wv, i64, ['val->i64', v]]],
                ['if', ['!=', ['and', wv, 7], 5], [tailcall, "rt_w1d_err_not_i32v_val", wv]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 184],
                    [tailcall, "rt_w1d_err_not_i32v_val", wv]
                ],
                [
                    'let',
                    [
                        [wlo, i64, ['val->i64', lo_v]],
                        [whi, i64, ['val->i64', hi_v]],
                        [wmn, i64, ['val->i64', min_val]],
                        [wmx, i64, ['val->i64', max_val]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', wlo, 7], 0],
                            ['!=', ['and', whi, 7], 0],
                            ['!=', ['and', wmn, 7], 0],
                            ['!=', ['and', wmx, 7], 0]
                        ],
                        [tailcall, "rt_w1d_err_not_num_val"]
                    ],
                    [
                        'let',
                        [
                            [n, i64, [load, i64, ['i64->ptr', wv], 3]],
                            [lo, i64, [sar, wlo, 3]],
                            [hi, i64, [sar, whi, 3]],
                            [mn, i64, [sar, wmn, 3]],
                            [mx, i64, [sar, wmx, 3]]
                        ],
                        ['if', ['or', ['<', lo, 0], ['<', hi, lo], ['>', hi, n]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'if',
                            ['or', ['<', mn, -2147483648], ['>', mn, 2147483647], ['<', mx, -2147483648], ['>', mx, 2147483647]],
                            [tailcall, "rt_w1d_err_i32_rng_val"]
                        ],
                        [
                            'let',
                            [[cnt, i64, ['-', hi, lo]]],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 5]]]],
                            [
                                'if',
                                ['or', ['==', cnt, 0], ['>', mn, mx]],
                                [
                                    'let*',
                                    [[p0, i64, [call, "rt_alloc", 16]], [pp0, ptr, ['i64->ptr', p0]]],
                                    [store, i64, pp0, 0, ['or', [shl, 16, 8], 184]],
                                    [store, i64, pp0, 8, 0],
                                    [ret, ['i64->val', ['or', p0, 5]]]
                                ]
                            ],
                            [
                                'let',
                                [[span, i64, ['-', mx, mn]]],
                                [
                                    'if',
                                    ['<=', cnt, 4096],
                                    [
                                        'let*',
                                        [
                                            [sbuf, ptr, [alloca, 16416]],
                                            [sbuf_i, i64, ['ptr->i64', sbuf]],
                                            [
                                                k,
                                                i64,
                                                [
                                                    call,
                                                    "rt_w1d_i32_filter_write",
                                                    ['i64->ptr', ['+', ['val->i64', v], 11]],
                                                    sbuf,
                                                    lo,
                                                    hi,
                                                    mn,
                                                    span,
                                                    4104
                                                ]
                                            ],
                                            [nb, i64, [shl, k, 2]],
                                            [totb, i64, ['and', ['+', ['+', 16, nb], 7], -8]],
                                            [p, i64, [call, "rt_alloc", totb]],
                                            [pp, ptr, ['i64->ptr', p]]
                                        ],
                                        [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                                        [store, i64, pp, 8, k],
                                        [
                                            'if',
                                            ['>', nb, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0],
                                                [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', sbuf_i], nb]
                                            ]
                                        ],
                                        [ret, ['i64->val', ['or', p, 5]]]
                                    ],
                                    [
                                        'let',
                                        [
                                            [
                                                k,
                                                i64,
                                                [call, "rt_w1d_i32_filter_count", ['i64->ptr', ['+', ['val->i64', v], 11]], lo, hi, mn, span]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', k, 0],
                                            [
                                                'let*',
                                                [[p0, i64, [call, "rt_alloc", 16]], [pp0, ptr, ['i64->ptr', p0]]],
                                                [store, i64, pp0, 0, ['or', [shl, 16, 8], 184]],
                                                [store, i64, pp0, 8, 0],
                                                [ret, ['i64->val', ['or', p0, 5]]]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [totb, i64, ['and', ['+', ['+', 16, [shl, k, 2]], 7], -8]],
                                                [p, i64, [call, "rt_alloc", totb]],
                                                [pp, ptr, ['i64->ptr', p]]
                                            ],
                                            [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                                            [store, i64, pp, 8, k],
                                            [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0],
                                            [
                                                'let',
                                                [
                                                    [
                                                        '_k2',
                                                        i64,
                                                        [
                                                            call,
                                                            "rt_w1d_i32_filter_write",
                                                            ['i64->ptr', ['+', ['val->i64', v], 11]],
                                                            ['i64->ptr', ['+', p, 16]],
                                                            lo,
                                                            hi,
                                                            mn,
                                                            span,
                                                            k
                                                        ]
                                                    ]
                                                ],
                                                [ret, ['i64->val', ['or', p, 5]]]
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

%% Selection-vector f64 filter, dense i32 histogram, and f64 scatter-add routines (pure, portable).
% local
xa_air_rt_w1d_pvec_scatter() ->
    [
        [
            routine,
            "rt_b_f64_vec_filter_sel",
            [[v, val], [sel, val], [op_v, val], [lo_v, val], [hi_v, val]],
            '->',
            [val],
            [
                'let',
                [[wv, i64, ['val->i64', v]], [ws, i64, ['val->i64', sel]], [wo, i64, ['val->i64', op_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wv]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", ws]
                ],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let*',
                    [[op, i64, [sar, wo, 3]]],
                    ['if', ['or', ['<', op, 0], ['>', op, 2]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [lo, f64, [call, "rt_w1d_val_to_f64", lo_v]],
                            [hi, f64, [call, "rt_w1d_val_to_f64", hi_v]],
                            [vn, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]],
                            [sn, i64, [load, i64, ['i64->ptr', ['val->i64', sel]], 3]]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, sn, 5]]]],
                        [
                            'if',
                            ['==', sn, 0],
                            [
                                'let*',
                                [[p0, i64, [call, "rt_alloc", 16]], [pp0, ptr, ['i64->ptr', p0]]],
                                [store, i64, pp0, 0, ['or', [shl, 16, 8], 184]],
                                [store, i64, pp0, 8, 0],
                                [ret, ['i64->val', ['or', p0, 5]]]
                            ]
                        ],
                        [
                            'if',
                            ['<=', sn, 4096],
                            [
                                'let*',
                                [
                                    [sbuf, ptr, [alloca, 16388]],
                                    [sbuf_i, i64, ['ptr->i64', sbuf]],
                                    [vp, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]],
                                    [sp, ptr, ['i64->ptr', ['+', ['val->i64', sel], 11]]],
                                    [j, i64, 0],
                                    [lim4, i64, ['-', sn, 3]],
                                    [k, i64, 0]
                                ],
                                [
                                    'if',
                                    ['==', op, 0],
                                    [
                                        progn,
                                        [
                                            while,
                                            ['<', j, lim4],
                                            [
                                                'let',
                                                [
                                                    [r0, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]],
                                                    [r1, i64, [sext, i64, [loadx, i32, sp, j, 4, 4]]],
                                                    [r2, i64, [sext, i64, [loadx, i32, sp, j, 4, 8]]],
                                                    [r3, i64, [sext, i64, [loadx, i32, sp, j, 4, 12]]]
                                                ],
                                                [
                                                    'if',
                                                    ['or', ['u>=', r0, vn], ['u>=', r1, vn], ['u>=', r2, vn], ['u>=', r3, vn]],
                                                    [tailcall, "rt_prim_oob_val"]
                                                ],
                                                [
                                                    'let',
                                                    [
                                                        [x0, f64, [loadx, f64, vp, r0, 8, 0]],
                                                        [x1, f64, [loadx, f64, vp, r1, 8, 0]],
                                                        [x2, f64, [loadx, f64, vp, r2, 8, 0]],
                                                        [x3, f64, [loadx, f64, vp, r3, 8, 0]]
                                                    ],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r0]],
                                                    ['set!', k, ['+', k, ['and', [select, ['f>=', x0, lo], 1, 0], [select, ['f<=', x0, hi], 1, 0]]]],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r1]],
                                                    ['set!', k, ['+', k, ['and', [select, ['f>=', x1, lo], 1, 0], [select, ['f<=', x1, hi], 1, 0]]]],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r2]],
                                                    ['set!', k, ['+', k, ['and', [select, ['f>=', x2, lo], 1, 0], [select, ['f<=', x2, hi], 1, 0]]]],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r3]],
                                                    ['set!', k, ['+', k, ['and', [select, ['f>=', x3, lo], 1, 0], [select, ['f<=', x3, hi], 1, 0]]]],
                                                    ['set!', j, ['+', j, 4]]
                                                ]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['<', j, sn],
                                            [
                                                'let',
                                                [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]]],
                                                ['if', ['u>=', r, vn], [tailcall, "rt_prim_oob_val"]],
                                                [
                                                    'let',
                                                    [[x, f64, [loadx, f64, vp, r, 8, 0]]],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r]],
                                                    ['set!', k, ['+', k, ['and', [select, ['f>=', x, lo], 1, 0], [select, ['f<=', x, hi], 1, 0]]]],
                                                    ['set!', j, ['+', j, 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', op, 1],
                                        [
                                            progn,
                                            [
                                                while,
                                                ['<', j, lim4],
                                                [
                                                    'let',
                                                    [
                                                        [r0, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]],
                                                        [r1, i64, [sext, i64, [loadx, i32, sp, j, 4, 4]]],
                                                        [r2, i64, [sext, i64, [loadx, i32, sp, j, 4, 8]]],
                                                        [r3, i64, [sext, i64, [loadx, i32, sp, j, 4, 12]]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['or', ['u>=', r0, vn], ['u>=', r1, vn], ['u>=', r2, vn], ['u>=', r3, vn]],
                                                        [tailcall, "rt_prim_oob_val"]
                                                    ],
                                                    [
                                                        'let',
                                                        [
                                                            [x0, f64, [loadx, f64, vp, r0, 8, 0]],
                                                            [x1, f64, [loadx, f64, vp, r1, 8, 0]],
                                                            [x2, f64, [loadx, f64, vp, r2, 8, 0]],
                                                            [x3, f64, [loadx, f64, vp, r3, 8, 0]]
                                                        ],
                                                        [storex, i32, sbuf, k, 4, 0, [trunc, i32, r0]],
                                                        ['set!', k, ['+', k, [select, ['f<', x0, hi], 1, 0]]],
                                                        [storex, i32, sbuf, k, 4, 0, [trunc, i32, r1]],
                                                        ['set!', k, ['+', k, [select, ['f<', x1, hi], 1, 0]]],
                                                        [storex, i32, sbuf, k, 4, 0, [trunc, i32, r2]],
                                                        ['set!', k, ['+', k, [select, ['f<', x2, hi], 1, 0]]],
                                                        [storex, i32, sbuf, k, 4, 0, [trunc, i32, r3]],
                                                        ['set!', k, ['+', k, [select, ['f<', x3, hi], 1, 0]]],
                                                        ['set!', j, ['+', j, 4]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                while,
                                                ['<', j, sn],
                                                [
                                                    'let',
                                                    [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]]],
                                                    ['if', ['u>=', r, vn], [tailcall, "rt_prim_oob_val"]],
                                                    [
                                                        'let',
                                                        [[x, f64, [loadx, f64, vp, r, 8, 0]]],
                                                        [storex, i32, sbuf, k, 4, 0, [trunc, i32, r]],
                                                        ['set!', k, ['+', k, [select, ['f<', x, hi], 1, 0]]],
                                                        ['set!', j, ['+', j, 1]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['<', j, sn],
                                            [
                                                'let',
                                                [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]]],
                                                ['if', ['u>=', r, vn], [tailcall, "rt_prim_oob_val"]],
                                                [
                                                    'let',
                                                    [[x, f64, [loadx, f64, vp, r, 8, 0]]],
                                                    [storex, i32, sbuf, k, 4, 0, [trunc, i32, r]],
                                                    ['set!', k, ['+', k, [select, ['f>', x, lo], 1, 0]]],
                                                    ['set!', j, ['+', j, 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [nb, i64, [shl, k, 2]],
                                        [totb, i64, ['and', ['+', ['+', 16, nb], 7], -8]],
                                        [p, i64, [call, "rt_alloc", totb]],
                                        [pp, ptr, ['i64->ptr', p]]
                                    ],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                                    [store, i64, pp, 8, k],
                                    [
                                        'if',
                                        ['>', nb, 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0],
                                            [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', sbuf_i], nb]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', p, 5]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [
                                [vp0, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]],
                                [sp0, ptr, ['i64->ptr', ['+', ['val->i64', sel], 11]]],
                                [j, i64, 0],
                                [k_tot, i64, 0]
                            ],
                            [
                                while,
                                ['<', j, sn],
                                [
                                    'let',
                                    [[r, i64, [sext, i64, [loadx, i32, sp0, j, 4, 0]]]],
                                    ['if', ['u>=', r, vn], [tailcall, "rt_prim_oob_val"]],
                                    [
                                        'let',
                                        [[x, f64, [loadx, f64, vp0, r, 8, 0]]],
                                        [
                                            'set!',
                                            k_tot,
                                            [
                                                '+',
                                                k_tot,
                                                [
                                                    'if',
                                                    ['==', op, 0],
                                                    ['and', [select, ['f>=', x, lo], 1, 0], [select, ['f<=', x, hi], 1, 0]],
                                                    ['if', ['==', op, 1], [select, ['f<', x, hi], 1, 0], [select, ['f>', x, lo], 1, 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ],
                            [
                                'if',
                                ['==', k_tot, 0],
                                [
                                    'let*',
                                    [[p0, i64, [call, "rt_alloc", 16]], [pp0, ptr, ['i64->ptr', p0]]],
                                    [store, i64, pp0, 0, ['or', [shl, 16, 8], 184]],
                                    [store, i64, pp0, 8, 0],
                                    [ret, ['i64->val', ['or', p0, 5]]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [totb, i64, ['and', ['+', ['+', 16, [shl, k_tot, 2]], 7], -8]],
                                    [p, i64, [call, "rt_alloc", totb]],
                                    [pp, ptr, ['i64->ptr', p]],
                                    [vp, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]],
                                    [sp, ptr, ['i64->ptr', ['+', ['val->i64', sel], 11]]],
                                    [dp, ptr, ['i64->ptr', ['+', p, 16]]],
                                    [k, i64, 0]
                                ],
                                [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                                [store, i64, pp, 8, k_tot],
                                [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0],
                                ['set!', j, 0],
                                [
                                    while,
                                    ['<', j, sn],
                                    [
                                        'let*',
                                        [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]], [x, f64, [loadx, f64, vp, r, 8, 0]]],
                                        [storex, i32, dp, k, 4, 0, [trunc, i32, r]],
                                        [
                                            'set!',
                                            k,
                                            [
                                                '+',
                                                k,
                                                [
                                                    'if',
                                                    ['==', op, 0],
                                                    ['and', [select, ['f>=', x, lo], 1, 0], [select, ['f<=', x, hi], 1, 0]],
                                                    ['if', ['==', op, 1], [select, ['f<', x, hi], 1, 0], [select, ['f>', x, lo], 1, 0]]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', k, k_tot], [break]]
                                    ],
                                    ['set!', j, ['+', j, 1]]
                                ],
                                [ret, ['i64->val', ['or', p, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Dense i32 histogram and single-column f64 scatter-add routines (pure, portable).
% local
xa_air_rt_w1d_pvec_hist() ->
    [
        [
            routine,
            "rt_b_i32_vec_hist",
            [[idx, val], [lo_v, val], [hi_v, val], [nb_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wi, i64, ['val->i64', idx]],
                    [wlo, i64, ['val->i64', lo_v]],
                    [whi, i64, ['val->i64', hi_v]],
                    [wnb, i64, ['val->i64', nb_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wi]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', whi, 7], 0], ['!=', ['and', wnb, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [n, i64, [load, i64, ['i64->ptr', wi], 3]],
                        [lo, i64, [sar, wlo, 3]],
                        [hi, i64, [sar, whi, 3]],
                        [nb, i64, [sar, wnb, 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', lo, 0], ['<', hi, lo], ['>', hi, n], ['<', nb, 0], ['>', nb, 1048576]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', ['+', 1, [shr, ['-', hi, lo], 5]], [shr, nb, 3]]]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, [shl, nb, 3]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]],
                            [dp, ptr, ['i64->ptr', ['+', p, 16]]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 136]],
                        [store, i64, pp, 8, nb],
                        ['if', ['>', nb, 0], [memset, dp, [trunc, i8, 0], [shl, nb, 3]]],
                        [
                            'let',
                            [[ip, ptr, ['i64->ptr', ['+', ['val->i64', idx], 11]]], [i, i64, lo], [lim4, i64, ['-', hi, 3]]],
                            [
                                while,
                                ['<', i, lim4],
                                [
                                    'let',
                                    [
                                        [g0, i64, [sext, i64, [loadx, i32, ip, i, 4, 0]]],
                                        [g1, i64, [sext, i64, [loadx, i32, ip, i, 4, 4]]],
                                        [g2, i64, [sext, i64, [loadx, i32, ip, i, 4, 8]]],
                                        [g3, i64, [sext, i64, [loadx, i32, ip, i, 4, 12]]]
                                    ],
                                    ['if', ['u<', g0, nb], [storex, i64, dp, g0, 8, 0, ['+', [loadx, i64, dp, g0, 8, 0], 1]]],
                                    ['if', ['u<', g1, nb], [storex, i64, dp, g1, 8, 0, ['+', [loadx, i64, dp, g1, 8, 0], 1]]],
                                    ['if', ['u<', g2, nb], [storex, i64, dp, g2, 8, 0, ['+', [loadx, i64, dp, g2, 8, 0], 1]]],
                                    ['if', ['u<', g3, nb], [storex, i64, dp, g3, 8, 0, ['+', [loadx, i64, dp, g3, 8, 0], 1]]],
                                    ['set!', i, ['+', i, 4]]
                                ]
                            ],
                            [
                                while,
                                ['<', i, hi],
                                [
                                    'let',
                                    [[g, i64, [sext, i64, [loadx, i32, ip, i, 4, 0]]]],
                                    ['if', ['u<', g, nb], [storex, i64, dp, g, 8, 0, ['+', [loadx, i64, dp, g, 8, 0], 1]]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_scatter_add",
            [[idx, val], [vals, val], [lo_v, val], [hi_v, val], [nb_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wi, i64, ['val->i64', idx]],
                    [wv, i64, ['val->i64', vals]],
                    [wlo, i64, ['val->i64', lo_v]],
                    [whi, i64, ['val->i64', hi_v]],
                    [wnb, i64, ['val->i64', nb_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wi]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wv]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', whi, 7], 0], ['!=', ['and', wnb, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [ni, i64, [load, i64, ['i64->ptr', wi], 3]],
                        [nv, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [lo, i64, [sar, wlo, 3]],
                        [hi, i64, [sar, whi, 3]],
                        [nb, i64, [sar, wnb, 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', lo, 0], ['<', hi, lo], ['>', hi, ni], ['>', hi, nv], ['<', nb, 0], ['>', nb, 1048576]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', ['+', 1, [shr, ['-', hi, lo], 5]], [shr, nb, 3]]]
                    ],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, [shl, nb, 3]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]],
                            [dp, ptr, ['i64->ptr', ['+', p, 16]]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, pp, 8, nb],
                        ['if', ['>', nb, 0], [memset, dp, [trunc, i8, 0], [shl, nb, 3]]],
                        [
                            'let',
                            [
                                [ip, ptr, ['i64->ptr', ['+', ['val->i64', idx], 11]]],
                                [vp, ptr, ['i64->ptr', ['+', ['val->i64', vals], 11]]],
                                [i, i64, lo],
                                [lim4, i64, ['-', hi, 3]]
                            ],
                            [
                                while,
                                ['<', i, lim4],
                                [
                                    'let',
                                    [
                                        [g0, i64, [sext, i64, [loadx, i32, ip, i, 4, 0]]],
                                        [g1, i64, [sext, i64, [loadx, i32, ip, i, 4, 4]]],
                                        [g2, i64, [sext, i64, [loadx, i32, ip, i, 4, 8]]],
                                        [g3, i64, [sext, i64, [loadx, i32, ip, i, 4, 12]]]
                                    ],
                                    [
                                        'if',
                                        ['u<', g0, nb],
                                        [storex, f64, dp, g0, 8, 0, [fadd, [loadx, f64, dp, g0, 8, 0], [loadx, f64, vp, i, 8, 0]]]
                                    ],
                                    [
                                        'if',
                                        ['u<', g1, nb],
                                        [storex, f64, dp, g1, 8, 0, [fadd, [loadx, f64, dp, g1, 8, 0], [loadx, f64, vp, i, 8, 8]]]
                                    ],
                                    [
                                        'if',
                                        ['u<', g2, nb],
                                        [storex, f64, dp, g2, 8, 0, [fadd, [loadx, f64, dp, g2, 8, 0], [loadx, f64, vp, i, 8, 16]]]
                                    ],
                                    [
                                        'if',
                                        ['u<', g3, nb],
                                        [storex, f64, dp, g3, 8, 0, [fadd, [loadx, f64, dp, g3, 8, 0], [loadx, f64, vp, i, 8, 24]]]
                                    ],
                                    ['set!', i, ['+', i, 4]]
                                ]
                            ],
                            [
                                while,
                                ['<', i, hi],
                                [
                                    'let',
                                    [[g, i64, [sext, i64, [loadx, i32, ip, i, 4, 0]]]],
                                    [
                                        'if',
                                        ['u<', g, nb],
                                        [storex, f64, dp, g, 8, 0, [fadd, [loadx, f64, dp, g, 8, 0], [loadx, f64, vp, i, 8, 0]]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ]
    ].

%% General-purpose 8-way radix hash partitioner for i64 keys + f64 payloads (pure, GC-safe, 1-mul Fibonacci hash).
% local
xa_air_rt_w1d_pvec_radix() ->
    [
        [
            routine,
            "rt_b_i64_vec_radix_part8",
            [[keys, val], [vals, val], [lo_v, val], [hi_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', keys]],
                    [wv, i64, ['val->i64', vals]],
                    [wlo, i64, ['val->i64', lo_v]],
                    [whi, i64, ['val->i64', hi_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 136]],
                    [tailcall, "rt_w1d_err_not_i64v_val", wk]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wv]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', whi, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                        [nv, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [lo, i64, [sar, wlo, 3]],
                        [hi, i64, [sar, whi, 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', lo, 0], ['<', hi, lo], ['>', hi, nk], ['>', hi, nv], ['>', ['-', hi, lo], 8388608]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let',
                        [[n, i64, ['-', hi, lo]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, n, 4]]]],
                        [
                            'let',
                            [[cnts_i, i64, ['ptr->i64', [alloca, 64]]], [cur_i, i64, ['ptr->i64', [alloca, 64]]]],
                            [memset, ['i64->ptr', cnts_i], [trunc, i8, 0], 64],
                            [
                                'let',
                                [
                                    [kp0, ptr, ['i64->ptr', ['+', ['val->i64', keys], 11]]],
                                    [cnts0, ptr, ['i64->ptr', cnts_i]],
                                    [i, i64, lo],
                                    [lim2, i64, ['-', hi, 1]]
                                ],
                                [
                                    while,
                                    ['<', i, lim2],
                                    [
                                        'let*',
                                        [
                                            [k0, i64, [loadx, i64, kp0, i, 8, 0]],
                                            [k1, i64, [loadx, i64, kp0, i, 8, 8]],
                                            [b0, i64, [shr, ['*', ['xor', k0, [shr, k0, 32]], -7046029254386353131], 61]],
                                            [b1, i64, [shr, ['*', ['xor', k1, [shr, k1, 32]], -7046029254386353131], 61]]
                                        ],
                                        [storex, i64, cnts0, b0, 8, 0, ['+', [loadx, i64, cnts0, b0, 8, 0], 1]],
                                        [storex, i64, cnts0, b1, 8, 0, ['+', [loadx, i64, cnts0, b1, 8, 0], 1]],
                                        ['set!', i, ['+', i, 2]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<', i, hi],
                                    [
                                        'let*',
                                        [
                                            [k, i64, [loadx, i64, kp0, i, 8, 0]],
                                            [b, i64, [shr, ['*', ['xor', k, [shr, k, 32]], -7046029254386353131], 61]]
                                        ],
                                        [storex, i64, cnts0, b, 8, 0, ['+', [loadx, i64, cnts0, b, 8, 0], 1]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [[po, i64, [call, "rt_alloc", 88]], [ppo, ptr, ['i64->ptr', po]]],
                                [store, i64, ppo, 0, ['or', [shl, 88, 8], 136]],
                                [store, i64, ppo, 8, 9],
                                [
                                    'let',
                                    [[offs_v, val, ['i64->val', ['or', po, 5]]], [tot_b, i64, ['+', 16, [shl, n, 3]]]],
                                    [
                                        'let',
                                        [[acc, i64, 0], [cnts1, ptr, ['i64->ptr', cnts_i]], [cur1, ptr, ['i64->ptr', cur_i]], [b, i64, 0]],
                                        [
                                            while,
                                            ['<', b, 8],
                                            [storex, i64, ['i64->ptr', ['+', po, 16]], b, 8, 0, acc],
                                            [storex, i64, cur1, b, 8, 0, acc],
                                            ['set!', acc, ['+', acc, [loadx, i64, cnts1, b, 8, 0]]],
                                            ['set!', b, ['+', b, 1]]
                                        ],
                                        [store, i64, ['i64->ptr', ['+', po, 16]], 64, acc]
                                    ],
                                    [
                                        'let*',
                                        [[pk, i64, [call, "rt_alloc", tot_b]], [ppk, ptr, ['i64->ptr', pk]]],
                                        [store, i64, ppk, 0, ['or', [shl, tot_b, 8], 136]],
                                        [store, i64, ppk, 8, n],
                                        [
                                            'let',
                                            [[pks_v, val, ['i64->val', ['or', pk, 5]]]],
                                            [
                                                'let*',
                                                [[pv, i64, [call, "rt_alloc", tot_b]], [ppv, ptr, ['i64->ptr', pv]]],
                                                [store, i64, ppv, 0, ['or', [shl, tot_b, 8], 56]],
                                                [store, i64, ppv, 8, n],
                                                [
                                                    'let',
                                                    [[pvs_v, val, ['i64->val', ['or', pv, 5]]]],
                                                    [
                                                        'let',
                                                        [
                                                            [kp, ptr, ['i64->ptr', ['+', ['val->i64', keys], 11]]],
                                                            [vp, ptr, ['i64->ptr', ['+', ['val->i64', vals], 11]]],
                                                            [dk, ptr, ['i64->ptr', ['+', ['val->i64', pks_v], 11]]],
                                                            [dv, ptr, ['i64->ptr', ['+', ['val->i64', pvs_v], 11]]],
                                                            [cur2, ptr, ['i64->ptr', cur_i]],
                                                            [i, i64, lo],
                                                            [lim2, i64, ['-', hi, 1]]
                                                        ],
                                                        [
                                                            while,
                                                            ['<', i, lim2],
                                                            [
                                                                'let*',
                                                                [
                                                                    [k0, i64, [loadx, i64, kp, i, 8, 0]],
                                                                    [k1, i64, [loadx, i64, kp, i, 8, 8]],
                                                                    [v0, f64, [loadx, f64, vp, i, 8, 0]],
                                                                    [v1, f64, [loadx, f64, vp, i, 8, 8]],
                                                                    [b0, i64, [shr, ['*', ['xor', k0, [shr, k0, 32]], -7046029254386353131], 61]],
                                                                    [b1, i64, [shr, ['*', ['xor', k1, [shr, k1, 32]], -7046029254386353131], 61]],
                                                                    [p0, i64, [loadx, i64, cur2, b0, 8, 0]]
                                                                ],
                                                                [storex, i64, cur2, b0, 8, 0, ['+', p0, 1]],
                                                                [storex, i64, dk, p0, 8, 0, k0],
                                                                [storex, f64, dv, p0, 8, 0, v0],
                                                                [
                                                                    'let',
                                                                    [[p1, i64, [loadx, i64, cur2, b1, 8, 0]]],
                                                                    [storex, i64, cur2, b1, 8, 0, ['+', p1, 1]],
                                                                    [storex, i64, dk, p1, 8, 0, k1],
                                                                    [storex, f64, dv, p1, 8, 0, v1]
                                                                ],
                                                                ['set!', i, ['+', i, 2]]
                                                            ]
                                                        ],
                                                        [
                                                            'if',
                                                            ['<', i, hi],
                                                            [
                                                                'let*',
                                                                [
                                                                    [k, i64, [loadx, i64, kp, i, 8, 0]],
                                                                    [b, i64, [shr, ['*', ['xor', k, [shr, k, 32]], -7046029254386353131], 61]],
                                                                    [pos, i64, [loadx, i64, cur2, b, 8, 0]]
                                                                ],
                                                                [storex, i64, cur2, b, 8, 0, ['+', pos, 1]],
                                                                [storex, i64, dk, pos, 8, 0, k],
                                                                [storex, f64, dv, pos, 8, 0, [loadx, f64, vp, i, 8, 0]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'let',
                                                        [[tail_v, val, [call, "rt_b_cons", pks_v, pvs_v]]],
                                                        [ret, [call, "rt_b_cons", offs_v, tail_v]]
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
        ]
    ].

%% General-purpose conditional 2-column dense key packer, open-addressing hash-sum, and count-distinct-sel.
% local
xa_air_rt_w1d_pvec_hash() ->
    [
        [
            routine,
            "rt_b_i32_vec_pack_cond",
            [[a, val], [b, val], [sh_v, val], [cv, val], [lo_v, val], [hi_v, val], [disc_v, val]],
            '->',
            [val],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [wc, i64, ['val->i64', cv]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 184],
                        ['!=', ['and', wb, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 184],
                        ['!=', ['and', wc, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wc], -5], 248], 184]
                    ],
                    [tailcall, "rt_w1d_err_not_i32v_val", wa]
                ],
                [
                    'let',
                    [
                        [wsh, i64, ['val->i64', sh_v]],
                        [wlo, i64, ['val->i64', lo_v]],
                        [whi, i64, ['val->i64', hi_v]],
                        [wds, i64, ['val->i64', disc_v]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', wsh, 7], 0],
                            ['!=', ['and', wlo, 7], 0],
                            ['!=', ['and', whi, 7], 0],
                            ['!=', ['and', wds, 7], 0]
                        ],
                        [tailcall, "rt_w1d_err_not_num_val"]
                    ],
                    [
                        'let',
                        [
                            [n, i64, [load, i64, ['i64->ptr', wa], 3]],
                            [nb, i64, [load, i64, ['i64->ptr', wb], 3]],
                            [nc, i64, [load, i64, ['i64->ptr', wc], 3]],
                            [sh, i64, [sar, wsh, 3]],
                            [mn, i64, [sar, wlo, 3]],
                            [mx, i64, [sar, whi, 3]],
                            [disc, i64, [sar, wds, 3]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', n, nb],
                                ['!=', n, nc],
                                ['<', sh, 0],
                                ['>', sh, 30],
                                ['>', mn, mx],
                                ['<', disc, -2147483648],
                                ['>', disc, 2147483647]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, n, 5]]]],
                        [
                            'let*',
                            [
                                [totb, i64, ['and', ['+', ['+', 16, [shl, n, 2]], 7], -8]],
                                [p, i64, [call, "rt_alloc", totb]],
                                [pp, ptr, ['i64->ptr', p]],
                                [ap, ptr, ['i64->ptr', ['+', ['val->i64', a], 11]]],
                                [bp, ptr, ['i64->ptr', ['+', ['val->i64', b], 11]]],
                                [cp, ptr, ['i64->ptr', ['+', ['val->i64', cv], 11]]],
                                [dp, ptr, ['i64->ptr', ['+', p, 16]]],
                                [span, i64, ['-', mx, mn]],
                                [bmask, i64, ['-', [shl, 1, sh], 1]],
                                [alim, i64, [shl, 1, ['-', 31, sh]]],
                                [i, i64, 0]
                            ],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 184]],
                            [store, i64, pp, 8, n],
                            ['if', ['>', n, 0], [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0]],
                            [
                                while,
                                ['<', i, n],
                                [
                                    'let*',
                                    [
                                        [c, i64, [sext, i64, [loadx, i32, cp, i, 4, 0]]],
                                        [av, i64, [sext, i64, [loadx, i32, ap, i, 4, 0]]],
                                        [bv, i64, [sext, i64, [loadx, i32, bp, i, 4, 0]]],
                                        [in_r, i64, [select, ['u<=', ['-', c, mn], span], 1, 0]]
                                    ],
                                    [
                                        'if',
                                        ['and', ['!=', in_r, 0], ['or', ['u>=', av, alim], ['u>', bv, bmask]]],
                                        [tailcall, "rt_prim_oob_val"]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [pk, i64, ['or', [shl, av, sh], ['and', bv, bmask]]],
                                            [outv, i64, [select, ['!=', in_r, 0], pk, disc]]
                                        ],
                                        [storex, i32, dp, i, 4, 0, [trunc, i32, outv]],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ]
                            ],
                            [ret, ['i64->val', ['or', p, 5]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_cdist_run",
            [[kp, ptr], [sp, ptr], [hkp, ptr], [j_in, i64], [ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [j, i64, j_in],
                    [nk, i64, [load, i64, ctx, 0]],
                    [ns, i64, [load, i64, ctx, 8]],
                    [mask, i64, [load, i64, ctx, 16]],
                    [salt, i64, [load, i64, ctx, 24]],
                    [used, i64, [load, i64, ctx, 32]],
                    [lim, i64, ['if', ['==', mask, 33554431], ['+', mask, 2], ['+', [shr, mask, 1], 1]]]
                ],
                [
                    while,
                    ['<', j, ns],
                    [
                        'let',
                        [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]]],
                        ['if', ['u>=', r, nk], [ret, -1]],
                        [
                            'let',
                            [[k, i64, [loadx, i64, kp, r, 8, 0]]],
                            [
                                'if',
                                ['==', k, 0],
                                [store, i64, ctx, 40, 1],
                                [
                                    'let*',
                                    [
                                        [x0, i64, ['xor', k, salt]],
                                        [h, i64, ['*', ['xor', x0, [shr, x0, 32]], -7046029254386353131]],
                                        [s, i64, ['and', [shr, h, 32], mask]]
                                    ],
                                    [
                                        while,
                                        ['==', 0, 0],
                                        [
                                            'let',
                                            [[ek, i64, [loadx, i64, hkp, s, 8, 0]]],
                                            ['if', ['==', ek, k], [break]],
                                            [
                                                'if',
                                                ['==', ek, 0],
                                                [
                                                    progn,
                                                    [storex, i64, hkp, s, 8, 0, k],
                                                    ['set!', used, ['+', used, 1]],
                                                    ['if', ['>=', used, lim], [progn, [store, i64, ctx, 32, used], [ret, ['+', j, 1]]]],
                                                    [break]
                                                ]
                                            ],
                                            ['set!', s, ['and', ['+', s, 1], mask]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [store, i64, ctx, 32, used],
                [ret, j]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_count_distinct_sel",
            [[keys, val], [sel, val]],
            '->',
            [val],
            [
                'let',
                [[wk, i64, ['val->i64', keys]], [ws, i64, ['val->i64', sel]]],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 136]],
                    [tailcall, "rt_w1d_err_not_i64v_val", wk]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", ws]
                ],
                [
                    'let',
                    [[nk, i64, [load, i64, ['i64->ptr', wk], 3]], [ns, i64, [load, i64, ['i64->ptr', ws], 3]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ns, 4]]]],
                    ['if', ['==', ns, 0], [ret, ['fix-word', 0]]],
                    [
                        'let',
                        [[cap, i64, 1024], [cmax, i64, ['if', ['>', ns, 262144], 1048576, 8192]]],
                        [while, ['and', ['<', cap, cmax], ['<', cap, ['+', ns, ns]]], ['set!', cap, [shl, cap, 1]]],
                        [
                            'let*',
                            [
                                [hk, val, [call, "rt_b_i64_vec_make", ['fix-word', [shl, cap, 3]], ['fix-word', 0]]],
                                [ctx_i, i64, ['ptr->i64', [alloca, 48]]],
                                [salt, i64, ctx_i],
                                [used, i64, 0],
                                [j, i64, 0]
                            ],
                            [store, i64, ['i64->ptr', ctx_i], 0, nk],
                            [store, i64, ['i64->ptr', ctx_i], 8, ns],
                            [store, i64, ['i64->ptr', ctx_i], 24, salt],
                            [store, i64, ['i64->ptr', ctx_i], 32, 0],
                            [store, i64, ['i64->ptr', ctx_i], 40, 0],
                            [
                                while,
                                ['<', j, ns],
                                [store, i64, ['i64->ptr', ctx_i], 16, ['-', cap, 1]],
                                [
                                    'set!',
                                    j,
                                    [
                                        call,
                                        "rt_w1d_cdist_run",
                                        ['i64->ptr', ['+', ['val->i64', keys], 11]],
                                        ['i64->ptr', ['+', ['val->i64', sel], 11]],
                                        ['i64->ptr', ['+', ['val->i64', hk], 11]],
                                        j,
                                        ['i64->ptr', ctx_i]
                                    ]
                                ],
                                ['if', ['<', j, 0], [tailcall, "rt_prim_oob_val"]],
                                ['set!', used, [load, i64, ['i64->ptr', ctx_i], 32]],
                                [
                                    'if',
                                    ['and', ['<', j, ns], ['<', cap, 33554432], ['>=', [shl, used, 1], cap]],
                                    [
                                        'let',
                                        [
                                            [
                                                ncap,
                                                i64,
                                                [
                                                    'if',
                                                    ['and', ['<', cap, 16777216], ['>', [udiv, ['*', used, ns], j], cap]],
                                                    [shl, cap, 2],
                                                    [shl, cap, 1]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ncap, 3]]]],
                                        [
                                            'let*',
                                            [
                                                [nmask, i64, ['-', ncap, 1]],
                                                [nhk, val, [call, "rt_b_i64_vec_make", ['fix-word', [shl, ncap, 3]], ['fix-word', 0]]],
                                                [nhkp, ptr, ['i64->ptr', ['+', ['val->i64', nhk], 11]]],
                                                [ohkp, ptr, ['i64->ptr', ['+', ['val->i64', hk], 11]]],
                                                [p, i64, 0]
                                            ],
                                            [
                                                while,
                                                ['<', p, cap],
                                                [
                                                    'let',
                                                    [[ek, i64, [loadx, i64, ohkp, p, 8, 0]]],
                                                    [
                                                        'if',
                                                        ['!=', ek, 0],
                                                        [
                                                            'let*',
                                                            [
                                                                [ex0, i64, ['xor', ek, salt]],
                                                                [eh, i64, ['*', ['xor', ex0, [shr, ex0, 32]], -7046029254386353131]],
                                                                [es, i64, ['and', [shr, eh, 32], nmask]]
                                                            ],
                                                            [while, ['!=', [loadx, i64, nhkp, es, 8, 0], 0], ['set!', es, ['and', ['+', es, 1], nmask]]],
                                                            [storex, i64, nhkp, es, 8, 0, ek]
                                                        ]
                                                    ]
                                                ],
                                                ['set!', p, ['+', p, 1]]
                                            ],
                                            ['set!', hk, nhk],
                                            ['set!', cap, ncap]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['fix-word', [shl, ['+', used, [load, i64, ['i64->ptr', ctx_i], 40]], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% General-purpose dynamic open-addressing i64-key -> f64-sum hash aggregate (pure, GC-safe).
% local
xa_air_rt_w1d_pvec_hash_sum() ->
    [
        [
            routine,
            "rt_w1d_hash_sum_run",
            [[kp, ptr], [vp, ptr], [hkp, ptr], [hsp, ptr], [i_in, i64], [ctx, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [i, i64, i_in],
                    [hi, i64, [load, i64, ctx, 0]],
                    [mask, i64, [load, i64, ctx, 8]],
                    [salt, i64, [load, i64, ctx, 16]],
                    [used, i64, [load, i64, ctx, 24]],
                    [lim, i64, ['if', ['==', mask, 33554431], ['+', mask, 2], ['+', [shr, mask, 1], 1]]]
                ],
                [
                    while,
                    ['<', i, hi],
                    [
                        'let',
                        [[k, i64, [loadx, i64, kp, i, 8, 0]], [xv, f64, [loadx, f64, vp, i, 8, 0]]],
                        [
                            'if',
                            ['==', k, 0],
                            [
                                'if',
                                ['==', [load, i64, ctx, 32], 0],
                                [progn, [store, i64, ctx, 32, 1], [store, f64, ctx, 40, xv]],
                                [store, f64, ctx, 40, [fadd, [load, f64, ctx, 40], xv]]
                            ],
                            [
                                'let*',
                                [
                                    [x0, i64, ['xor', k, salt]],
                                    [h, i64, ['*', ['xor', x0, [shr, x0, 32]], -7046029254386353131]],
                                    [s, i64, ['and', [shr, h, 32], mask]]
                                ],
                                [
                                    while,
                                    ['==', 0, 0],
                                    [
                                        'let',
                                        [[ek, i64, [loadx, i64, hkp, s, 8, 0]]],
                                        [
                                            'if',
                                            ['==', ek, k],
                                            [progn, [storex, f64, hsp, s, 8, 0, [fadd, [loadx, f64, hsp, s, 8, 0], xv]], [break]]
                                        ],
                                        [
                                            'if',
                                            ['==', ek, 0],
                                            [
                                                progn,
                                                [storex, i64, hkp, s, 8, 0, k],
                                                [storex, f64, hsp, s, 8, 0, xv],
                                                ['set!', used, ['+', used, 1]],
                                                ['if', ['>=', used, lim], [progn, [store, i64, ctx, 24, used], [ret, ['+', i, 1]]]],
                                                [break]
                                            ]
                                        ],
                                        ['set!', s, ['and', ['+', s, 1], mask]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [store, i64, ctx, 24, used],
                [ret, i]
            ]
        ],
        [
            routine,
            "rt_b_i64_vec_hash_sum",
            [[keys, val], [vals, val], [lo_v, val], [hi_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wk, i64, ['val->i64', keys]],
                    [wv, i64, ['val->i64', vals]],
                    [wlo, i64, ['val->i64', lo_v]],
                    [whi, i64, ['val->i64', hi_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wk, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wk], -5], 248], 136]],
                    [tailcall, "rt_w1d_err_not_i64v_val", wk]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wv]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', whi, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [nk, i64, [load, i64, ['i64->ptr', wk], 3]],
                        [nv, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [lo, i64, [sar, wlo, 3]],
                        [hi, i64, [sar, whi, 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', lo, 0], ['<', hi, lo], ['>', hi, nk], ['>', hi, nv]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let',
                        [[n, i64, ['-', hi, lo]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, n, 4]]]],
                        [
                            'let',
                            [[cap, i64, 1024], [cmax, i64, ['if', ['>', n, 262144], 524288, 8192]]],
                            [while, ['and', ['<', cap, cmax], ['<', cap, n]], ['set!', cap, [shl, cap, 1]]],
                            [
                                'let*',
                                [
                                    [hk, val, [call, "rt_b_i64_vec_make", ['fix-word', [shl, cap, 3]], ['fix-word', 0]]],
                                    [htot, i64, ['+', 16, [shl, cap, 3]]],
                                    [hsp0, i64, [call, "rt_alloc", htot]]
                                ],
                                [store, i64, ['i64->ptr', hsp0], 0, ['or', [shl, htot, 8], 56]],
                                [store, i64, ['i64->ptr', hsp0], 8, cap],
                                [
                                    'let*',
                                    [
                                        [hs, val, ['i64->val', ['or', hsp0, 5]]],
                                        [ctx_i, i64, ['ptr->i64', [alloca, 48]]],
                                        [salt, i64, ctx_i],
                                        [used, i64, 0],
                                        [i, i64, lo]
                                    ],
                                    [store, i64, ['i64->ptr', ctx_i], 0, hi],
                                    [store, i64, ['i64->ptr', ctx_i], 16, salt],
                                    [store, i64, ['i64->ptr', ctx_i], 24, 0],
                                    [store, i64, ['i64->ptr', ctx_i], 32, 0],
                                    [store, f64, ['i64->ptr', ctx_i], 40, ['bits->f64', 0]],
                                    [
                                        while,
                                        ['<', i, hi],
                                        [store, i64, ['i64->ptr', ctx_i], 8, ['-', cap, 1]],
                                        [
                                            'set!',
                                            i,
                                            [
                                                call,
                                                "rt_w1d_hash_sum_run",
                                                ['i64->ptr', ['+', ['val->i64', keys], 11]],
                                                ['i64->ptr', ['+', ['val->i64', vals], 11]],
                                                ['i64->ptr', ['+', ['val->i64', hk], 11]],
                                                ['i64->ptr', ['+', ['val->i64', hs], 11]],
                                                i,
                                                ['i64->ptr', ctx_i]
                                            ]
                                        ],
                                        ['set!', used, [load, i64, ['i64->ptr', ctx_i], 24]],
                                        [
                                            'if',
                                            ['and', ['<', i, hi], ['<', cap, 33554432], ['>=', [shl, used, 1], cap]],
                                            [
                                                'let',
                                                [
                                                    [
                                                        ncap,
                                                        i64,
                                                        [
                                                            'if',
                                                            ['and', ['<', cap, 16777216], ['>', [udiv, ['*', used, n], ['-', i, lo]], cap]],
                                                            [shl, cap, 2],
                                                            [shl, cap, 1]
                                                        ]
                                                    ]
                                                ],
                                                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ncap, 3]]]],
                                                [
                                                    'let*',
                                                    [
                                                        [nmask, i64, ['-', ncap, 1]],
                                                        [nhk, val, [call, "rt_b_i64_vec_make", ['fix-word', [shl, ncap, 3]], ['fix-word', 0]]],
                                                        [ntot, i64, ['+', 16, [shl, ncap, 3]]],
                                                        [np0, i64, [call, "rt_alloc", ntot]]
                                                    ],
                                                    [store, i64, ['i64->ptr', np0], 0, ['or', [shl, ntot, 8], 56]],
                                                    [store, i64, ['i64->ptr', np0], 8, ncap],
                                                    [
                                                        'let*',
                                                        [
                                                            [nhs, val, ['i64->val', ['or', np0, 5]]],
                                                            [nhkp, ptr, ['i64->ptr', ['+', ['val->i64', nhk], 11]]],
                                                            [nhsp, ptr, ['i64->ptr', ['+', ['val->i64', nhs], 11]]],
                                                            [ohkp, ptr, ['i64->ptr', ['+', ['val->i64', hk], 11]]],
                                                            [ohsp, ptr, ['i64->ptr', ['+', ['val->i64', hs], 11]]],
                                                            [p, i64, 0]
                                                        ],
                                                        [
                                                            while,
                                                            ['<', p, cap],
                                                            [
                                                                'let',
                                                                [[ek, i64, [loadx, i64, ohkp, p, 8, 0]]],
                                                                [
                                                                    'if',
                                                                    ['!=', ek, 0],
                                                                    [
                                                                        'let*',
                                                                        [
                                                                            [ev, f64, [loadx, f64, ohsp, p, 8, 0]],
                                                                            [ex0, i64, ['xor', ek, salt]],
                                                                            [eh, i64, ['*', ['xor', ex0, [shr, ex0, 32]], -7046029254386353131]],
                                                                            [es, i64, ['and', [shr, eh, 32], nmask]]
                                                                        ],
                                                                        [while, ['!=', [loadx, i64, nhkp, es, 8, 0], 0], ['set!', es, ['and', ['+', es, 1], nmask]]],
                                                                        [storex, i64, nhkp, es, 8, 0, ek],
                                                                        [storex, f64, nhsp, es, 8, 0, ev]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['set!', p, ['+', p, 1]]
                                                        ],
                                                        ['set!', hk, nhk],
                                                        ['set!', hs, nhs],
                                                        ['set!', cap, ncap]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [hz, i64, [load, i64, ['i64->ptr', ctx_i], 32]],
                                            [total, i64, ['+', used, hz]],
                                            [otot, i64, ['+', 16, [shl, total, 3]]],
                                            [okp0, i64, [call, "rt_alloc", otot]]
                                        ],
                                        [store, i64, ['i64->ptr', okp0], 0, ['or', [shl, otot, 8], 136]],
                                        [store, i64, ['i64->ptr', okp0], 8, total],
                                        [
                                            'let*',
                                            [[ok, val, ['i64->val', ['or', okp0, 5]]], [osp0, i64, [call, "rt_alloc", otot]]],
                                            [store, i64, ['i64->ptr', osp0], 0, ['or', [shl, otot, 8], 56]],
                                            [store, i64, ['i64->ptr', osp0], 8, total],
                                            [
                                                'let*',
                                                [
                                                    [os, val, ['i64->val', ['or', osp0, 5]]],
                                                    [okp, ptr, ['i64->ptr', ['+', ['val->i64', ok], 11]]],
                                                    [osp, ptr, ['i64->ptr', ['+', ['val->i64', os], 11]]],
                                                    [fhkp, ptr, ['i64->ptr', ['+', ['val->i64', hk], 11]]],
                                                    [fhsp, ptr, ['i64->ptr', ['+', ['val->i64', hs], 11]]],
                                                    [p, i64, 0],
                                                    [dst, i64, 0]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', hz, 0],
                                                    [
                                                        progn,
                                                        [storex, i64, okp, 0, 8, 0, 0],
                                                        [storex, f64, osp, 0, 8, 0, [load, f64, ['i64->ptr', ctx_i], 40]],
                                                        ['set!', dst, 1]
                                                    ]
                                                ],
                                                [
                                                    while,
                                                    ['<', p, cap],
                                                    [
                                                        'let',
                                                        [[ek, i64, [loadx, i64, fhkp, p, 8, 0]]],
                                                        [
                                                            'if',
                                                            ['!=', ek, 0],
                                                            [
                                                                progn,
                                                                [storex, i64, okp, dst, 8, 0, ek],
                                                                [storex, f64, osp, dst, 8, 0, [loadx, f64, fhsp, p, 8, 0]],
                                                                ['set!', dst, ['+', dst, 1]]
                                                            ]
                                                        ]
                                                    ],
                                                    ['set!', p, ['+', p, 1]]
                                                ],
                                                [ret, [call, "rt_b_cons", ok, os]]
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

%% f64-vec-make, the f64 twin of f32-vec-make: a fast bump-allocated fill and an exact slow path.
% local
xa_air_rt_w1d_pvec_f64_make() ->
    [
        [
            routine,
            "rt_w1d_f64_vec_make_slow",
            [[n, i64], [init, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', [shr, n, 6], 1]]],
            [
                'let*',
                [
                    [bits, i64, ['f64->bits', [call, "rt_w1d_val_to_f64", init]]],
                    [totb, i64, ['+', 16, [shl, n, 3]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [dp, ptr, ['i64->ptr', ['+', p, 16]]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                [store, i64, pp, 8, n],
                [
                    'if',
                    ['==', bits, 0],
                    [progn, [memset, dp, [trunc, i8, 0], [shl, n, 3]], [ret, ['i64->val', ['or', p, 5]]]]
                ],
                [tailcall, "rt_w1x_fill64", dp, n, bits, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_make",
            [[n_v, val], [init, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wn, i64, ['val->i64', n_v]]],
                ['if', ['!=', ['and', wn, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [[n, i64, [sar, wn, 3]]],
                    ['if', ['u>', n, 33554432], [tailcall, "rt_w1d_err_vsz_val", 33554432]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_f64_vec_make_slow", n, init]],
                    [
                        'let*',
                        [[wi, i64, ['val->i64', init]], [tg, i64, ['and', wi, 7]], [bits, i64, 0]],
                        [
                            'if',
                            ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 216]],
                            ['set!', bits, [load, i64, ['i64->ptr', wi], 3]],
                            [
                                'if',
                                ['==', tg, 0],
                                ['set!', bits, ['f64->bits', ['i64->f64', [sar, wi, 3]]]],
                                [tailcall, "rt_w1d_f64_vec_make_slow", n, ['i64->val', wi]]
                            ]
                        ],
                        [
                            'let*',
                            [[totb, i64, ['+', 16, [shl, n, 3]]]],
                            [
                                'if',
                                ['and', ['u>=', totb, 1048576], ['==', ['tc-load', 'non-main'], 2]],
                                [
                                    'let',
                                    [[sp, i64, [call, "rt_w1s_worker_slab_alloc", totb, 56, n]]],
                                    [
                                        'if',
                                        ['!=', sp, 0],
                                        [tailcall, "rt_w1x_fill64", ['i64->ptr', ['+', sp, 16]], n, bits, ['i64->val', ['or', sp, 5]]]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                                [
                                    'if',
                                    ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                                    [tailcall, "rt_w1d_f64_vec_make_slow", n, ['i64->val', wi]]
                                ],
                                ['hp-set', nxt],
                                [
                                    'let',
                                    [[pp, ptr, ['i64->ptr', cur]], [dp, ptr, ['i64->ptr', ['+', cur, 16]]]],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                                    [store, i64, pp, 8, n],
                                    ['if', ['>=', n, 24], [tailcall, "rt_w1x_fill64", dp, n, bits, ['i64->val', ['or', cur, 5]]]],
                                    [
                                        'let',
                                        [[k, i64, n]],
                                        [
                                            while,
                                            ['>=', k, 8],
                                            [store, i64, dp, 0, bits],
                                            [store, i64, dp, 8, bits],
                                            [store, i64, dp, 16, bits],
                                            [store, i64, dp, 24, bits],
                                            [store, i64, dp, 32, bits],
                                            [store, i64, dp, 40, bits],
                                            [store, i64, dp, 48, bits],
                                            [store, i64, dp, 56, bits],
                                            ['set!', dp, ['ptr+', dp, 64]],
                                            ['set!', k, ['-', k, 8]]
                                        ],
                                        [
                                            'if',
                                            ['>=', k, 4],
                                            [
                                                progn,
                                                [store, i64, dp, 0, bits],
                                                [store, i64, dp, 8, bits],
                                                [store, i64, dp, 16, bits],
                                                [store, i64, dp, 24, bits],
                                                ['set!', dp, ['ptr+', dp, 32]],
                                                ['set!', k, ['-', k, 4]]
                                            ]
                                        ],
                                        [
                                            while,
                                            ['>', k, 0],
                                            [store, i64, dp, 0, bits],
                                            ['set!', dp, ['ptr+', dp, 8]],
                                            ['set!', k, ['-', k, 1]]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', cur, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns Wave 1 Data packed typed vector routines (i64, f64, f32, i32, u8),
%% FBIP in-place mutators, and chunked arithmetic/reduction/dot/axpy kernels.
xa_air_rt_w1d_pvec_routines() ->
    al_cons(xa_air_rt_w1d_find_byte_raw_routine(), xa_air_rt_w1d_concat(
    [
        xa_air_rt_w1d_pvec_part_01(),
        xa_air_rt_w1d_pvec_part_02(),
        xa_air_rt_w1d_pvec_part_03(),
        xa_air_rt_w1d_pvec_part_04(),
        xa_air_rt_w1d_pvec_part_05(),
        xa_air_rt_w1d_pvec_part_06(),
        xa_air_rt_w1d_pvec_part_07(),
        xa_air_rt_w1d_pvec_part_08(),
        xa_air_rt_w1d_pvec_part_09(),
        xa_air_rt_w1d_pvec_f64_make(),
        xa_air_rt_w1d_pvec_part_10(),
        xa_air_rt_w1d_pvec_part_11(),
        xa_air_rt_w1d_pvec_part_12(),
        xa_air_rt_w1d_pvec_part_13(),
        xa_air_rt_w1d_pvec_part_14(),
        xa_air_rt_w1d_pvec_part_15(),
        xa_air_rt_w1d_pvec_part_16(),
        xa_air_rt_w1d_pvec_part_17(),
        xa_air_rt_w1d_pvec_part_18(),
        xa_air_rt_w1d_pvec_part_19(),
        xa_air_rt_w1d_pvec_part_20(),
        xa_air_rt_w1d_pvec_filter(),
        xa_air_rt_w1d_pvec_scatter(),
        xa_air_rt_w1d_pvec_hist(),
        xa_air_rt_w1d_pvec_radix(),
        xa_air_rt_w1d_pvec_hash(),
        xa_air_rt_w1d_pvec_hash_sum()
    ]
)).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

