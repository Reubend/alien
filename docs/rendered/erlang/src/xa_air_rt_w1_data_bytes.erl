% [Alien pure view (erlang) | 37 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_f32_red_x64/3, xa_air_rt_w1d_bytes_routines/0]).

%% Instantiate checked `bytes-*-at` string-load routines from `((name width body) ...)`.
% local
xa_air_rt_w1d_bytes_at_rows(Rows) ->
    xa_air_rt_sub_rows(
        [
            routine,
            '__nm__',
            [[s, val], [off, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wo, i64, ['val->i64', off]]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['or', ['<', o, 0], ['>', o, ['-', slen, '__sz__']]], [tailcall, "rt_prim_oob_val"]],
                    '__body__'
                ]
            ]
        ],
        ['__nm__', '__sz__', '__body__'],
        Rows,
        nil
    ).

%% Expand shared bytes/strbuf boilerplate shorthands across the Group E routine bundle.
% local
xa_air_rt_w1d_bytes_expand(Forms) ->
    CpyCnt = [
        'if',
        ['>=', count, 16],
        [
            progn,
            [vstore, [vec, i8, 16], dst, 0, [vload, [vec, i8, 16], src, 0]],
            [vstore, [vec, i8, 16], dst, ['-', count, 16], [vload, [vec, i8, 16], src, ['-', count, 16]]]
        ],
        [
            'if',
            ['>=', count, 8],
            [
                progn,
                [store, i64, dst, 0, [load, i64, src, 0]],
                [store, i64, dst, ['-', count, 8], [load, i64, src, ['-', count, 8]]]
            ],
            [
                'if',
                ['>=', count, 4],
                [
                    progn,
                    [store, i32, dst, 0, [load, i32, src, 0]],
                    [store, i32, dst, ['-', count, 4], [load, i32, src, ['-', count, 4]]]
                ],
                [
                    'if',
                    ['>=', count, 2],
                    [
                        progn,
                        [store, i16, dst, 0, [load, i16, src, 0]],
                        [store, i8, dst, ['-', count, 1], [load, i8, src, ['-', count, 1]]]
                    ],
                    [store, i8, dst, 0, [load, i8, src, 0]]
                ]
            ]
        ]
    ],
    Fbip0 = xa_air_rt_pal_ffi_sub(
        [
            'let',
            [[p, ptr, ['i64->ptr', wb]]],
            [
                'if',
                ['!=', ['and', [load, i64, p, -5], 248], 208],
                [tailcall, "rt_w1d_strbuf_copy_span", sb, s, 0, count, 1]
            ],
            ['if', ['==', count, 0], [ret, sb]],
            [
                'let',
                [[obj, i64, ['-', wb, 5]], [ns, i64, ['tc-load', 'nursery-start']]],
                [
                    'if',
                    [
                        'or',
                        ['u<', obj, ['tc-load', 'arena-base']],
                        ['u>=', ['-', obj, ns], ['-', ['tc-load', 'nursery-end'], ns]]
                    ],
                    [
                        'if',
                        [
                            'not',
                            [
                                'and',
                                ['==', ['tc-load', 'arena-base'], 0],
                                ['==', ['tc-load', 'arena-depth'], 0],
                                ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]],
                                ['u>=', obj, ['tc-load', 'old-start']],
                                ['u<', obj, ['tc-load', 'old-bump']]
                            ]
                        ],
                        [tailcall, "rt_w1d_strbuf_copy_span", sb, s, 0, count, 1]
                    ]
                ]
            ],
            [
                'let',
                [[n, i64, [load, i64, p, 3]], [cap, i64, [load, i64, p, 11]]],
                ['if', ['u>', ['+', n, count], cap], [tailcall, "rt_w1d_strbuf_copy_span", sb, s, 0, count, 1]],
                [
                    'if',
                    ['>', count, 32],
                    [
                        tailcall,
                        "rt_w1d_strbuf_copy_long",
                        sb,
                        ['+', ws, 14],
                        ['+', wb, ['+', n, 19]],
                        count,
                        ['+', n, count]
                    ]
                ],
                [
                    'let',
                    [[src, ptr, ['i64->ptr', ['+', ws, 14]]], [dst, ptr, ['ptr+', p, ['+', n, 19]]]],
                    '__cpy16_cnt__',
                    [store, i64, p, 3, ['+', n, count]],
                    [ret, sb]
                ]
            ]
        ],
        [al_cons('__cpy16_cnt__', CpyCnt)]
    ),
    xa_air_rt_pal_ffi_sub(
        Forms,
        [al_cons('__fbip_body0__', Fbip0) | al_cons(al_cons('__cpy16_cnt__', CpyCnt), [
            [
                '__cpy16_n__',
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
            ],
            [
                '__lut4_eq__',
                while,
                ['<', pos, lim4],
                [
                    'let',
                    [[c0, i64, [zext, i64, [load, i8, sp, pos]]]],
                    ['if', ['==', [zext, i64, [load, i8, lut, c0]], 0], [ret, ['fix-word', [shl, pos, 3]]]]
                ],
                [
                    'let',
                    [[c1, i64, [zext, i64, [load, i8, sp, ['+', pos, 1]]]]],
                    ['if', ['==', [zext, i64, [load, i8, lut, c1]], 0], [ret, ['fix-word', [shl, ['+', pos, 1], 3]]]]
                ],
                [
                    'let',
                    [[c2, i64, [zext, i64, [load, i8, sp, ['+', pos, 2]]]]],
                    ['if', ['==', [zext, i64, [load, i8, lut, c2]], 0], [ret, ['fix-word', [shl, ['+', pos, 2], 3]]]]
                ],
                [
                    'let',
                    [[c3, i64, [zext, i64, [load, i8, sp, ['+', pos, 3]]]]],
                    ['if', ['==', [zext, i64, [load, i8, lut, c3]], 0], [ret, ['fix-word', [shl, ['+', pos, 3], 3]]]]
                ],
                ['set!', pos, ['+', pos, 4]]
            ],
            [
                '__swar_fb__',
                'let*',
                [
                    [pos, i64, start],
                    [lim, i64, ['-', slen, 8]],
                    [ones, i64, 72340172838076673],
                    [highs, i64, -9187201950435737472],
                    [pat, i64, ['*', target, ones]]
                ],
                [
                    while,
                    ['<=', pos, lim],
                    [
                        'let*',
                        [
                            [x, i64, ['xor', [load, i64, sp, pos], pat]],
                            [hz, i64, ['and', ['and', ['-', x, ones], ['xor', x, -1]], highs]]
                        ],
                        ['if', ['!=', hz, 0], [ret, ['fix-word', [shl, ['+', pos, [shr, [ctz, hz], 3]], 3]]]],
                        ['set!', pos, ['+', pos, 8]]
                    ]
                ],
                [
                    while,
                    ['<', pos, slen],
                    ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                    ['set!', pos, ['+', pos, 1]]
                ],
                [ret, ['i64->val', -8]]
            ]
        ])]
    ).

%% Part 1 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_bytes_byte_slow` .. `rt_b_bytes_i64_at` (11 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_01() ->
    xa_air_rt_w1d_concat(
        [
            [
                [
                    routine,
                    "rt_w1d_bytes_byte_slow",
                    [[x, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let*',
                        [
                            [w, i64, ['val->i64', x]],
                            [n, i64, ['if', ['==', ['and', w, 7], 0], [sar, w, 3], [call, "rt_w1d_val_to_low_u64", x]]],
                            [b, i64, ['and', n, 255]],
                            [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]
                        ],
                        [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                    ]
                ],
                [
                    routine,
                    "rt_b_bytes_byte",
                    [[x, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', x]]],
                        ['if', ['!=', ['and', w, 7], 0], [tailcall, "rt_w1d_bytes_byte_slow", x]],
                        [
                            'let*',
                            [[b, i64, ['and', [sar, w, 3], 255]], [tbl, i64, ['val->i64', [data, "rt_d_byte_strs"]]]],
                            [ret, ['i64->val', ['or', ['+', tbl, ['*', b, 24]], 2]]]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_bytes_u32_slow",
                    [[x, val]],
                    '->',
                    [val],
                    [
                        'let*',
                        [
                            [w, i64, ['val->i64', x]],
                            [v, i64, ['if', ['==', ['and', w, 7], 0], [sar, w, 3], [call, "rt_w1d_val_to_low_u64", x]]],
                            [p, i64, [call, "rt_alloc", 24]],
                            [pp, ptr, ['i64->ptr', p]]
                        ],
                        [store, i64, pp, 0, 6160],
                        [store, i64, pp, 8, 4],
                        [store, i64, pp, 16, ['and', v, 4294967295]],
                        [ret, ['i64->val', ['or', p, 2]]]
                    ]
                ],
                [
                    routine,
                    "rt_b_bytes_u32",
                    [[x, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', x]]],
                        ['if', ['!=', ['and', w, 7], 0], [tailcall, "rt_w1d_bytes_u32_slow", x]],
                        [
                            'let*',
                            [[cur, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', cur, 24]]],
                            ['if', ['or', ['u<', nxt, cur], ['u>', nxt, lim]], [tailcall, "rt_w1d_bytes_u32_slow", x]],
                            ['hp-set', nxt],
                            [
                                'let',
                                [[pp, ptr, ['i64->ptr', cur]]],
                                [store, i64, pp, 0, 6160],
                                [store, i64, pp, 8, 4],
                                [store, i64, pp, 16, ['and', [sar, w, 3], 4294967295]],
                                [ret, ['i64->val', ['or', cur, 2]]]
                            ]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_bytes_u64_slow",
                    [[x, val]],
                    '->',
                    [val],
                    [
                        'let*',
                        [
                            [w, i64, ['val->i64', x]],
                            [v, i64, ['if', ['==', ['and', w, 7], 0], [sar, w, 3], [call, "rt_w1d_val_to_low_u64", x]]],
                            [p, i64, [call, "rt_alloc", 32]],
                            [pp, ptr, ['i64->ptr', p]]
                        ],
                        [store, i64, pp, 0, 8208],
                        [store, i64, pp, 8, 8],
                        [store, i64, pp, 16, v],
                        [store, i64, pp, 24, 0],
                        [ret, ['i64->val', ['or', p, 2]]]
                    ]
                ],
                [
                    routine,
                    "rt_b_bytes_u64",
                    [[x, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[w, i64, ['val->i64', x]]],
                        ['if', ['!=', ['and', w, 7], 0], [tailcall, "rt_w1d_bytes_u64_slow", x]],
                        [
                            'let*',
                            [[cur, i64, ['hp-get']], [lim, i64, ['hl-get']], [nxt, i64, ['+', cur, 32]]],
                            ['if', ['or', ['u<', nxt, cur], ['u>', nxt, lim]], [tailcall, "rt_w1d_bytes_u64_slow", x]],
                            ['hp-set', nxt],
                            [
                                'let',
                                [[pp, ptr, ['i64->ptr', cur]]],
                                [store, i64, pp, 0, 8208],
                                [store, i64, pp, 8, 8],
                                [store, i64, pp, 16, [sar, w, 3]],
                                [store, i64, pp, 24, 0],
                                [ret, ['i64->val', ['or', cur, 2]]]
                            ]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_b_bytes_concat",
                    [[lst, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [tailcall, "rt_w1d_string_join_sb", lst, [data, "rt_d_empty"]]
                    ],
                    [tailcall, "rt_w1d_join_nosep", lst]
                ],
                [
                    routine,
                    "rt_b_bytes_find_non_ascii",
                    [[s, val], [start, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[ws, i64, ['val->i64', s]], [wi, i64, ['val->i64', start]]],
                        ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                        ['if', ['!=', ['and', wi, 7], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let*',
                            [
                                [n, i64, [load, i64, ['i64->ptr', ws], 6]],
                                [pos, i64, [sar, wi, 3]],
                                [sb, i64, ['tc-load', sandbox]],
                                [mask, i64, -9187201950435737472]
                            ],
                            ['if', ['or', ['<', pos, 0], ['>', pos, n]], [tailcall, "rt_prim_oob_val"]],
                            [
                                while,
                                ['<', pos, n],
                                [
                                    'let',
                                    [['end', i64, n]],
                                    [
                                        'if',
                                        ['==', sb, 2],
                                        [
                                            progn,
                                            ['call-void', "rt_w1d_sb_charge", 1],
                                            ['if', ['u>', ['-', n, pos], 64], ['set!', 'end', ['+', pos, 64]]]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[p, ptr, ['i64->ptr', ['+', ['val->i64', s], 14]]]],
                                        [
                                            while,
                                            ['u>=', ['-', 'end', pos], 32],
                                            [
                                                'let*',
                                                [
                                                    [q, ptr, ['ptr+', p, pos]],
                                                    [a, i64, ['or', [load, i64, q, 0], [load, i64, q, 8]]],
                                                    [b, i64, ['or', [load, i64, q, 16], [load, i64, q, 24]]]
                                                ],
                                                ['if', ['!=', ['and', ['or', a, b], mask], 0], [break]]
                                            ],
                                            ['set!', pos, ['+', pos, 32]]
                                        ],
                                        [
                                            while,
                                            ['u>=', ['-', 'end', pos], 8],
                                            ['if', ['!=', ['and', [load, i64, ['ptr+', p, pos], 0], mask], 0], [break]],
                                            ['set!', pos, ['+', pos, 8]]
                                        ],
                                        [
                                            while,
                                            ['<', pos, 'end'],
                                            ['if', ['u>=', [zext, i64, [load, i8, p, pos]], 128], [ret, ['fix-word', [shl, pos, 3]]]],
                                            ['set!', pos, ['+', pos, 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['fix-word', [shl, n, 3]]]
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1d_bytes_at_rows(
                [
                    [
                        routine,
                        "rt_b_bytes_u32_at",
                        4,
                        [ret, ['fix-word', [shl, [zext, i64, [load, i32, ['i64->ptr', ['+', ws, o]], 14]], 3]]]
                    ],
                    [
                        routine,
                        "rt_b_bytes_u64_at",
                        8,
                        [
                            'let',
                            [[u, i64, [load, i64, ['i64->ptr', ['+', ws, o]], 14]]],
                            ['if', ['==', [shr, u, 60], 0], [ret, ['fix-word', [shl, u, 3]]]],
                            [tailcall, "rt_w1d_alloc_big2", 1, u]
                        ]
                    ],
                    [
                        routine,
                        "rt_b_bytes_i64_at",
                        8,
                        [
                            'let*',
                            [[v, i64, [load, i64, ['i64->ptr', ['+', ws, o]], 14]], [sv, i64, [shl, v, 3]]],
                            ['if', ['==', [sar, sv, 3], v], [ret, ['fix-word', sv]]],
                            [tailcall, "rt_w1d_i64_to_val", v]
                        ]
                    ]
                ]
            )
        ]
    ).

%% Part 2 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_bytes_patch_u32_slow` .. `rt_b_bytes_patch_u32` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_02() ->
    [
        [
            routine,
            "rt_w1d_bytes_patch_u32_slow",
            [[s, val], [o, i64], [val_v, val]],
            '->',
            [val],
            [
                'let',
                [[slen, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 6]]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, slen, 6]]]],
                [
                    'let*',
                    [
                        [wv, i64, ['val->i64', val_v]],
                        [uv, i64, ['if', ['==', ['and', wv, 7], 0], [sar, wv, 3], [call, "rt_w1d_val_to_low_u64", val_v]]],
                        [out, val, [call, "rt_str_alloc_any", slen]],
                        [oo, i64, ['-', ['val->i64', out], 2]],
                        [os, i64, ['-', ['val->i64', s], 2]]
                    ],
                    [memcpy, ['i64->ptr', ['+', oo, 16]], ['i64->ptr', ['+', os, 16]], slen],
                    [store, i32, ['i64->ptr', ['+', ['+', oo, 16], o]], 0, [trunc, i32, uv]],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_bytes_patch_copy_long",
            [[cur, i64], [ws, i64], [slen, i64], [o, i64], [uv, i64]],
            '->',
            [val],
            [attrs, noguard],
            [memcpy, ['i64->ptr', ['+', cur, 16]], ['i64->ptr', ['+', ws, 14]], slen],
            [store, i32, ['i64->ptr', ['+', ['+', cur, 16], o]], 0, [trunc, i32, uv]],
            [ret, ['i64->val', ['or', cur, 2]]]
        ],
        [
            routine,
            "rt_w1d_bytes_patch_fill",
            [[cur, i64], [ws, i64], [slen, i64], [o, i64], [uv, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [dp, ptr, ['i64->ptr', ['+', cur, 16]]],
                    [sp, ptr, ['i64->ptr', ['+', ws, 14]]],
                    ['rem', i64, slen]
                ],
                [
                    'if',
                    ['>=', 'rem', 8],
                    [
                        progn,
                        [store, i64, dp, ['-', 'rem', 8], [load, i64, sp, ['-', 'rem', 8]]],
                        [
                            while,
                            ['>', 'rem', 8],
                            [store, i64, dp, 0, [load, i64, sp, 0]],
                            ['set!', dp, ['ptr+', dp, 8]],
                            ['set!', sp, ['ptr+', sp, 8]],
                            ['set!', 'rem', ['-', 'rem', 8]]
                        ]
                    ],
                    [
                        progn,
                        [store, i32, dp, 0, [load, i32, sp, 0]],
                        [store, i32, dp, ['-', 'rem', 4], [load, i32, sp, ['-', 'rem', 4]]]
                    ]
                ],
                [store, i32, ['i64->ptr', ['+', ['+', cur, 16], o]], 0, [trunc, i32, uv]],
                [ret, ['i64->val', ['or', cur, 2]]]
            ]
        ],
        [
            routine,
            "rt_b_bytes_patch_u32",
            [[s, val], [off, val], [val_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wo, i64, ['val->i64', off]], [wv, i64, ['val->i64', val_v]]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['or', ['<', o, 0], ['>', o, ['-', slen, 4]]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'if',
                        ['or', ['!=', ['and', wv, 7], 0], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_bytes_patch_u32_slow", ['i64->val', ws], o, ['i64->val', wv]]
                    ],
                    [
                        'let*',
                        [[totb, i64, ['and', ['+', slen, 24], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u<', nxt, cur], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_bytes_patch_u32_slow", ['i64->val', ws], o, ['i64->val', wv]]
                        ],
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                            [store, i64, pp, 8, slen],
                            [store, i8, pp, ['+', 16, slen], [trunc, i8, 0]]
                        ],
                        ['if', ['u>', slen, 64], [tailcall, "rt_w1d_bytes_patch_copy_long", cur, ws, slen, o, [sar, wv, 3]]],
                        [tailcall, "rt_w1d_bytes_patch_fill", cur, ws, slen, o, [sar, wv, 3]]
                    ]
                ]
            ]
        ]
    ].

%% Fixnum word loads and integer appends: little-endian u16/u56 and big-endian u16/u32 string loads, and the
%% low 2, 4, 7 or 8 bytes of an exact integer appended to a strbuf with strbuf-push-byte! ownership semantics.
% local
xa_air_rt_w1d_bytes_word() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_bytes_at_rows(
                [
                    [
                        routine,
                        "rt_b_bytes_u16_at",
                        2,
                        [ret, ['fix-word', [shl, [zext, i64, [load, i16, ['i64->ptr', ['+', ws, o]], 14]], 3]]]
                    ],
                    [
                        routine,
                        "rt_b_bytes_u56_at",
                        7,
                        [ret, ['fix-word', [shl, [shr, [load, i64, ['i64->ptr', ['+', ws, o]], 13], 8], 3]]]
                    ],
                    [
                        routine,
                        "rt_b_bytes_u16be_at",
                        2,
                        [
                            ret,
                            [
                                'fix-word',
                                [shl, ['and', [zext, i64, [bswap32, [load, i32, ['i64->ptr', ['+', ws, o]], 12]]], 65535], 3]
                            ]
                        ]
                    ],
                    [
                        routine,
                        "rt_b_bytes_u32be_at",
                        4,
                        [ret, ['fix-word', [shl, [zext, i64, [bswap32, [load, i32, ['i64->ptr', ['+', ws, o]], 14]]], 3]]]
                    ]
                ]
            ),
            [
                [
                    routine,
                    "rt_w1d_strbuf_word_commit",
                    [[out, val], [v, i64], [k, i64], [n, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['val->i64', out]]]],
                        [
                            'if',
                            ['==', k, 8],
                            [store, i64, p, ['+', n, 19], v],
                            [
                                'if',
                                ['==', k, 7],
                                [
                                    progn,
                                    [store, i32, p, ['+', n, 19], [trunc, i32, v]],
                                    [store, i32, p, ['+', n, 22], [trunc, i32, [shr, v, 24]]]
                                ],
                                [
                                    'if',
                                    ['==', k, 4],
                                    [store, i32, p, ['+', n, 19], [trunc, i32, v]],
                                    [store, i16, p, ['+', n, 19], [trunc, i16, v]]
                                ]
                            ]
                        ],
                        [store, i64, p, 3, ['+', n, k]],
                        [ret, out]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_strbuf_push_word",
                    [[sb, val], [x, val], [k, i64], [unique, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[v, i64, [call, "rt_w1d_val_to_low_u64", x]]],
                        [
                            'let-mv',
                            [[out, val], [n, i64]],
                            [call, "rt_w1d_strbuf_reserve", sb, k, unique],
                            [tailcall, "rt_w1d_strbuf_word_commit", out, v, k, n]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_strbuf_push_word_fbip",
                    [[sb, val], [x, val], [k, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[wx, i64, ['val->i64', x]], [ws, i64, ['val->i64', sb]]],
                        [
                            'if',
                            ['or', ['!=', ['and', wx, 7], 0], ['!=', ['and', ws, 7], 5], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1d_strbuf_push_word", sb, x, k, 1]
                        ],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ws]]],
                            [
                                'if',
                                ['!=', ['and', [load, i64, p, -5], 248], 208],
                                [tailcall, "rt_w1d_strbuf_push_word", sb, x, k, 1]
                            ],
                            [
                                'let',
                                [[n, i64, [load, i64, p, 3]]],
                                [
                                    'if',
                                    ['or', ['u>', ['+', n, k], [load, i64, p, 11]], ['==', [call, "rt_w1d_strbuf_writable", sb], 0]],
                                    [tailcall, "rt_w1d_strbuf_push_word", sb, x, k, 1]
                                ],
                                [tailcall, "rt_w1d_strbuf_word_commit", sb, [sar, wx, 3], k, n]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [routine, '__nm__', [[sb, val], [x, val]], '->', [val], [attrs, noguard], '__body__'],
                ['__nm__', '__body__'],
                [
                    ["rt_b_strbuf_push_u16", [tailcall, "rt_w1d_strbuf_push_word", sb, x, 2, 0]],
                    ["rt_fbip_strbuf_push_u16", [tailcall, "rt_w1d_strbuf_push_word_fbip", sb, x, 2]],
                    ["rt_b_strbuf_push_u32", [tailcall, "rt_w1d_strbuf_push_word", sb, x, 4, 0]],
                    ["rt_fbip_strbuf_push_u32", [tailcall, "rt_w1d_strbuf_push_word_fbip", sb, x, 4]],
                    ["rt_b_strbuf_push_u56", [tailcall, "rt_w1d_strbuf_push_word", sb, x, 7, 0]],
                    ["rt_fbip_strbuf_push_u56", [tailcall, "rt_w1d_strbuf_push_word_fbip", sb, x, 7]],
                    ["rt_b_strbuf_push_u64", [tailcall, "rt_w1d_strbuf_push_word", sb, x, 8, 0]],
                    ["rt_fbip_strbuf_push_u64", [tailcall, "rt_w1d_strbuf_push_word_fbip", sb, x, 8]]
                ],
                nil
            )
        ]
    ).

%% Part 3 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_find_byte_words` .. `rt_w1d_find_byte_short` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_03() ->
    [
        [
            routine,
            "rt_w1d_find_byte_words",
            [[sp, ptr], [start, i64], [slen, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        [
                            'and',
                            ['>=', ['-', slen, start], 64],
                            ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                        ],
                        [tailcall, "rt_w1x_find_byte_avx", sp, start, slen, target]
                    ],
                    [tailcall, "rt_w1x_find_byte_sse", sp, start, slen, target]
                ],
                [
                    aarch64,
                    ['if', ['>=', ['-', slen, start], 16], [tailcall, "rt_w1x_find_byte_sse", sp, start, slen, target]],
                    '__swar_fb__'
                ],
                [portable, '__swar_fb__']
            ]
        ],
        [
            routine,
            "rt_w1d_find_byte_short",
            [[sp, ptr], [p1, i64], [slen, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['<=', ['+', p1, 16], slen],
                        [
                            'let*',
                            [
                                [vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                                [m0, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, p1], vt]]]
                            ],
                            ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', p1, [ctz, m0]], 3]]]],
                            [
                                'let',
                                [[pos, i64, ['+', p1, 16]], [cap, i64, ['+', p1, 144]]],
                                ['if', ['>', cap, slen], ['set!', cap, slen]],
                                [
                                    while,
                                    ['<=', ['+', pos, 32], cap],
                                    [
                                        'let',
                                        [
                                            [v0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, pos], vt]],
                                            [v1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], sp, ['+', pos, 16]], vt]]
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
                                                    [ret, ['fix-word', [shl, ['+', pos, [ctz, ma]], 3]]],
                                                    [ret, ['fix-word', [shl, ['+', ['+', pos, 16], [ctz, [vmask, v1]]], 3]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 32]]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', pos, 16], cap],
                                    [
                                        'let',
                                        [[m1, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vt]]]],
                                        ['if', ['!=', m1, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m1]], 3]]]],
                                        ['set!', pos, ['+', pos, 16]]
                                    ]
                                ],
                                [tailcall, "rt_w1d_find_byte_words", sp, pos, slen, target]
                            ]
                        ]
                    ],
                    [tailcall, "rt_w1d_find_byte_words", sp, p1, slen, target]
                ],
                [
                    aarch64,
                    [
                        'if',
                        ['<=', ['+', p1, 16], slen],
                        [
                            'let*',
                            [
                                [vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                                [e0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], ['ptr+', sp, p1], 0], vt]]
                            ],
                            ['if', ['!=', [vred, min, e0], 0], [ret, ['fix-word', [shl, ['+', p1, [ctz, [vmask, e0]]], 3]]]],
                            [
                                'let',
                                [[p2, i64, ['+', p1, 16]]],
                                [
                                    'if',
                                    ['<=', ['+', p2, 16], slen],
                                    [
                                        'let',
                                        [[e1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], ['ptr+', sp, p2], 0], vt]]],
                                        ['if', ['!=', [vred, min, e1], 0], [ret, ['fix-word', [shl, ['+', p2, [ctz, [vmask, e1]]], 3]]]],
                                        [tailcall, "rt_w1d_find_byte_words", sp, ['+', p2, 16], slen, target]
                                    ]
                                ],
                                [tailcall, "rt_w1d_find_byte_words", sp, p2, slen, target]
                            ]
                        ]
                    ],
                    [tailcall, "rt_w1d_find_byte_words", sp, p1, slen, target]
                ],
                [
                    portable,
                    ['if', ['>', ['+', p1, 8], slen], [tailcall, "rt_w1d_find_byte_words", sp, p1, slen, target]],
                    [
                        'let*',
                        [
                            [ones, i64, 72340172838076673],
                            [pat, i64, ['*', target, ones]],
                            [x0, i64, ['xor', [load, i64, sp, p1], pat]],
                            [hz0, i64, ['and', ['and', ['-', x0, ones], ['xor', x0, -1]], -9187201950435737472]]
                        ],
                        ['if', ['!=', hz0, 0], [ret, ['fix-word', [shl, ['+', p1, [shr, [ctz, hz0], 3]], 3]]]],
                        [tailcall, "rt_w1d_find_byte_words", sp, ['+', p1, 8], slen, target]
                    ]
                ]
            ]
        ]
    ].

%% Part 4 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_b_bytes_find_byte` .. `rt_b_bytes_skip_ws` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_04() ->
    [
        [
            routine,
            "rt_b_bytes_find_byte",
            [[s, val], [start, val], [byte_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]], [wb, i64, ['val->i64', byte_v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', ['or', ['+', ws, 6], ['or', wstart, wb]], 7], 0],
                        ['==', ['tc-load', sandbox], 2]
                    ],
                    [tailcall, "rt_w1d_bytes_find_byte_full", ['i64->val', ws], ['i64->val', wstart], ['i64->val', wb]]
                ],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    [
                        'if',
                        ['u>=', pos, slen],
                        [
                            'if',
                            ['<', pos, 0],
                            [tailcall, "rt_w1d_bytes_find_byte_full", ['i64->val', ws], ['i64->val', wstart], ['i64->val', wb]],
                            [ret, ['i64->val', -8]]
                        ]
                    ],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ws, 14]]], [target, i64, ['and', [sar, wb, 3], 255]]],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['>=', slen, 16],
                                    [
                                        'let',
                                        [[vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]]],
                                        [
                                            'if',
                                            ['<=', ['+', pos, 16], slen],
                                            [
                                                'let',
                                                [[m0, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vt]]]],
                                                ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m0]], 3]]]],
                                                [
                                                    'let',
                                                    [[p, i64, ['+', pos, 16]], [cap, i64, ['+', pos, 144]]],
                                                    ['if', ['>', cap, slen], ['set!', cap, slen]],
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
                                                    ['if', ['==', p, slen], [ret, ['i64->val', -8]]],
                                                    [
                                                        'if',
                                                        ['<', ['-', slen, p], 16],
                                                        [
                                                            'let*',
                                                            [
                                                                [last, i64, ['-', slen, 16]],
                                                                [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, last], vt]], ['-', p, last]]]
                                                            ],
                                                            [ret, ['if', ['!=', mt, 0], ['fix-word', [shl, ['+', p, [ctz, mt]], 3]], ['i64->val', -8]]]
                                                        ]
                                                    ],
                                                    [tailcall, "rt_w1d_find_byte_words", sp, p, slen, target]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [last, i64, ['-', slen, 16]],
                                                [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, last], vt]], ['-', pos, last]]]
                                            ],
                                            [ret, ['if', ['!=', mt, 0], ['fix-word', [shl, ['+', pos, [ctz, mt]], 3]], ['i64->val', -8]]]
                                        ]
                                    ]
                                ],
                                ['if', ['>=', ['-', slen, pos], 8], [tailcall, "rt_w1x_find_byte_sse", sp, pos, slen, target]],
                                [
                                    while,
                                    ['<', pos, slen],
                                    ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [ret, ['i64->val', -8]]
                            ],
                            [portable, [tailcall, "rt_w1d_find_byte_short", sp, pos, slen, target]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_skip_ws",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                [
                    'if',
                    ['or', ['!=', ['and', ['or', ['+', ws, 6], wstart], 7], 0], ['==', ['tc-load', sandbox], 2]],
                    [tailcall, "rt_w1d_bytes_skip_ws_full", ['i64->val', ws], ['i64->val', wstart]]
                ],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    [
                        'if',
                        ['u>=', pos, slen],
                        [
                            'if',
                            ['<', pos, 0],
                            [tailcall, "rt_w1d_bytes_skip_ws_full", ['i64->val', ws], ['i64->val', wstart]],
                            [ret, ['fix-word', [shl, slen, 3]]]
                        ]
                    ],
                    [
                        'let',
                        [[b0, i64, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', pos, 14]]]]],
                        ['if', ['u>', b0, 32], [ret, ['i64->val', wstart]]],
                        [
                            'if',
                            ['!=', b0, 32],
                            ['if', ['and', ['!=', b0, 10], ['and', ['!=', b0, 9], ['!=', b0, 13]]], [ret, ['i64->val', wstart]]]
                        ]
                    ],
                    [
                        'let',
                        [[pos1, i64, ['+', pos, 1]]],
                        ['if', ['>=', pos1, slen], [ret, ['fix-word', [shl, slen, 3]]]],
                        [
                            'let',
                            [[b1, i64, [zext, i64, [load, i8, ['i64->ptr', ws], ['+', pos, 15]]]]],
                            ['if', ['u>', b1, 32], [ret, ['i64->val', ['+', wstart, 8]]]],
                            [
                                'if',
                                ['!=', b1, 32],
                                [
                                    'if',
                                    ['and', ['!=', b1, 10], ['and', ['!=', b1, 9], ['!=', b1, 13]]],
                                    [ret, ['i64->val', ['+', wstart, 8]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[pos2, i64, ['+', pos, 2]]],
                            ['if', ['>=', pos2, slen], [ret, ['fix-word', [shl, slen, 3]]]],
                            [
                                impl,
                                [
                                    'x86-64',
                                    [
                                        'let',
                                        [[sp, ptr, ['i64->ptr', ['+', ws, 14]]]],
                                        [
                                            'if',
                                            ['<=', ['+', pos2, 16], slen],
                                            [
                                                'let*',
                                                [
                                                    [vsp, [vec, i8, 16], [vload, [vec, i8, 16], ['i64->ptr', ['val->i64', [data, "rt_d_simd_ws"]]], 96]],
                                                    [m, i64, ['xor', [vmask, [veq, [vload, [vec, i8, 16], sp, pos2], vsp]], 65535]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', m, 0],
                                                    [
                                                        'let*',
                                                        [[p0, i64, ['+', pos2, [ctz, m]]], [b, i64, [zext, i64, [load, i8, sp, p0]]]],
                                                        ['if', ['u>', b, 32], [ret, ['fix-word', [shl, p0, 3]]]],
                                                        [
                                                            'if',
                                                            ['and', ['!=', b, 10], ['and', ['!=', b, 9], ['!=', b, 13]]],
                                                            [ret, ['fix-word', [shl, p0, 3]]]
                                                        ],
                                                        [tailcall, "rt_w1d_skip_ws_rest", ['+', ws, 14], ['+', p0, 1], slen]
                                                    ]
                                                ],
                                                [tailcall, "rt_w1d_skip_ws_rest", ['+', ws, 14], ['+', pos2, 16], slen]
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_skip_ws_rest", ['+', ws, 14], pos2, slen]
                                    ]
                                ],
                                [portable, [tailcall, "rt_w1d_skip_ws_rest", ['+', ws, 14], pos2, slen]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 5 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_skip_ws_rest` .. `rt_b_bytes_scan_atom` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_05() ->
    [
        [
            routine,
            "rt_w1d_skip_ws_rest",
            [[sp_i, i64], [pos, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[sp, ptr, ['i64->ptr', sp_i]]],
                [
                    impl,
                    [
                        'x86-64',
                        [
                            'if',
                            ['<=', ['+', pos, 16], slen],
                            [
                                'let*',
                                [
                                    [vsp, [vec, i8, 16], [vload, [vec, i8, 16], ['i64->ptr', ['val->i64', [data, "rt_d_simd_ws"]]], 96]],
                                    [m0, i64, ['xor', [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vsp]], 65535]]
                                ],
                                [
                                    'if',
                                    ['!=', m0, 0],
                                    [
                                        'let*',
                                        [[p0, i64, ['+', pos, [ctz, m0]]], [b0, i64, [zext, i64, [load, i8, sp, p0]]]],
                                        ['if', ['u>', b0, 32], [ret, ['fix-word', [shl, p0, 3]]]],
                                        [
                                            'if',
                                            ['and', ['!=', b0, 10], ['and', ['!=', b0, 9], ['!=', b0, 13]]],
                                            [ret, ['fix-word', [shl, p0, 3]]]
                                        ],
                                        ['set!', pos, ['+', p0, 1]]
                                    ],
                                    ['set!', pos, ['+', pos, 16]]
                                ],
                                [
                                    'if',
                                    ['<=', ['+', pos, 16], slen],
                                    [
                                        'let',
                                        [[nonsp, i64, 0]],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            [
                                                'let',
                                                [[m, i64, ['xor', [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vsp]], 65535]]],
                                                [
                                                    'if',
                                                    ['==', m, 0],
                                                    ['set!', pos, ['+', pos, 16]],
                                                    [
                                                        progn,
                                                        ['set!', pos, ['+', pos, [ctz, m]]],
                                                        [
                                                            'let',
                                                            [[b, i64, [zext, i64, [load, i8, sp, pos]]]],
                                                            ['if', ['u>', b, 32], [ret, ['fix-word', [shl, pos, 3]]]],
                                                            [
                                                                'if',
                                                                ['and', ['!=', b, 10], ['and', ['!=', b, 9], ['!=', b, 13]]],
                                                                [ret, ['fix-word', [shl, pos, 3]]]
                                                            ],
                                                            ['set!', pos, ['+', pos, 1]],
                                                            ['set!', nonsp, ['+', nonsp, 1]],
                                                            [
                                                                'if',
                                                                [
                                                                    'and',
                                                                    ['>=', nonsp, 2],
                                                                    ['>=', ['-', slen, pos], 32],
                                                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                                                                ],
                                                                [tailcall, "rt_w1x_skip_ws_avx", sp, pos, slen]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            ['if', ['>', ['+', pos, 16], slen], [break]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', pos, slen],
                            [
                                'let',
                                [[b, i64, [zext, i64, [load, i8, sp, pos]]]],
                                ['if', ['u>', b, 32], [ret, ['fix-word', [shl, pos, 3]]]],
                                [
                                    'if',
                                    ['!=', b, 32],
                                    [
                                        'if',
                                        ['and', ['!=', b, 10], ['and', ['!=', b, 9], ['!=', b, 13]]],
                                        [ret, ['fix-word', [shl, pos, 3]]]
                                    ]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 1]]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ],
                    [aarch64, ['if', ['>=', ['-', slen, pos], 16], [tailcall, "rt_w1x_skip_ws_avx", sp, pos, slen]]]
                ],
                [
                    'let',
                    [
                        [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_ws"]]]],
                        [lim8, i64, ['-', slen, 7]],
                        [lim4, i64, ['-', slen, 3]]
                    ],
                    [
                        while,
                        ['and', ['<', pos, lim8], ['==', [load, i64, sp, pos], 2314885530818453536]],
                        ['set!', pos, ['+', pos, 8]]
                    ],
                    '__lut4_eq__',
                    [
                        while,
                        ['<', pos, slen],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                            ['if', ['==', [zext, i64, [load, i8, lut, c]], 0], [ret, ['fix-word', [shl, pos, 3]]]]
                        ],
                        ['set!', pos, ['+', pos, 1]]
                    ],
                    [ret, ['fix-word', [shl, slen, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_scan_atom",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                [
                    'if',
                    ['or', ['!=', ['and', ['or', ['+', ws, 6], wstart], 7], 0], ['==', ['tc-load', sandbox], 2]],
                    [tailcall, "rt_w1d_bytes_scan_atom_full", ['i64->val', ws], ['i64->val', wstart]]
                ],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ws], 6]], [sp, ptr, ['i64->ptr', ['+', ws, 14]]], [w, i64, 0]],
                    [
                        'let',
                        [[pos, i64, [sar, wstart, 3]]],
                        [
                            'if',
                            ['u>=', pos, slen],
                            [
                                'if',
                                ['<', wstart, 0],
                                [tailcall, "rt_w1d_bytes_scan_atom_full", ['i64->val', ws], ['i64->val', wstart]],
                                [ret, ['fix-word', [shl, slen, 3]]]
                            ]
                        ],
                        [
                            'if',
                            ['>', ['+', pos, 8], slen],
                            [
                                'let',
                                [[lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]],
                                [
                                    while,
                                    ['<', pos, slen],
                                    [
                                        'if',
                                        ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, pos]]]], 0],
                                        [ret, ['fix-word', [shl, pos, 3]]]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [ret, ['fix-word', [shl, slen, 3]]]
                            ]
                        ],
                        ['set!', w, [load, i64, sp, pos]]
                    ],
                    [
                        'let',
                        [[m, i64, ['or', w, ['-', w, 3255307777713450285]]]],
                        [
                            'let',
                            [[x1, i64, ['xor', w, 4268070197446523707]]],
                            ['set!', m, ['or', m, ['and', ['-', x1, 72340172838076673], ['xor', x1, -1]]]]
                        ],
                        [
                            'let',
                            [[x2, i64, ['xor', w, 6944656592455360608]]],
                            [
                                'set!',
                                m,
                                ['and', ['or', m, ['and', ['-', x2, 72340172838076673], ['xor', x2, -1]]], -9187201950435737472]
                            ]
                        ],
                        ['if', ['==', m, 0], [tailcall, "rt_w1d_scan_atom_rest", sp, ['+', [sar, wstart, 3], 8], slen]],
                        [
                            'let*',
                            [[k8, i64, ['and', [ctz, m], 56]], [b, i64, ['and', [shr, w, k8], 255]]],
                            [
                                'if',
                                ['or', ['u>=', b, 64], ['==', ['and', [shr, 576482214255011328, b], 1], 0]],
                                [
                                    progn,
                                    ['if', ['==', b, 96], [ret, ['i64->val', ['+', wstart, k8]]]],
                                    ['set!', m, ['and', m, ['-', m, 1]]],
                                    [
                                        'let',
                                        [[lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]],
                                        [
                                            while,
                                            ['!=', m, 0],
                                            [
                                                'let',
                                                [[k2, i64, ['and', [ctz, m], 56]]],
                                                [
                                                    'if',
                                                    ['!=', [zext, i64, [load, i8, lut, ['and', [shr, w, k2], 255]]], 0],
                                                    [ret, ['i64->val', ['+', wstart, k2]]]
                                                ],
                                                ['set!', m, ['and', m, ['-', m, 1]]]
                                            ]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_scan_atom_rest", sp, ['+', [sar, wstart, 3], 8], slen]
                                ]
                            ],
                            [ret, ['i64->val', ['+', wstart, k8]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 6 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_scan_atom_rest` .. `rt_w1d_json_special` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_06() ->
    [
        [
            routine,
            "rt_w1d_scan_atom_rest",
            [[sp, ptr], [pos, i64], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    'x86-64',
                    [
                        'if',
                        ['<=', ['+', pos, 16], slen],
                        [
                            'let*',
                            [
                                [ak, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_simd_atom_k"]]]],
                                [k211, [vec, i8, 16], [vload, [vec, i8, 16], ak, 0]],
                                [k59, [vec, i8, 16], [vload, [vec, i8, 16], ak, 32]],
                                [k96, [vec, i8, 16], [vload, [vec, i8, 16], ak, 64]],
                                [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                [m0, i64, [vmask, [vor, [vor, [vadd, v0, k211], v0], [vor, [veq, v0, k59], [veq, v0, k96]]]]]
                            ],
                            [
                                'if',
                                ['!=', m0, 0],
                                [
                                    'let*',
                                    [
                                        [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]],
                                        [idx0, i64, ['+', pos, [ctz, m0]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx0]]]], 0],
                                        [ret, ['fix-word', [shl, idx0, 3]]]
                                    ],
                                    ['set!', m0, ['and', m0, ['-', m0, 1]]],
                                    [
                                        while,
                                        ['!=', m0, 0],
                                        [
                                            'let',
                                            [[idx, i64, ['+', pos, [ctz, m0]]]],
                                            [
                                                'if',
                                                ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                                [ret, ['fix-word', [shl, idx, 3]]]
                                            ],
                                            ['set!', m0, ['and', m0, ['-', m0, 1]]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 16]],
                            [
                                'if',
                                ['<=', ['+', pos, 16], slen],
                                [
                                    'let*',
                                    [
                                        [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                        [m1, i64, [vmask, [vor, [vor, [vadd, v1, k211], v1], [vor, [veq, v1, k59], [veq, v1, k96]]]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', m1, 0],
                                        [
                                            'let*',
                                            [
                                                [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]],
                                                [idx1, i64, ['+', pos, [ctz, m1]]]
                                            ],
                                            [
                                                'if',
                                                ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx1]]]], 0],
                                                [ret, ['fix-word', [shl, idx1, 3]]]
                                            ],
                                            ['set!', m1, ['and', m1, ['-', m1, 1]]],
                                            [
                                                while,
                                                ['!=', m1, 0],
                                                [
                                                    'let',
                                                    [[idx, i64, ['+', pos, [ctz, m1]]]],
                                                    [
                                                        'if',
                                                        ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                                        [ret, ['fix-word', [shl, idx, 3]]]
                                                    ],
                                                    ['set!', m1, ['and', m1, ['-', m1, 1]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['>=', ['-', slen, pos], 32],
                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                                ],
                                [tailcall, "rt_w1x_scan_atom_avx", sp, pos, slen]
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
                                        'if',
                                        ['!=', m, 0],
                                        [
                                            'let',
                                            [[lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]],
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
                                    ],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ]
                        ]
                    ]
                ],
                [aarch64, ['if', ['<=', ['+', pos, 16], slen], [tailcall, "rt_w1x_scan_atom_avx", sp, pos, slen]]],
                [
                    portable,
                    [
                        'let',
                        [[c01, i64, 72340172838076673], [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]],
                        [
                            while,
                            ['<=', ['+', pos, 8], slen],
                            [
                                'let*',
                                [
                                    [w, i64, [load, i64, sp, pos]],
                                    [m, i64, ['or', w, ['-', w, 3255307777713450285]]],
                                    [x, i64, ['xor', w, 4268070197446523707]]
                                ],
                                ['set!', m, ['or', m, ['and', ['-', x, c01], ['xor', x, -1]]]],
                                ['set!', x, ['xor', w, 6944656592455360608]],
                                ['set!', m, ['and', ['or', m, ['and', ['-', x, c01], ['xor', x, -1]]], -9187201950435737472]],
                                [
                                    'if',
                                    ['==', m, 0],
                                    ['set!', pos, ['+', pos, 8]],
                                    [
                                        'let',
                                        [[idx, i64, ['+', pos, [shr, [ctz, m], 3]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, idx]]]], 0],
                                            [ret, ['fix-word', [shl, idx, 3]]]
                                        ],
                                        ['set!', pos, ['+', idx, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]],
                [
                    while,
                    ['<', pos, slen],
                    [
                        'if',
                        ['!=', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, pos]]]], 0],
                        [ret, ['fix-word', [shl, pos, 3]]]
                    ],
                    ['set!', pos, ['+', pos, 1]]
                ],
                [ret, ['fix-word', [shl, slen, 3]]]
            ]
        ],
        [
            routine,
            "rt_w1d_json_special",
            [[sp_i, i64], [pos, i64], [lim, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[sp, ptr, ['i64->ptr', sp_i]]],
                [
                    impl,
                    [
                        'x86-64',
                        [
                            'if',
                            ['<=', ['+', pos, 16], lim],
                            [
                                'let',
                                [
                                    [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                    [quote_v, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                    [slash_v, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                ],
                                [
                                    while,
                                    ['<=', ['+', pos, 16], lim],
                                    [
                                        'let*',
                                        [
                                            [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                            [hit, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, quote_v], [veq, w, slash_v]]]]]
                                        ],
                                        ['if', ['!=', hit, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, hit]], 3]]]]
                                    ],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        aarch64,
                        [
                            'if',
                            ['<=', ['+', pos, 16], lim],
                            [
                                'let',
                                [
                                    [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                    [quote_v, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                    [slash_v, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                ],
                                [
                                    while,
                                    ['<=', ['+', pos, 16], lim],
                                    [
                                        'let*',
                                        [
                                            [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                            [acc, [vec, i8, 16], [vor, [vgt, v32, w], [vor, [veq, w, quote_v], [veq, w, slash_v]]]]
                                        ],
                                        ['if', ['<', [vred, min, acc], 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, [vmask, acc]]], 3]]]]
                                    ],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            while,
                            ['<=', ['+', pos, 8], lim],
                            [
                                'let*',
                                [
                                    [w, i64, [load, i64, sp, pos]],
                                    [q, i64, ['xor', w, 2459565876494606882]],
                                    [b, i64, ['xor', w, 6655295901103053916]],
                                    [low, i64, ['or', w, ['-', w, 2314885530818453536]]],
                                    [
                                        m,
                                        i64,
                                        [
                                            'or',
                                            low,
                                            [
                                                'or',
                                                ['and', ['-', q, 72340172838076673], ['xor', q, -1]],
                                                ['and', ['-', b, 72340172838076673], ['xor', b, -1]]
                                            ]
                                        ]
                                    ],
                                    [hit, i64, ['and', m, -9187201950435737472]]
                                ],
                                ['if', ['!=', hit, 0], [ret, ['fix-word', [shl, ['+', pos, [shr, [ctz, hit], 3]], 3]]]]
                            ],
                            ['set!', pos, ['+', pos, 8]]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', pos, lim],
                    [
                        'let',
                        [[b, i64, [zext, i64, [load, i8, sp, pos]]]],
                        [
                            'if',
                            ['or', ['<', b, 32], ['>=', b, 128], ['==', b, 34], ['==', b, 92]],
                            [ret, ['fix-word', [shl, pos, 3]]]
                        ]
                    ],
                    ['set!', pos, ['+', pos, 1]]
                ],
                [ret, ['fix-word', [shl, lim, 3]]]
            ]
        ]
    ].

%% Part 7b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_b_bytes_find_json_special` .. `rt_b_strbufp` (4 routines).
% local
xa_air_rt_w1d_bytes_part_07b() ->
    [
        [
            routine,
            "rt_b_bytes_find_json_special",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [a, i64, ['val->i64', start]], [b, i64, ['val->i64', 'end']]],
                [
                    'if',
                    ['or', ['!=', ['and', ['or', ['xor', ws, 2], ['or', a, b]], 7], 0], ['==', ['tc-load', sandbox], 2]],
                    [tailcall, "rt_w1d_bounded_scan", s, start, 'end', 1, 0]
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
                    ['if', ['==', lo, hi], [ret, ['fix-word', [shl, hi, 3]]]],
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
                                        [
                                            [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                            [qv, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [sv, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', lo, 16], hi],
                                            [
                                                'let*',
                                                [
                                                    [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, lo]],
                                                    [hit, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, qv], [veq, w, sv]]]]]
                                                ],
                                                ['if', ['!=', hit, 0], [ret, ['fix-word', [shl, ['+', lo, [ctz, hit]], 3]]]]
                                            ],
                                            ['set!', lo, ['+', lo, 16]]
                                        ],
                                        ['if', ['==', lo, hi], [ret, ['fix-word', [shl, hi, 3]]]],
                                        [
                                            'let*',
                                            [
                                                [base, i64, [select, ['<=', ['+', lo, 16], n], lo, ['-', n, 16]]],
                                                [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, base]],
                                                [hit, i64, [shr, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, qv], [veq, w, sv]]]], ['-', lo, base]]]
                                            ],
                                            [
                                                'if',
                                                ['!=', hit, 0],
                                                [
                                                    'let',
                                                    [[idx, i64, ['+', lo, [ctz, hit]]]],
                                                    [ret, ['fix-word', [shl, [select, ['<', idx, hi], idx, hi], 3]]]
                                                ]
                                            ],
                                            [ret, ['fix-word', [shl, hi, 3]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['<=', ['+', lo, 16], hi],
                                    [
                                        'let',
                                        [
                                            [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                            [qv, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [sv, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', lo, 16], hi],
                                            [
                                                'let*',
                                                [
                                                    [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, lo]],
                                                    [acc, [vec, i8, 16], [vor, [vgt, v32, w], [vor, [veq, w, qv], [veq, w, sv]]]]
                                                ],
                                                ['if', ['<', [vred, min, acc], 0], [ret, ['fix-word', [shl, ['+', lo, [ctz, [vmask, acc]]], 3]]]]
                                            ],
                                            ['set!', lo, ['+', lo, 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                ['if', ['>=', ['-', hi, lo], 16], [tailcall, "rt_w1d_json_special", ['+', ws, 14], lo, hi]]
                            ]
                        ],
                        [
                            while,
                            ['<', lo, hi],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, sp, lo]]]],
                                [
                                    'if',
                                    ['or', ['<', c, 32], ['>=', c, 128], ['==', c, 34], ['==', c, 92]],
                                    [ret, ['fix-word', [shl, lo, 3]]]
                                ]
                            ],
                            ['set!', lo, ['+', lo, 1]]
                        ],
                        [ret, ['fix-word', [shl, hi, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_bytes_skip_json_ws",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_bounded_scan", s, start, 'end', 2, 0]
        ],
        [
            routine,
            "rt_w1d_strbuf_alloc",
            [[cap, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', 'arena-depth'], 0], [tailcall, "rt_w1d_strbuf_alloc_arena", cap, n]],
            [
                'let*',
                [[size, i64, ['and', ['+', cap, 32], -8]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, size]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', ['tc-load', sandbox], 2],
                        ['u<', size, 262144],
                        ['u>=', nxt, cur],
                        ['u<=', nxt, ['hl-get']]
                    ],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        ['hp-set', nxt],
                        [store, i64, pp, 0, ['or', [shl, size, 8], 208]],
                        [store, i64, pp, 8, n],
                        [store, i64, pp, 16, cap],
                        [ret, ['i64->val', ['or', cur, 5]]]
                    ]
                ],
                [tailcall, "rt_w1d_strbuf_alloc_slow", cap, n, size]
            ]
        ],
        [
            routine,
            "rt_b_strbufp",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    ret,
                    ['if', ['==', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208], ['$alien:sym:true'], [nil]]
                ]
            ]
        ]
    ].

%% Part 8a of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_strbuf_err` .. `rt_w1d_strbuf_reserve` (6 routines).
% local
xa_air_rt_w1d_bytes_part_08a() ->
    [
        [
            routine,
            "rt_w1d_strbuf_err",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard, noreturn],
            [tailcall, "rt_w1d_err_expects_val", [data, "rt_d_ef_strbuf"], ['val->i64', sb]]
        ],
        [
            routine,
            "rt_b_strbuf_new",
            [[cap, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', cap]], [n, i64, [sar, w, 3]]],
                ['if', ['or', ['!=', ['and', w, 7], 0], ['u>', n, 268435456]], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[size, i64, ['if', ['<', n, 32], 32, n]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, size, 6]]]],
                    [tailcall, "rt_w1d_strbuf_alloc", size, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_len",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_strbuf_err", sb]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208],
                    [tailcall, "rt_w1d_strbuf_err", sb]
                ],
                [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', w], 3], 3]]]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_writable",
            [[sb, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', sb], 5]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [ab, i64, ['tc-load', 'arena-base']]
                ],
                ['if', ['and', ['u>=', obj, ns], ['u>=', obj, ab], ['u<', obj, ne]], [ret, 1]],
                [
                    'let',
                    [[mode, i64, ['tc-load', sandbox]]],
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', mode, 0], ['!=', mode, 3]],
                            ['u<', obj, ['tc-load', 'old-start']],
                            ['u>=', obj, ['tc-load', 'old-bump']]
                        ],
                        [ret, 0]
                    ],
                    ['if', ['and', ['==', ab, 0], ['==', ['tc-load', 'arena-depth'], 0]], [ret, 1]],
                    [
                        'let*',
                        [
                            [p, ptr, ['i64->ptr', obj]],
                            [totb, i64, [shr, [load, i64, p, 0], 8]],
                            [cap, i64, [load, i64, p, 16]],
                            [ep, i64, ['tc-load', 'arena-epoch']]
                        ],
                        [
                            ret,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', ep, 0],
                                    ['u>=', totb, ['+', cap, 33]],
                                    ['==', [load, i64, ['i64->ptr', ['+', obj, ['-', totb, 8]]], 0], ep]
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
            "rt_w1d_strbuf_room",
            [[sb, val], [extra, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', sb]], [p, ptr, ['i64->ptr', w]]],
                ['if', ['or', ['!=', ['and', w, 7], 5], ['==', ['tc-load', sandbox], 2]], [ret, -1]],
                ['if', ['!=', ['and', [load, i64, p, -5], 248], 208], [ret, -1]],
                [
                    'let',
                    [[n, i64, [load, i64, p, 3]]],
                    [
                        'if',
                        ['or', ['u>', ['+', n, extra], [load, i64, p, 11]], ['==', [call, "rt_w1d_strbuf_writable", sb], 0]],
                        [ret, -1]
                    ],
                    [ret, n]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_reserve",
            [[sb, val], [extra, i64], [unique, i64]],
            '->',
            [val, i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                [
                    'if',
                    ['or', ['!=', ['and', w, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208]],
                    [progn, [call, "rt_w1d_strbuf_err", sb], [ret, [nil], 0]]
                ]
            ],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['val->i64', sb]]],
                    [n, i64, [load, i64, p, 3]],
                    [cap, i64, [load, i64, p, 11]],
                    [need, i64, ['+', n, extra]]
                ],
                ['if', ['u>', need, 268435456], [progn, ['call-void', "rt_prim_oob"], [ret, [nil], 0]]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, extra, 6]]]
                ],
                ['if', ['==', extra, 0], [ret, sb, n]],
                [
                    'if',
                    ['and', ['!=', unique, 0], ['<=', need, cap], ['!=', [call, "rt_w1d_strbuf_writable", sb], 0]],
                    [ret, sb, n]
                ],
                [
                    'let',
                    [[next, i64, cap]],
                    [
                        while,
                        ['<', next, need],
                        ['set!', next, ['if', ['>', next, 134217728], 268435456, [shl, next, 1]]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', next, n], 6]]]
                    ],
                    [
                        'let',
                        [[out, val, [call, "rt_w1d_strbuf_alloc", next, n]]],
                        [
                            'if',
                            ['>', n, 0],
                            [
                                'let',
                                [
                                    [dst, ptr, ['i64->ptr', ['+', ['val->i64', out], 19]]],
                                    [src, ptr, ['i64->ptr', ['+', ['val->i64', sb], 19]]]
                                ],
                                [
                                    'if',
                                    ['u>=', n, 2048],
                                    [memcpy, dst, src, n],
                                    [
                                        'if',
                                        ['>', n, 32],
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
                                        '__cpy16_n__'
                                    ]
                                ]
                            ]
                        ],
                        [ret, out, n]
                    ]
                ]
            ]
        ]
    ].

%% Part 8b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_strbuf_push_byte` .. `rt_w1d_strbuf_copy_commit` (4 routines).
% local
xa_air_rt_w1d_bytes_part_08b() ->
    [
        [
            routine,
            "rt_w1d_strbuf_push_byte",
            [[sb, val], [b, val], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', w, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let-mv',
                    [[out, val], [n, i64]],
                    [call, "rt_w1d_strbuf_reserve", sb, 1, unique],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['val->i64', out]]]],
                        [store, i8, p, ['+', n, 19], [trunc, i8, [sar, w, 3]]],
                        [store, i64, p, 3, ['+', n, 1]],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_push_byte",
            [[sb, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_byte", sb, b, 0]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_byte",
            [[sb, val], [b, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wb, i64, ['val->i64', b]]],
                ['if', ['!=', ['and', wb, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let*',
                    [[ws, i64, ['val->i64', sb]], [mode, i64, ['tc-load', sandbox]]],
                    [
                        'if',
                        ['or', ['!=', ['and', ws, 7], 5], ['==', mode, 2]],
                        [tailcall, "rt_w1d_strbuf_push_byte", sb, b, 1]
                    ],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ws]]],
                        [
                            'if',
                            ['!=', ['and', [load, i64, p, -5], 248], 208],
                            [tailcall, "rt_w1d_strbuf_push_byte", sb, b, 1]
                        ],
                        [
                            'let',
                            [[n, i64, [load, i64, p, 3]], [cap, i64, [load, i64, p, 11]]],
                            ['if', ['u>=', n, cap], [tailcall, "rt_w1d_strbuf_push_byte", sb, b, 1]],
                            [
                                'let*',
                                [
                                    [obj, i64, ['-', ws, 5]],
                                    [ns, i64, ['tc-load', 'nursery-start']],
                                    [ne, i64, ['tc-load', 'nursery-end']],
                                    [ab, i64, ['tc-load', 'arena-base']]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['and', ['u>=', obj, ns], ['u>=', obj, ab], ['u<', obj, ne]],
                                        [
                                            'and',
                                            ['==', ab, 0],
                                            ['==', ['tc-load', 'arena-depth'], 0],
                                            ['or', ['==', mode, 0], ['==', mode, 3]],
                                            ['u>=', obj, ['tc-load', 'old-start']],
                                            ['u<', obj, ['tc-load', 'old-bump']]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [store, i8, p, ['+', n, 19], [trunc, i8, [sar, wb, 3]]],
                                        [store, i64, p, 3, ['+', n, 1]],
                                        [ret, sb]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_strbuf_push_byte", sb, b, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_copy_commit",
            [[out, val], [s, val], [lo, i64], [count, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', count, 0], [ret, out]],
            [
                'if',
                ['>', count, 32],
                [
                    tailcall,
                    "rt_w1d_strbuf_copy_long",
                    out,
                    ['+', ['+', ['val->i64', s], 14], lo],
                    ['+', ['val->i64', out], ['+', n, 19]],
                    count,
                    ['+', n, count]
                ]
            ],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['val->i64', out]]],
                    [src, ptr, ['i64->ptr', ['+', ['+', ['val->i64', s], 14], lo]]],
                    [dst, ptr, ['ptr+', p, ['+', n, 19]]]
                ],
                '__cpy16_cnt__',
                [store, i64, p, 3, ['+', n, count]],
                [ret, out]
            ]
        ]
    ].

%% Part 9 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_strbuf_copy_span` .. `rt_fbip_strbuf_push_slice` (7 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_09() ->
    [
        [
            routine,
            "rt_w1d_strbuf_copy_span",
            [[sb, val], [s, val], [lo, i64], [count, i64], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['!=', unique, 0],
                [
                    'let',
                    [[n, i64, [call, "rt_w1d_strbuf_room", sb, count]]],
                    ['if', ['>=', n, 0], [tailcall, "rt_w1d_strbuf_copy_commit", sb, s, lo, count, n]]
                ]
            ],
            [
                'let-mv',
                [[out, val], [n, i64]],
                [call, "rt_w1d_strbuf_reserve", sb, count, unique],
                [tailcall, "rt_w1d_strbuf_copy_commit", out, s, lo, count, n]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_push_str",
            [[sb, val], [s, val], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', w, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                [tailcall, "rt_w1d_strbuf_copy_span", sb, s, 0, [load, i64, ['i64->ptr', w], 6], unique]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_push_str",
            [[sb, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_str", sb, s, 0]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_str",
            [[sb, val], [s, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                [
                    'let*',
                    [[count, i64, [load, i64, ['i64->ptr', ws], 6]], [wb, i64, ['val->i64', sb]]],
                    [
                        'if',
                        ['or', ['!=', ['and', wb, 7], 5], ['==', ['tc-load', sandbox], 2]],
                        [tailcall, "rt_w1d_strbuf_copy_span", sb, s, 0, count, 1]
                    ],
                    '__fbip_body0__'
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_push_slice",
            [[sb, val], [s, val], [start, val], ['end', val], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]], [a, i64, ['val->i64', start]], [b, i64, ['val->i64', 'end']]],
                ['if', ['!=', ['and', w, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', ['or', a, b], 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                    [
                        'if',
                        ['or', ['u>', lo, hi], ['u>', hi, [load, i64, ['i64->ptr', w], 6]]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [tailcall, "rt_w1d_strbuf_copy_span", sb, s, lo, ['-', hi, lo], unique]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_push_slice",
            [[sb, val], [s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_slice", sb, s, start, 'end', 0]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_slice",
            [[sb, val], [s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [a, i64, ['val->i64', start]], [b, i64, ['val->i64', 'end']]],
                ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                ['if', ['!=', ['and', ['or', a, b], 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                    [
                        'if',
                        ['or', ['u>', lo, hi], ['u>', hi, [load, i64, ['i64->ptr', ws], 6]]],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'let*',
                        [[count, i64, ['-', hi, lo]], [wb, i64, ['val->i64', sb]]],
                        [
                            'if',
                            ['or', ['!=', ['and', wb, 7], 5], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1d_strbuf_copy_span", sb, s, lo, count, 1]
                        ],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', wb]]],
                            [
                                'if',
                                ['!=', ['and', [load, i64, p, -5], 248], 208],
                                [tailcall, "rt_w1d_strbuf_copy_span", sb, s, lo, count, 1]
                            ],
                            ['if', ['==', count, 0], [ret, sb]],
                            [
                                'let',
                                [[obj, i64, ['-', wb, 5]], [ns, i64, ['tc-load', 'nursery-start']]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['u<', obj, ['tc-load', 'arena-base']],
                                        ['u>=', ['-', obj, ns], ['-', ['tc-load', 'nursery-end'], ns]]
                                    ],
                                    [
                                        'if',
                                        [
                                            'not',
                                            [
                                                'and',
                                                ['==', ['tc-load', 'arena-base'], 0],
                                                ['==', ['tc-load', 'arena-depth'], 0],
                                                ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]],
                                                ['u>=', obj, ['tc-load', 'old-start']],
                                                ['u<', obj, ['tc-load', 'old-bump']]
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_strbuf_copy_span", sb, s, lo, count, 1]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[n, i64, [load, i64, p, 3]], [cap, i64, [load, i64, p, 11]]],
                                ['if', ['u>', ['+', n, count], cap], [tailcall, "rt_w1d_strbuf_copy_span", sb, s, lo, count, 1]],
                                [
                                    'if',
                                    ['>', count, 32],
                                    [
                                        tailcall,
                                        "rt_w1d_strbuf_copy_long",
                                        sb,
                                        ['+', ['+', ws, 14], lo],
                                        ['+', wb, ['+', n, 19]],
                                        count,
                                        ['+', n, count]
                                    ]
                                ],
                                [
                                    'let',
                                    [[src, ptr, ['i64->ptr', ['+', ['+', ws, 14], lo]]], [dst, ptr, ['ptr+', p, ['+', n, 19]]]],
                                    '__cpy16_cnt__',
                                    [store, i64, p, 3, ['+', n, count]],
                                    [ret, sb]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 10 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_strbuf_push_i64` .. `rt_b_strbuf_to_str` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_10() ->
    [
        [
            routine,
            "rt_w1d_strbuf_push_i64",
            [[sb, val], [value, val], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [x, i64, [call, "rt_w1d_val_to_i64", value]],
                    [neg, i64, ['if', ['<', x, 0], 1, 0]],
                    [m, i64, ['if', ['<', x, 0], ['-', 0, x], x]]
                ],
                [
                    'if',
                    ['u<', m, 100000000],
                    [
                        'let*',
                        [[d, i64, xa_air_rt_w1n_dlen8(m)], [count, i64, ['+', d, neg]]],
                        [
                            'let-mv',
                            [[out, val], [n, i64]],
                            [call, "rt_w1d_strbuf_reserve", sb, count, unique],
                            [
                                'let',
                                [[p, ptr, ['i64->ptr', ['val->i64', out]]]],
                                ['if', ['!=', neg, 0], [store, i8, p, ['+', n, 19], [trunc, i8, 45]]],
                                xa_air_rt_w1n_put_d8(['ptr+', p, ['+', ['+', n, 19], neg]], m, d),
                                [store, i64, p, 3, ['+', n, count]],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u<', m, 10000000000000000],
                        [
                            'let*',
                            [
                                [hi, i64, [shr, [umulh, m, -6067343680855748867], 26]],
                                [lo, i64, ['-', m, ['*', hi, 100000000]]],
                                [hd, i64, xa_air_rt_w1n_dlen8(hi)],
                                [count, i64, ['+', ['+', hd, 8], neg]]
                            ],
                            [
                                'let-mv',
                                [[out, val], [n, i64]],
                                [call, "rt_w1d_strbuf_reserve", sb, count, unique],
                                [
                                    'let',
                                    [
                                        [p, ptr, ['i64->ptr', ['val->i64', out]]],
                                        [dp, ptr, ['ptr+', ['i64->ptr', ['val->i64', out]], ['+', ['+', n, 19], neg]]]
                                    ],
                                    ['if', ['!=', neg, 0], [store, i8, p, ['+', n, 19], [trunc, i8, 45]]],
                                    xa_air_rt_w1n_put_d8(dp, hi, hd),
                                    ['let*', xa_air_rt_w1n_swar8_binds(lo, dw_lo), [store, i64, dp, hd, dw_lo]],
                                    [store, i64, p, 3, ['+', n, count]],
                                    [ret, out]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [q1, i64, [shr, [umulh, m, -6067343680855748867], 26]],
                                [lo, i64, ['-', m, ['*', q1, 100000000]]],
                                [top, i64, [shr, [umulh, q1, -6067343680855748867], 26]],
                                [mid, i64, ['-', q1, ['*', top, 100000000]]],
                                [td, i64, ['if', ['u<', top, 100], ['if', ['u<', top, 10], 1, 2], ['if', ['u<', top, 1000], 3, 4]]],
                                [count, i64, ['+', ['+', td, 16], neg]]
                            ],
                            [
                                'let-mv',
                                [[out, val], [n, i64]],
                                [call, "rt_w1d_strbuf_reserve", sb, count, unique],
                                [
                                    'let',
                                    [
                                        [p, ptr, ['i64->ptr', ['val->i64', out]]],
                                        [dp, ptr, ['ptr+', ['i64->ptr', ['val->i64', out]], ['+', ['+', n, 19], neg]]]
                                    ],
                                    ['if', ['!=', neg, 0], [store, i8, p, ['+', n, 19], [trunc, i8, 45]]],
                                    xa_air_rt_w1n_put_d8(dp, top, td),
                                    ['let*', xa_air_rt_w1n_swar8_binds(mid, dw_mid), [store, i64, dp, td, dw_mid]],
                                    ['let*', xa_air_rt_w1n_swar8_binds(lo, dw_lo), [store, i64, dp, ['+', td, 8], dw_lo]],
                                    [store, i64, p, 3, ['+', n, count]],
                                    [ret, out]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_push_i64",
            [[sb, val], [x, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 0]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_i64",
            [[sb, val], [x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[wx, i64, ['val->i64', x]], [wb, i64, ['val->i64', sb]], [mode, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['or', ['!=', ['and', wx, 7], 0], ['!=', ['and', wb, 7], 5], ['==', mode, 2]],
                    [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]
                ],
                [
                    'let',
                    [[p, ptr, ['i64->ptr', wb]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, p, -5], 248], 208],
                        [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]
                    ],
                    [
                        'let*',
                        [
                            [obj, i64, ['-', wb, 5]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [ab, i64, ['tc-load', 'arena-base']]
                        ],
                        [
                            'if',
                            [
                                'not',
                                [
                                    'or',
                                    ['and', ['u>=', obj, ns], ['u>=', obj, ab], ['u<', obj, ne]],
                                    [
                                        'and',
                                        ['==', ab, 0],
                                        ['==', ['tc-load', 'arena-depth'], 0],
                                        ['or', ['==', mode, 0], ['==', mode, 3]],
                                        ['u>=', obj, ['tc-load', 'old-start']],
                                        ['u<', obj, ['tc-load', 'old-bump']]
                                    ]
                                ]
                            ],
                            [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [v, i64, [sar, wx, 3]],
                            [neg, i64, ['if', ['<', v, 0], 1, 0]],
                            [m, i64, ['if', ['<', v, 0], ['-', 0, v], v]],
                            [n, i64, [load, i64, p, 3]],
                            [cap, i64, [load, i64, p, 11]]
                        ],
                        [
                            'if',
                            ['u<', m, 100000000],
                            [
                                'let*',
                                [[d, i64, xa_air_rt_w1n_dlen8(m)], [count, i64, ['+', d, neg]]],
                                ['if', ['u>', ['+', n, count], cap], [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]],
                                ['if', ['!=', neg, 0], [store, i8, p, ['+', n, 19], [trunc, i8, 45]]],
                                xa_air_rt_w1n_put_d8(['ptr+', p, ['+', ['+', n, 19], neg]], m, d),
                                [store, i64, p, 3, ['+', n, count]],
                                [ret, sb]
                            ],
                            [
                                'if',
                                ['u<', m, 10000000000000000],
                                [
                                    'let*',
                                    [
                                        [hi, i64, [shr, [umulh, m, -6067343680855748867], 26]],
                                        [lo, i64, ['-', m, ['*', hi, 100000000]]],
                                        [hd, i64, xa_air_rt_w1n_dlen8(hi)],
                                        [count, i64, ['+', ['+', hd, 8], neg]]
                                    ],
                                    ['if', ['u>', ['+', n, count], cap], [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]],
                                    [
                                        'let',
                                        [[dp, ptr, ['ptr+', p, ['+', ['+', n, 19], neg]]]],
                                        ['if', ['!=', neg, 0], [store, i8, p, ['+', n, 19], [trunc, i8, 45]]],
                                        xa_air_rt_w1n_put_d8(dp, hi, hd),
                                        ['let*', xa_air_rt_w1n_swar8_binds(lo, dw_lo), [store, i64, dp, hd, dw_lo]],
                                        [store, i64, p, 3, ['+', n, count]],
                                        [ret, sb]
                                    ]
                                ],
                                [tailcall, "rt_w1d_strbuf_push_i64", sb, x, 1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_to_str",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_strbuf_err", sb]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208],
                    [tailcall, "rt_w1d_strbuf_err", sb]
                ],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_strbuf_to_str_slow", sb, n]],
                    ['if', ['==', n, 0], [ret, [data, "rt_d_empty"]]],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [totb, i64, ['and', ['+', n, 24], -8]], [nxt, i64, ['+', cur, totb]]],
                        [
                            'if',
                            ['or', ['u>', n, 65536], ['u>', nxt, ['hl-get']]],
                            [tailcall, "rt_w1d_strbuf_to_str_slow", sb, n]
                        ],
                        ['hp-set', nxt],
                        [store, i64, ['i64->ptr', nxt], -8, 0],
                        [store, i64, ['i64->ptr', cur], 0, ['or', [shl, totb, 8], 16]],
                        [store, i64, ['i64->ptr', cur], 8, n],
                        ['if', ['u>', n, 32], [tailcall, "rt_w1d_str_fill_long", cur, ['+', w, 19], n]],
                        [
                            'let',
                            [[dst, ptr, ['i64->ptr', ['+', cur, 16]]], [src, ptr, ['i64->ptr', ['+', w, 19]]]],
                            '__cpy16_n__'
                        ],
                        [ret, ['i64->val', ['or', cur, 2]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 11 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_b_strbuf_clear` .. `rt_w1d_bytes_find_byte_full` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_11() ->
    [
        [
            routine,
            "rt_b_strbuf_clear",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_strbuf_err", sb]],
                [
                    'if',
                    ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 208],
                    [tailcall, "rt_w1d_strbuf_err", sb]
                ],
                [
                    'let',
                    [[cap, i64, [load, i64, ['i64->ptr', w], 11]]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cap, 6]]]],
                    [tailcall, "rt_w1d_strbuf_alloc", cap, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_fbip_strbuf_clear",
            [[sb, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', sb]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_strbuf_err", sb]],
                [
                    'let',
                    [[p, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, p, -5], 248], 208], [tailcall, "rt_w1d_strbuf_err", sb]],
                    [
                        'let*',
                        [
                            [obj, i64, ['-', w, 5]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']],
                            [ab, i64, ['tc-load', 'arena-base']],
                            [mode, i64, ['tc-load', sandbox]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['and', ['u>=', obj, ab], ['u<', ['-', obj, ns], ['-', ne, ns]]],
                                [
                                    'and',
                                    ['==', ab, 0],
                                    ['==', ['tc-load', 'arena-depth'], 0],
                                    ['or', ['==', mode, 0], ['==', mode, 3]],
                                    ['u>=', obj, ['tc-load', 'old-start']],
                                    ['u<', obj, ['tc-load', 'old-bump']]
                                ]
                            ],
                            [progn, [store, i64, p, 3, 0], [ret, sb]]
                        ],
                        [tailcall, "rt_w1d_strbuf_clear_slow", sb]
                    ]
                ]
            ]
        ]
    ].

%% Part 12 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_w1d_bytes_find_byte_full`, `rt_w1d_bytes_skip_ws_full`, `rt_w1d_bytes_scan_atom_full` (3 routines).
% local
xa_air_rt_w1d_bytes_part_12() ->
    [
        [
            routine,
            "rt_w1d_bytes_find_byte_full",
            [[s, val], [start, val], [byte_v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]], [wb, i64, ['val->i64', byte_v]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['or', ['!=', ['and', wstart, 7], 0], ['!=', ['and', wb, 7], 0]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                [
                    'let',
                    [
                        [pos, i64, [sar, wstart, 3]],
                        [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]],
                        [target, i64, ['and', [sar, wb, 3], 255]]
                    ],
                    ['if', ['<', pos, 0], ['set!', pos, 0]],
                    ['if', ['>=', pos, slen], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['i64->val', -8]]]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['+', ['-', ws, 2], 16]]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [f, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                                    [start_pos, i64, pos],
                                    [lim, i64, slen]
                                ],
                                ['if', ['<=', f, 0], [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['i64->val', -8]]]],
                                [
                                    'if',
                                    ['and', ['<=', f, 1048576], ['<', ['+', start_pos, [shl, f, 6]], slen]],
                                    ['set!', lim, ['+', start_pos, [shl, f, 6]]]
                                ],
                                [
                                    while,
                                    ['<', pos, lim],
                                    [
                                        'if',
                                        ['==', [zext, i64, [load, i8, sp, pos]], target],
                                        [
                                            progn,
                                            ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', pos, start_pos], 6]]],
                                            [ret, ['fix-word', [shl, pos, 3]]]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [
                                    'if',
                                    ['<', lim, slen],
                                    ['call-void', "rt_w1d_sb_charge", ['+', f, 1]],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', slen, start_pos], 6]]]
                                ],
                                [ret, ['i64->val', -8]]
                            ]
                        ],
                        ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                        ['set!', pos, ['+', pos, 1]],
                        ['if', ['==', pos, slen], [ret, ['i64->val', -8]]],
                        ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                        ['set!', pos, ['+', pos, 1]],
                        ['if', ['<=', pos, ['-', slen, 16]], [tailcall, "rt_w1d_find_byte_words", sp, pos, slen, target]],
                        [
                            while,
                            ['<', pos, slen],
                            ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                            ['set!', pos, ['+', pos, 1]]
                        ],
                        [ret, ['i64->val', -8]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_bytes_skip_ws_full",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['and', wstart, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                    ['if', ['<', pos, 0], ['set!', pos, 0]],
                    [
                        'if',
                        ['>=', pos, slen],
                        [
                            progn,
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                            [ret, ['fix-word', [shl, slen, 3]]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [sp, ptr, ['i64->ptr', ['+', ['-', ws, 2], 16]]],
                            [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_ws"]]]],
                            [lim8, i64, ['-', slen, 7]],
                            [lim4, i64, ['-', slen, 3]]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [f, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                                    [start_pos, i64, pos],
                                    [lim, i64, slen]
                                ],
                                [
                                    'if',
                                    ['<=', f, 0],
                                    [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['fix-word', [shl, slen, 3]]]]
                                ],
                                [
                                    'if',
                                    ['and', ['<=', f, 1048576], ['<', ['+', start_pos, [shl, f, 6]], slen]],
                                    ['set!', lim, ['+', start_pos, [shl, f, 6]]]
                                ],
                                [
                                    while,
                                    ['<', pos, lim],
                                    [
                                        'let',
                                        [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                        [
                                            'if',
                                            ['==', [zext, i64, [load, i8, lut, c]], 0],
                                            [
                                                progn,
                                                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', pos, start_pos], 6]]],
                                                [ret, ['fix-word', [shl, pos, 3]]]
                                            ]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [
                                    'if',
                                    ['<', lim, slen],
                                    ['call-void', "rt_w1d_sb_charge", ['+', f, 1]],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', slen, start_pos], 6]]]
                                ],
                                [ret, ['fix-word', [shl, slen, 3]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, lut, [zext, i64, [load, i8, sp, pos]]]], 0],
                            [ret, ['fix-word', [shl, pos, 3]]]
                        ],
                        ['set!', pos, ['+', pos, 1]],
                        [
                            while,
                            [
                                'and',
                                ['<', pos, lim8],
                                ['==', [load, i64, ['i64->ptr', ['+', ['-', ws, 2], ['+', 16, pos]]], 0], 2314885530818453536]
                            ],
                            ['set!', pos, ['+', pos, 8]]
                        ],
                        '__lut4_eq__',
                        [
                            while,
                            ['<', pos, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                ['if', ['==', [zext, i64, [load, i8, lut, c]], 0], [ret, ['fix-word', [shl, pos, 3]]]]
                            ],
                            ['set!', pos, ['+', pos, 1]]
                        ],
                        [ret, ['fix-word', [shl, slen, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_bytes_scan_atom_full",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['and', wstart, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ['-', ws, 2]], 8]]],
                    ['if', ['<', pos, 0], ['set!', pos, 0]],
                    [
                        'if',
                        ['>=', pos, slen],
                        [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['fix-word', [shl, slen, 3]]]]
                    ],
                    [
                        'let',
                        [
                            [sp, ptr, ['i64->ptr', ['+', ['-', ws, 2], 16]]],
                            [lut, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lut_delim"]]]]
                        ],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [f, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                                    [start_pos, i64, pos],
                                    [lim, i64, slen]
                                ],
                                [
                                    'if',
                                    ['<=', f, 0],
                                    [progn, ['call-void', "rt_w1d_sb_charge", 1], [ret, ['fix-word', [shl, slen, 3]]]]
                                ],
                                [
                                    'if',
                                    ['and', ['<=', f, 1048576], ['<', ['+', start_pos, [shl, f, 6]], slen]],
                                    ['set!', lim, ['+', start_pos, [shl, f, 6]]]
                                ],
                                [
                                    while,
                                    ['<', pos, lim],
                                    [
                                        'let',
                                        [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                        [
                                            'if',
                                            ['!=', [zext, i64, [load, i8, lut, c]], 0],
                                            [
                                                progn,
                                                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', pos, start_pos], 6]]],
                                                [ret, ['fix-word', [shl, pos, 3]]]
                                            ]
                                        ]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ],
                                [
                                    'if',
                                    ['<', lim, slen],
                                    ['call-void', "rt_w1d_sb_charge", ['+', f, 1]],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', slen, start_pos], 6]]]
                                ],
                                [ret, ['fix-word', [shl, slen, 3]]]
                            ]
                        ],
                        [
                            'let',
                            [[lim4, i64, ['-', slen, 3]]],
                            [
                                while,
                                ['<', pos, lim4],
                                [
                                    'let',
                                    [[c0, i64, [zext, i64, [load, i8, sp, pos]]]],
                                    ['if', ['!=', [zext, i64, [load, i8, lut, c0]], 0], [ret, ['fix-word', [shl, pos, 3]]]]
                                ],
                                [
                                    'let',
                                    [[c1, i64, [zext, i64, [load, i8, sp, ['+', pos, 1]]]]],
                                    ['if', ['!=', [zext, i64, [load, i8, lut, c1]], 0], [ret, ['fix-word', [shl, ['+', pos, 1], 3]]]]
                                ],
                                [
                                    'let',
                                    [[c2, i64, [zext, i64, [load, i8, sp, ['+', pos, 2]]]]],
                                    ['if', ['!=', [zext, i64, [load, i8, lut, c2]], 0], [ret, ['fix-word', [shl, ['+', pos, 2], 3]]]]
                                ],
                                [
                                    'let',
                                    [[c3, i64, [zext, i64, [load, i8, sp, ['+', pos, 3]]]]],
                                    ['if', ['!=', [zext, i64, [load, i8, lut, c3]], 0], [ret, ['fix-word', [shl, ['+', pos, 3], 3]]]]
                                ],
                                ['set!', pos, ['+', pos, 4]]
                            ],
                            [
                                while,
                                ['<', pos, slen],
                                [
                                    'let',
                                    [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                    ['if', ['!=', [zext, i64, [load, i8, lut, c]], 0], [ret, ['fix-word', [shl, pos, 3]]]]
                                ],
                                ['set!', pos, ['+', pos, 1]]
                            ],
                            [ret, ['fix-word', [shl, slen, 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 13 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
%% `rt_b_bytes_write_file`, verbatim in template order.
% local
xa_air_rt_w1d_bytes_part_13() ->
    [
        [
            routine,
            "rt_b_bytes_write_file",
            [[data_v, val], [path, val], [mode, val]],
            '->',
            [val],
            ['call-void', "rt_sb_chk_cap", 4],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                [
                    'let',
                    [[wp, i64, ['val->i64', path]], [wd, i64, ['val->i64', data_v]], [wm, i64, ['val->i64', mode]]],
                    [
                        'if',
                        ['or', ['!=', ['and', wp, 7], 2], ['!=', ['and', wd, 7], 2]],
                        [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                    ],
                    ['if', ['!=', ['and', wm, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let*',
                        [
                            [plen, i64, [load, i64, ['i64->ptr', ['-', wp, 2]], 8]],
                            [pbuf, i64, ['+', ['-', wp, 2], 16]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, plen],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', pbuf], i]], 0],
                                [progn, ['call-void', "rt_err_nul"], [ret, [nil]]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [
                            'let*',
                            [
                                [m, i64, ['and', [sar, wm, 3], 4095]],
                                [oflags, i64, ['if', ['==', sb, 2], 526913, 524865]],
                                [fd, i64, [sys, openat, -100, pbuf, oflags, m]]
                            ],
                            ['if', ['<', fd, 0], [progn, ['call-void', "rt_err_io"], [ret, [nil]]]],
                            [
                                'let',
                                [[tc, i64, ['tc-load', base]]],
                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                                [
                                    'if',
                                    ['==', sb, 2],
                                    [
                                        'let*',
                                        [
                                            [st, ptr, [alloca, 48]],
                                            [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                                            [st_mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['<', src, 0], ['!=', ['and', st_mode, 61440], 32768]],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                                ['sys-void', close, fd],
                                                ['call-void', "rt_err_io"],
                                                [ret, [nil]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [dlen, i64, [load, i64, ['i64->ptr', ['-', wd, 2]], 8]],
                                        [dbuf, i64, ['+', ['-', wd, 2], 16]],
                                        [off, i64, 0]
                                    ],
                                    [
                                        while,
                                        ['<', off, dlen],
                                        [
                                            'let',
                                            [[rc, i64, [sys, write, fd, ['+', dbuf, off], ['-', dlen, off]]]],
                                            ['if', ['==', rc, -4], [continue]],
                                            [
                                                'if',
                                                ['<=', rc, 0],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                                    ['sys-void', close, fd],
                                                    ['call-void', "rt_err_io"],
                                                    [ret, [nil]]
                                                ]
                                            ],
                                            ['set!', off, ['+', off, rc]]
                                        ]
                                    ],
                                    ['sys-void', fchmod, fd, m],
                                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                    ['sys-void', close, fd],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Checked overlapping byte-buffer append. Geometric copies always use disjoint initialized ranges.
% local
xa_air_rt_w1d_bytes_backref() ->
    [
        [
            routine,
            "rt_w1d_strbuf_backref_commit",
            [[out, val], [dist, i64], [count, i64], [n, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [p, ptr, ['i64->ptr', ['val->i64', out]]],
                    [dst, ptr, ['ptr+', p, ['+', n, 19]]],
                    [src, ptr, ['ptr+', dst, ['-', 0, dist]]]
                ],
                [
                    'if',
                    ['==', dist, 1],
                    [memset, dst, [load, i8, src, 0], count],
                    [
                        'let',
                        [[made, i64, ['if', ['<', count, dist], count, dist]]],
                        [
                            'if',
                            ['>=', made, 16],
                            [memcpy, dst, src, made],
                            [
                                'if',
                                ['>=', made, 8],
                                [
                                    progn,
                                    [store, i64, dst, 0, [load, i64, src, 0]],
                                    [store, i64, dst, ['-', made, 8], [load, i64, src, ['-', made, 8]]]
                                ],
                                [
                                    'if',
                                    ['>=', made, 4],
                                    [
                                        progn,
                                        [store, i32, dst, 0, [load, i32, src, 0]],
                                        [store, i32, dst, ['-', made, 4], [load, i32, src, ['-', made, 4]]]
                                    ],
                                    [
                                        'if',
                                        ['>=', made, 2],
                                        [
                                            progn,
                                            [store, i16, dst, 0, [load, i16, src, 0]],
                                            [store, i8, dst, ['-', made, 1], [load, i8, src, ['-', made, 1]]]
                                        ],
                                        [store, i8, dst, 0, [load, i8, src, 0]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['<', made, count],
                            [
                                'let*',
                                [[left, i64, ['-', count, made]], [take, i64, ['if', ['<', left, made], left, made]]],
                                [memcpy, ['ptr+', dst, made], dst, take],
                                ['set!', made, ['+', made, take]]
                            ]
                        ]
                    ]
                ],
                [store, i64, p, 3, ['+', n, count]],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_push_backref",
            [[sb, val], [distance, val], [length, val], [unique, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', sb]], [d, i64, ['val->i64', distance]], [k, i64, ['val->i64', length]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_strbuf_err", sb]],
                [
                    'let',
                    [[p, ptr, ['i64->ptr', w]]],
                    ['if', ['!=', ['and', [load, i64, p, -5], 248], 208], [tailcall, "rt_w1d_strbuf_err", sb]],
                    [
                        'let',
                        [[dist, i64, [sar, d, 3]], [count, i64, [sar, k, 3]], [n, i64, [load, i64, p, 3]]],
                        [
                            'if',
                            ['or', ['!=', ['and', ['or', d, k], 7], 0], ['<=', dist, 0], ['u>', dist, n], ['<', count, 0]],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        ['if', ['==', count, 0], [ret, sb]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', unique, 0],
                                ['!=', ['tc-load', sandbox], 2],
                                ['u<=', ['+', n, count], [load, i64, p, 11]],
                                ['!=', [call, "rt_w1d_strbuf_writable", sb], 0]
                            ],
                            [tailcall, "rt_w1d_strbuf_backref_commit", sb, dist, count, n]
                        ],
                        [
                            'let-mv',
                            [[out, val], [used, i64]],
                            [call, "rt_w1d_strbuf_reserve", sb, count, unique],
                            [tailcall, "rt_w1d_strbuf_backref_commit", out, dist, count, used]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_strbuf_push_backref",
            [[sb, val], [distance, val], [length, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_strbuf_push_backref", sb, distance, length, 0]
        ],
        [
            routine,
            "rt_w1d_strbuf_backref_short",
            [[p, ptr], [dist, i64], [count, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[dst, ptr, ['ptr+', p, ['+', n, 19]]], [src, ptr, ['ptr+', dst, ['-', 0, dist]]]],
                [
                    'if',
                    ['and', ['>=', dist, 8], ['>=', count, 8]],
                    [
                        progn,
                        [store, i64, dst, 0, [load, i64, src, 0]],
                        [store, i64, dst, ['-', count, 8], [load, i64, src, ['-', count, 8]]]
                    ],
                    [
                        progn,
                        [store, i32, dst, 0, [load, i32, src, 0]],
                        [store, i32, dst, ['-', count, 4], [load, i32, src, ['-', count, 4]]]
                    ]
                ],
                [store, i64, p, 3, ['+', n, count]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_w1d_strbuf_backref_wide",
            [[p, ptr], [dist, i64], [count, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[dst, ptr, ['ptr+', p, ['+', n, 19]]], [src, ptr, ['ptr+', dst, ['-', 0, dist]]]],
                [store, i64, dst, 0, [load, i64, src, 0]],
                [store, i64, dst, 8, [load, i64, src, 8]],
                [
                    'if',
                    ['>', count, 16],
                    [progn, [store, i64, dst, 16, [load, i64, src, 16]], [store, i64, dst, 24, [load, i64, src, 24]]]
                ],
                [store, i64, p, 3, ['+', n, count]],
                [ret]
            ]
        ],
        [
            routine,
            "rt_fbip_strbuf_push_backref",
            [[sb, val], [distance, val], [length, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', sb]],
                    [d, i64, ['val->i64', distance]],
                    [k, i64, ['val->i64', length]],
                    [dist, i64, [sar, d, 3]],
                    [count, i64, [sar, k, 3]],
                    [obj, i64, ['-', w, 5]]
                ],
                [
                    'if',
                    [
                        'and',
                        ['u<=', ['-', count, 4], 28],
                        ['>=', dist, 4],
                        ['==', ['and', w, 7], 5],
                        ['==', ['and', ['or', d, k], 7], 0],
                        ['!=', ['tc-load', sandbox], 2],
                        [
                            'or',
                            [
                                'and',
                                ['u>=', obj, ['tc-load', 'nursery-start']],
                                ['u>=', obj, ['tc-load', 'arena-base']],
                                ['u<', obj, ['tc-load', 'nursery-end']]
                            ],
                            [
                                'and',
                                ['==', ['tc-load', 'arena-base'], 0],
                                ['==', ['tc-load', 'arena-depth'], 0],
                                ['or', ['==', ['tc-load', sandbox], 0], ['==', ['tc-load', sandbox], 3]],
                                ['u>=', obj, ['tc-load', 'old-start']],
                                ['u<', obj, ['tc-load', 'old-bump']]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', w]]],
                        [
                            'if',
                            ['==', ['and', [load, i64, p, -5], 248], 208],
                            [
                                'let*',
                                [
                                    [n, i64, [load, i64, p, 3]],
                                    [cap, i64, [load, i64, p, 11]],
                                    [wide, i64, ['if', ['<=', count, 16], 16, 32]]
                                ],
                                [
                                    'if',
                                    ['u<=', dist, n],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['and', ['>=', dist, 16], ['u<=', ['+', n, wide], cap]],
                                            [progn, ['call-void', "rt_w1d_strbuf_backref_wide", p, dist, count, n], [ret, sb]]
                                        ],
                                        [
                                            'if',
                                            ['and', ['<=', count, 16], ['or', ['>=', dist, 8], ['<=', count, 8]], ['u<=', ['+', n, count], cap]],
                                            [progn, ['call-void', "rt_w1d_strbuf_backref_short", p, dist, count, n], [ret, sb]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_strbuf_push_backref", sb, distance, length, 1]
            ]
        ]
    ].

%% Slicing-by-8 Castagnoli CRC32C and bulk bytes <-> packed typed-vector routines.
% local
xa_air_rt_w1d_bytes_crc_pvec() ->
    xa_air_rt_w1d_concat(
        [
            [
                [
                    routine,
                    "rt_b_bytes_crc32c",
                    [[src, val], [start_v, val], [len_v, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let*',
                        [
                            [ws, i64, ['val->i64', src]],
                            [w0, i64, ['val->i64', start_v]],
                            [w1, i64, ['val->i64', len_v]],
                            [tg, i64, ['and', ws, 7]],
                            [slen, i64, 0],
                            [base, i64, 0]
                        ],
                        [
                            'if',
                            ['==', tg, 2],
                            [progn, ['set!', slen, [load, i64, ['i64->ptr', ws], 6]], ['set!', base, ['+', ws, 14]]],
                            [
                                'if',
                                ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 248]],
                                [progn, ['set!', slen, [load, i64, ['i64->ptr', ws], 3]], ['set!', base, ['+', ws, 11]]],
                                [tailcall, "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        ['if', ['or', ['!=', ['and', w0, 7], 0], ['!=', ['and', w1, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[st, i64, [sar, w0, 3]], [n, i64, [sar, w1, 3]]],
                            [
                                'if',
                                ['or', ['<', st, 0], ['<', n, 0], ['>', st, slen], ['>', n, ['-', slen, st]]],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, n, 6]]]],
                            [
                                'let',
                                [[c, i64, [call, "rt_crc32c_raw", 0, ['+', base, st], n]]],
                                [ret, ['fix-word', [shl, ['and', c, 4294967295], 3]]]
                            ]
                        ]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_bytes_to_pvec",
                    [[src, val], [boff_v, val], [cnt_v, val], [subtag, i64], [shift, i64], [maxc, i64]],
                    '->',
                    [val],
                    [
                        'let*',
                        [
                            [ws0, i64, ['val->i64', src]],
                            [w0, i64, ['val->i64', boff_v]],
                            [w1, i64, ['val->i64', cnt_v]],
                            [tg, i64, ['and', ws0, 7]],
                            [slen, i64, 0],
                            [poff, i64, 14]
                        ],
                        [
                            'if',
                            ['==', tg, 2],
                            ['set!', slen, [load, i64, ['i64->ptr', ws0], 6]],
                            [
                                'if',
                                ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ws0], -5], 248], 248]],
                                [progn, ['set!', slen, [load, i64, ['i64->ptr', ws0], 3]], ['set!', poff, 11]],
                                [tailcall, "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        ['if', ['or', ['!=', ['and', w0, 7], 0], ['!=', ['and', w1, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[boff, i64, [sar, w0, 3]], [cnt, i64, [sar, w1, 3]]],
                            ['if', ['or', ['<', boff, 0], ['<', cnt, 0], ['u>', cnt, maxc]], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[nbytes, i64, [shl, cnt, shift]]],
                                ['if', ['or', ['>', boff, slen], ['>', nbytes, ['-', slen, boff]]], [tailcall, "rt_prim_oob_val"]],
                                [
                                    'if',
                                    ['==', ['tc-load', sandbox], 2],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, nbytes, 6]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [totb, i64, ['and', ['+', ['+', 16, nbytes], 7], -8]],
                                        [p, i64, [call, "rt_alloc", totb]],
                                        [pp, ptr, ['i64->ptr', p]]
                                    ],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], subtag]],
                                    [store, i64, pp, 8, cnt],
                                    [
                                        'if',
                                        ['>', nbytes, 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0],
                                            [
                                                'let',
                                                [[ws1, i64, ['val->i64', src]]],
                                                [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', ['+', ws1, poff], boff]], nbytes]
                                            ]
                                        ]
                                    ],
                                    [ret, ['i64->val', ['or', p, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    routine,
                    '__nm__',
                    [[src, val], [boff_v, val], [cnt_v, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [tailcall, "rt_w1d_bytes_to_pvec", src, boff_v, cnt_v, '__sub__', '__sh__', '__max__']
                ],
                ['__nm__', '__sub__', '__sh__', '__max__'],
                [
                    ["rt_b_bytes_to_i64_vec", 136, 3, 8388608],
                    ["rt_b_bytes_to_f64_vec", 56, 3, 8388608],
                    ["rt_b_bytes_to_i32_vec", 184, 2, 16777216],
                    ["rt_b_bytes_to_f32_vec", 88, 2, 16777216]
                ],
                nil
            ),
            [
                [
                    routine,
                    "rt_b_bytes_from_tvec",
                    [[v, val], [start_v, val], [cnt_v, val]],
                    '->',
                    [val],
                    [
                        'let*',
                        [[wv0, i64, ['val->i64', v]], [w0, i64, ['val->i64', start_v]], [w1, i64, ['val->i64', cnt_v]]],
                        ['if', ['!=', ['and', wv0, 7], 5], [tailcall, "rt_w1d_err_len_type_val", v]],
                        [
                            'let*',
                            [[sub, i64, ['and', [load, i64, ['i64->ptr', wv0], -5], 248]], [sh, i64, -1]],
                            ['if', ['or', ['==', sub, 56], ['==', sub, 136]], ['set!', sh, 3]],
                            ['if', ['or', ['==', sub, 88], ['==', sub, 184]], ['set!', sh, 2]],
                            ['if', ['==', sub, 248], ['set!', sh, 0]],
                            ['if', ['<', sh, 0], [tailcall, "rt_w1d_err_len_type_val", v]],
                            ['if', ['or', ['!=', ['and', w0, 7], 0], ['!=', ['and', w1, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                            [
                                'let',
                                [[st, i64, [sar, w0, 3]], [cnt, i64, [sar, w1, 3]], [vlen, i64, [load, i64, ['i64->ptr', wv0], 3]]],
                                [
                                    'if',
                                    ['or', ['<', st, 0], ['<', cnt, 0], ['>', st, vlen], ['>', cnt, ['-', vlen, st]]],
                                    [tailcall, "rt_prim_oob_val"]
                                ],
                                [
                                    'let',
                                    [[nbytes, i64, [shl, cnt, sh]]],
                                    ['if', ['u>', nbytes, 67108864], [tailcall, "rt_prim_oob_val"]],
                                    [
                                        'if',
                                        ['==', ['tc-load', sandbox], 2],
                                        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, nbytes, 6]]]
                                    ],
                                    [
                                        'let',
                                        [[out, val, [call, "rt_str_alloc_any", nbytes]]],
                                        [
                                            'if',
                                            ['>', nbytes, 0],
                                            [
                                                'let',
                                                [[wv1, i64, ['val->i64', v]], [wo, i64, ['val->i64', out]]],
                                                [memcpy, ['i64->ptr', ['+', wo, 14]], ['i64->ptr', ['+', ['+', wv1, 11], [shl, st, sh]]], nbytes]
                                            ]
                                        ],
                                        [ret, out]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ).

%% Fused AVX2 affine-scaled multiplication `a * (1 + alpha * b)`.
% local
xa_air_rt_w1d_pvec_fma() ->
    [
        [
            routine,
            "rt_b_f64_vec_mul_add1",
            [[a, val], [b, val], [alpha_v, val]],
            '->',
            [val],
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
                    'let*',
                    [
                        [alpha, f64, [call, "rt_w1d_val_to_f64", alpha_v]],
                        [na, i64, [load, i64, ['i64->ptr', ['val->i64', a]], 3]],
                        [nb, i64, [load, i64, ['i64->ptr', ['val->i64', b]], 3]]
                    ],
                    ['if', ['!=', na, nb], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, na, 5]]]],
                    [
                        'let*',
                        [
                            [totb, i64, ['+', 16, [shl, na, 3]]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]],
                            [pa, ptr, ['i64->ptr', ['+', ['val->i64', a], 11]]],
                            [pb, ptr, ['i64->ptr', ['+', ['val->i64', b], 11]]],
                            [pd, ptr, ['i64->ptr', ['+', p, 16]]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, pp, 8, na],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                                    [
                                        progn,
                                        ['call-void', "rt_w1x_f64_mul_add1_avx", pa, pb, pd, na, alpha, 1.0],
                                        [ret, ['i64->val', ['or', p, 5]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['<', i, na],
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
                        ],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_f64_vec_scatter_add2",
            [[idx, val], [va, val], [vb, val], [lo_v, val], [hi_v, val], [nb_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wi, i64, ['val->i64', idx]],
                    [wa, i64, ['val->i64', va]],
                    [wb, i64, ['val->i64', vb]],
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
                    ['or', ['!=', ['and', wa, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wb, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 56]],
                    [tailcall, "rt_w1d_err_not_f64v_val", wb]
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
                        [na, i64, [load, i64, ['i64->ptr', wa], 3]],
                        [nbv, i64, [load, i64, ['i64->ptr', wb], 3]],
                        [lo, i64, [sar, wlo, 3]],
                        [hi, i64, [sar, whi, 3]],
                        [nb, i64, [sar, wnb, 3]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', lo, 0],
                            ['<', hi, lo],
                            ['>', hi, ni],
                            ['>', hi, na],
                            ['>', hi, nbv],
                            ['<', nb, 0],
                            ['>', nb, 1048576]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', ['+', 1, [shr, ['-', hi, lo], 5]], [shr, nb, 2]]]
                    ],
                    [
                        'let*',
                        [[totb, i64, ['+', 16, [shl, nb, 3]]], [pa, i64, [call, "rt_alloc", totb]]],
                        [store, i64, ['i64->ptr', pa], 0, ['or', [shl, totb, 8], 56]],
                        [store, i64, ['i64->ptr', pa], 8, nb],
                        ['if', ['>', nb, 0], [memset, ['i64->ptr', ['+', pa, 16]], [trunc, i8, 0], [shl, nb, 3]]],
                        [
                            'let*',
                            [[da_v, val, ['i64->val', ['or', pa, 5]]], [pb, i64, [call, "rt_alloc", totb]]],
                            [store, i64, ['i64->ptr', pb], 0, ['or', [shl, totb, 8], 56]],
                            [store, i64, ['i64->ptr', pb], 8, nb],
                            ['if', ['>', nb, 0], [memset, ['i64->ptr', ['+', pb, 16]], [trunc, i8, 0], [shl, nb, 3]]],
                            [
                                'let*',
                                [
                                    [db_v, val, ['i64->val', ['or', pb, 5]]],
                                    [ip, ptr, ['i64->ptr', ['+', ['val->i64', idx], 11]]],
                                    [vap, ptr, ['i64->ptr', ['+', ['val->i64', va], 11]]],
                                    [vbp, ptr, ['i64->ptr', ['+', ['val->i64', vb], 11]]],
                                    [dap, ptr, ['i64->ptr', ['+', ['val->i64', da_v], 11]]],
                                    [dbp, ptr, ['i64->ptr', ['+', ['val->i64', db_v], 11]]],
                                    [i, i64, lo]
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
                                            [
                                                progn,
                                                [storex, f64, dap, g, 8, 0, [fadd, [loadx, f64, dap, g, 8, 0], [loadx, f64, vap, i, 8, 0]]],
                                                [storex, f64, dbp, g, 8, 0, [fadd, [loadx, f64, dbp, g, 8, 0], [loadx, f64, vbp, i, 8, 0]]]
                                            ]
                                        ],
                                        ['set!', i, ['+', i, 1]]
                                    ]
                                ],
                                [ret, [call, "rt_b_cons", da_v, db_v]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Branchless SelectionVector i32 range filter & indexed f64 dot product (pure, portable).
% local
xa_air_rt_w1d_pvec_sel2() ->
    [
        [
            routine,
            "rt_b_i32_vec_filter_sel",
            [[v, val], [sel, val], [mn_v, val], [mx_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wv, i64, ['val->i64', v]],
                    [ws, i64, ['val->i64', sel]],
                    [wmn, i64, ['val->i64', mn_v]],
                    [wmx, i64, ['val->i64', mx_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wv]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", ws]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wmn, 7], 0], ['!=', ['and', wmx, 7], 0]],
                    [tailcall, "rt_w1d_err_not_num_val"]
                ],
                [
                    'let',
                    [
                        [vn, i64, [load, i64, ['i64->ptr', wv], 3]],
                        [sn, i64, [load, i64, ['i64->ptr', ws], 3]],
                        [mn, i64, [sar, wmn, 3]],
                        [mx, i64, [sar, wmx, 3]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, sn, 5]]]],
                    [
                        'if',
                        ['or', ['==', sn, 0], ['>', mn, mx]],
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
                            ['<=', sn, 4096],
                            [
                                'let*',
                                [
                                    [sbuf, ptr, [alloca, 16388]],
                                    [sbuf_i, i64, ['ptr->i64', sbuf]],
                                    [vp, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]],
                                    [sp, ptr, ['i64->ptr', ['+', ['val->i64', sel], 11]]],
                                    [j, i64, 0],
                                    [k, i64, 0]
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
                                            [[x, i64, [sext, i64, [loadx, i32, vp, r, 4, 0]]]],
                                            [storex, i32, sbuf, k, 4, 0, [trunc, i32, r]],
                                            ['set!', k, ['+', k, [select, ['u<=', ['-', x, mn], span], 1, 0]]],
                                            ['set!', j, ['+', j, 1]]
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
                                            'set!',
                                            k_tot,
                                            ['+', k_tot, [select, ['u<=', ['-', [sext, i64, [loadx, i32, vp0, r, 4, 0]], mn], span], 1, 0]]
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
                                            [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]], [x, i64, [sext, i64, [loadx, i32, vp, r, 4, 0]]]],
                                            [storex, i32, dp, k, 4, 0, [trunc, i32, r]],
                                            ['set!', k, ['+', k, [select, ['u<=', ['-', x, mn], span], 1, 0]]],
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
        ],
        [
            routine,
            "rt_b_f64_vec_dot_sel",
            [[a, val], [b, val], [sel, val]],
            '->',
            [val],
            [
                'let',
                [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [ws, i64, ['val->i64', sel]]],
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
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", ws]
                ],
                [
                    'let',
                    [
                        [na, i64, [load, i64, ['i64->ptr', wa], 3]],
                        [nb, i64, [load, i64, ['i64->ptr', wb], 3]],
                        [sn, i64, [load, i64, ['i64->ptr', ws], 3]]
                    ],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, sn, 5]]]],
                    [
                        'let',
                        [
                            [ap, ptr, ['i64->ptr', ['+', wa, 11]]],
                            [bp, ptr, ['i64->ptr', ['+', wb, 11]]],
                            [sp, ptr, ['i64->ptr', ['+', ws, 11]]],
                            [lim, i64, [select, ['<', na, nb], na, nb]],
                            [j, i64, 0],
                            [acc, f64, 0.0]
                        ],
                        [
                            while,
                            ['<', j, sn],
                            [
                                'let',
                                [[r, i64, [sext, i64, [loadx, i32, sp, j, 4, 0]]]],
                                ['if', ['u>=', r, lim], [tailcall, "rt_prim_oob_val"]],
                                ['set!', acc, [fadd, acc, [fmul, [loadx, f64, ap, r, 8, 0], [loadx, f64, bp, r, 8, 0]]]],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ],
                        [ret, [call, "rt_f64_box", acc]]
                    ]
                ]
            ]
        ]
    ].

%% Composable packed-bitmask filter & masked dot-product kernels (1 bit/row, AVX2-accelerated, pure, portable).
% local
xa_air_rt_w1d_pvec_mask() ->
    [
        [
            routine,
            "rt_b_i32_vec_mask_range",
            [[v, val], [lo_v, val], [hi_v, val], [mn_v, val], [mx_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wv, i64, ['val->i64', v]],
                    [wlo, i64, ['val->i64', lo_v]],
                    [whi, i64, ['val->i64', hi_v]],
                    [wmn, i64, ['val->i64', mn_v]],
                    [wmx, i64, ['val->i64', mx_v]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 184]],
                    [tailcall, "rt_w1d_err_not_i32v_val", wv]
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
                        'let*',
                        [[cnt, i64, ['-', hi, lo]], [nb, i64, [shr, ['+', cnt, 7], 3]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 5]]]],
                        [
                            'let*',
                            [
                                [totb, i64, ['and', ['+', ['+', 16, nb], 7], -8]],
                                [p, i64, [call, "rt_alloc", totb]],
                                [pp, ptr, ['i64->ptr', p]]
                            ],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                            [store, i64, pp, 8, nb],
                            ['if', ['>', nb, 0], [store, i64, ['i64->ptr', ['+', p, ['-', totb, 8]]], 0, 0]],
                            [
                                'if',
                                ['or', ['==', cnt, 0], ['>', mn, mx]],
                                [
                                    progn,
                                    ['if', ['>', nb, 0], [memset, ['i64->ptr', ['+', p, 16]], [trunc, i8, 0], nb]],
                                    [ret, ['i64->val', ['or', p, 5]]]
                                ]
                            ],
                            [
                                'let',
                                [[vp, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]], [dp, ptr, ['i64->ptr', ['+', p, 16]]]],
                                [
                                    impl,
                                    [
                                        'x86-64',
                                        [
                                            'if',
                                            ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                                            [
                                                progn,
                                                ['call-void', "rt_w1x_i32_mask_range_avx", vp, dp, lo, hi, mn, mx],
                                                [ret, ['i64->val', ['or', p, 5]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[span, i64, ['-', mx, mn]], [bi, i64, 0], [off, i64, 0]],
                                    [
                                        while,
                                        ['<', off, cnt],
                                        [
                                            'let',
                                            [[b, i64, 0], [bit, i64, 0], [lim, i64, [select, ['<', ['+', off, 8], cnt], ['+', off, 8], cnt]]],
                                            [
                                                while,
                                                ['<', ['+', off, bit], lim],
                                                [
                                                    'if',
                                                    ['u<=', ['-', [sext, i64, [loadx, i32, vp, ['+', lo, ['+', off, bit]], 4, 0]], mn], span],
                                                    ['set!', b, ['or', b, [shl, 1, bit]]]
                                                ],
                                                ['set!', bit, ['+', bit, 1]]
                                            ],
                                            [storex, i8, dp, bi, 1, 0, [trunc, i8, b]],
                                            ['set!', bi, ['+', bi, 1]],
                                            ['set!', off, ['+', off, 8]]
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
    ].

%% 64-bit word ctz f64 mask helpers (range & lt) and public f64-vec-mask-filter dispatcher.
% local
xa_air_rt_w1d_pvec_mask_f64() ->
    (xa_air_rt_sub_rows(
    [
        routine,
        '__nm__',
        '__params__',
        '->',
        nil,
        [attrs, noguard],
        [
            impl,
            [
                'x86-64',
                ['if', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0], '__avx__']
            ]
        ],
        [
            'let',
            [[bi, i64, 0], [nb8, i64, ['and', nb, -8]]],
            [
                while,
                ['<', bi, nb8],
                [
                    'let',
                    [[mw, i64, [load, i64, ['i64->ptr', ['+', ['ptr->i64', mp], bi]], 0]]],
                    [
                        'if',
                        ['==', mw, 0],
                        [store, i64, ['i64->ptr', ['+', ['ptr->i64', dp], bi]], 0, 0],
                        [
                            'let',
                            [[base, i64, ['+', lo, [shl, bi, 3]]], [ow, i64, 0]],
                            [
                                while,
                                ['!=', mw, 0],
                                [
                                    'let*',
                                    [[tz, i64, [ctz, mw]], [idx, i64, ['+', base, tz]]],
                                    ['if', ['u>=', idx, vn], [tailcall, "rt_prim_oob"]],
                                    '__w_step__',
                                    ['set!', mw, ['and', mw, ['-', mw, 1]]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', ['+', ['ptr->i64', dp], bi]], 0, ow]
                        ]
                    ]
                ],
                ['set!', bi, ['+', bi, 8]]
            ],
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
                            '__b_step__',
                            ['set!', mb, ['and', mb, ['-', mb, 1]]]
                        ]
                    ],
                    [storex, i8, dp, bi, 1, 0, [trunc, i8, ob]]
                ],
                ['set!', bi, ['+', bi, 1]]
            ]
        ]
    ],
    ['__nm__', '__params__', '__avx__', '__w_step__', '__b_step__'],
    [
        [
            "rt_w1d_f64_mask_range",
            [[vp, ptr], [mp, ptr], [dp, ptr], [lo, i64], [vn, i64], [nb, i64], [mn, f64], [mx, f64]],
            [tailcall, "rt_w1x_f64_mask_range_avx", vp, mp, dp, lo, vn, nb, mn, mx],
            [
                'let*',
                [
                    [x, f64, [loadx, f64, vp, idx, 8, 0]],
                    [ok, i64, ['and', [select, ['f>=', x, mn], 1, 0], [select, ['f<=', x, mx], 1, 0]]]
                ],
                ['set!', ow, ['or', ow, [shl, ok, tz]]]
            ],
            [
                'let',
                [[x, f64, [loadx, f64, vp, idx, 8, 0]]],
                [
                    'set!',
                    ob,
                    ['or', ob, [shl, ['and', [select, ['f>=', x, mn], 1, 0], [select, ['f<=', x, mx], 1, 0]], tz]]
                ]
            ]
        ],
        [
            "rt_w1d_f64_mask_lt",
            [[vp, ptr], [mp, ptr], [dp, ptr], [lo, i64], [vn, i64], [nb, i64], [mx, f64]],
            [tailcall, "rt_w1x_f64_mask_lt_avx", vp, mp, dp, lo, vn, nb, mx],
            [
                'let',
                [[ok, i64, [select, ['f<', [loadx, f64, vp, idx, 8, 0], mx], 1, 0]]],
                ['set!', ow, ['or', ow, [shl, ok, tz]]]
            ],
            ['set!', ob, ['or', ob, [shl, [select, ['f<', [loadx, f64, vp, idx, 8, 0], mx], 1, 0], tz]]]
        ]
    ],
    nil
) ++ [
    [
        routine,
        "rt_b_f64_vec_mask_filter",
        [[v, val], [mask, val], [lo_v, val], [op_v, val], [mn_v, val], [mx_v, val]],
        '->',
        [val],
        [
            'let',
            [
                [wv, i64, ['val->i64', v]],
                [wm, i64, ['val->i64', mask]],
                [wlo, i64, ['val->i64', lo_v]],
                [wop, i64, ['val->i64', op_v]]
            ],
            [
                'if',
                ['or', ['!=', ['and', wv, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wv], -5], 248], 56]],
                [tailcall, "rt_w1d_err_not_f64v_val", wv]
            ],
            [
                'if',
                ['or', ['!=', ['and', wm, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wm], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", wm]
            ],
            [
                'if',
                ['or', ['!=', ['and', wlo, 7], 0], ['!=', ['and', wop, 7], 0]],
                [tailcall, "rt_w1d_err_not_num_val"]
            ],
            [
                'let*',
                [
                    [mn, f64, [call, "rt_w1d_val_to_f64", mn_v]],
                    [mx, f64, [call, "rt_w1d_val_to_f64", mx_v]],
                    [vn, i64, [load, i64, ['i64->ptr', ['val->i64', v]], 3]],
                    [nb, i64, [load, i64, ['i64->ptr', ['val->i64', mask]], 3]],
                    [lo, i64, [sar, wlo, 3]],
                    [op, i64, [sar, wop, 3]]
                ],
                [
                    'if',
                    ['or', ['<', lo, 0], ['>', lo, vn], ['<', op, 0], ['>', op, 2]],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, nb]]],
                [
                    'let*',
                    [
                        [totb, i64, ['and', ['+', ['+', 16, nb], 7], -8]],
                        [p, i64, [call, "rt_alloc", totb]],
                        [pp, ptr, ['i64->ptr', p]],
                        [vp, ptr, ['i64->ptr', ['+', ['val->i64', v], 11]]],
                        [mp, ptr, ['i64->ptr', ['+', ['val->i64', mask], 11]]],
                        [dp, ptr, ['i64->ptr', ['+', p, 16]]]
                    ],
                    [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                    [store, i64, pp, 8, nb],
                    ['if', ['>', nb, 0], [memset, dp, [trunc, i8, 0], ['-', totb, 16]]],
                    [
                        'if',
                        ['==', op, 0],
                        ['call-void', "rt_w1d_f64_mask_range", vp, mp, dp, lo, vn, nb, mn, mx],
                        [
                            'if',
                            ['==', op, 1],
                            ['call-void', "rt_w1d_f64_mask_lt", vp, mp, dp, lo, vn, nb, mx],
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
                                                ['if', ['u>=', idx, vn], [tailcall, "rt_prim_oob_val"]],
                                                ['set!', ob, ['or', ob, [shl, [select, ['f>', [loadx, f64, vp, idx, 8, 0], mn], 1, 0], tz]]],
                                                ['set!', mb, ['and', mb, ['-', mb, 1]]]
                                            ]
                                        ],
                                        [storex, i8, dp, bi, 1, 0, [trunc, i8, ob]]
                                    ],
                                    ['set!', bi, ['+', bi, 1]]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ]
        ]
    ]
]).

%% Packed-bitmask masked dot product skipping 64-row zero qwords in O(1) (pure, portable).
% local
xa_air_rt_w1d_pvec_mask_dot() ->
    [
        [
            routine,
            "rt_b_f64_vec_mask_dot",
            [[a, val], [b, val], [mask, val], [lo_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [wa, i64, ['val->i64', a]],
                    [wb, i64, ['val->i64', b]],
                    [wm, i64, ['val->i64', mask]],
                    [wlo, i64, ['val->i64', lo_v]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wa, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wa], -5], 248], 56],
                        ['!=', ['and', wb, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', wb], -5], 248], 56]
                    ],
                    [tailcall, "rt_w1d_err_not_f64v_val", wa]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wm, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wm], -5], 248], 248]],
                    [tailcall, "rt_w1d_err_not_u8v_val", wm]
                ],
                ['if', ['!=', ['and', wlo, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'let',
                    [
                        [na, i64, [load, i64, ['i64->ptr', wa], 3]],
                        [nb_v, i64, [load, i64, ['i64->ptr', wb], 3]],
                        [nb, i64, [load, i64, ['i64->ptr', wm], 3]],
                        [lo, i64, [sar, wlo, 3]]
                    ],
                    ['if', ['<', lo, 0], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, nb]]],
                    [
                        'let',
                        [
                            [ap, ptr, ['i64->ptr', ['+', wa, 11]]],
                            [bp, ptr, ['i64->ptr', ['+', wb, 11]]],
                            [mp, ptr, ['i64->ptr', ['+', wm, 11]]],
                            [lim, i64, [select, ['<', na, nb_v], na, nb_v]],
                            [nb8, i64, ['and', nb, -8]],
                            [bi, i64, 0],
                            [acc, f64, 0.0]
                        ],
                        [
                            while,
                            ['<', bi, nb8],
                            [
                                'let',
                                [[mw, i64, [load, i64, ['i64->ptr', ['+', ['ptr->i64', mp], bi]], 0]]],
                                [
                                    'if',
                                    ['!=', mw, 0],
                                    [
                                        'let',
                                        [[base, i64, ['+', lo, [shl, bi, 3]]]],
                                        [
                                            while,
                                            ['!=', mw, 0],
                                            [
                                                'let*',
                                                [[tz, i64, [ctz, mw]], [idx, i64, ['+', base, tz]]],
                                                ['if', ['u>=', idx, lim], [tailcall, "rt_prim_oob_val"]],
                                                ['set!', acc, [fadd, acc, [fmul, [loadx, f64, ap, idx, 8, 0], [loadx, f64, bp, idx, 8, 0]]]],
                                                ['set!', mw, ['and', mw, ['-', mw, 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', bi, ['+', bi, 8]]
                        ],
                        [
                            while,
                            ['<', bi, nb],
                            [
                                'let',
                                [[mb, i64, [zext, i64, [loadx, i8, mp, bi, 1, 0]]]],
                                [
                                    'if',
                                    ['!=', mb, 0],
                                    [
                                        'let',
                                        [[base, i64, ['+', lo, [shl, bi, 3]]]],
                                        [
                                            while,
                                            ['!=', mb, 0],
                                            [
                                                'let*',
                                                [[tz, i64, [ctz, mb]], [idx, i64, ['+', base, tz]]],
                                                ['if', ['u>=', idx, lim], [tailcall, "rt_prim_oob_val"]],
                                                ['set!', acc, [fadd, acc, [fmul, [loadx, f64, ap, idx, 8, 0], [loadx, f64, bp, idx, 8, 0]]]],
                                                ['set!', mb, ['and', mb, ['-', mb, 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', bi, ['+', bi, 1]]
                        ],
                        [ret, [call, "rt_f64_box", acc]]
                    ]
                ]
            ]
        ]
    ].

%% Float loads and ASCII case mapping: little-endian f64 and f32 (widened) and big-endian f64 string loads boxed
%% by the runtime, and SWAR ASCII upper/lower casing that returns the input itself when no byte changes.
% local
xa_air_rt_w1d_bytes_word2() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_bytes_at_rows(
                [
                    [
                        routine,
                        "rt_b_bytes_f64_at",
                        8,
                        [tailcall, "rt_f64_box", [load, f64, ['i64->ptr', ['+', ws, o]], 14]]
                    ],
                    [
                        routine,
                        "rt_b_bytes_f32_at",
                        4,
                        [tailcall, "rt_f64_box", ['f32->f64', [load, f32, ['i64->ptr', ['+', ws, o]], 14]]]
                    ],
                    [
                        routine,
                        "rt_b_bytes_f64be_at",
                        8,
                        [tailcall, "rt_f64_box", ['bits->f64', [bswap64, [load, i64, ['i64->ptr', ['+', ws, o]], 14]]]]
                    ]
                ]
            ),
            [
                [
                    routine,
                    "rt_w1d_ascii_case",
                    [[s, val], [first, i64], [ca, i64], [cz, i64]],
                    '->',
                    [val],
                    [
                        'let',
                        [[slen, i64, [load, i64, ['i64->ptr', ['val->i64', s]], 6]]],
                        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_sb_charge", ['+', 1, [shr, slen, 6]]]],
                        [
                            'let',
                            [
                                [sp, ptr, ['i64->ptr', ['+', ['val->i64', s], 14]]],
                                [m7, i64, 9187201950435737471],
                                [m80, i64, -9187201950435737472],
                                [i, i64, 0],
                                [hit, i64, 0]
                            ],
                            [
                                while,
                                ['<=', ['+', i, 8], slen],
                                [
                                    'let*',
                                    [[w, i64, [load, i64, sp, i]], [lo, i64, ['and', w, m7]]],
                                    [
                                        'if',
                                        ['!=', ['and', ['and', ['xor', ['+', lo, ca], ['+', lo, cz]], ['xor', w, -1]], m80], 0],
                                        [progn, ['set!', hit, 1], [break]]
                                    ]
                                ],
                                ['set!', i, ['+', i, 8]]
                            ],
                            [
                                'if',
                                ['==', hit, 0],
                                [
                                    'let',
                                    [[j, i64, i]],
                                    [
                                        while,
                                        ['<', j, slen],
                                        ['if', ['u<', ['-', [zext, i64, [load, i8, sp, j]], first], 26], [progn, ['set!', hit, 1], [break]]],
                                        ['set!', j, ['+', j, 1]]
                                    ]
                                ]
                            ],
                            ['if', ['==', hit, 0], [ret, s]],
                            [
                                'let',
                                [[out, val, [nil]]],
                                [
                                    'if',
                                    ['u>=', slen, 262144],
                                    [
                                        'let*',
                                        [
                                            [tb, i64, ['and', ['+', slen, 24], -8]],
                                            [p, i64, [call, "rt_w1s_pfree_large_alloc", tb]],
                                            [pp, ptr, ['i64->ptr', p]]
                                        ],
                                        [store, i64, pp, 0, ['or', [shl, tb, 8], 16]],
                                        [store, i64, pp, 8, slen],
                                        [store, i64, ['i64->ptr', ['+', p, tb]], -8, 0],
                                        ['set!', out, ['i64->val', ['or', p, 2]]]
                                    ],
                                    ['set!', out, [call, "rt_str_alloc_any", slen]]
                                ],
                                [
                                    'let',
                                    [
                                        [op, ptr, ['i64->ptr', ['+', ['val->i64', out], 14]]],
                                        [sp2, ptr, ['i64->ptr', ['+', ['val->i64', s], 14]]],
                                        [j, i64, i]
                                    ],
                                    ['if', ['>', i, 0], [memcpy, op, sp2, i]],
                                    [
                                        while,
                                        ['<=', ['+', j, 8], slen],
                                        [
                                            'let*',
                                            [[w, i64, [load, i64, sp2, j]], [lo, i64, ['and', w, m7]]],
                                            [
                                                store,
                                                i64,
                                                op,
                                                j,
                                                ['xor', w, [shr, ['and', ['and', ['xor', ['+', lo, ca], ['+', lo, cz]], ['xor', w, -1]], m80], 2]]
                                            ]
                                        ],
                                        ['set!', j, ['+', j, 8]]
                                    ],
                                    [
                                        'if',
                                        ['<', j, slen],
                                        [
                                            'if',
                                            ['>=', slen, 8],
                                            [
                                                'let*',
                                                [[k, i64, ['-', slen, 8]], [w, i64, [load, i64, sp2, k]], [lo, i64, ['and', w, m7]]],
                                                [
                                                    store,
                                                    i64,
                                                    op,
                                                    k,
                                                    ['xor', w, [shr, ['and', ['and', ['xor', ['+', lo, ca], ['+', lo, cz]], ['xor', w, -1]], m80], 2]]
                                                ]
                                            ],
                                            [
                                                while,
                                                ['<', j, slen],
                                                [
                                                    'let',
                                                    [[c, i64, [zext, i64, [load, i8, sp2, j]]]],
                                                    [store, i8, op, j, [trunc, i8, ['if', ['u<', ['-', c, first], 26], ['xor', c, 32], c]]]
                                                ],
                                                ['set!', j, ['+', j, 1]]
                                            ]
                                        ]
                                    ],
                                    [ret, out]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    routine,
                    '__nm__',
                    [[s, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    ['if', ['!=', ['and', ['val->i64', s], 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                    [tailcall, "rt_w1d_ascii_case", s, '__f__', '__ca__', '__cz__']
                ],
                ['__nm__', '__f__', '__ca__', '__cz__'],
                [
                    [routine, "rt_b_bytes_ascii_upcase", 97, 2242545357980376863, 361700864190383365],
                    [routine, "rt_b_bytes_ascii_downcase", 65, 4557430888798830399, 2676586395008836901]
                ],
                nil
            )
        ]
    ).

%% Canonical scalar gather-dot of dim f32 lanes at qp and rp (hosts without AVX2+FMA, portable targets).
% local
xa_air_rt_w1d_f32_dot_scalar() ->
    [
        [
            routine,
            "rt_w1d_f32_dot32_sc",
            [[qp, i64], [rp, i64], [dim, i64]],
            '->',
            [f64],
            [attrs, noguard],
            [
                'let',
                [
                    [acc, ptr, [alloca, 128]],
                    [pq, ptr, ['i64->ptr', qp]],
                    [pr, ptr, ['i64->ptr', rp]],
                    [lim16, i64, ['and', dim, -16]],
                    [j, i64, 0],
                    [k, i64, 0],
                    [d, f64, [f, 0.0]]
                ],
                [while, ['<', j, 16], [storex, f64, acc, j, 8, 0, [f, 0.0]], ['set!', j, ['+', j, 1]]],
                [
                    while,
                    ['<', k, lim16],
                    ['set!', j, 0],
                    [
                        while,
                        ['<', j, 16],
                        [
                            storex,
                            f64,
                            acc,
                            j,
                            8,
                            0,
                            [
                                'f32->f64',
                                [
                                    'f64->f32',
                                    [
                                        fma,
                                        ['f32->f64', [loadx, f32, pq, j, 4, 0]],
                                        ['f32->f64', [loadx, f32, pr, j, 4, 0]],
                                        [loadx, f64, acc, j, 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ],
                    ['set!', pq, ['ptr+', pq, 64]],
                    ['set!', pr, ['ptr+', pr, 64]],
                    ['set!', k, ['+', k, 16]]
                ],
                [
                    'if',
                    ['<=', ['+', k, 8], dim],
                    [
                        progn,
                        ['set!', j, 0],
                        [
                            while,
                            ['<', j, 8],
                            [
                                storex,
                                f64,
                                acc,
                                j,
                                8,
                                0,
                                [
                                    'f32->f64',
                                    [
                                        'f64->f32',
                                        [
                                            fma,
                                            ['f32->f64', [loadx, f32, pq, j, 4, 0]],
                                            ['f32->f64', [loadx, f32, pr, j, 4, 0]],
                                            [loadx, f64, acc, j, 8, 0]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', j, ['+', j, 1]]
                        ],
                        ['set!', pq, ['ptr+', pq, 32]],
                        ['set!', pr, ['ptr+', pr, 32]],
                        ['set!', k, ['+', k, 8]]
                    ]
                ],
                ['set!', j, 0],
                [
                    while,
                    ['<', j, 8],
                    [
                        storex,
                        f64,
                        acc,
                        j,
                        8,
                        0,
                        ['f32->f64', ['f64->f32', [fadd, [loadx, f64, acc, j, 8, 0], [loadx, f64, acc, j, 8, 64]]]]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                [
                    'set!',
                    d,
                    [
                        fadd,
                        [
                            fadd,
                            [fadd, [load, f64, acc, 0], [load, f64, acc, 32]],
                            [fadd, [load, f64, acc, 16], [load, f64, acc, 48]]
                        ],
                        [
                            fadd,
                            [fadd, [load, f64, acc, 8], [load, f64, acc, 40]],
                            [fadd, [load, f64, acc, 24], [load, f64, acc, 56]]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', k, dim],
                    ['set!', d, [fadd, d, [fmul, ['f32->f64', [load, f32, pq, 0]], ['f32->f64', [load, f32, pr, 0]]]]],
                    ['set!', pq, ['ptr+', pq, 4]],
                    ['set!', pr, ['ptr+', pr, 4]],
                    ['set!', k, ['+', k, 1]]
                ],
                [ret, d]
            ]
        ]
    ].

%% Statement setting dst to the f64 total of one row's two 8-lane f32 accumulators (lanes 0..7 and 8..15) in the
%% canonical order (x86-64 form), emitting `vzeroupper` before 128-bit SSE `vadd`/`fadd` to avoid AVX-SSE stalls.
xa_air_rt_w1d_f32_red_x64(Lo, Hi, Dst) ->
    [
        'let*',
        [
            [sv, [vec, f32, 8], [vadd, Lo, Hi]],
            [
                wv,
                [vec, f64, 4],
                [
                    vadd,
                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 0]],
                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sv, 1]]
                ]
            ],
            [lo2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 0]],
            [hi2, [vec, f64, 2], [vget, [vec, f64, 2], wv, 1]]
        ],
        [vzeroupper],
        [
            'let',
            [[hv, [vec, f64, 2], [vadd, lo2, hi2]]],
            ['set!', Dst, [fadd, [vget, f64, hv, 0], [vget, f64, hv, 1]]]
        ]
    ].

%% x86-64 AVX2+FMA gather-dot driver: contiguous scans (`idp == 0`) dispatch to 1-row sequential `rt_w1d_f32_dots_seq_x64`
%% to saturate L3/DRAM hardware stream prefetchers; random gathers (`idp != 0`) run 4 rows simultaneously with one
%% hoisted `vzeroupper` before all four 128-bit reductions (zero AVX-SSE transitions).
% local
xa_air_rt_w1d_f32_dots_x64() ->
    [
        'x86-64',
        [
            'let',
            [
                [has, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0]],
                [rb4, i64, [shl, rs, 2]],
                [lim16, i64, ['and', dim, -16]],
                [i, i64, 0]
            ],
            [
                'if',
                ['==', has, 0],
                [
                    progn,
                    [
                        while,
                        ['<', i, cnt],
                        [
                            'let',
                            [
                                [
                                    r,
                                    i64,
                                    ['if', ['==', idp, 0], ['+', start, i], [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]
                                ]
                            ],
                            [
                                storex,
                                f64,
                                ['i64->ptr', op],
                                i,
                                8,
                                0,
                                [call, "rt_w1d_f32_dot32_sc", qp, ['+', fp, ['*', r, rb4]], dim]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret]
                ]
            ],
            [
                'if',
                ['==', idp, 0],
                [tailcall, "rt_w1d_f32_dots_seq_x64", qp, ['+', fp, ['*', start, rb4]], dim, rb4, cnt, op]
            ],
            [
                while,
                ['<', i, cnt],
                [
                    'let*',
                    [
                        [i1, i64, [select, ['<', ['+', i, 1], cnt], ['+', i, 1], i]],
                        [i2, i64, [select, ['<', ['+', i, 2], cnt], ['+', i, 2], i1]],
                        [i3, i64, [select, ['<', ['+', i, 3], cnt], ['+', i, 3], i2]],
                        [r0, i64, [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]],
                        [r1, i64, [sext, i64, [loadx, i32, ['i64->ptr', idp], i1, 4, 0]]],
                        [r2, i64, [sext, i64, [loadx, i32, ['i64->ptr', idp], i2, 4, 0]]],
                        [r3, i64, [sext, i64, [loadx, i32, ['i64->ptr', idp], i3, 4, 0]]],
                        [pa, ptr, ['i64->ptr', ['+', fp, ['*', r0, rb4]]]],
                        [pb, ptr, ['i64->ptr', ['+', fp, ['*', r1, rb4]]]],
                        [pc, ptr, ['i64->ptr', ['+', fp, ['*', r2, rb4]]]],
                        [pd, ptr, ['i64->ptr', ['+', fp, ['*', r3, rb4]]]],
                        [pq, ptr, ['i64->ptr', qp]],
                        [a0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [a1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [b0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [b1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [c0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [c1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [d0, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [d1, [vec, f32, 8], [vzero, [vec, f32, 8]]],
                        [k, i64, 0],
                        [da, f64, [f, 0.0]],
                        [db, f64, [f, 0.0]],
                        [dc, f64, [f, 0.0]],
                        [dd, f64, [f, 0.0]]
                    ],
                    [
                        while,
                        ['<', k, lim16],
                        [
                            'let',
                            [
                                [q0, [vec, f32, 8], [vload, [vec, f32, 8], pq, 0]],
                                [q1, [vec, f32, 8], [vload, [vec, f32, 8], pq, 32]]
                            ],
                            ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], q0, a0]],
                            ['set!', a1, [vfma, [vload, [vec, f32, 8], pa, 32], q1, a1]],
                            ['set!', b0, [vfma, [vload, [vec, f32, 8], pb, 0], q0, b0]],
                            ['set!', b1, [vfma, [vload, [vec, f32, 8], pb, 32], q1, b1]],
                            ['set!', c0, [vfma, [vload, [vec, f32, 8], pc, 0], q0, c0]],
                            ['set!', c1, [vfma, [vload, [vec, f32, 8], pc, 32], q1, c1]],
                            ['set!', d0, [vfma, [vload, [vec, f32, 8], pd, 0], q0, d0]],
                            ['set!', d1, [vfma, [vload, [vec, f32, 8], pd, 32], q1, d1]]
                        ],
                        ['set!', pq, ['ptr+', pq, 64]],
                        ['set!', pa, ['ptr+', pa, 64]],
                        ['set!', pb, ['ptr+', pb, 64]],
                        ['set!', pc, ['ptr+', pc, 64]],
                        ['set!', pd, ['ptr+', pd, 64]],
                        ['set!', k, ['+', k, 16]]
                    ],
                    [
                        'if',
                        ['<=', ['+', k, 8], dim],
                        [
                            'let',
                            [[q0, [vec, f32, 8], [vload, [vec, f32, 8], pq, 0]]],
                            ['set!', a0, [vfma, [vload, [vec, f32, 8], pa, 0], q0, a0]],
                            ['set!', b0, [vfma, [vload, [vec, f32, 8], pb, 0], q0, b0]],
                            ['set!', c0, [vfma, [vload, [vec, f32, 8], pc, 0], q0, c0]],
                            ['set!', d0, [vfma, [vload, [vec, f32, 8], pd, 0], q0, d0]],
                            ['set!', pq, ['ptr+', pq, 32]],
                            ['set!', pa, ['ptr+', pa, 32]],
                            ['set!', pb, ['ptr+', pb, 32]],
                            ['set!', pc, ['ptr+', pc, 32]],
                            ['set!', pd, ['ptr+', pd, 32]],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [sa, [vec, f32, 8], [vadd, a0, a1]],
                            [
                                wa,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sa, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sa, 1]]
                                ]
                            ],
                            [la, [vec, f64, 2], [vget, [vec, f64, 2], wa, 0]],
                            [ha, [vec, f64, 2], [vget, [vec, f64, 2], wa, 1]],
                            [sb, [vec, f32, 8], [vadd, b0, b1]],
                            [
                                wb,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sb, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sb, 1]]
                                ]
                            ],
                            [lb, [vec, f64, 2], [vget, [vec, f64, 2], wb, 0]],
                            [hb, [vec, f64, 2], [vget, [vec, f64, 2], wb, 1]],
                            [sc, [vec, f32, 8], [vadd, c0, c1]],
                            [
                                wc,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sc, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sc, 1]]
                                ]
                            ],
                            [lc, [vec, f64, 2], [vget, [vec, f64, 2], wc, 0]],
                            [hc, [vec, f64, 2], [vget, [vec, f64, 2], wc, 1]],
                            [sd, [vec, f32, 8], [vadd, d0, d1]],
                            [
                                wd,
                                [vec, f64, 4],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sd, 0]],
                                    [vwiden, [vec, f64, 4], [vget, [vec, f32, 4], sd, 1]]
                                ]
                            ],
                            [ld, [vec, f64, 2], [vget, [vec, f64, 2], wd, 0]],
                            [hd, [vec, f64, 2], [vget, [vec, f64, 2], wd, 1]]
                        ],
                        [vzeroupper],
                        [
                            'let',
                            [
                                [hva, [vec, f64, 2], [vadd, la, ha]],
                                [hvb, [vec, f64, 2], [vadd, lb, hb]],
                                [hvc, [vec, f64, 2], [vadd, lc, hc]],
                                [hvd, [vec, f64, 2], [vadd, ld, hd]]
                            ],
                            ['set!', da, [fadd, [vget, f64, hva, 0], [vget, f64, hva, 1]]],
                            ['set!', db, [fadd, [vget, f64, hvb, 0], [vget, f64, hvb, 1]]],
                            ['set!', dc, [fadd, [vget, f64, hvc, 0], [vget, f64, hvc, 1]]],
                            ['set!', dd, [fadd, [vget, f64, hvd, 0], [vget, f64, hvd, 1]]]
                        ]
                    ],
                    [
                        while,
                        ['<', k, dim],
                        [
                            'let',
                            [[qv, f64, ['f32->f64', [load, f32, pq, 0]]]],
                            ['set!', da, [fadd, da, [fmul, qv, ['f32->f64', [load, f32, pa, 0]]]]],
                            ['set!', db, [fadd, db, [fmul, qv, ['f32->f64', [load, f32, pb, 0]]]]],
                            ['set!', dc, [fadd, dc, [fmul, qv, ['f32->f64', [load, f32, pc, 0]]]]],
                            ['set!', dd, [fadd, dd, [fmul, qv, ['f32->f64', [load, f32, pd, 0]]]]]
                        ],
                        ['set!', pq, ['ptr+', pq, 4]],
                        ['set!', pa, ['ptr+', pa, 4]],
                        ['set!', pb, ['ptr+', pb, 4]],
                        ['set!', pc, ['ptr+', pc, 4]],
                        ['set!', pd, ['ptr+', pd, 4]],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [storex, f64, ['i64->ptr', op], i3, 8, 0, dd],
                    [storex, f64, ['i64->ptr', op], i2, 8, 0, dc],
                    [storex, f64, ['i64->ptr', op], i1, 8, 0, db],
                    [storex, f64, ['i64->ptr', op], i, 8, 0, da],
                    ['set!', i, ['+', i, 4]]
                ]
            ],
            [ret]
        ]
    ].

%% AArch64 NEON one-row gather-dot loop of rt_w1d_f32_dots (4 q accumulators = the 16 canonical lanes).
% local
xa_air_rt_w1d_f32_dots_a64() ->
    [
        aarch64,
        [
            'let',
            [[rb4, i64, [shl, rs, 2]], [lim16, i64, ['and', dim, -16]], [i, i64, 0]],
            [
                while,
                ['<', i, cnt],
                [
                    'let*',
                    [
                        [
                            r,
                            i64,
                            ['if', ['==', idp, 0], ['+', start, i], [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]
                        ],
                        [pa, ptr, ['i64->ptr', ['+', fp, ['*', r, rb4]]]],
                        [pq, ptr, ['i64->ptr', qp]],
                        [n0, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                        [n1, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                        [n2, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                        [n3, [vec, f32, 4], [vzero, [vec, f32, 4]]],
                        [k, i64, 0],
                        [d, f64, [f, 0.0]]
                    ],
                    [
                        while,
                        ['<', k, lim16],
                        ['set!', n0, [vfma, [vload, [vec, f32, 4], pa, 0], [vload, [vec, f32, 4], pq, 0], n0]],
                        ['set!', n1, [vfma, [vload, [vec, f32, 4], pa, 16], [vload, [vec, f32, 4], pq, 16], n1]],
                        ['set!', n2, [vfma, [vload, [vec, f32, 4], pa, 32], [vload, [vec, f32, 4], pq, 32], n2]],
                        ['set!', n3, [vfma, [vload, [vec, f32, 4], pa, 48], [vload, [vec, f32, 4], pq, 48], n3]],
                        ['set!', pq, ['ptr+', pq, 64]],
                        ['set!', pa, ['ptr+', pa, 64]],
                        ['set!', k, ['+', k, 16]]
                    ],
                    [
                        'if',
                        ['<=', ['+', k, 8], dim],
                        [
                            progn,
                            ['set!', n0, [vfma, [vload, [vec, f32, 4], pa, 0], [vload, [vec, f32, 4], pq, 0], n0]],
                            ['set!', n1, [vfma, [vload, [vec, f32, 4], pa, 16], [vload, [vec, f32, 4], pq, 16], n1]],
                            ['set!', pq, ['ptr+', pq, 32]],
                            ['set!', pa, ['ptr+', pa, 32]],
                            ['set!', k, ['+', k, 8]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [lo, [vec, f32, 4], [vadd, n0, n2]],
                            [hi, [vec, f32, 4], [vadd, n1, n3]],
                            [
                                w01,
                                [vec, f64, 2],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 0]],
                                    [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 0]]
                                ]
                            ],
                            [
                                w23,
                                [vec, f64, 2],
                                [
                                    vadd,
                                    [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], lo, 1]],
                                    [vwiden, [vec, f64, 2], [vget, [vec, f32, 2], hi, 1]]
                                ]
                            ],
                            [h, [vec, f64, 2], [vadd, w01, w23]]
                        ],
                        ['set!', d, [fadd, [vget, f64, h, 0], [vget, f64, h, 1]]]
                    ],
                    [
                        while,
                        ['<', k, dim],
                        ['set!', d, [fadd, d, [fmul, ['f32->f64', [load, f32, pq, 0]], ['f32->f64', [load, f32, pa, 0]]]]],
                        ['set!', pq, ['ptr+', pq, 4]],
                        ['set!', pa, ['ptr+', pa, 4]],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [storex, f64, ['i64->ptr', op], i, 8, 0, d],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            [ret]
        ]
    ].

%% Raw gather-dot driver: out[i] (f64 at op) = dot(q, row_i) over dim lanes for i < cnt, where row_i starts at
%% fp + 4*rs*r with r = start + i (idp = 0) or the i32 lane idp[i]. Callers validate every row; it never allocates.
% local
xa_air_rt_w1d_f32_dots() ->
    [
        [
            routine,
            "rt_w1d_f32_dots",
            [[qp, i64], [fp, i64], [dim, i64], [rs, i64], [idp, i64], [start, i64], [cnt, i64], [op, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                xa_air_rt_w1d_f32_dots_x64(),
                xa_air_rt_w1d_f32_dots_win(),
                xa_air_rt_w1d_f32_dots_a64(),
                [
                    portable,
                    [
                        'let',
                        [[rb4, i64, [shl, rs, 2]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [
                                    [
                                        r,
                                        i64,
                                        ['if', ['==', idp, 0], ['+', start, i], [sext, i64, [loadx, i32, ['i64->ptr', idp], i, 4, 0]]]
                                    ]
                                ],
                                [
                                    storex,
                                    f64,
                                    ['i64->ptr', op],
                                    i,
                                    8,
                                    0,
                                    [call, "rt_w1d_f32_dot32_sc", qp, ['+', fp, ['*', r, rb4]], dim]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret]
                    ]
                ]
            ]
        ]
    ].

%% Argument checks shared by the f32 gather-dot builtins (1 = valid; otherwise the type or bounds error is raised).
% local
xa_air_rt_w1d_f32_dots_chk() ->
    [
        [
            routine,
            "rt_w1d_f32_dots_chk",
            [[q, val], [fl, val], [dim_v, val], [rs_v, val], [cnt_v, val], [out, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [wq, i64, ['val->i64', q]],
                    [wf, i64, ['val->i64', fl]],
                    [wd, i64, ['val->i64', dim_v]],
                    [wr, i64, ['val->i64', rs_v]],
                    [wc, i64, ['val->i64', cnt_v]],
                    [wo, i64, ['val->i64', out]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wq], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wf, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wf], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wf], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wo, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wo], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", wo], [ret, 0]]
                ],
                [
                    'if',
                    ['!=', ['and', ['or', wd, ['or', wr, wc]], 7], 0],
                    [progn, ['call-void', "rt_err_not_num"], [ret, 0]]
                ],
                [
                    'let',
                    [[dim, i64, [sar, wd, 3]], [rs, i64, [sar, wr, 3]], [cnt, i64, [sar, wc, 3]]],
                    [
                        'if',
                        [
                            'or',
                            ['<', dim, 0],
                            ['>', dim, [load, i64, ['i64->ptr', wq], 3]],
                            ['<', rs, 0],
                            ['>', rs, [load, i64, ['i64->ptr', wf], 3]],
                            ['<', cnt, 0],
                            ['>', cnt, [load, i64, ['i64->ptr', wo], 3]]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        ['call-void', "rt_w1d_sb_charge", ['+', 1, ['*', cnt, ['+', dim, 1]]]]
                    ],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_f32_dot_ids_chk",
            [[fl, val], [dim_v, val], [rs_v, val], [ids, val], [off_v, val], [cnt_v, val]],
            '->',
            [i64],
            [
                'let',
                [[wi, i64, ['val->i64', ids]], [wo, i64, ['val->i64', off_v]]],
                [
                    'if',
                    ['or', ['!=', ['and', wi, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wi], -5], 248], 184]],
                    [progn, ['call-void', "rt_err_not_i32v", wi], [ret, 0]]
                ],
                ['if', ['!=', ['and', wo, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let*',
                    [
                        [dim, i64, [sar, ['val->i64', dim_v], 3]],
                        [rs, i64, [sar, ['val->i64', rs_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [off, i64, [sar, wo, 3]],
                        [flen, i64, [load, i64, ['i64->ptr', ['val->i64', fl]], 3]],
                        [ip, ptr, ['i64->ptr', ['+', wi, 11]]],
                        [i, i64, 0]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', off, 0],
                            ['>', off, [load, i64, ['i64->ptr', wi], 3]],
                            ['>', ['+', off, cnt], [load, i64, ['i64->ptr', wi], 3]]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [
                        while,
                        ['<', i, cnt],
                        [
                            'let',
                            [[id, i64, [sext, i64, [loadx, i32, ip, ['+', off, i], 4, 0]]]],
                            [
                                'if',
                                ['or', ['<', id, 0], ['>', ['+', ['*', id, rs], dim], flen]],
                                [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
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
            "rt_w1d_f32_dot_rows_chk",
            [[fl, val], [dim_v, val], [rs_v, val], [start_v, val], [cnt_v, val]],
            '->',
            [i64],
            [
                'let',
                [[ws, i64, ['val->i64', start_v]]],
                ['if', ['!=', ['and', ws, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, 0]]],
                [
                    'let',
                    [
                        [dim, i64, [sar, ['val->i64', dim_v], 3]],
                        [rs, i64, [sar, ['val->i64', rs_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [start, i64, [sar, ws, 3]],
                        [flen, i64, [load, i64, ['i64->ptr', ['val->i64', fl]], 3]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', start, 0],
                            ['>', start, flen],
                            ['and', ['>', cnt, 0], ['>', ['+', ['*', ['-', ['+', start, cnt], 1], rs], dim], flen]]
                        ],
                        [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                    ],
                    [ret, 1]
                ]
            ]
        ]
    ].

%% Public f32 gather-dot builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
% local
xa_air_rt_w1d_f32_dots_pub() ->
    (xa_air_rt_w1d_concat(
    xa_air_rt_sub_rows(
        [
            [
                routine,
                '__bnm__',
                '__params__',
                '->',
                [val],
                ['if', ['==', [call, "rt_w1d_f32_dots_chk", q, fl, dim_v, rs_v, cnt_v, out], 0], [ret, [nil]]],
                ['if', ['==', '__chk2__', 0], [ret, [nil]]],
                [
                    'let*',
                    [
                        [n, i64, [load, i64, ['i64->ptr', ['val->i64', out]], 3]],
                        [totb, i64, ['+', 16, [shl, n, 3]]],
                        [p, i64, [call, "rt_alloc", totb]]
                    ],
                    [memcpy, ['i64->ptr', p], ['i64->ptr', ['-', ['val->i64', out], 5]], totb],
                    [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], 56]],
                    [
                        'call-void',
                        "rt_w1d_f32_dots",
                        ['+', ['val->i64', q], 11],
                        ['+', ['val->i64', fl], 11],
                        [sar, ['val->i64', dim_v], 3],
                        [sar, ['val->i64', rs_v], 3],
                        '__idp__',
                        '__st__',
                        [sar, ['val->i64', cnt_v], 3],
                        ['+', p, 16]
                    ],
                    [ret, ['i64->val', ['or', p, 5]]]
                ]
            ],
            [
                routine,
                '__fnm__',
                '__params__',
                '->',
                [val],
                [
                    'let',
                    [[wo, i64, ['val->i64', out]]],
                    ['if', ['==', [call, "rt_w1d_f64v_inplace", out], 0], '__fcall__'],
                    ['if', ['==', [call, "rt_w1d_f32_dots_chk", q, fl, dim_v, rs_v, cnt_v, out], 0], [ret, [nil]]],
                    ['if', ['==', '__chk2__', 0], [ret, [nil]]],
                    [
                        'call-void',
                        "rt_w1d_f32_dots",
                        ['+', ['val->i64', q], 11],
                        ['+', ['val->i64', fl], 11],
                        [sar, ['val->i64', dim_v], 3],
                        [sar, ['val->i64', rs_v], 3],
                        '__idp__',
                        '__st__',
                        [sar, ['val->i64', cnt_v], 3],
                        ['+', wo, 11]
                    ],
                    [ret, out]
                ]
            ]
        ],
        ['__bnm__', '__fnm__', '__params__', '__chk2__', '__idp__', '__st__', '__fcall__'],
        [
            [
                routine,
                "rt_b_f32_vec_dot_batch",
                "rt_fbip_f32_vec_dot_batch",
                [[q, val], [fl, val], [dim_v, val], [rs_v, val], [ids, val], [off_v, val], [cnt_v, val], [out, val]],
                [call, "rt_w1d_f32_dot_ids_chk", fl, dim_v, rs_v, ids, off_v, cnt_v],
                ['+', ['+', ['val->i64', ids], 11], [shl, [sar, ['val->i64', off_v], 3], 2]],
                0,
                [tailcall, "rt_b_f32_vec_dot_batch", q, fl, dim_v, rs_v, ids, off_v, cnt_v, out]
            ],
            [
                routine,
                "rt_b_f32_vec_dot_rows",
                "rt_fbip_f32_vec_dot_rows",
                [[q, val], [fl, val], [dim_v, val], [rs_v, val], [start_v, val], [cnt_v, val], [out, val]],
                [call, "rt_w1d_f32_dot_rows_chk", fl, dim_v, rs_v, start_v, cnt_v],
                0,
                [sar, ['val->i64', start_v], 3],
                [tailcall, "rt_b_f32_vec_dot_rows", q, fl, dim_v, rs_v, start_v, cnt_v, out]
            ]
        ],
        nil
    )
) ++ [
    [
        routine,
        "rt_b_f32_vec_dot_at",
        [[a, val], [ao_v, val], [b, val], [bo_v, val], [dim_v, val]],
        '->',
        [val],
        [
            'let',
            [
                [wa, i64, ['val->i64', a]],
                [wb, i64, ['val->i64', b]],
                [wao, i64, ['val->i64', ao_v]],
                [wbo, i64, ['val->i64', bo_v]],
                [wd, i64, ['val->i64', dim_v]]
            ],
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
            ['if', ['!=', ['and', ['or', wao, ['or', wbo, wd]], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'let',
                [[ao, i64, [sar, wao, 3]], [bo, i64, [sar, wbo, 3]], [dim, i64, [sar, wd, 3]]],
                [
                    'if',
                    [
                        'or',
                        ['<', ao, 0],
                        ['<', bo, 0],
                        ['<', dim, 0],
                        ['>', ao, [load, i64, ['i64->ptr', wa], 3]],
                        ['>', bo, [load, i64, ['i64->ptr', wb], 3]],
                        ['>', ['+', ao, dim], [load, i64, ['i64->ptr', wa], 3]],
                        ['>', ['+', bo, dim], [load, i64, ['i64->ptr', wb], 3]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', dim, 1]]],
                [
                    'let',
                    [[ys, ptr, [alloca, 8]]],
                    [
                        'call-void',
                        "rt_w1d_f32_dots",
                        ['+', ['+', wa, 11], [shl, ao, 2]],
                        ['+', ['+', wb, 11], [shl, bo, 2]],
                        dim,
                        dim,
                        0,
                        0,
                        1,
                        ['ptr->i64', ys]
                    ],
                    [tailcall, "rt_f64_box", [load, f64, ys, 0]]
                ]
            ]
        ]
    ]
]).

%% The f32 gather-dot routine bundle (kernels, checks and public builtins).
% local
xa_air_rt_w1d_f32_gather() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_f32_dot_scalar(),
            xa_air_rt_w1d_f32_dots(),
            xa_air_rt_w1d_f32_dots_chk(),
            xa_air_rt_w1d_f32_dots_pub()
        ]
    ).

%% Float appends: the 8 little-endian IEEE-754 bytes of a number as f64, or the 4 of its single rounding, appended
%% with strbuf-push-byte! ownership semantics (the shared form copies the builder, the rt_fbip_ form extends a
%% writable unique builder in place).
% local
xa_air_rt_w1d_bytes_pushf() ->
    xa_air_rt_w1d_concat(
        [
            [
                [
                    routine,
                    "rt_w1d_strbuf_push_raw",
                    [[sb, val], [v, i64], [k, i64], [unique, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let-mv',
                        [[out, val], [n, i64]],
                        [call, "rt_w1d_strbuf_reserve", sb, k, unique],
                        [tailcall, "rt_w1d_strbuf_word_commit", out, v, k, n]
                    ]
                ],
                [
                    routine,
                    "rt_w1d_strbuf_push_raw_fbip",
                    [[sb, val], [v, i64], [k, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [[ws, i64, ['val->i64', sb]]],
                        [
                            'if',
                            ['or', ['!=', ['and', ws, 7], 5], ['==', ['tc-load', sandbox], 2]],
                            [tailcall, "rt_w1d_strbuf_push_raw", sb, v, k, 1]
                        ],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ws]]],
                            [
                                'if',
                                ['!=', ['and', [load, i64, p, -5], 248], 208],
                                [tailcall, "rt_w1d_strbuf_push_raw", sb, v, k, 1]
                            ],
                            [
                                'let',
                                [[n, i64, [load, i64, p, 3]]],
                                [
                                    'if',
                                    ['or', ['u>', ['+', n, k], [load, i64, p, 11]], ['==', [call, "rt_w1d_strbuf_writable", sb], 0]],
                                    [tailcall, "rt_w1d_strbuf_push_raw", sb, v, k, 1]
                                ],
                                [tailcall, "rt_w1d_strbuf_word_commit", sb, v, k, n]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [routine, '__nm__', [[sb, val], [x, val]], '->', [val], [attrs, noguard], '__body__'],
                ['__nm__', '__body__'],
                [
                    [
                        "rt_b_strbuf_push_f64",
                        [tailcall, "rt_w1d_strbuf_push_raw", sb, ['f64->bits', [call, "rt_w1d_val_to_f64", x]], 8, 0]
                    ],
                    [
                        "rt_fbip_strbuf_push_f64",
                        [tailcall, "rt_w1d_strbuf_push_raw_fbip", sb, ['f64->bits', [call, "rt_w1d_val_to_f64", x]], 8]
                    ]
                ],
                nil
            ),
            [
                [
                    routine,
                    "rt_w1d_f32_push_bits",
                    [[x, val]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let',
                        [[tg, i64, ['and', ['val->i64', x], 7]]],
                        [
                            'if',
                            ['or', ['==', tg, 0], ['==', tg, 6]],
                            [ret, [zext, i64, [call, "rt_w1d_val_to_f32_bits", x]]]
                        ],
                        [ret, [zext, i64, ['f32->bits', ['f64->f32', [call, "rt_w1d_val_to_f64", x]]]]]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [routine, '__nm__', [[sb, val], [x, val]], '->', [val], [attrs, noguard], '__body__'],
                ['__nm__', '__body__'],
                [
                    [
                        "rt_b_strbuf_push_f32",
                        [tailcall, "rt_w1d_strbuf_push_raw", sb, [call, "rt_w1d_f32_push_bits", x], 4, 0]
                    ],
                    [
                        "rt_fbip_strbuf_push_f32",
                        [tailcall, "rt_w1d_strbuf_push_raw_fbip", sb, [call, "rt_w1d_f32_push_bits", x], 4]
                    ]
                ],
                nil
            )
        ]
    ).

%% XXH32 and XXH64 of a checked string range: the shared entry checks and the XXH32 stripe loop over untagged
%% 32-bit words (no tagging or allocation inside the loop, the same code on every target).
% local
xa_air_rt_w1d_bytes_xxh32() ->
    xa_air_rt_w1d_concat(
        [
            [
                [
                    routine,
                    "rt_w1d_xxh_entry",
                    [[s, val], [start, val], ['end', val], [seed, val], [mode, i64]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [
                        'let',
                        [
                            [ws, i64, ['val->i64', s]],
                            [ta, i64, ['and', ['val->i64', start], 7]],
                            [tb, i64, ['and', ['val->i64', 'end'], 7]],
                            [tk, i64, ['and', ['val->i64', seed], 7]]
                        ],
                        ['if', ['!=', ['and', ws, 7], 2], [tailcall, "rt_w1d_err_not_str_val"]],
                        [
                            'if',
                            [
                                'or',
                                ['or', ['and', ['!=', ta, 0], ['!=', ta, 6]], ['and', ['!=', tb, 0], ['!=', tb, 6]]],
                                ['and', ['!=', tk, 0], ['!=', tk, 6]]
                            ],
                            [tailcall, "rt_w1d_err_not_num_val"]
                        ],
                        ['if', ['!=', ['or', ta, tb], 0], [tailcall, "rt_prim_oob_val"]],
                        [
                            'let',
                            [[lo, i64, [sar, ['val->i64', start], 3]], [hi, i64, [sar, ['val->i64', 'end'], 3]]],
                            [
                                'if',
                                ['or', ['or', ['<', lo, 0], ['<', hi, lo]], ['>', hi, [load, i64, ['i64->ptr', ws], 6]]],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'let',
                                [[k, i64, ['if', ['==', tk, 0], [sar, ['val->i64', seed], 3], [call, "rt_w1d_val_to_low_u64", seed]]]],
                                [
                                    'if',
                                    ['==', ['tc-load', sandbox], 2],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['-', hi, lo], 6]]]
                                ],
                                [
                                    'let',
                                    [[p, ptr, ['i64->ptr', ['+', ['val->i64', s], ['+', lo, 14]]]]],
                                    [
                                        'if',
                                        ['==', mode, 0],
                                        [ret, ['fix-word', [shl, [call, "rt_w1d_xxh32_core", p, ['-', hi, lo], ['and', k, 4294967295]], 3]]]
                                    ],
                                    [
                                        'let',
                                        [
                                            [
                                                h,
                                                i64,
                                                [call, "rt_w1d_xxh64_core", p, ['-', hi, lo], k, -7046029288634856825, -4417276706812531889]
                                            ]
                                        ],
                                        ['if', ['==', mode, 2], [ret, ['fix-word', [shl, ['and', h, 4294967295], 3]]]],
                                        [tailcall, "rt_w1d_u64_to_val", h]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                [
                    routine,
                    '__nm__',
                    [[s, val], [start, val], ['end', val], [seed, val]],
                    '->',
                    [val],
                    [attrs, noguard],
                    [tailcall, "rt_w1d_xxh_entry", s, start, 'end', seed, '__mode__']
                ],
                ['__nm__', '__mode__'],
                [
                    [routine, "rt_b_bytes_xxh32", 0],
                    [routine, "rt_b_bytes_xxh64", 1],
                    [routine, "rt_b_bytes_xxh64_low", 2]
                ],
                nil
            ),
            [
                [
                    routine,
                    "rt_w1d_xxh32_core",
                    [[p, ptr], [n, i64], [k, i64]],
                    '->',
                    [i64],
                    [attrs, noguard],
                    [
                        'let',
                        [[h, i64, ['+', k, 374761393]], [q, ptr, p], [m, i64, n]],
                        [
                            'if',
                            ['>=', n, 16],
                            [
                                'let',
                                [
                                    [v1, i64, ['+', k, 606290984]],
                                    [v2, i64, ['+', k, 2246822519]],
                                    [v3, i64, k],
                                    [v4, i64, ['+', k, 1640531535]],
                                    [c, i64, [shr, n, 4]]
                                ],
                                [
                                    while,
                                    ['>', c, 0],
                                    [
                                        'set!',
                                        v1,
                                        ['*', [rotr32, ['+', v1, ['*', [zext, i64, [load, i32, q, 0]], -2048144777]], 19], -1640531535]
                                    ],
                                    [
                                        'set!',
                                        v2,
                                        ['*', [rotr32, ['+', v2, ['*', [zext, i64, [load, i32, q, 4]], -2048144777]], 19], -1640531535]
                                    ],
                                    [
                                        'set!',
                                        v3,
                                        ['*', [rotr32, ['+', v3, ['*', [zext, i64, [load, i32, q, 8]], -2048144777]], 19], -1640531535]
                                    ],
                                    [
                                        'set!',
                                        v4,
                                        ['*', [rotr32, ['+', v4, ['*', [zext, i64, [load, i32, q, 12]], -2048144777]], 19], -1640531535]
                                    ],
                                    ['set!', q, ['ptr+', q, 16]],
                                    ['set!', c, ['-', c, 1]]
                                ],
                                [
                                    'set!',
                                    h,
                                    ['+', ['+', [rotr32, v1, 31], [rotr32, v2, 25]], ['+', [rotr32, v3, 20], [rotr32, v4, 14]]]
                                ],
                                ['set!', m, ['and', n, 15]]
                            ]
                        ],
                        ['set!', h, ['+', h, n]],
                        [
                            while,
                            ['>=', m, 4],
                            [
                                'set!',
                                h,
                                ['*', [rotr32, ['+', h, ['*', [zext, i64, [load, i32, q, 0]], -1028477379]], 15], 668265263]
                            ],
                            ['set!', q, ['ptr+', q, 4]],
                            ['set!', m, ['-', m, 4]]
                        ],
                        [
                            while,
                            ['>', m, 0],
                            [
                                'set!',
                                h,
                                ['*', [rotr32, ['+', h, ['*', [zext, i64, [load, i8, q, 0]], 374761393]], 21], -1640531535]
                            ],
                            ['set!', q, ['ptr+', q, 1]],
                            ['set!', m, ['-', m, 1]]
                        ],
                        ['set!', h, ['and', h, 4294967295]],
                        ['set!', h, ['and', ['*', ['xor', h, [shr, h, 15]], -2048144777], 4294967295]],
                        ['set!', h, ['and', ['*', ['xor', h, [shr, h, 13]], -1028477379], 4294967295]],
                        [ret, ['xor', h, [shr, h, 16]]]
                    ]
                ]
            ]
        ]
    ).

%% XXH64 stripe loop over untagged 64-bit words (wrapping multiplies and rotates, no allocation or call).
% local
xa_air_rt_w1d_bytes_xxh64() ->
    [
        [
            routine,
            "rt_w1d_xxh64_core",
            [[p, ptr], [n, i64], [k, i64], [p1, i64], [p2, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, ['+', k, 2870177450012600261]], [q, ptr, p], [m, i64, n]],
                [
                    'if',
                    ['>=', n, 32],
                    [
                        'let',
                        [
                            [v1, i64, ['+', ['+', k, p1], p2]],
                            [v2, i64, ['+', k, p2]],
                            [v3, i64, k],
                            [v4, i64, ['-', k, p1]],
                            [c, i64, [shr, n, 6]]
                        ],
                        [
                            while,
                            ['>', c, 0],
                            ['set!', v1, ['+', v1, ['*', [load, i64, q, 0], p2]]],
                            ['let', [[true, i64, [shr, v1, 33]]], ['set!', v1, ['*', ['or', [shl, v1, 31], true], p1]]],
                            ['set!', v2, ['+', v2, ['*', [load, i64, q, 8], p2]]],
                            ['let', [[true, i64, [shr, v2, 33]]], ['set!', v2, ['*', ['or', [shl, v2, 31], true], p1]]],
                            ['set!', v3, ['+', v3, ['*', [load, i64, q, 16], p2]]],
                            ['let', [[true, i64, [shr, v3, 33]]], ['set!', v3, ['*', ['or', [shl, v3, 31], true], p1]]],
                            ['set!', v4, ['+', v4, ['*', [load, i64, q, 24], p2]]],
                            ['let', [[true, i64, [shr, v4, 33]]], ['set!', v4, ['*', ['or', [shl, v4, 31], true], p1]]],
                            ['set!', v1, ['+', v1, ['*', [load, i64, q, 32], p2]]],
                            ['let', [[true, i64, [shr, v1, 33]]], ['set!', v1, ['*', ['or', [shl, v1, 31], true], p1]]],
                            ['set!', v2, ['+', v2, ['*', [load, i64, q, 40], p2]]],
                            ['let', [[true, i64, [shr, v2, 33]]], ['set!', v2, ['*', ['or', [shl, v2, 31], true], p1]]],
                            ['set!', v3, ['+', v3, ['*', [load, i64, q, 48], p2]]],
                            ['let', [[true, i64, [shr, v3, 33]]], ['set!', v3, ['*', ['or', [shl, v3, 31], true], p1]]],
                            ['set!', v4, ['+', v4, ['*', [load, i64, q, 56], p2]]],
                            ['let', [[true, i64, [shr, v4, 33]]], ['set!', v4, ['*', ['or', [shl, v4, 31], true], p1]]],
                            ['set!', q, ['ptr+', q, 64]],
                            ['set!', c, ['-', c, 1]]
                        ],
                        [
                            'if',
                            ['!=', ['and', n, 32], 0],
                            [
                                progn,
                                ['set!', v1, ['+', v1, ['*', [load, i64, q, 0], p2]]],
                                ['let', [[true, i64, [shr, v1, 33]]], ['set!', v1, ['*', ['or', [shl, v1, 31], true], p1]]],
                                ['set!', v2, ['+', v2, ['*', [load, i64, q, 8], p2]]],
                                ['let', [[true, i64, [shr, v2, 33]]], ['set!', v2, ['*', ['or', [shl, v2, 31], true], p1]]],
                                ['set!', v3, ['+', v3, ['*', [load, i64, q, 16], p2]]],
                                ['let', [[true, i64, [shr, v3, 33]]], ['set!', v3, ['*', ['or', [shl, v3, 31], true], p1]]],
                                ['set!', v4, ['+', v4, ['*', [load, i64, q, 24], p2]]],
                                ['let', [[true, i64, [shr, v4, 33]]], ['set!', v4, ['*', ['or', [shl, v4, 31], true], p1]]],
                                ['set!', q, ['ptr+', q, 32]]
                            ]
                        ],
                        [
                            'set!',
                            h,
                            [
                                '+',
                                ['+', ['or', [shl, v1, 1], [shr, v1, 63]], ['or', [shl, v2, 7], [shr, v2, 57]]],
                                ['+', ['or', [shl, v3, 12], [shr, v3, 52]], ['or', [shl, v4, 18], [shr, v4, 46]]]
                            ]
                        ],
                        ['set!', v1, ['*', v1, p2]],
                        [
                            'set!',
                            h,
                            ['+', ['*', ['xor', h, ['*', ['or', [shl, v1, 31], [shr, v1, 33]], p1]], p1], -8796714831421723037]
                        ],
                        ['set!', v2, ['*', v2, p2]],
                        [
                            'set!',
                            h,
                            ['+', ['*', ['xor', h, ['*', ['or', [shl, v2, 31], [shr, v2, 33]], p1]], p1], -8796714831421723037]
                        ],
                        ['set!', v3, ['*', v3, p2]],
                        [
                            'set!',
                            h,
                            ['+', ['*', ['xor', h, ['*', ['or', [shl, v3, 31], [shr, v3, 33]], p1]], p1], -8796714831421723037]
                        ],
                        ['set!', v4, ['*', v4, p2]],
                        [
                            'set!',
                            h,
                            ['+', ['*', ['xor', h, ['*', ['or', [shl, v4, 31], [shr, v4, 33]], p1]], p1], -8796714831421723037]
                        ],
                        ['set!', m, ['and', n, 31]]
                    ]
                ],
                ['set!', h, ['+', h, n]],
                [
                    while,
                    ['>=', m, 8],
                    [
                        'let',
                        [[w, i64, ['*', [load, i64, q, 0], p2]]],
                        ['set!', h, ['xor', h, ['*', ['or', [shl, w, 31], [shr, w, 33]], p1]]],
                        ['set!', h, ['+', ['*', ['or', [shl, h, 27], [shr, h, 37]], p1], -8796714831421723037]]
                    ],
                    ['set!', q, ['ptr+', q, 8]],
                    ['set!', m, ['-', m, 8]]
                ],
                [
                    'if',
                    ['>=', m, 4],
                    [
                        progn,
                        ['set!', h, ['xor', h, ['*', [zext, i64, [load, i32, q, 0]], p1]]],
                        ['set!', h, ['+', ['*', ['or', [shl, h, 23], [shr, h, 41]], p2], 1609587929392839161]],
                        ['set!', q, ['ptr+', q, 4]],
                        ['set!', m, ['-', m, 4]]
                    ]
                ],
                [
                    while,
                    ['>', m, 0],
                    ['set!', h, ['xor', h, ['*', [zext, i64, [load, i8, q, 0]], 2870177450012600261]]],
                    ['set!', h, ['*', ['or', [shl, h, 11], [shr, h, 53]], p1]],
                    ['set!', q, ['ptr+', q, 1]],
                    ['set!', m, ['-', m, 1]]
                ],
                ['set!', h, ['*', ['xor', h, [shr, h, 33]], p2]],
                ['set!', h, ['*', ['xor', h, [shr, h, 29]], 1609587929392839161]],
                [ret, ['xor', h, [shr, h, 32]]]
            ]
        ]
    ].

%% Returns Wave 1 Data raw byte-buffer routines for little-endian integer packing/patching,
%% word-at-a-time byte scanning, whitespace/atom skipping, and binary file output.
xa_air_rt_w1d_bytes_routines() ->
    xa_air_rt_w1d_bytes_expand(
        xa_air_rt_w1d_concat(
            [
                xa_air_rt_w1d_bytes_part_01(),
                xa_air_rt_w1d_bytes_part_02(),
                xa_air_rt_w1d_bytes_word(),
                xa_air_rt_w1d_bytes_word2(),
                xa_air_rt_w1d_bytes_xxh32(),
                xa_air_rt_w1d_bytes_xxh64(),
                xa_air_rt_w1d_bytes_pushf(),
                xa_air_rt_w1d_bytes_part_03(),
                xa_air_rt_w1d_bytes_part_04(),
                xa_air_rt_w1d_bytes_part_05(),
                xa_air_rt_w1d_bytes_part_06(),
                xa_air_rt_w1d_bytes_part_07b(),
                xa_air_rt_w1d_bytes_part_08a(),
                xa_air_rt_w1d_bytes_part_08b(),
                xa_air_rt_w1d_bytes_part_09(),
                xa_air_rt_w1d_bytes_part_10(),
                xa_air_rt_w1d_bytes_part_11(),
                xa_air_rt_w1d_bytes_part_12(),
                xa_air_rt_w1d_bytes_part_13(),
                xa_air_rt_w1d_bytes_backref(),
                xa_air_rt_w1d_bytes_crc_pvec(),
                xa_air_rt_w1d_pvec_fma(),
                xa_air_rt_w1d_pvec_sel2(),
                xa_air_rt_w1d_pvec_mask(),
                xa_air_rt_w1d_pvec_mask_f64(),
                xa_air_rt_w1d_pvec_mask_dot(),
                xa_air_rt_w1d_f32_gather()
            ]
        )
    ).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

