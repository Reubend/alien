% [Alien pure view (erlang) | 29 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_cmp_bytes_routine/0, xa_air_rt_w1d_eq_bytes_raw_routine/0, xa_air_rt_w1d_with_x64_arm/2, xa_air_rt_w1d_eq_bytes_raw_portable/0, xa_air_rt_w1d_hamt_a_routines/0, xa_air_rt_w1d_ext_bytes_f32_beam_api/0]).

%% Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
%% Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
%% one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
%% (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
%% is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
xa_air_rt_w1d_cmp_bytes_routine() ->
    xa_air_rt_s_expand(
        [
            def,
            rt_w1d_cmp_bytes,
            [[a, [slice, u8]], [b, [slice, u8]]],
            '->',
            i64,
            [
                'let*',
                [
                    [la, i64, [len, a]],
                    [lb, i64, [len, b]],
                    [lim, i64, ['if', ['<', la, lb], la, lb]],
                    [tie, i64, ['if', ['<', la, lb], -1, ['if', ['>', la, lb], 1, 0]]],
                    [i, i64, 0]
                ],
                [
                    'if',
                    ['>=', lim, 8],
                    [
                        'let*',
                        [[last, i64, ['-', lim, 8]]],
                        [
                            while,
                            ['<', i, last],
                            ['if', ['!=', ['load-u64', a, i], ['load-u64', b, i]], [break]],
                            ['set!', i, ['+', i, 8]]
                        ],
                        ['if', ['>', i, last], ['set!', i, last]],
                        [
                            'let*',
                            [[wa, i64, ['load-u64', a, i]], [wb, i64, ['load-u64', b, i]], [x, i64, ['bit-xor', wa, wb]]],
                            [
                                'if',
                                ['!=', x, 0],
                                [
                                    'let*',
                                    [
                                        [low7, i64, 9187201950435737471],
                                        [y, i64, ['bit-and', ['bit-or', ['+', ['bit-and', x, low7], low7], x], ['bit-xor', low7, -1]]],
                                        [f, i64, ['bit-and', y, ['-', 0, y]]],
                                        [m, i64, ['-', [shl, f, 1], 1]]
                                    ],
                                    [return, ['if', ['u<', ['bit-and', wa, m], ['bit-and', wb, m]], -1, 1]]
                                ]
                            ]
                        ],
                        [return, tie]
                    ]
                ],
                ['if', ['and', ['>=', lim, 4], ['=', ['load-u32', a, 0], ['load-u32', b, 0]]], ['set!', i, 4]],
                [
                    while,
                    ['<', i, lim],
                    [
                        'let*',
                        [[ca, i64, [at, a, i]], [cb, i64, [at, b, i]]],
                        ['if', ['!=', ca, cb], [return, ['if', ['<', ca, cb], -1, 1]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [return, tie]
            ]
        ]
    ).

%% Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
%% Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
%% shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
%% On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
xa_air_rt_w1d_eq_bytes_raw_routine() ->
    xa_air_rt_w1d_with_x64_arm(
        xa_air_rt_w1d_eq_bytes_raw_portable(),
        [[tailcall, "rt_w1x_eq_bytes", 'xa-s-base-a', 'xa-s-len-a', 'xa-s-base-b', 'xa-s-len-b']]
    ).

%% Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
%% `(impl ...)` whose x86-64 arm is `x86-stmts`.
xa_air_rt_w1d_with_x64_arm(Rform, X86Stmts) ->
    ([
    al_nth(0, Rform),
    al_nth(1, Rform),
    al_nth(2, Rform),
    al_nth(3, Rform),
    al_nth(4, Rform),
    al_nth(5, Rform)
] ++ [
    [
        impl,
        al_cons('x86-64', X86Stmts),
        al_cons(portable, al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Rform)))))))
    ]
]).

%% The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine).
xa_air_rt_w1d_eq_bytes_raw_portable() ->
    xa_air_rt_s_expand(
        [
            def,
            rt_w1d_eq_bytes_raw,
            [[a, [slice, u8]], [b, [slice, u8]]],
            '->',
            i64,
            [
                'let*',
                [[n, i64, [len, a]], [i, i64, 0]],
                ['if', ['!=', n, [len, b]], [return, 0]],
                [
                    'if',
                    ['>=', n, 8],
                    [
                        'let*',
                        [[last, i64, ['-', n, 8]]],
                        [
                            while,
                            ['<', i, last],
                            ['if', ['!=', ['load-u64', a, i], ['load-u64', b, i]], [return, 0]],
                            ['set!', i, ['+', i, 8]]
                        ],
                        [return, ['if', ['=', ['load-u64', a, last], ['load-u64', b, last]], 1, 0]]
                    ]
                ],
                [
                    'if',
                    ['>=', n, 4],
                    [
                        return,
                        [
                            'if',
                            [
                                'and',
                                ['=', ['load-u32', a, 0], ['load-u32', b, 0]],
                                ['=', ['load-u32', a, ['-', n, 4]], ['load-u32', b, ['-', n, 4]]]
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
                        return,
                        [
                            'if',
                            [
                                'and',
                                ['=', ['load-u16', a, 0], ['load-u16', b, 0]],
                                ['=', ['load-u16', a, ['-', n, 2]], ['load-u16', b, ['-', n, 2]]]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                ['if', ['=', n, 1], [return, ['if', ['=', [at, a, 0], [at, b, 0]], 1, 0]]],
                [return, 1]
            ]
        ]
    ).

%% Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_01() ->
    [
        [
            routine,
            "rt_w1d_hash_hnode",
            [[hn, val], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'if',
                    [
                        '==',
                        [
                            call,
                            "rt_w1d_sb_try_charge",
                            ['tc-load', base],
                            ['+', [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3], 1]
                        ],
                        0
                    ],
                    [ret, 0]
                ]
            ],
            [
                'let*',
                [
                    [op, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]],
                    [hdr, i64, [load, i64, op, 0]],
                    [nslots, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                    [acc, i64, 0],
                    [i, i64, 0]
                ],
                ['if', ['==', [call, "rt_w1d_hash_take", ['+', nslots, 1]], 0], [ret, 0]],
                [
                    while,
                    ['<', i, nslots],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                            [ew, i64, ['val->i64', el]]
                        ],
                        [
                            'if',
                            ['==', ['and', ew, 7], 1],
                            [
                                'let*',
                                [
                                    [ep, ptr, ['i64->ptr', ['-', ew, 1]]],
                                    [ek, val, [load, val, ep, 8]],
                                    [ev, val, [load, val, ep, 16]],
                                    [hk, i64, [call, "rt_w1d_hash_d", ek, d]],
                                    [hv, i64, [call, "rt_w1d_hash_d", ev, d]],
                                    [p, i64, ['*', ['xor', ['*', hk, 1099511628211], hv], 1099511628211]]
                                ],
                                ['set!', acc, ['+', acc, p]]
                            ],
                            ['set!', acc, ['+', acc, [call, "rt_w1d_hash_hnode", el, d]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1d_hash_bytes_sb",
            [[base, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', [call, "rt_w1d_sb_try_charge", ['tc-load', base], ['+', [shr, slen, 6], 1]], 0],
                [ret, 0]
            ],
            [tailcall, "rt_w1d_hash_bytes_raw", base, slen]
        ],
        [
            routine,
            "rt_w1d_hash_bytes_raw",
            [[base, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                    [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                    [bp, ptr, ['i64->ptr', base]]
                ],
                [
                    'if',
                    ['u<=', slen, 16],
                    [
                        progn,
                        [
                            'if',
                            ['>=', slen, 8],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [load, i64, bp, 0], seed]],
                                    [b, i64, ['xor', [load, i64, bp, ['-', slen, 8]], sn]]
                                ],
                                [ret, ['xor', ['*', a, b], [umulh, a, b]]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', slen, 4],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [zext, i64, [load, i32, bp, 0]], seed]],
                                    [b, i64, ['xor', [zext, i64, [load, i32, bp, ['-', slen, 4]]], sn]]
                                ],
                                [ret, ['xor', ['*', a, b], [umulh, a, b]]]
                            ]
                        ],
                        [
                            'if',
                            ['>', slen, 0],
                            [
                                'let*',
                                [
                                    [
                                        w,
                                        i64,
                                        [
                                            'or',
                                            [zext, i64, [load, i8, bp, 0]],
                                            [
                                                'or',
                                                [shl, [zext, i64, [load, i8, bp, [shr, slen, 1]]], 8],
                                                [shl, [zext, i64, [load, i8, bp, ['-', slen, 1]]], 16]
                                            ]
                                        ]
                                    ],
                                    [a, i64, ['xor', w, seed]]
                                ],
                                [ret, ['xor', ['*', a, sn], [umulh, a, sn]]]
                            ]
                        ],
                        [ret, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                    ]
                ],
                [
                    'let',
                    [[h, i64, sn], [p, ptr, bp], ['rem', i64, slen]],
                    [
                        while,
                        ['>', 'rem', 16],
                        [
                            'let*',
                            [[a, i64, ['xor', [load, i64, p, 0], seed]], [b, i64, ['xor', [load, i64, p, 8], h]]],
                            ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]],
                            ['set!', p, ['ptr+', p, 16]],
                            ['set!', 'rem', ['-', 'rem', 16]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [ep, ptr, ['ptr+', p, 'rem']],
                            [a, i64, ['xor', [load, i64, ep, -16], h]],
                            [b, i64, ['xor', [load, i64, ep, -8], sn]]
                        ],
                        [ret, ['xor', ['*', a, b], [umulh, a, b]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_hash_bytes",
            [[base, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_hash_bytes_sb", base, slen]],
            [tailcall, "rt_w1d_hash_bytes_raw", base, slen]
        ],
        [
            routine,
            "rt_w1d_mix_i64",
            [[v, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                    [x, i64, ['xor', v, seed]],
                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                ],
                [ret, ['xor', z, [shr, z, 31]]]
            ]
        ],
        [
            routine,
            "rt_w1d_hash_seed",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [ret, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]]
        ],
        [
            routine,
            "rt_w1d_hash_take",
            [[n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [b, i64, [load, i64, ['i64->ptr', tc], 63416]]],
                ['if', ['<', b, n], [progn, [store, i64, ['i64->ptr', tc], 63416, -1], [ret, 0]]],
                [store, i64, ['i64->ptr', tc], 63416, ['-', b, n]],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_hash_cost",
            [[w, i64], [d, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [ret, ['if', ['<=', d, 0], 0, 1]]],
                ['if', ['==', tg, 6], [ret, ['+', [shr, [load, i64, ['i64->ptr', ['-', w, 6]], 16], 6], 1]]],
                [
                    'if',
                    ['and', ['==', tg, 5], ['>', d, 0]],
                    [
                        'let*',
                        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]], [sub, i64, ['and', hdr, 248]]],
                        [
                            'if',
                            ['==', sub, 104],
                            [
                                'let',
                                [[n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                                [ret, ['+', ['if', ['<', n, 32], n, 32], 1]]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', sub, 120], ['==', sub, 152]],
                            ['let', [[n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]]], [ret, ['+', ['if', ['<', n, 32], n, 32], 1]]]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
% local
xa_air_rt_w1d_hash_d_piece_1() ->
    [
        'let*',
        [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
        ['if', ['==', tg, 3], [ret, [load, i64, ['i64->ptr', ['-', w, 3]], 16]]],
        [
            'if',
            ['==', tg, 2],
            [
                'let*',
                [[os, i64, ['-', w, 2]], [slen, i64, [load, i64, ['i64->ptr', os], 8]]],
                [
                    'if',
                    ['!=', [shr, slen, 9], 0],
                    ['if', ['==', [call, "rt_w1d_hash_take", [shr, slen, 9]], 0], [ret, -3750763034362895579]]
                ],
                [tailcall, "rt_w1d_hash_bytes", ['+', os, 16], slen]
            ]
        ],
        ['if', ['==', tg, 4], [tailcall, "rt_w1d_mix_i64", [load, i64, ['i64->ptr', ['-', w, 4]], 8]]],
        ['if', ['or', ['==', tg, 0], ['==', tg, 7]], [tailcall, "rt_w1d_mix_i64", w]],
        [
            'if',
            ['==', tg, 6],
            [
                'let*',
                [
                    [bp, ptr, ['i64->ptr', ['-', w, 6]]],
                    [sign, i64, [load, i64, bp, 8]],
                    [nl, i64, [load, i64, bp, 16]],
                    [h, i64, ['*', ['xor', -3750763034362895579, sign], 1099511628211]],
                    [i, i64, 0]
                ],
                [
                    'if',
                    ['!=', [shr, nl, 7], 0],
                    ['if', ['==', [call, "rt_w1d_hash_take", [shr, nl, 7]], 0], [ret, -3750763034362895579]]
                ],
                ['set!', h, ['*', ['xor', h, nl], 1099511628211]],
                [
                    while,
                    ['<', i, nl],
                    [
                        'let',
                        [[limb, i64, [zext, i64, [loadx, i32, bp, i, 4, 24]]]],
                        ['set!', h, ['*', ['xor', h, limb], 1099511628211]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, h]
            ]
        ],
        [
            'if',
            ['==', tg, 1],
            [
                progn,
                ['if', ['<=', d, 0], [ret, -3750763034362895579]],
                ['if', ['==', [call, "rt_w1d_hash_take", 1], 0], [ret, -3750763034362895579]],
                [
                    'let*',
                    [
                        [pp, ptr, ['i64->ptr', ['-', w, 1]]],
                        [a, val, [load, val, pp, 8]],
                        [b, val, [load, val, pp, 16]],
                        [h1, i64, [call, "rt_w1d_hash_d", a, ['-', d, 1]]],
                        [h2, i64, [call, "rt_w1d_hash_d", b, ['-', d, 1]]],
                        [m, i64, ['*', ['xor', h1, -7046029254386353131], 1099511628211]]
                    ],
                    [ret, ['*', ['xor', h2, m], 1099511628211]]
                ]
            ]
        ]
    ].

%% Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
%% nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
% local
xa_air_rt_w1d_hash_d_piece_2() ->
    [
        [
            'if',
            ['==', tg, 5],
            [
                'let*',
                [
                    [op, ptr, ['i64->ptr', ['-', w, 5]]],
                    [hdr, i64, [load, i64, op, 0]],
                    [sub, i64, ['and', hdr, 248]]
                ],
                [
                    'if',
                    ['==', sub, 216],
                    [
                        'let',
                        [[bits, i64, [load, i64, op, 8]]],
                        ['if', ['==', [shl, bits, 1], 0], ['set!', bits, 0]],
                        [tailcall, "rt_w1d_mix_i64", bits]
                    ]
                ],
                ['if', ['==', sub, 72], [tailcall, "rt_w1d_mix_i64", [load, i64, op, 8]]],
                ['if', ['==', sub, 176], [tailcall, "rt_w1d_mix_i64", 45061]],
                [
                    'if',
                    ['==', sub, 200],
                    [
                        'let*',
                        [
                            [bstr, val, [load, val, op, 8]],
                            [off, i64, [load, i64, op, 16]],
                            [slen, i64, [load, i64, op, 24]],
                            [bos, i64, ['-', ['val->i64', bstr], 2]]
                        ],
                        [
                            'if',
                            ['!=', [shr, slen, 9], 0],
                            ['if', ['==', [call, "rt_w1d_hash_take", [shr, slen, 9]], 0], [ret, -3750763034362895579]]
                        ],
                        [tailcall, "rt_w1d_hash_bytes", ['+', ['+', bos, 16], off], slen]
                    ]
                ],
                [
                    'if',
                    ['==', sub, 168],
                    [
                        progn,
                        ['if', ['<=', d, 0], [ret, -3750763034362895579]],
                        ['if', ['==', [call, "rt_w1d_hash_take", 1], 0], [ret, -3750763034362895579]],
                        [
                            'let*',
                            [
                                [cnt, i64, [load, i64, op, 8]],
                                [root, val, [load, val, op, 16]],
                                [base_h, i64, ['xor', ['*', cnt, 1099511628211], -7046029254386353131]]
                            ],
                            ['if', ['==', ['val->i64', root], 7], [ret, base_h]],
                            [
                                'let',
                                [[eh, i64, [call, "rt_w1d_hash_hnode", root, ['-', d, 1]]]],
                                ['if', ['<', [load, i64, ['i64->ptr', ['tc-load', base]], 63416], 0], [ret, base_h]],
                                [ret, ['+', base_h, eh]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', sub, 104],
                    [
                        progn,
                        ['if', ['<=', d, 0], [ret, -3750763034362895579]],
                        [
                            'let*',
                            [
                                [n, i64, [load, i64, op, 8]],
                                [lim, i64, ['if', ['<', n, 32], n, 32]],
                                [h, i64, ['*', ['xor', -3750763034362895579, n], 1099511628211]],
                                [i, i64, 0]
                            ],
                            ['if', ['==', [call, "rt_w1d_hash_take", ['+', lim, 1]], 0], [ret, -3750763034362895579]],
                            [
                                while,
                                ['<', i, lim],
                                [
                                    'let',
                                    [
                                        [
                                            eh,
                                            i64,
                                            [
                                                call,
                                                "rt_w1d_hash_d",
                                                [loadx, val, ['i64->ptr', ['-', ['val->i64', x], 5]], i, 8, 16],
                                                ['-', d, 1]
                                            ]
                                        ]
                                    ],
                                    ['set!', h, ['*', ['xor', h, eh], 1099511628211]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ],
                            [ret, h]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', sub, 136], ['==', sub, 56]],
                    [
                        'let*',
                        [
                            [n, i64, [load, i64, op, 8]],
                            [lim, i64, ['if', ['<', n, 32], n, 32]],
                            [h, i64, ['*', ['xor', -3750763034362895579, sub], 1099511628211]],
                            [i, i64, 0]
                        ],
                        ['set!', h, ['*', ['xor', h, n], 1099511628211]],
                        [
                            while,
                            ['<', i, lim],
                            [
                                'let',
                                [[v, i64, [loadx, i64, op, i, 8, 16]]],
                                ['if', ['and', ['==', sub, 56], ['==', [shl, v, 1], 0]], ['set!', v, 0]],
                                ['set!', h, ['*', ['xor', h, v], 1099511628211]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, h]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', sub, 88], ['==', sub, 184], ['==', sub, 248]],
                    [
                        'let*',
                        [
                            [n, i64, [load, i64, op, 8]],
                            [lim, i64, ['if', ['<', n, 32], n, 32]],
                            [h, i64, ['*', ['xor', -3750763034362895579, sub], 1099511628211]],
                            [i, i64, 0]
                        ],
                        ['set!', h, ['*', ['xor', h, n], 1099511628211]],
                        [
                            while,
                            ['<', i, lim],
                            [
                                'let',
                                [[ev, i64, 0]],
                                [
                                    'if',
                                    ['==', sub, 248],
                                    ['set!', ev, [zext, i64, [loadx, i8, op, i, 1, 16]]],
                                    [
                                        'if',
                                        ['==', sub, 184],
                                        ['set!', ev, [sext, i64, [loadx, i32, op, i, 4, 16]]],
                                        [
                                            progn,
                                            ['set!', ev, [zext, i64, [loadx, i32, op, i, 4, 16]]],
                                            ['if', ['==', [shl, ev, 33], 0], ['set!', ev, 0]]
                                        ]
                                    ]
                                ],
                                ['set!', h, ['*', ['xor', h, ev], 1099511628211]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, h]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', sub, 120], ['==', sub, 152]],
                    [
                        progn,
                        ['if', ['<=', d, 0], [ret, -3750763034362895579]],
                        [
                            'let*',
                            [
                                [op_i, i64, ['-', w, 5]],
                                [n, i64, [shr, ['-', [shr, hdr, 8], 8], 3]],
                                [lim, i64, ['if', ['<', n, 32], n, 32]],
                                [h, i64, ['*', ['xor', -3750763034362895579, n], 1099511628211]],
                                [i, i64, 1]
                            ],
                            ['if', ['==', [call, "rt_w1d_hash_take", ['+', lim, 1]], 0], [ret, -3750763034362895579]],
                            [
                                'if',
                                ['>', lim, 0],
                                [
                                    'let',
                                    [[s0h, i64, [call, "rt_w1d_hash_d", [load, val, ['i64->ptr', op_i], 8], ['-', d, 1]]]],
                                    ['set!', h, ['*', ['xor', h, s0h], 1099511628211]]
                                ]
                            ],
                            [
                                while,
                                ['<', i, lim],
                                [
                                    'let',
                                    [[rv, i64, [loadx, i64, ['i64->ptr', op_i], i, 8, 8]], [eh, i64, 0]],
                                    [
                                        'if',
                                        ['==', sub, 120],
                                        [
                                            'let',
                                            [[bits, i64, rv]],
                                            ['if', ['==', [shl, bits, 1], 0], ['set!', bits, 0]],
                                            ['set!', eh, [call, "rt_w1d_mix_i64", bits]]
                                        ],
                                        [
                                            'if',
                                            ['==', [sar, [shl, rv, 3], 3], rv],
                                            ['set!', eh, [call, "rt_w1d_mix_i64", [shl, rv, 3]]],
                                            [
                                                'let*',
                                                [
                                                    [sign, i64, ['if', ['>', rv, 0], 1, -1]],
                                                    [mag, i64, ['if', ['>', rv, 0], rv, ['-', 0, rv]]],
                                                    [l0, i64, ['and', mag, 4294967295]],
                                                    [l1, i64, [shr, mag, 32]],
                                                    [bh0, i64, ['*', ['xor', -3750763034362895579, sign], 1099511628211]],
                                                    [bh1, i64, ['*', ['xor', bh0, 2], 1099511628211]],
                                                    [bh2, i64, ['*', ['xor', bh1, l0], 1099511628211]]
                                                ],
                                                ['set!', eh, ['*', ['xor', bh2, l1], 1099511628211]]
                                            ]
                                        ]
                                    ],
                                    ['set!', h, ['*', ['xor', h, eh], 1099511628211]],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ],
                            [ret, h]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', sub, 64], ['==', sub, 96]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_msg_eb_nothash"]], [ret, 0]]
                ],
                [tailcall, "rt_w1d_mix_i64", sub]
            ]
        ],
        [tailcall, "rt_w1d_mix_i64", w]
    ].

%% Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
%% pieces so no helper exceeds the function size cap; the result is `equal` to the original.
% local
xa_air_rt_w1d_hash_d_form() ->
    xa_air_rt_w1d_concat(
        [
            [
                routine,
                "rt_w1d_hash_d",
                [[x, val], [d, i64]],
                '->',
                [i64],
                [attrs, noguard],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let',
                        [[cost, i64, [call, "rt_w1d_hash_cost", ['val->i64', x], d]]],
                        [
                            'if',
                            ['>', cost, 0],
                            ['if', ['==', [call, "rt_w1d_sb_try_charge", ['tc-load', base], cost], 0], [ret, 0]]
                        ]
                    ]
                ]
            ],
            [xa_air_rt_w1d_concat([xa_air_rt_w1d_hash_d_piece_1(), xa_air_rt_w1d_hash_d_piece_2()])]
        ]
    ).

%% Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_02() ->
    [
        [
            routine,
            "rt_w1d_sb_fuel_chk",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'and',
                        ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                        ['<', [load, i64, ['i64->ptr', ['+', tc, 328]], 0], 0]
                    ],
                    ['call-void', "rt_sandbox_fuel_err"]
                ]
            ]
        ],
        [
            routine,
            "rt_val_hash",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', x]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 3], [ret, [load, i64, ['i64->ptr', w], 13]]],
                [
                    'if',
                    ['or', ['==', tg, 0], ['==', tg, 7]],
                    [
                        'let*',
                        [
                            [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                            [v, i64, ['xor', w, seed]],
                            [y, i64, ['*', ['xor', v, [shr, v, 30]], -4658895280553007687]],
                            [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                        ],
                        [ret, ['xor', z, [shr, z, 31]]]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 2],
                    [
                        'let',
                        [[os, i64, ['-', w, 2]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            [
                                'let',
                                [[h, i64, [call, "rt_w1d_hash_bytes", ['+', os, 16], [load, i64, ['i64->ptr', os], 8]]]],
                                ['call-void', "rt_w1d_sb_fuel_chk"],
                                [ret, h]
                            ]
                        ],
                        [tailcall, "rt_w1d_hash_bytes", ['+', os, 16], [load, i64, ['i64->ptr', os], 8]]
                    ]
                ],
                ['if', ['==', tg, 4], [tailcall, "rt_w1d_mix_i64", [load, i64, ['i64->ptr', ['-', w, 4]], 8]]],
                [store, i64, ['i64->ptr', ['tc-load', base]], 63416, 262144],
                ['let', [[h, i64, [call, "rt_w1d_hash_d", x, 16]]], ['call-void', "rt_w1d_sb_fuel_chk"], [ret, h]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_alloc_slow",
            [[cnt, i64], [root, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 24]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 6312],
                [store, i64, pp, 8, cnt],
                [store, val, pp, 16, root],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_alloc",
            [[cnt, i64], [root, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 6312],
                            [store, i64, pp, 8, cnt],
                            [store, val, pp, 16, root],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_map_alloc_slow", cnt, root]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_mk1_slow",
            [[bmap, i64], [s0, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 24]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 6376],
                [store, i64, pp, 8, bmap],
                [store, val, pp, 16, s0],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_mk1",
            [[bmap, i64], [s0, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 6376],
                            [store, i64, pp, 8, bmap],
                            [store, val, pp, 16, s0],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_hnode_mk1_slow", bmap, s0]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_mk2_slow",
            [[bmap, i64], [s0, val], [s1, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[p, i64, [call, "rt_alloc", 32]], [pp, ptr, ['i64->ptr', p]]],
                [store, i64, pp, 0, 8424],
                [store, i64, pp, 8, bmap],
                [store, val, pp, 16, s0],
                [store, val, pp, 24, s1],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_mk2",
            [[bmap, i64], [s0, val], [s1, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 32]]],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[pp, ptr, ['i64->ptr', cur]]],
                            [store, i64, pp, 0, 8424],
                            [store, i64, pp, 8, bmap],
                            [store, val, pp, 16, s0],
                            [store, val, pp, 24, s1],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_hnode_mk2_slow", bmap, s0, s1]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_replace_slow",
            [[hn, val], [idx, i64], [newel, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [src, i64, ['-', ['val->i64', hn], 5]]
                ],
                [memcpy, ['i64->ptr', p], ['i64->ptr', src], totb],
                [storex, val, ['i64->ptr', p], idx, 8, 16, newel],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_03() ->
    [
        [
            routine,
            "rt_w1d_hnode_replace",
            [[hn, val], [idx, i64], [newel, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [src, i64, ['-', ['val->i64', hn], 5]],
                    [totb, i64, [shr, [load, i64, ['i64->ptr', src], 0], 8]],
                    [cur, i64, ['hp-get']],
                    [nxt, i64, ['+', cur, totb]]
                ],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[dp, ptr, ['i64->ptr', cur]], [sp, ptr, ['i64->ptr', src]]],
                            [
                                'if',
                                ['>', totb, 64],
                                [
                                    'let',
                                    [[end64, i64, ['-', nxt, 64]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end64], 0, [vload, [vec, i8, 16], sp, ['-', totb, 64]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end64], 16, [vload, [vec, i8, 16], sp, ['-', totb, 48]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end64], 32, [vload, [vec, i8, 16], sp, ['-', totb, 32]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end64], 48, [vload, [vec, i8, 16], sp, ['-', totb, 16]]],
                                    [
                                        while,
                                        ['u<', ['ptr->i64', dp], end64],
                                        [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                        [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                        [vstore, [vec, i8, 16], dp, 32, [vload, [vec, i8, 16], sp, 32]],
                                        [vstore, [vec, i8, 16], dp, 48, [vload, [vec, i8, 16], sp, 48]],
                                        ['set!', dp, ['ptr+', dp, 64]],
                                        ['set!', sp, ['ptr+', sp, 64]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>', totb, 32],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                        [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                        [vstore, [vec, i8, 16], dp, ['-', totb, 32], [vload, [vec, i8, 16], sp, ['-', totb, 32]]],
                                        [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                    ],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                        [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                    ]
                                ]
                            ],
                            [storex, val, ['i64->ptr', cur], idx, 8, 16, newel]
                        ],
                        [ret, ['i64->val', ['or', cur, 5]]]
                    ]
                ],
                [tailcall, "rt_w1d_hnode_replace_slow", hn, idx, newel]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_replace_kv_slow",
            [[hn, val], [idx, i64], [k, val], [v, val]],
            '->',
            [val],
            ['let', [[npr, val, [call, "rt_b_cons", k, v]]], [tailcall, "rt_w1d_hnode_replace", hn, idx, npr]]
        ],
        [
            routine,
            "rt_w1d_hnode_replace_kv",
            [[hn, val], [idx, i64], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [totb, i64, [shr, [load, i64, ['i64->ptr', ['val->i64', hn]], -5], 8]],
                    [need, i64, ['+', totb, 24]]
                ],
                [
                    'if',
                    ['u>', ['+', ['hp-get'], need], ['hl-get']],
                    [tailcall, "rt_w1d_hnode_replace_kv_slow", hn, idx, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, need]], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', nxt],
                    [store, i64, pp, 0, 6152],
                    [store, val, pp, 8, k],
                    [store, val, pp, 16, v],
                    [
                        'let',
                        [[dp, ptr, ['i64->ptr', ['+', cur, 24]]], [sp, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]]],
                        [
                            'if',
                            ['>', totb, 64],
                            [
                                'let',
                                [[end64, i64, ['-', nxt, 64]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 0, [vload, [vec, i8, 16], sp, ['-', totb, 64]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 16, [vload, [vec, i8, 16], sp, ['-', totb, 48]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 32, [vload, [vec, i8, 16], sp, ['-', totb, 32]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 48, [vload, [vec, i8, 16], sp, ['-', totb, 16]]],
                                [
                                    while,
                                    ['u<', ['ptr->i64', dp], end64],
                                    [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                    [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                    [vstore, [vec, i8, 16], dp, 32, [vload, [vec, i8, 16], sp, 32]],
                                    [vstore, [vec, i8, 16], dp, 48, [vload, [vec, i8, 16], sp, 48]],
                                    ['set!', dp, ['ptr+', dp, 64]],
                                    ['set!', sp, ['ptr+', sp, 64]]
                                ]
                            ],
                            [
                                'if',
                                ['>', totb, 32],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                    [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                    [vstore, [vec, i8, 16], dp, ['-', totb, 32], [vload, [vec, i8, 16], sp, ['-', totb, 32]]],
                                    [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                ],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], dp, 0, [vload, [vec, i8, 16], sp, 0]],
                                    [vstore, [vec, i8, 16], dp, ['-', totb, 16], [vload, [vec, i8, 16], sp, ['-', totb, 16]]]
                                ]
                            ]
                        ],
                        [storex, val, ['i64->ptr', ['+', cur, 24]], idx, 8, 16, ['i64->val', ['or', cur, 1]]]
                    ],
                    [ret, ['i64->val', ['or', ['+', cur, 24], 5]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_insert_slow",
            [[hn, val], [idx, i64], [newel, val], [nbmap, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [old_totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8]],
                    [nslots, i64, [shr, ['-', old_totb, 16], 3]],
                    [new_totb, i64, ['+', old_totb, 8]],
                    [p, i64, [call, "rt_alloc", new_totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [src, i64, ['-', ['val->i64', hn], 5]]
                ],
                [store, i64, pp, 0, ['or', [shl, new_totb, 8], 232]],
                [store, i64, pp, 8, nbmap],
                [
                    'if',
                    ['>', idx, 0],
                    [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', src, 16]], [shl, idx, 3]]
                ],
                [storex, val, pp, idx, 8, 16, newel],
                [
                    'let',
                    [[tail, i64, ['-', nslots, idx]]],
                    [
                        'if',
                        ['>', tail, 0],
                        [
                            memcpy,
                            ['i64->ptr', ['+', p, ['+', 24, [shl, idx, 3]]]],
                            ['i64->ptr', ['+', src, ['+', 16, [shl, idx, 3]]]],
                            [shl, tail, 3]
                        ]
                    ]
                ],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_04() ->
    [
        [
            routine,
            "rt_w1d_hnode_insert",
            [[hn, val], [idx, i64], [newel, val], [nbmap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[new_totb, i64, ['+', [shr, [load, i64, ['i64->ptr', ['val->i64', hn]], -5], 8], 8]]],
                [
                    'if',
                    ['u>', ['+', ['hp-get'], new_totb], ['hl-get']],
                    [tailcall, "rt_w1d_hnode_insert_slow", hn, idx, newel, nbmap]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [dp, ptr, ['i64->ptr', cur]], [pre_b, i64, [shl, idx, 3]]],
                    ['hp-set', ['+', cur, new_totb]],
                    [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                    [store, i64, dp, 8, nbmap],
                    [store, val, dp, ['+', 16, pre_b], newel],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]]],
                        [
                            'if',
                            ['>', pre_b, 0],
                            [
                                'if',
                                ['>', pre_b, 32],
                                [
                                    'let',
                                    [[cd, ptr, ['ptr+', dp, 16]], [cs, ptr, ['ptr+', sp, 16]], ['rem', i64, pre_b]],
                                    [
                                        while,
                                        ['>', 'rem', 32],
                                        [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                        [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                        ['set!', cd, ['ptr+', cd, 32]],
                                        ['set!', cs, ['ptr+', cs, 32]],
                                        ['set!', 'rem', ['-', 'rem', 32]]
                                    ],
                                    [vstore, [vec, i8, 16], dp, ['-', pre_b, 16], [vload, [vec, i8, 16], sp, ['-', pre_b, 16]]],
                                    [vstore, [vec, i8, 16], dp, pre_b, [vload, [vec, i8, 16], sp, pre_b]]
                                ],
                                [
                                    'if',
                                    ['>=', pre_b, 16],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                        [vstore, [vec, i8, 16], dp, pre_b, [vload, [vec, i8, 16], sp, pre_b]]
                                    ],
                                    [store, i64, dp, 16, [load, i64, sp, 16]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[tail_b, i64, ['-', ['-', new_totb, 24], pre_b]]],
                            [
                                'if',
                                ['>', tail_b, 0],
                                [
                                    'if',
                                    ['>', tail_b, 32],
                                    [
                                        'let',
                                        [
                                            [cd, ptr, ['ptr+', dp, ['+', 24, pre_b]]],
                                            [cs, ptr, ['ptr+', sp, ['+', 16, pre_b]]],
                                            ['rem', i64, tail_b]
                                        ],
                                        [
                                            while,
                                            ['>', 'rem', 32],
                                            [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                            [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                            ['set!', cd, ['ptr+', cd, 32]],
                                            ['set!', cs, ['ptr+', cs, 32]],
                                            ['set!', 'rem', ['-', 'rem', 32]]
                                        ],
                                        [vstore, [vec, i8, 16], dp, ['-', new_totb, 32], [vload, [vec, i8, 16], sp, ['-', new_totb, 40]]],
                                        [vstore, [vec, i8, 16], dp, ['-', new_totb, 16], [vload, [vec, i8, 16], sp, ['-', new_totb, 24]]]
                                    ],
                                    [
                                        'if',
                                        ['>=', tail_b, 16],
                                        [
                                            'let',
                                            [[cd, ptr, ['ptr+', dp, ['+', 24, pre_b]]], [cs, ptr, ['ptr+', sp, ['+', 16, pre_b]]]],
                                            [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                            [vstore, [vec, i8, 16], cd, ['-', tail_b, 16], [vload, [vec, i8, 16], cs, ['-', tail_b, 16]]]
                                        ],
                                        [store, i64, dp, ['+', 24, pre_b], [load, i64, sp, ['+', 16, pre_b]]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', ['+', cur, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_insert_kv_slow",
            [[hn, val], [idx, i64], [nbmap, i64], [k, val], [v, val]],
            '->',
            [val],
            [
                'let',
                [[npr, val, [call, "rt_b_cons", k, v]]],
                [tailcall, "rt_w1d_hnode_insert", hn, idx, npr, nbmap]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_insert_kv",
            [[hn, val], [idx, i64], [nbmap, i64], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[need, i64, ['+', [shr, [load, i64, ['i64->ptr', ['val->i64', hn]], -5], 8], 32]]],
                [
                    'if',
                    ['u>', ['+', ['hp-get'], need], ['hl-get']],
                    [tailcall, "rt_w1d_hnode_insert_kv_slow", hn, idx, nbmap, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', ['+', cur, need]],
                    [store, i64, pp, 0, 6152],
                    [store, val, pp, 8, k],
                    [store, val, pp, 16, v],
                    [store, i64, pp, 32, nbmap],
                    [
                        'let*',
                        [
                            [hn_p, i64, ['+', cur, 24]],
                            [dp, ptr, ['i64->ptr', hn_p]],
                            [new_totb, i64, ['-', need, 24]],
                            [pre_b, i64, [shl, idx, 3]]
                        ],
                        [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                        [store, val, dp, ['+', 16, pre_b], ['i64->val', ['+', cur, 1]]],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]]],
                            [
                                'if',
                                ['>', pre_b, 0],
                                [
                                    'if',
                                    ['>', pre_b, 32],
                                    [
                                        'let',
                                        [[cd, ptr, ['ptr+', dp, 16]], [cs, ptr, ['ptr+', sp, 16]], ['rem', i64, pre_b]],
                                        [
                                            while,
                                            ['>', 'rem', 32],
                                            [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                            [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                            ['set!', cd, ['ptr+', cd, 32]],
                                            ['set!', cs, ['ptr+', cs, 32]],
                                            ['set!', 'rem', ['-', 'rem', 32]]
                                        ],
                                        [vstore, [vec, i8, 16], dp, ['-', pre_b, 16], [vload, [vec, i8, 16], sp, ['-', pre_b, 16]]],
                                        [vstore, [vec, i8, 16], dp, pre_b, [vload, [vec, i8, 16], sp, pre_b]]
                                    ],
                                    [
                                        'if',
                                        ['>=', pre_b, 16],
                                        [
                                            progn,
                                            [vstore, [vec, i8, 16], dp, 16, [vload, [vec, i8, 16], sp, 16]],
                                            [vstore, [vec, i8, 16], dp, pre_b, [vload, [vec, i8, 16], sp, pre_b]]
                                        ],
                                        [store, i64, dp, 16, [load, i64, sp, 16]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[tail_b, i64, ['-', ['-', new_totb, 24], pre_b]]],
                                [
                                    'if',
                                    ['>', tail_b, 0],
                                    [
                                        'if',
                                        ['>', tail_b, 32],
                                        [
                                            'let',
                                            [
                                                [cd, ptr, ['ptr+', dp, ['+', 24, pre_b]]],
                                                [cs, ptr, ['ptr+', sp, ['+', 16, pre_b]]],
                                                ['rem', i64, tail_b]
                                            ],
                                            [
                                                while,
                                                ['>', 'rem', 32],
                                                [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                                [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                                ['set!', cd, ['ptr+', cd, 32]],
                                                ['set!', cs, ['ptr+', cs, 32]],
                                                ['set!', 'rem', ['-', 'rem', 32]]
                                            ],
                                            [vstore, [vec, i8, 16], dp, ['-', new_totb, 32], [vload, [vec, i8, 16], sp, ['-', new_totb, 40]]],
                                            [vstore, [vec, i8, 16], dp, ['-', new_totb, 16], [vload, [vec, i8, 16], sp, ['-', new_totb, 24]]]
                                        ],
                                        [
                                            'if',
                                            ['>=', tail_b, 16],
                                            [
                                                'let',
                                                [[cd, ptr, ['ptr+', dp, ['+', 24, pre_b]]], [cs, ptr, ['ptr+', sp, ['+', 16, pre_b]]]],
                                                [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                                [vstore, [vec, i8, 16], cd, ['-', tail_b, 16], [vload, [vec, i8, 16], cs, ['-', tail_b, 16]]]
                                            ],
                                            [store, i64, dp, ['+', 24, pre_b], [load, i64, sp, ['+', 16, pre_b]]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['i64->val', ['+', hn_p, 5]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_05() ->
    [
        [
            routine,
            "rt_w1d_hnode_remove_slow",
            [[hn, val], [idx, i64], [nbmap, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [old_totb, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8]],
                    [nslots, i64, [shr, ['-', old_totb, 16], 3]],
                    [new_totb, i64, ['-', old_totb, 8]],
                    [p, i64, [call, "rt_alloc", new_totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [src, i64, ['-', ['val->i64', hn], 5]]
                ],
                [store, i64, pp, 0, ['or', [shl, new_totb, 8], 232]],
                [store, i64, pp, 8, nbmap],
                [
                    'if',
                    ['>', idx, 0],
                    [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', src, 16]], [shl, idx, 3]]
                ],
                [
                    'let',
                    [[tail, i64, ['-', ['-', nslots, idx], 1]]],
                    [
                        'if',
                        ['>', tail, 0],
                        [
                            memcpy,
                            ['i64->ptr', ['+', p, ['+', 16, [shl, idx, 3]]]],
                            ['i64->ptr', ['+', src, ['+', 24, [shl, idx, 3]]]],
                            [shl, tail, 3]
                        ]
                    ]
                ],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_remove",
            [[hn, val], [idx, i64], [nbmap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [src, i64, ['-', ['val->i64', hn], 5]],
                    [old_totb, i64, [shr, [load, i64, ['i64->ptr', src], 0], 8]],
                    [new_totb, i64, ['-', old_totb, 8]],
                    [cur, i64, ['hp-get']],
                    [nxt, i64, ['+', cur, new_totb]]
                ],
                [
                    'if',
                    ['u<=', nxt, ['hl-get']],
                    [
                        progn,
                        ['hp-set', nxt],
                        [
                            'let',
                            [[dp, ptr, ['i64->ptr', cur]], [sp, ptr, ['i64->ptr', src]], [pre_b, i64, [shl, idx, 3]]],
                            [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                            [store, i64, dp, 8, nbmap],
                            [
                                'if',
                                ['>', pre_b, 0],
                                [
                                    'if',
                                    ['u>=', pre_b, 64],
                                    [memcpy, ['ptr+', dp, 16], ['ptr+', sp, 16], pre_b],
                                    [
                                        'if',
                                        ['>=', pre_b, 16],
                                        [
                                            'let',
                                            [
                                                [dpre, ptr, ['ptr+', dp, 16]],
                                                [spre, ptr, ['ptr+', sp, 16]],
                                                ['end', i64, ['-', pre_b, 16]],
                                                [off, i64, 0]
                                            ],
                                            [vstore, [vec, i8, 16], dpre, 'end', [vload, [vec, i8, 16], spre, 'end']],
                                            [
                                                while,
                                                ['<', off, 'end'],
                                                [vstore, [vec, i8, 16], dpre, off, [vload, [vec, i8, 16], spre, off]],
                                                ['set!', off, ['+', off, 16]]
                                            ]
                                        ],
                                        [store, i64, dp, 16, [load, i64, sp, 16]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[tail_b, i64, ['-', ['-', new_totb, 16], pre_b]]],
                                [
                                    'if',
                                    ['>', tail_b, 0],
                                    [
                                        'if',
                                        ['u>=', tail_b, 64],
                                        [memcpy, ['ptr+', dp, ['+', 16, pre_b]], ['ptr+', sp, ['+', 24, pre_b]], tail_b],
                                        [
                                            'if',
                                            ['>=', tail_b, 16],
                                            [
                                                'let',
                                                [
                                                    [dtail, ptr, ['ptr+', dp, ['+', 16, pre_b]]],
                                                    [stail, ptr, ['ptr+', sp, ['+', 24, pre_b]]],
                                                    ['end', i64, ['-', tail_b, 16]],
                                                    [off, i64, 0]
                                                ],
                                                [vstore, [vec, i8, 16], dtail, 'end', [vload, [vec, i8, 16], stail, 'end']],
                                                [
                                                    while,
                                                    ['<', off, 'end'],
                                                    [vstore, [vec, i8, 16], dtail, off, [vload, [vec, i8, 16], stail, off]],
                                                    ['set!', off, ['+', off, 16]]
                                                ]
                                            ],
                                            [store, i64, dp, ['+', 16, pre_b], [load, i64, sp, ['+', 24, pre_b]]]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['i64->val', ['or', cur, 5]]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_hnode_remove_slow", hn, idx, nbmap]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_merge2",
            [[p0, val], [p1, val], [h0_rem, i64], [h1_rem, i64], [depth, i64]],
            '->',
            [val],
            ['if', ['>=', depth, 65], [tailcall, "rt_w1d_hnode_mk2", 4294967296, p0, p1]],
            [
                'let*',
                [
                    [i0, i64, ['and', h0_rem, 31]],
                    [i1, i64, ['and', h1_rem, 31]],
                    [b0, i64, [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], i0, 4, 0]]]
                ],
                [
                    'if',
                    ['==', i0, i1],
                    [
                        'let',
                        [
                            [
                                sub,
                                val,
                                [call, "rt_w1d_hnode_merge2", p0, p1, [shr, h0_rem, 5], [shr, h1_rem, 5], ['+', depth, 5]]
                            ]
                        ],
                        [tailcall, "rt_w1d_hnode_mk1", b0, sub]
                    ]
                ],
                [
                    'let*',
                    [
                        [b1, i64, [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], i1, 4, 0]]],
                        [bm, i64, ['or', b0, b1]]
                    ],
                    [
                        'if',
                        ['<', i0, i1],
                        [tailcall, "rt_w1d_hnode_mk2", bm, p0, p1],
                        [tailcall, "rt_w1d_hnode_mk2", bm, p1, p0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_id_coll",
            [[hn, val], [kw, i64], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    [
                        'if',
                        ['and', ['==', ['and', i, 63], 63], ['==', ['tc-load', sandbox], 2]],
                        ['call-void', "rt_w1d_sb_charge", 1]
                    ],
                    [
                        'let*',
                        [
                            [pr, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                            [pp, ptr, ['i64->ptr', ['-', ['val->i64', pr], 1]]]
                        ],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, pp, 8]], kw],
                            [
                                'if',
                                ['==', mode, 1],
                                [ret, [load, val, pp, 16]],
                                ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, pr]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_str_leaf_slow",
            [[el, val], [k, val], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [pkw, i64, ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', el], 1]], 8]]],
                    [ko, i64, ['-', ['val->i64', k], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', ko], 8]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', pkw, 7], 2], ['!=', [load, i64, ['i64->ptr', pkw], 6], slen]],
                    [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                ],
                [
                    'let',
                    [[po, i64, ['-', pkw, 2]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            'if',
                            ['!=', [call, "rt_w1d_eq_bytes", ['+', po, 16], ['+', ko, 16], slen], 0],
                            [
                                'if',
                                ['==', mode, 1],
                                [ret, [load, val, ['i64->ptr', ['-', ['val->i64', el], 1]], 16]],
                                ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, el]]
                            ],
                            [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                        ]
                    ],
                    [
                        'if',
                        ['!=', [call, "rt_w1d_eq_bytes_raw", ['+', po, 16], slen, ['+', ko, 16], slen], 0],
                        [
                            'if',
                            ['==', mode, 1],
                            [ret, [load, val, ['i64->ptr', ['-', ['val->i64', el], 1]], 16]],
                            ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, el]]
                        ]
                    ],
                    [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                ]
            ]
        ]
    ].

%% Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_06() ->
    [
        [
            routine,
            "rt_w1d_map_str_coll",
            [[hn, val], [k, val], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', k], 2]], 8]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    [
                        'if',
                        ['and', ['==', ['and', i, 63], 63], ['==', ['tc-load', sandbox], 2]],
                        ['call-void', "rt_w1d_sb_charge", 1]
                    ],
                    [
                        'let*',
                        [
                            [pr, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                            [pkw, i64, ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 8]]],
                            [kw, i64, ['val->i64', k]]
                        ],
                        [
                            'if',
                            ['==', pkw, kw],
                            [
                                'if',
                                ['==', mode, 1],
                                [ret, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 16]],
                                ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, pr]]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', ['and', pkw, 7], 2], ['==', [load, i64, ['i64->ptr', ['-', pkw, 2]], 8], slen]],
                            [
                                'let*',
                                [
                                    [ko, i64, ['-', kw, 2]],
                                    [
                                        eq,
                                        i64,
                                        [
                                            'if',
                                            ['==', ['tc-load', sandbox], 2],
                                            [call, "rt_w1d_eq_bytes", ['+', ['-', pkw, 2], 16], ['+', ko, 16], slen],
                                            [call, "rt_w1d_eq_bytes_raw", ['+', ['-', pkw, 2], 16], slen, ['+', ko, 16], slen]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', eq, 0],
                                    [
                                        'if',
                                        ['==', mode, 1],
                                        [ret, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 16]],
                                        ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, pr]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_find_slow_eq",
            [[root, val], [k, val], [mode, i64], ['rem', i64], [slim, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[cur, val, root], [h_full, i64, [call, "rt_val_hash", k]], [h, i64, h_full]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [cp_i, i64, ['-', ['val->i64', cur], 5]],
                            [cp, ptr, ['i64->ptr', cp_i]],
                            [bm, i64, [load, i64, cp, 8]]
                        ],
                        [
                            'if',
                            ['!=', [shr, bm, 32], 0],
                            [
                                'let*',
                                [[ns, i64, [shr, ['-', [shr, [load, i64, cp, 0], 8], 16], 3]], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, ns],
                                    [
                                        'if',
                                        ['and', ['==', ['and', i, 63], 63], ['==', ['tc-load', sandbox], 2]],
                                        ['call-void', "rt_w1d_sb_charge", 1]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [pr, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', cur], 5]], i, 8, 16]],
                                            [pk, val, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 8]],
                                            [eq, i64, [call, "rt_w1d_key_eq_rem", pk, k, 'rem', slim]]
                                        ],
                                        [
                                            'if',
                                            ['==', eq, 1],
                                            [
                                                'if',
                                                ['==', mode, 1],
                                                [ret, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 16]],
                                                ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, pr]]
                                            ]
                                        ],
                                        ['if', ['==', eq, 2], [ret, ['i64->val', 2]]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                            ]
                        ],
                        [
                            'let',
                            [
                                [
                                    bit,
                                    i64,
                                    [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h, 31], 4, 0]]
                                ]
                            ],
                            ['if', ['==', ['and', bm, bit], 0], [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]],
                            [
                                'let*',
                                [
                                    [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                    [el, val, [loadx, val, cp, slot_idx, 8, 16]],
                                    [ew, i64, ['val->i64', el]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', ew, 7], 1],
                                    [
                                        'let*',
                                        [
                                            [pk, val, [load, val, ['i64->ptr', ['-', ew, 1]], 8]],
                                            [eq, i64, [call, "rt_w1d_key_eq_rem", pk, k, ['or', 'rem', 1], slim]]
                                        ],
                                        [
                                            'if',
                                            ['==', eq, 1],
                                            [
                                                'if',
                                                ['==', mode, 1],
                                                [ret, [load, val, ['i64->ptr', ['-', ['val->i64', el], 1]], 16]],
                                                ['if', ['==', mode, 2], [ret, ['$alien:sym:true']], [ret, el]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', eq, 2],
                                            [
                                                'if',
                                                ['==', [call, "rt_val_hash", pk], h_full],
                                                ['if', ['!=', ['and', 'rem', 1], 0], [ret, ['i64->val', 2]], ['call-void', "rt_err_depth"]]
                                            ]
                                        ],
                                        [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                                    ]
                                ],
                                ['set!', cur, el],
                                ['set!', h, [shr, h, 5]]
                            ]
                        ]
                    ]
                ],
                [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_find_slow",
            [[root, val], [k, val], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1d_map_find_slow_eq", root, k, mode, 1024, -1]
        ],
        [
            routine,
            "rt_w1d_map_str_leaf_get",
            [[el, val], [k, val], [pkw, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ew, i64, ['val->i64', el]], [kw, i64, ['val->i64', k]]],
                ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                    ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], slen], [ret, [nil]]],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let',
                                [
                                    [
                                        eq,
                                        b1,
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                            ],
                                            0
                                        ]
                                    ],
                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                ],
                                [ret, [select, eq, v, [nil]]]
                            ],
                            [
                                'let',
                                [
                                    [
                                        d0,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                            ['xor', [load, i64, ['i64->ptr', pkw], 22], [load, i64, ['i64->ptr', kw], 22]]
                                        ]
                                    ],
                                    [
                                        d1,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, -2], [loadx, i64, ['i64->ptr', kw], slen, 1, -2]],
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                        ]
                                    ],
                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                ],
                                [ret, [select, ['==', ['or', d0, d1], 0], v, [nil]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['>=', slen, 4],
                        [
                            'let',
                            [
                                [
                                    eq,
                                    b1,
                                    [
                                        '==',
                                        [
                                            'or',
                                            [
                                                'xor',
                                                [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                            ],
                                            [
                                                'xor',
                                                [zext, i64, [loadx, i32, ['i64->ptr', pkw], slen, 1, 10]],
                                                [zext, i64, [loadx, i32, ['i64->ptr', kw], slen, 1, 10]]
                                            ]
                                        ],
                                        0
                                    ]
                                ],
                                [v, val, [load, val, ['i64->ptr', ew], 15]]
                            ],
                            [ret, [select, eq, v, [nil]]]
                        ]
                    ],
                    ['if', ['==', slen, 0], [ret, [load, val, ['i64->ptr', ew], 15]]],
                    [
                        'let*',
                        [
                            [mid, i64, [shr, slen, 1]],
                            [
                                d,
                                i64,
                                [
                                    'or',
                                    [
                                        'xor',
                                        [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                        [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                    ],
                                    [
                                        'or',
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], slen, 1, 13]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]]
                                        ],
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], mid, 1, 14]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], mid, 1, 14]]
                                        ]
                                    ]
                                ]
                            ],
                            [v, val, [load, val, ['i64->ptr', ew], 15]]
                        ],
                        [ret, [select, ['==', d, 0], v, [nil]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_07() ->
    [
        [
            routine,
            "rt_w1d_map_str_leaf_has",
            [[k, val], [pkw, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[kw, i64, ['val->i64', k]]],
                ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                    ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], slen], [ret, [nil]]],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let',
                                [
                                    [
                                        eq,
                                        b1,
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                            ],
                            [
                                'let',
                                [
                                    [
                                        d0,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                            ['xor', [load, i64, ['i64->ptr', pkw], 22], [load, i64, ['i64->ptr', kw], 22]]
                                        ]
                                    ],
                                    [
                                        d1,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, -2], [loadx, i64, ['i64->ptr', kw], slen, 1, -2]],
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                        ]
                                    ]
                                ],
                                [ret, [select, ['==', ['or', d0, d1], 0], ['$alien:sym:true'], [nil]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['>=', slen, 4],
                        [
                            'let',
                            [
                                [
                                    eq,
                                    b1,
                                    [
                                        '==',
                                        [
                                            'or',
                                            [
                                                'xor',
                                                [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                            ],
                                            [
                                                'xor',
                                                [zext, i64, [loadx, i32, ['i64->ptr', pkw], slen, 1, 10]],
                                                [zext, i64, [loadx, i32, ['i64->ptr', kw], slen, 1, 10]]
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                        ]
                    ],
                    ['if', ['==', slen, 0], [ret, ['$alien:sym:true']]],
                    [
                        'let*',
                        [
                            [mid, i64, [shr, slen, 1]],
                            [
                                d,
                                i64,
                                [
                                    'or',
                                    [
                                        'xor',
                                        [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                        [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                    ],
                                    [
                                        'or',
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], slen, 1, 13]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]]
                                        ],
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], mid, 1, 14]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], mid, 1, 14]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, [select, ['==', d, 0], ['$alien:sym:true'], [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_str_leaf_pair",
            [[el, val], [k, val], [pkw, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[ew, i64, ['val->i64', el]], [kw, i64, ['val->i64', k]]],
                ['if', ['!=', ['and', pkw, 7], 2], [ret, ['i64->val', 0]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                    ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], slen], [ret, ['i64->val', 0]]],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let',
                                [
                                    [
                                        eq,
                                        b1,
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [ret, [select, eq, ['i64->val', ew], ['i64->val', 0]]]
                            ],
                            [
                                'let',
                                [
                                    [
                                        d0,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                            ['xor', [load, i64, ['i64->ptr', pkw], 22], [load, i64, ['i64->ptr', kw], 22]]
                                        ]
                                    ],
                                    [
                                        d1,
                                        i64,
                                        [
                                            'or',
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, -2], [loadx, i64, ['i64->ptr', kw], slen, 1, -2]],
                                            ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                        ]
                                    ]
                                ],
                                [ret, [select, ['==', ['or', d0, d1], 0], ['i64->val', ew], ['i64->val', 0]]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['>=', slen, 4],
                        [
                            'let',
                            [
                                [
                                    eq,
                                    b1,
                                    [
                                        '==',
                                        [
                                            'or',
                                            [
                                                'xor',
                                                [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                            ],
                                            [
                                                'xor',
                                                [zext, i64, [loadx, i32, ['i64->ptr', pkw], slen, 1, 10]],
                                                [zext, i64, [loadx, i32, ['i64->ptr', kw], slen, 1, 10]]
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [ret, [select, eq, ['i64->val', ew], ['i64->val', 0]]]
                        ]
                    ],
                    ['if', ['==', slen, 0], [ret, ['i64->val', ew]]],
                    [
                        'let*',
                        [
                            [mid, i64, [shr, slen, 1]],
                            [
                                d,
                                i64,
                                [
                                    'or',
                                    [
                                        'xor',
                                        [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                        [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                    ],
                                    [
                                        'or',
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], slen, 1, 13]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]]
                                        ],
                                        [
                                            'xor',
                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], mid, 1, 14]],
                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], mid, 1, 14]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, [select, ['==', d, 0], ['i64->val', ew], ['i64->val', 0]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_str_probe_h",
            [[root, val], [k, val], [h_in, i64], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [cur_w, i64, ['val->i64', root]],
                    [kw, i64, ['val->i64', k]],
                    [h, i64, h_in],
                    [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]]
                ],
                [
                    while,
                    ['==', [trunc, i32, bm], -1],
                    [
                        'let',
                        [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                        [
                            'if',
                            ['==', ['and', ew, 4], 0],
                            [
                                'if',
                                ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                [
                                    'if',
                                    ['==', mode, 1],
                                    [ret, [load, val, ['i64->ptr', ew], 15]],
                                    [ret, ['if', ['==', mode, 2], ['$alien:sym:true'], ['i64->val', ew]]]
                                ],
                                [tailcall, "rt_w1d_map_str_leaf_slow", ['i64->val', ew], k, mode]
                            ]
                        ],
                        ['set!', cur_w, ew],
                        ['set!', h, [shr, h, 5]],
                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                    ]
                ],
                [
                    'let',
                    [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                            [
                                'if',
                                ['==', ['and', bm, bit], 0],
                                [
                                    'if',
                                    ['!=', [shr, bm, 32], 0],
                                    [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], k, mode],
                                    [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                    [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', ew, 4], 0],
                                    [
                                        'if',
                                        ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                        [
                                            'if',
                                            ['==', mode, 1],
                                            [ret, [load, val, ['i64->ptr', ew], 15]],
                                            [ret, ['if', ['==', mode, 2], ['$alien:sym:true'], ['i64->val', ew]]]
                                        ],
                                        [tailcall, "rt_w1d_map_str_leaf_slow", ['i64->val', ew], k, mode]
                                    ]
                                ],
                                ['set!', cur_w, ew],
                                ['set!', h, [shr, h, 5]],
                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                            ]
                        ]
                    ]
                ],
                [ret, ['if', ['==', mode, 0], ['i64->val', 0], [nil]]]
            ]
        ],
        [
            routine,
            "rt_w1d_map_str_long",
            [[root, val], [k, val], [mode, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [kw, i64, ['val->i64', k]],
                    [h, i64, [call, "rt_w1d_hash_bytes", ['+', kw, 14], [load, i64, ['i64->ptr', kw], 6]]]
                ],
                [tailcall, "rt_w1d_map_str_probe_h", root, k, h, mode]
            ]
        ]
    ].

%% Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_map_get_str`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_08() ->
    [
        [
            routine,
            "rt_w1d_map_get_str",
            [[root, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_map_find_slow", root, k, 1]],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', root]],
                    [kw, i64, ['val->i64', k]],
                    [slen, i64, [load, i64, ['i64->ptr', kw], 6]]
                ],
                ['if', ['u>', slen, 32], [tailcall, "rt_w1d_map_str_long", ['i64->val', rw], ['i64->val', kw], 1]],
                [
                    'let*',
                    [
                        [bm, i64, [load, i64, ['i64->ptr', rw], 3]],
                        [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                        [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                        [h, i64, 0]
                    ],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'let*',
                                [
                                    [a0, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b0, i64, ['xor', [load, i64, ['i64->ptr', kw], 22], sn]],
                                    [h0, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                                    [a1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, -2], h0]],
                                    [b1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', slen, 4],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', kw], 14]], seed]],
                                    [b, i64, ['xor', [zext, i64, [loadx, i32, ['i64->ptr', kw], slen, 1, 10]], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'if',
                                ['>', slen, 0],
                                [
                                    'let*',
                                    [
                                        [
                                            w,
                                            i64,
                                            [
                                                'or',
                                                [zext, i64, [load, i8, ['i64->ptr', kw], 14]],
                                                [
                                                    'or',
                                                    [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, slen, 1], 1, 14]], 8],
                                                    [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]], 16]
                                                ]
                                            ]
                                        ],
                                        [a, i64, ['xor', w, seed]]
                                    ],
                                    ['set!', h, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                ],
                                ['set!', h, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[cur_w, i64, rw], [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                        [
                            'if',
                            ['==', [trunc, i32, bm], -1],
                            [
                                while,
                                ['==', [trunc, i32, bm], -1],
                                [
                                    'let',
                                    [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                    [
                                        'if',
                                        ['==', ['and', ew, 4], 0],
                                        [
                                            'let',
                                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                            [
                                                'if',
                                                ['==', pkw, kw],
                                                [ret, [load, val, ['i64->ptr', ew], 15]],
                                                [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', ew], ['i64->val', kw], pkw]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['and', ew, 4], 0],
                                        [
                                            progn,
                                            ['set!', cur_w, ew],
                                            ['set!', h, [shr, h, 5]],
                                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                        ],
                                        [
                                            'let',
                                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                            ['if', ['==', pkw, kw], [ret, [load, val, ['i64->ptr', ew], 15]]],
                                            ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                                            [
                                                'let',
                                                [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                                ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                                                [
                                                    'if',
                                                    ['u>', kl, 16],
                                                    [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', ew], ['i64->val', kw], pkw]
                                                ],
                                                [
                                                    'if',
                                                    ['>=', kl, 8],
                                                    [
                                                        'let',
                                                        [
                                                            [
                                                                eq,
                                                                b1,
                                                                [
                                                                    '==',
                                                                    [
                                                                        'or',
                                                                        ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                                        ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [ret, [select, eq, [load, val, ['i64->ptr', ew], 15], [nil]]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['>=', kl, 4],
                                                    [
                                                        'let',
                                                        [
                                                            [
                                                                eq,
                                                                b1,
                                                                [
                                                                    '==',
                                                                    [
                                                                        'or',
                                                                        [
                                                                            'xor',
                                                                            [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                                            [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                                        ],
                                                                        [
                                                                            'xor',
                                                                            [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                                            [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [ret, [select, eq, [load, val, ['i64->ptr', ew], 15], [nil]]]
                                                    ]
                                                ],
                                                ['if', ['==', kl, 0], [ret, [load, val, ['i64->ptr', ew], 15]]],
                                                [
                                                    'let',
                                                    [
                                                        [
                                                            d,
                                                            i64,
                                                            [
                                                                'or',
                                                                [
                                                                    'xor',
                                                                    [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                                    [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                                                ],
                                                                [
                                                                    'or',
                                                                    [
                                                                        'xor',
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                                                    ],
                                                                    [
                                                                        'xor',
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [ret, [select, ['==', d, 0], [load, val, ['i64->ptr', ew], 15], [nil]]]
                                                ]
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
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [
                                        'if',
                                        ['!=', [shr, bm, 32], 0],
                                        [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], ['i64->val', kw], 1],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    ['if', ['==', ['and', ew, 4], 0], [progn, ['set!', cur_w, ew], [break]]],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', cur_w], 7]]]],
                            ['if', ['==', pkw, kw], [ret, [load, val, ['i64->ptr', cur_w], 15]]],
                            ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                            [
                                'let',
                                [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                                [
                                    'if',
                                    ['u>', kl, 16],
                                    [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', cur_w], ['i64->val', kw], pkw]
                                ],
                                [
                                    'if',
                                    ['>=', kl, 8],
                                    [
                                        'let',
                                        [
                                            [
                                                eq,
                                                b1,
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                        ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [ret, [select, eq, [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', kl, 4],
                                    [
                                        'let',
                                        [
                                            [
                                                eq,
                                                b1,
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        [
                                                            'xor',
                                                            [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                            [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                        ],
                                                        [
                                                            'xor',
                                                            [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                            [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [ret, [select, eq, [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                                    ]
                                ],
                                ['if', ['==', kl, 0], [ret, [load, val, ['i64->ptr', cur_w], 15]]],
                                [
                                    'let',
                                    [
                                        [
                                            d,
                                            i64,
                                            [
                                                'or',
                                                [
                                                    'xor',
                                                    [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                    [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                                ],
                                                [
                                                    'or',
                                                    [
                                                        'xor',
                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                                    ],
                                                    [
                                                        'xor',
                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [ret, [select, ['==', d, 0], [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_map_has_str`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_09() ->
    [
        [
            routine,
            "rt_w1d_map_has_str",
            [[root, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_map_find_slow", root, k, 2]],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', root]],
                    [kw, i64, ['val->i64', k]],
                    [slen, i64, [load, i64, ['i64->ptr', kw], 6]]
                ],
                ['if', ['u>', slen, 32], [tailcall, "rt_w1d_map_str_long", ['i64->val', rw], ['i64->val', kw], 2]],
                [
                    'let*',
                    [
                        [bm, i64, [load, i64, ['i64->ptr', rw], 3]],
                        [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                        [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                        [h, i64, 0]
                    ],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'let*',
                                [
                                    [a0, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b0, i64, ['xor', [load, i64, ['i64->ptr', kw], 22], sn]],
                                    [h0, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                                    [a1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, -2], h0]],
                                    [b1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', slen, 4],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', kw], 14]], seed]],
                                    [b, i64, ['xor', [zext, i64, [loadx, i32, ['i64->ptr', kw], slen, 1, 10]], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'if',
                                ['>', slen, 0],
                                [
                                    'let*',
                                    [
                                        [
                                            w,
                                            i64,
                                            [
                                                'or',
                                                [zext, i64, [load, i8, ['i64->ptr', kw], 14]],
                                                [
                                                    'or',
                                                    [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, slen, 1], 1, 14]], 8],
                                                    [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]], 16]
                                                ]
                                            ]
                                        ],
                                        [a, i64, ['xor', w, seed]]
                                    ],
                                    ['set!', h, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                ],
                                ['set!', h, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[cur_w, i64, rw], [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                        [
                            'if',
                            ['==', [trunc, i32, bm], -1],
                            [
                                while,
                                ['==', [trunc, i32, bm], -1],
                                [
                                    'let',
                                    [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                    [
                                        'if',
                                        ['==', ['and', ew, 4], 0],
                                        [
                                            'let',
                                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                            [
                                                'if',
                                                ['==', pkw, kw],
                                                [ret, ['$alien:sym:true']],
                                                [tailcall, "rt_w1d_map_str_leaf_has", ['i64->val', kw], pkw]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['and', ew, 4], 0],
                                        [
                                            progn,
                                            ['set!', cur_w, ew],
                                            ['set!', h, [shr, h, 5]],
                                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                        ],
                                        [
                                            'let',
                                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                            ['if', ['==', pkw, kw], [ret, ['$alien:sym:true']]],
                                            ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                                            [
                                                'let',
                                                [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                                ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                                                ['if', ['u>', kl, 16], [tailcall, "rt_w1d_map_str_leaf_has", ['i64->val', kw], pkw]],
                                                [
                                                    'if',
                                                    ['>=', kl, 8],
                                                    [
                                                        'let',
                                                        [
                                                            [
                                                                eq,
                                                                b1,
                                                                [
                                                                    '==',
                                                                    [
                                                                        'or',
                                                                        ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                                        ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['>=', kl, 4],
                                                    [
                                                        'let',
                                                        [
                                                            [
                                                                eq,
                                                                b1,
                                                                [
                                                                    '==',
                                                                    [
                                                                        'or',
                                                                        [
                                                                            'xor',
                                                                            [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                                            [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                                        ],
                                                                        [
                                                                            'xor',
                                                                            [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                                            [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                                                    ]
                                                ],
                                                ['if', ['==', kl, 0], [ret, ['$alien:sym:true']]],
                                                [
                                                    'let',
                                                    [
                                                        [
                                                            d,
                                                            i64,
                                                            [
                                                                'or',
                                                                [
                                                                    'xor',
                                                                    [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                                    [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                                                ],
                                                                [
                                                                    'or',
                                                                    [
                                                                        'xor',
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                                                    ],
                                                                    [
                                                                        'xor',
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [ret, [select, ['==', d, 0], ['$alien:sym:true'], [nil]]]
                                                ]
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
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [
                                        'if',
                                        ['!=', [shr, bm, 32], 0],
                                        [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], ['i64->val', kw], 2],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    ['if', ['==', ['and', ew, 4], 0], [progn, ['set!', cur_w, ew], [break]]],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', cur_w], 7]]]],
                            ['if', ['==', pkw, kw], [ret, ['$alien:sym:true']]],
                            ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                            [
                                'let',
                                [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                                ['if', ['u>', kl, 16], [tailcall, "rt_w1d_map_str_leaf_has", ['i64->val', kw], pkw]],
                                [
                                    'if',
                                    ['>=', kl, 8],
                                    [
                                        'let',
                                        [
                                            [
                                                eq,
                                                b1,
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                        ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', kl, 4],
                                    [
                                        'let',
                                        [
                                            [
                                                eq,
                                                b1,
                                                [
                                                    '==',
                                                    [
                                                        'or',
                                                        [
                                                            'xor',
                                                            [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                            [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                        ],
                                                        [
                                                            'xor',
                                                            [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                            [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [ret, [select, eq, ['$alien:sym:true'], [nil]]]
                                    ]
                                ],
                                ['if', ['==', kl, 0], [ret, ['$alien:sym:true']]],
                                [
                                    'let',
                                    [
                                        [
                                            d,
                                            i64,
                                            [
                                                'or',
                                                [
                                                    'xor',
                                                    [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                    [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                                ],
                                                [
                                                    'or',
                                                    [
                                                        'xor',
                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                                    ],
                                                    [
                                                        'xor',
                                                        [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                        [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [ret, [select, ['==', d, 0], ['$alien:sym:true'], [nil]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_10() ->
    [
        [
            routine,
            "rt_w1d_map_find_str",
            [[root, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_map_find_slow", root, k, 0]],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', root]],
                    [kw, i64, ['val->i64', k]],
                    [slen, i64, [load, i64, ['i64->ptr', kw], 6]]
                ],
                ['if', ['u>', slen, 32], [tailcall, "rt_w1d_map_str_long", ['i64->val', rw], ['i64->val', kw], 0]],
                [
                    'let*',
                    [
                        [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                        [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                        [h, i64, 0]
                    ],
                    [
                        'if',
                        ['>=', slen, 8],
                        [
                            'if',
                            ['<=', slen, 16],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b, i64, ['xor', [load, i64, ['i64->ptr', ['+', kw, slen]], 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'let*',
                                [
                                    [a0, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                    [b0, i64, ['xor', [load, i64, ['i64->ptr', kw], 22], sn]],
                                    [h0, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                                    [a1, i64, ['xor', [load, i64, ['i64->ptr', ['+', kw, slen]], -2], h0]],
                                    [b1, i64, ['xor', [load, i64, ['i64->ptr', ['+', kw, slen]], 6], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', slen, 4],
                            [
                                'let*',
                                [
                                    [a, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', kw], 14]], seed]],
                                    [b, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', ['+', kw, slen]], 10]], sn]]
                                ],
                                ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
                            ],
                            [
                                'if',
                                ['>', slen, 0],
                                [
                                    'let*',
                                    [
                                        [
                                            w,
                                            i64,
                                            [
                                                'or',
                                                [zext, i64, [load, i8, ['i64->ptr', kw], 14]],
                                                [
                                                    'or',
                                                    [shl, [zext, i64, [load, i8, ['i64->ptr', ['+', kw, [shr, slen, 1]]], 14]], 8],
                                                    [shl, [zext, i64, [load, i8, ['i64->ptr', ['+', kw, slen]], 13]], 16]
                                                ]
                                            ]
                                        ],
                                        [a, i64, ['xor', w, seed]]
                                    ],
                                    ['set!', h, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                ],
                                ['set!', h, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [[cur_w, i64, rw], [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]]],
                        [
                            while,
                            ['==', [trunc, i32, bm], -1],
                            [
                                'let',
                                [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                [
                                    'if',
                                    ['==', ['and', ew, 4], 0],
                                    [
                                        'let',
                                        [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                        [
                                            'if',
                                            ['==', pkw, kw],
                                            [ret, ['i64->val', ew]],
                                            [tailcall, "rt_w1d_map_str_leaf_pair", ['i64->val', ew], ['i64->val', kw], pkw]
                                        ]
                                    ]
                                ],
                                ['set!', cur_w, ew],
                                ['set!', h, [shr, h, 5]],
                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                            ]
                        ],
                        [
                            'let',
                            [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let*',
                                    [[cp, ptr, ['i64->ptr', cur_w]], [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    [
                                        'if',
                                        ['==', ['and', bm, bit], 0],
                                        [
                                            'if',
                                            ['!=', [shr, bm, 32], 0],
                                            [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], ['i64->val', kw], 0],
                                            [ret, ['i64->val', 0]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, cp, slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                'let',
                                                [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                                [
                                                    'if',
                                                    ['==', pkw, kw],
                                                    [ret, ['i64->val', ew]],
                                                    [tailcall, "rt_w1d_map_str_leaf_pair", ['i64->val', ew], ['i64->val', kw], pkw]
                                                ]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_find_pair",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                ['if', ['==', cur_w, 7], [ret, ['i64->val', 0]]],
                [
                    'let*',
                    [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                    [
                        'if',
                        ['==', tg, 3],
                        ['set!', h, [load, i64, ['i64->ptr', kw], 13]],
                        [
                            'if',
                            ['u<=', ['and', ['+', kw, 1], 7], 1],
                            [
                                'let*',
                                [
                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                    [x, i64, ['xor', kw, seed]],
                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                ],
                                ['set!', h, ['xor', z, [shr, z, 31]]]
                            ],
                            [
                                'if',
                                ['==', tg, 2],
                                [tailcall, "rt_w1d_map_find_str", ['i64->val', cur_w], k],
                                [tailcall, "rt_w1d_map_find_slow", ['i64->val', cur_w], k, 0]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let*',
                                [
                                    [cp, ptr, ['i64->ptr', cur_w]],
                                    [bm, i64, [load, i64, cp, 3]],
                                    [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [
                                        'if',
                                        ['!=', [shr, bm, 32], 0],
                                        [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 0],
                                        [ret, ['i64->val', 0]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, cp, slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', ew, 4], 0],
                                        [
                                            'if',
                                            ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                            [ret, ['i64->val', ew]],
                                            [ret, ['i64->val', 0]]
                                        ]
                                    ],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', 0]]
                ]
            ]
        ]
    ].

%% Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_11() ->
    [
        [
            routine,
            "rt_w1d_hnode_no_nan",
            [[hn, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hdr, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0]],
                    [ns, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                            [ew, i64, ['val->i64', el]]
                        ],
                        [
                            'if',
                            ['==', ['and', ew, 7], 1],
                            [
                                'let*',
                                [
                                    [pp, ptr, ['i64->ptr', ['-', ew, 1]]],
                                    [kw, i64, ['val->i64', [load, val, pp, 8]]],
                                    [vw, i64, ['val->i64', [load, val, pp, 16]]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', kw, 3], 1],
                                    [
                                        'if',
                                        ['==', ['and', kw, 7], 1],
                                        [ret, 2],
                                        [
                                            'let*',
                                            [[kp, ptr, ['i64->ptr', ['-', kw, 5]]], [ksub, i64, ['and', [load, i64, kp, 0], 248]]],
                                            [
                                                'if',
                                                ['==', ksub, 216],
                                                ['let', [[fv, f64, [load, f64, kp, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', ksub, 56],
                                                        ['==', ksub, 88],
                                                        ['==', ksub, 104],
                                                        ['==', ksub, 120],
                                                        ['==', ksub, 168],
                                                        ['==', ksub, 232]
                                                    ],
                                                    [ret, 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', ['and', vw, 3], 1],
                                    [
                                        'if',
                                        ['==', ['and', vw, 7], 1],
                                        [ret, 2],
                                        [
                                            'let*',
                                            [[vp, ptr, ['i64->ptr', ['-', vw, 5]]], [vsub, i64, ['and', [load, i64, vp, 0], 248]]],
                                            [
                                                'if',
                                                ['==', vsub, 216],
                                                ['let', [[fv, f64, [load, f64, vp, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', vsub, 56],
                                                        ['==', vsub, 88],
                                                        ['==', vsub, 104],
                                                        ['==', vsub, 120],
                                                        ['==', vsub, 168],
                                                        ['==', vsub, 232]
                                                    ],
                                                    [ret, 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['let', [[r, i64, [call, "rt_w1d_hnode_no_nan", el]]], ['if', ['!=', r, 1], [ret, r]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_no_nan_sb",
            [[hn, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hdr, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0]],
                    [ns, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    ['call-void', "rt_w1d_sb_charge", 1],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                            [ew, i64, ['val->i64', el]]
                        ],
                        [
                            'if',
                            ['==', ['and', ew, 7], 1],
                            [
                                'let*',
                                [
                                    [pp, ptr, ['i64->ptr', ['-', ew, 1]]],
                                    [kw, i64, ['val->i64', [load, val, pp, 8]]],
                                    [vw, i64, ['val->i64', [load, val, pp, 16]]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', kw, 3], 1],
                                    [
                                        'if',
                                        ['==', ['and', kw, 7], 1],
                                        [ret, 2],
                                        [
                                            'let*',
                                            [[kp, ptr, ['i64->ptr', ['-', kw, 5]]], [ksub, i64, ['and', [load, i64, kp, 0], 248]]],
                                            [
                                                'if',
                                                ['==', ksub, 216],
                                                ['let', [[fv, f64, [load, f64, kp, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', ksub, 56],
                                                        ['==', ksub, 88],
                                                        ['==', ksub, 104],
                                                        ['==', ksub, 120],
                                                        ['==', ksub, 168],
                                                        ['==', ksub, 232]
                                                    ],
                                                    [ret, 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', ['and', vw, 3], 1],
                                    [
                                        'if',
                                        ['==', ['and', vw, 7], 1],
                                        [ret, 2],
                                        [
                                            'let*',
                                            [[vp, ptr, ['i64->ptr', ['-', vw, 5]]], [vsub, i64, ['and', [load, i64, vp, 0], 248]]],
                                            [
                                                'if',
                                                ['==', vsub, 216],
                                                ['let', [[fv, f64, [load, f64, vp, 8]]], ['if', ['not', ['f-ord', fv, fv]], [ret, 0]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', vsub, 56],
                                                        ['==', vsub, 88],
                                                        ['==', vsub, 104],
                                                        ['==', vsub, 120],
                                                        ['==', vsub, 168],
                                                        ['==', vsub, 232]
                                                    ],
                                                    [ret, 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['let', [[r, i64, [call, "rt_w1d_hnode_no_nan_sb", el]]], ['if', ['!=', r, 1], [ret, r]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_b_make_map",
            nil,
            '->',
            [val],
            [attrs, noguard],
            [ret, ['i64->val', ['or', ['val->i64', [data, "rt_d_empty_map_raw"]], 5]]]
        ],
        [
            routine,
            "rt_b_mapp",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [ret, [select, ['==', [load, i64, ['i64->ptr', w], -5], 6312], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_map_len",
            [[m, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                ['if', ['!=', [load, i64, ['i64->ptr', w], -5], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', w], 3], 3]]]
            ]
        ]
    ].

%% Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
%% (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
% local
xa_air_rt_w1d_hamt_part_11b() ->
    [
        [
            routine,
            "rt_w1d_hnode_eq_leaf",
            [[el1, val], [el2, val], ['rem', i64], [slim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [k1, val, [load, val, ['i64->ptr', ['-', ['val->i64', el1], 1]], 8]],
                    [k2, val, [load, val, ['i64->ptr', ['-', ['val->i64', el2], 1]], 8]],
                    [kw1, i64, ['val->i64', k1]],
                    [kw2, i64, ['val->i64', k2]]
                ],
                [
                    'if',
                    ['==', kw1, kw2],
                    ['if', ['==', ['and', kw1, 3], 1], ['if', ['==', [call, "rt_w1d_eq_self_fast", kw1], 0], [ret, 0]]],
                    [
                        'let',
                        [[tk1, i64, ['and', kw1, 7]]],
                        [
                            'if',
                            ['or', ['!=', tk1, ['and', kw2, 7]], ['==', tk1, 0], ['==', tk1, 3], ['==', tk1, 4], ['==', tk1, 7]],
                            [ret, 0]
                        ],
                        [
                            'let',
                            [[eq, i64, [call, "rt_w1d_key_eq_rem", k1, k2, 1025, slim]]],
                            ['if', ['==', eq, 0], [ret, 0]],
                            [
                                'if',
                                ['==', eq, 2],
                                ['if', ['!=', [call, "rt_val_hash", k1], [call, "rt_val_hash", k2]], [ret, 0], [ret, 2]]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [v1, val, [load, val, ['i64->ptr', ['-', ['val->i64', el1], 1]], 16]],
                        [v2, val, [load, val, ['i64->ptr', ['-', ['val->i64', el2], 1]], 16]],
                        [vw1, i64, ['val->i64', v1]],
                        [vw2, i64, ['val->i64', v2]]
                    ],
                    [
                        'if',
                        ['==', vw1, vw2],
                        ['if', ['!=', ['and', vw1, 3], 1], [ret, 1], [tailcall, "rt_w1d_eq_self_fast", vw1]]
                    ],
                    [
                        'let',
                        [[tv1, i64, ['and', vw1, 7]]],
                        [
                            'if',
                            ['or', ['!=', tv1, ['and', vw2, 7]], ['==', tv1, 0], ['==', tv1, 3], ['==', tv1, 4], ['==', tv1, 7]],
                            [ret, 0]
                        ],
                        [
                            'if',
                            ['and', ['==', tv1, 2], ['!=', ['tc-load', sandbox], 2]],
                            [
                                'let',
                                [[la, i64, [load, i64, ['i64->ptr', vw1], 6]]],
                                ['if', ['!=', la, [load, i64, ['i64->ptr', vw2], 6]], [ret, 0]],
                                [tailcall, "rt_w1d_eq_bytes_raw", ['+', vw1, 14], la, ['+', vw2, 14], la]
                            ]
                        ],
                        [tailcall, "rt_w1d_eq_rec", v1, v2, ['or', 'rem', 1], slim]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_eq_coll",
            [[hn1, val], [hn2, val], ['rem', i64], [slim, i64], [sb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns1, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn1], 5]], 0], 8], 16], 3]],
                    [ns2, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn2], 5]], 0], 8], 16], 3]]
                ],
                ['if', ['!=', ns1, ns2], [ret, 0]],
                [
                    'let',
                    [[und, i64, 0], [i, i64, 0]],
                    [
                        while,
                        ['<', i, ns1],
                        ['if', ['!=', sb, 0], ['call-void', "rt_w1d_sb_charge", 1]],
                        [
                            'let*',
                            [
                                [el1, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn1], 5]], i, 8, 16]],
                                [k1, val, [load, val, ['i64->ptr', ['-', ['val->i64', el1], 1]], 8]],
                                [v1, val, [load, val, ['i64->ptr', ['-', ['val->i64', el1], 1]], 16]],
                                [found, i64, 0],
                                [saw_u, i64, 0],
                                [j, i64, 0]
                            ],
                            [
                                while,
                                ['<', j, ns2],
                                ['if', ['and', ['!=', sb, 0], ['==', ['and', j, 63], 63]], ['call-void', "rt_w1d_sb_charge", 1]],
                                [
                                    'let*',
                                    [
                                        [el2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn2], 5]], j, 8, 16]],
                                        [k2, val, [load, val, ['i64->ptr', ['-', ['val->i64', el2], 1]], 8]],
                                        [eq, i64, [call, "rt_w1d_key_eq_rem", k1, k2, 1025, slim]]
                                    ],
                                    [
                                        'if',
                                        ['==', eq, 1],
                                        [
                                            'let*',
                                            [
                                                [v2, val, [load, val, ['i64->ptr', ['-', ['val->i64', el2], 1]], 16]],
                                                [vr, i64, [call, "rt_w1d_eq_rec", v1, v2, ['or', 'rem', 1], slim]]
                                            ],
                                            ['if', ['==', vr, 0], [ret, 0]],
                                            ['if', ['==', vr, 2], ['set!', und, 1]],
                                            ['set!', found, 1],
                                            [break]
                                        ]
                                    ],
                                    ['if', ['==', eq, 2], ['set!', saw_u, 1]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ],
                            ['if', ['==', found, 0], ['if', ['!=', saw_u, 0], ['set!', und, 1], [ret, 0]]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['==', und, 0], [ret, 1]],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2]],
                    ['call-void', "rt_err_depth"],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
%% (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
% local
xa_air_rt_w1d_hamt_part_11c() ->
    [
        [
            routine,
            "rt_w1d_hnode_eq",
            [[hn1, val], [hn2, val], ['rem', i64], [slim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', ['val->i64', hn1], ['val->i64', hn2]],
                [
                    'let',
                    [[r, i64, [call, "rt_w1d_hnode_no_nan", hn1]]],
                    ['if', ['!=', r, 2], [ret, r]],
                    [tailcall, "rt_w1d_has_nan_eq", ['val->i64', hn1]]
                ]
            ],
            [
                'let*',
                [
                    [p1, ptr, ['i64->ptr', ['-', ['val->i64', hn1], 5]]],
                    [p2, ptr, ['i64->ptr', ['-', ['val->i64', hn2], 5]]],
                    [bm1, i64, [load, i64, p1, 8]],
                    [bm2, i64, [load, i64, p2, 8]]
                ],
                ['if', ['!=', bm1, bm2], [ret, 0]],
                ['if', ['!=', [shr, bm1, 32], 0], [tailcall, "rt_w1d_hnode_eq_coll", hn1, hn2, 'rem', slim, 0]],
                [
                    'let',
                    [
                        [ns, i64, [shr, ['-', [shr, [load, i64, p1, 0], 8], 16], 3]],
                        [has_same, i64, 0],
                        [und, i64, 0],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, ns],
                        [
                            'let*',
                            [
                                [el1, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn1], 5]], i, 8, 16]],
                                [el2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn2], 5]], i, 8, 16]],
                                [ew1, i64, ['val->i64', el1]],
                                [ew2, i64, ['val->i64', el2]]
                            ],
                            [
                                'if',
                                ['==', ew1, ew2],
                                ['set!', has_same, 1],
                                [
                                    'let',
                                    [[t1, i64, ['and', ew1, 7]]],
                                    ['if', ['!=', t1, ['and', ew2, 7]], [ret, 0]],
                                    [
                                        'let',
                                        [
                                            [
                                                r,
                                                i64,
                                                [
                                                    'if',
                                                    ['==', t1, 1],
                                                    [call, "rt_w1d_hnode_eq_leaf", el1, el2, 'rem', slim],
                                                    [call, "rt_w1d_hnode_eq", el1, el2, ['or', 'rem', 1], slim]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', r, 0], [ret, 0]],
                                        ['if', ['==', r, 2], ['set!', und, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['!=', has_same, 0],
                        [
                            'let',
                            [[j, i64, 0]],
                            [
                                while,
                                ['<', j, ns],
                                [
                                    'let*',
                                    [
                                        [el1, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn1], 5]], j, 8, 16]],
                                        [el2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn2], 5]], j, 8, 16]],
                                        [ew1, i64, ['val->i64', el1]]
                                    ],
                                    [
                                        'if',
                                        ['==', ew1, ['val->i64', el2]],
                                        [
                                            'if',
                                            ['==', ['and', ew1, 7], 1],
                                            [
                                                'let*',
                                                [
                                                    [pp, ptr, ['i64->ptr', ['-', ew1, 1]]],
                                                    [kw, i64, ['val->i64', [load, val, pp, 8]]],
                                                    [vw, i64, ['val->i64', [load, val, pp, 16]]]
                                                ],
                                                ['if', ['==', ['and', kw, 3], 1], ['if', ['==', [call, "rt_w1d_eq_self_fast", kw], 0], [ret, 0]]],
                                                ['if', ['==', ['and', vw, 3], 1], ['if', ['==', [call, "rt_w1d_eq_self_fast", vw], 0], [ret, 0]]]
                                            ],
                                            [
                                                'let',
                                                [[r, i64, [call, "rt_w1d_hnode_no_nan", el1]]],
                                                ['if', ['==', r, 0], [ret, 0]],
                                                ['if', ['==', r, 2], ['if', ['==', [call, "rt_w1d_has_nan_eq", ew1], 0], [ret, 0]]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ]
                    ],
                    ['if', ['==', und, 0], [ret, 1]],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2]],
                    ['call-void', "rt_err_depth"],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_eq_sb",
            [[hn1, val], [hn2, val], ['rem', i64], [slim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', ['val->i64', hn1], ['val->i64', hn2]],
                [
                    'let',
                    [[r, i64, [call, "rt_w1d_hnode_no_nan_sb", hn1]]],
                    ['if', ['!=', r, 2], [ret, r]],
                    [tailcall, "rt_w1d_has_nan_eq", ['val->i64', hn1]]
                ]
            ],
            [
                'let*',
                [
                    [p1, ptr, ['i64->ptr', ['-', ['val->i64', hn1], 5]]],
                    [p2, ptr, ['i64->ptr', ['-', ['val->i64', hn2], 5]]],
                    [bm1, i64, [load, i64, p1, 8]],
                    [bm2, i64, [load, i64, p2, 8]]
                ],
                ['if', ['!=', bm1, bm2], [ret, 0]],
                ['if', ['!=', [shr, bm1, 32], 0], [tailcall, "rt_w1d_hnode_eq_coll", hn1, hn2, 'rem', slim, 1]],
                [
                    'let',
                    [
                        [ns, i64, [shr, ['-', [shr, [load, i64, p1, 0], 8], 16], 3]],
                        [has_same, i64, 0],
                        [und, i64, 0],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, ns],
                        ['call-void', "rt_w1d_sb_charge", 1],
                        [
                            'let*',
                            [
                                [el1, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn1], 5]], i, 8, 16]],
                                [el2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn2], 5]], i, 8, 16]],
                                [ew1, i64, ['val->i64', el1]],
                                [ew2, i64, ['val->i64', el2]]
                            ],
                            [
                                'if',
                                ['==', ew1, ew2],
                                ['set!', has_same, 1],
                                [
                                    'let',
                                    [[t1, i64, ['and', ew1, 7]]],
                                    ['if', ['!=', t1, ['and', ew2, 7]], [ret, 0]],
                                    [
                                        'let',
                                        [
                                            [
                                                r,
                                                i64,
                                                [
                                                    'if',
                                                    ['==', t1, 1],
                                                    [call, "rt_w1d_hnode_eq_leaf", el1, el2, 'rem', slim],
                                                    [call, "rt_w1d_hnode_eq_sb", el1, el2, ['or', 'rem', 1], slim]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', r, 0], [ret, 0]],
                                        ['if', ['==', r, 2], ['set!', und, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['!=', has_same, 0],
                        [
                            'let',
                            [[j, i64, 0]],
                            [
                                while,
                                ['<', j, ns],
                                [
                                    'let*',
                                    [
                                        [el1, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn1], 5]], j, 8, 16]],
                                        [el2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn2], 5]], j, 8, 16]],
                                        [ew1, i64, ['val->i64', el1]]
                                    ],
                                    [
                                        'if',
                                        ['==', ew1, ['val->i64', el2]],
                                        [
                                            'if',
                                            ['==', ['and', ew1, 7], 1],
                                            [
                                                'let*',
                                                [
                                                    [pp, ptr, ['i64->ptr', ['-', ew1, 1]]],
                                                    [kw, i64, ['val->i64', [load, val, pp, 8]]],
                                                    [vw, i64, ['val->i64', [load, val, pp, 16]]]
                                                ],
                                                ['if', ['==', ['and', kw, 3], 1], ['if', ['==', [call, "rt_w1d_eq_self_fast", kw], 0], [ret, 0]]],
                                                ['if', ['==', ['and', vw, 3], 1], ['if', ['==', [call, "rt_w1d_eq_self_fast", vw], 0], [ret, 0]]]
                                            ],
                                            [
                                                'let',
                                                [[r, i64, [call, "rt_w1d_hnode_no_nan_sb", el1]]],
                                                ['if', ['==', r, 0], [ret, 0]],
                                                ['if', ['==', r, 2], ['if', ['==', [call, "rt_w1d_has_nan_eq", ew1], 0], [ret, 0]]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ]
                        ]
                    ],
                    ['if', ['==', und, 0], [ret, 1]],
                    ['if', ['!=', ['and', 'rem', 1], 0], [ret, 2]],
                    ['call-void', "rt_err_depth"],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_12() ->
    [
        [
            routine,
            "rt_b_map_get_raw",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                ['if', ['==', cur_w, 7], [ret, [nil]]],
                [
                    'let*',
                    [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                    ['if', ['==', tg, 2], [tailcall, "rt_w1d_map_get_str", ['i64->val', cur_w], k]],
                    [
                        'let',
                        [[bm, i64, [load, i64, ['i64->ptr', cur_w], 3]]],
                        [
                            'if',
                            ['u<=', ['and', ['+', kw, 1], 7], 1],
                            [
                                'let*',
                                [
                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                    [x, i64, ['xor', kw, seed]],
                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                ],
                                ['set!', h, ['xor', z, [shr, z, 31]]]
                            ],
                            [
                                'if',
                                ['==', tg, 3],
                                ['set!', h, [load, i64, ['i64->ptr', kw], 13]],
                                [tailcall, "rt_w1d_map_find_slow", ['i64->val', cur_w], k, 1]
                            ]
                        ],
                        [
                            'let',
                            [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                            [
                                'if',
                                ['==', [trunc, i32, bm], -1],
                                [
                                    while,
                                    ['==', [trunc, i32, bm], -1],
                                    [
                                        'let',
                                        [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                'let',
                                                [
                                                    [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                                ],
                                                [ret, [select, hit, v, [nil]]]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', ['and', ew, 4], 0],
                                            [
                                                progn,
                                                ['set!', cur_w, ew],
                                                ['set!', h, [shr, h, 5]],
                                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                            ],
                                            [
                                                'let',
                                                [
                                                    [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                                ],
                                                [ret, [select, hit, v, [nil]]]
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
                                    [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    [
                                        'if',
                                        ['==', ['and', bm, bit], 0],
                                        [
                                            'if',
                                            ['!=', [shr, bm, 32], 0],
                                            [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 1],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                'let',
                                                [
                                                    [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                                ],
                                                [ret, [select, hit, v, [nil]]]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, [nil]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_map_has_raw",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                ['if', ['==', cur_w, 7], [ret, [nil]]],
                [
                    'let*',
                    [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                    ['if', ['==', tg, 2], [tailcall, "rt_w1d_map_has_str", ['i64->val', cur_w], k]],
                    [
                        'let',
                        [[bm, i64, [load, i64, ['i64->ptr', cur_w], 3]]],
                        [
                            'if',
                            ['u<=', ['and', ['+', kw, 1], 7], 1],
                            [
                                'let*',
                                [
                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                    [x, i64, ['xor', kw, seed]],
                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                ],
                                ['set!', h, ['xor', z, [shr, z, 31]]]
                            ],
                            [
                                'if',
                                ['==', tg, 3],
                                ['set!', h, [load, i64, ['i64->ptr', kw], 13]],
                                [tailcall, "rt_w1d_map_find_slow", ['i64->val', cur_w], k, 2]
                            ]
                        ],
                        [
                            'let',
                            [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                            [
                                'if',
                                ['==', [trunc, i32, bm], -1],
                                [
                                    while,
                                    ['==', [trunc, i32, bm], -1],
                                    [
                                        'let',
                                        [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                ret,
                                                [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', ['and', ew, 4], 0],
                                            [
                                                progn,
                                                ['set!', cur_w, ew],
                                                ['set!', h, [shr, h, 5]],
                                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                            ],
                                            [
                                                ret,
                                                [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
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
                                    [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    [
                                        'if',
                                        ['==', ['and', bm, bit], 0],
                                        [
                                            'if',
                                            ['!=', [shr, bm, 32], 0],
                                            [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 2],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                ret,
                                                [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, [nil]]
                    ]
                ]
            ]
        ]
    ].

%% Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_get`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_13() ->
    [
        [
            routine,
            "rt_b_map_get",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                ['if', ['!=', [load, i64, ['i64->ptr', w], -5], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                [tailcall, "rt_b_map_get_raw", m, k]
            ]
        ]
    ].

%% Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_14() ->
    [
        [
            routine,
            "rt_b_map_has",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                ['if', ['!=', [load, i64, ['i64->ptr', w], -5], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                [tailcall, "rt_b_map_has_raw", m, k]
            ]
        ],
        [
            routine,
            "rt_w1d_map_sym_find",
            [[m, val], [symk, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[kw, i64, ['val->i64', symk]]],
                ['if', ['!=', ['and', kw, 7], 3], [tailcall, "rt_w1d_map_find_pair", m, ['i64->val', kw]]],
                [
                    'let',
                    [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                    ['if', ['==', cur_w, 7], [ret, ['i64->val', 0]]],
                    [
                        'let',
                        [[h, i64, [load, i64, ['i64->ptr', kw], 13]], [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]]],
                        [
                            while,
                            ['==', [trunc, i32, bm], -1],
                            [
                                'let',
                                [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                [
                                    'if',
                                    ['==', ['and', ew, 4], 0],
                                    [
                                        'if',
                                        ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                        [ret, ['i64->val', ew]],
                                        [ret, ['i64->val', 0]]
                                    ]
                                ],
                                ['set!', cur_w, ew],
                                ['set!', h, [shr, h, 5]],
                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                            ]
                        ],
                        [
                            'let',
                            [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let',
                                    [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                    [
                                        'if',
                                        ['==', ['and', bm, bit], 0],
                                        [
                                            'if',
                                            ['!=', [shr, bm, 32], 0],
                                            [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 0],
                                            [ret, ['i64->val', 0]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                            [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                        ],
                                        [
                                            'if',
                                            ['==', ['and', ew, 4], 0],
                                            [
                                                'if',
                                                ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                                [ret, ['i64->val', ew]],
                                                [ret, ['i64->val', 0]]
                                            ]
                                        ],
                                        ['set!', cur_w, ew],
                                        ['set!', h, [shr, h, 5]],
                                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', 0]]
                ]
            ]
        ]
    ].

%% Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_15() ->
    [
        [
            routine,
            "rt_b_map_get_sym_raw",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[kw, i64, ['val->i64', k]]],
                ['if', ['!=', ['and', kw, 7], 3], [tailcall, "rt_b_map_get_raw", m, ['i64->val', kw]]],
                [
                    'let',
                    [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                    ['if', ['==', cur_w, 7], [ret, [nil]]],
                    [
                        'let',
                        [
                            [h, i64, [load, i64, ['i64->ptr', kw], 13]],
                            [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]],
                            [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                        ],
                        [
                            'if',
                            ['!=', [trunc, i32, bm], -1],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['and', ew, 4], 0],
                                        [
                                            progn,
                                            ['set!', cur_w, ew],
                                            ['set!', h, [shr, h, 5]],
                                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                        ],
                                        [
                                            'let',
                                            [
                                                [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                                [v, val, [load, val, ['i64->ptr', ew], 15]]
                                            ],
                                            [ret, [select, hit, v, [nil]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                [
                                    'if',
                                    ['==', ['and', ew, 4], 0],
                                    [
                                        'let',
                                        [
                                            [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                            [v, val, [load, val, ['i64->ptr', ew], 15]]
                                        ],
                                        [ret, [select, hit, v, [nil]]]
                                    ]
                                ],
                                ['set!', cur_w, ew],
                                ['set!', h, [shr, h, 5]],
                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                            ]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [
                                        'if',
                                        ['!=', [shr, bm, 32], 0],
                                        [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 1],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', ew, 4], 0],
                                        [
                                            'let',
                                            [
                                                [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                                [v, val, [load, val, ['i64->ptr', ew], 15]]
                                            ],
                                            [ret, [select, hit, v, [nil]]]
                                        ]
                                    ],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ]
                        ],
                        [ret, [nil]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_map_has_sym_raw",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[kw, i64, ['val->i64', k]]],
                ['if', ['!=', ['and', kw, 7], 3], [tailcall, "rt_b_map_has_raw", m, ['i64->val', kw]]],
                [
                    'let',
                    [[cur_w, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]]],
                    ['if', ['==', cur_w, 7], [ret, [nil]]],
                    [
                        'let',
                        [
                            [h, i64, [load, i64, ['i64->ptr', kw], 13]],
                            [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]],
                            [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                        ],
                        [
                            'if',
                            ['!=', [trunc, i32, bm], -1],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['and', ew, 4], 0],
                                        [
                                            progn,
                                            ['set!', cur_w, ew],
                                            ['set!', h, [shr, h, 5]],
                                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                        ],
                                        [
                                            ret,
                                            [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                                [
                                    'if',
                                    ['==', ['and', ew, 4], 0],
                                    [
                                        ret,
                                        [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
                                    ]
                                ],
                                ['set!', cur_w, ew],
                                ['set!', h, [shr, h, 5]],
                                ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                            ]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [
                                        'if',
                                        ['!=', [shr, bm, 32], 0],
                                        [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 2],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                        [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', ew, 4], 0],
                                        [
                                            ret,
                                            [select, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw], ['$alien:sym:true'], [nil]]
                                        ]
                                    ],
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ]
                            ]
                        ],
                        [ret, [nil]]
                    ]
                ]
            ]
        ]
    ].

%% Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
% local
xa_air_rt_w1d_hamt_part_15b() ->
    [
        [
            routine,
            "rt_b_map_get_id_sub",
            [[node, val], [k, val], [h0, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [cur_w, i64, ['val->i64', node]],
                    [kw, i64, ['val->i64', k]],
                    [h, i64, [shr, h0, 5]],
                    [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]],
                    [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                ],
                [
                    'if',
                    ['!=', [trunc, i32, bm], -1],
                    [
                        'let',
                        [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                        [
                            'if',
                            ['==', ['and', bm, bit], 0],
                            [
                                'if',
                                ['!=', [shr, bm, 32], 0],
                                [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 1],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                            ],
                            [
                                'if',
                                ['!=', ['and', ew, 4], 0],
                                [
                                    progn,
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ],
                                [
                                    'let',
                                    [
                                        [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                        [v, val, [load, val, ['i64->ptr', ew], 15]]
                                    ],
                                    [ret, [select, hit, v, [nil]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                        [
                            'if',
                            ['==', ['and', ew, 4], 0],
                            [
                                'let',
                                [
                                    [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                    [v, val, [load, val, ['i64->ptr', ew], 15]]
                                ],
                                [ret, [select, hit, v, [nil]]]
                            ]
                        ],
                        ['set!', cur_w, ew],
                        ['set!', h, [shr, h, 5]],
                        ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                    ]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                        [
                            'if',
                            ['==', ['and', bm, bit], 0],
                            [
                                'if',
                                ['!=', [shr, bm, 32], 0],
                                [tailcall, "rt_w1d_map_id_coll", ['i64->val', cur_w], kw, 1],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                            ],
                            [
                                'if',
                                ['==', ['and', ew, 4], 0],
                                [
                                    'let',
                                    [
                                        [hit, b1, ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw]],
                                        [v, val, [load, val, ['i64->ptr', ew], 15]]
                                    ],
                                    [ret, [select, hit, v, [nil]]]
                                ]
                            ],
                            ['set!', cur_w, ew],
                            ['set!', h, [shr, h, 5]],
                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                        ]
                    ]
                ],
                [ret, [nil]]
            ]
        ]
    ].

%% Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
% local
xa_air_rt_w1d_hamt_part_15c() ->
    [
        [
            routine,
            "rt_b_map_get_str_sub",
            [[node, val], [k, val], [h0, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [cur_w, i64, ['val->i64', node]],
                    [kw, i64, ['val->i64', k]],
                    [h, i64, [shr, h0, 5]],
                    [bm, i64, [load, i64, ['i64->ptr', cur_w], 3]],
                    [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                ],
                [
                    'if',
                    ['==', [trunc, i32, bm], -1],
                    [
                        while,
                        ['==', [trunc, i32, bm], -1],
                        [
                            'let',
                            [[ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], ['and', h, 31], 8, 11]]]],
                            [
                                'if',
                                ['==', ['and', ew, 4], 0],
                                [
                                    'let',
                                    [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                    [
                                        'if',
                                        ['==', pkw, kw],
                                        [ret, [load, val, ['i64->ptr', ew], 15]],
                                        [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', ew], ['i64->val', kw], pkw]
                                    ]
                                ]
                            ],
                            ['set!', cur_w, ew],
                            ['set!', h, [shr, h, 5]],
                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                        ]
                    ],
                    [
                        'let',
                        [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                        [
                            'if',
                            ['==', ['and', bm, bit], 0],
                            [
                                'if',
                                ['!=', [shr, bm, 32], 0],
                                [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], ['i64->val', kw], 1],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                            ],
                            [
                                'if',
                                ['!=', ['and', ew, 4], 0],
                                [
                                    progn,
                                    ['set!', cur_w, ew],
                                    ['set!', h, [shr, h, 5]],
                                    ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                                ],
                                [
                                    'let',
                                    [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]]],
                                    ['if', ['==', pkw, kw], [ret, [load, val, ['i64->ptr', ew], 15]]],
                                    ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                                    [
                                        'let',
                                        [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                        ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                                        [
                                            'if',
                                            ['u>', kl, 16],
                                            [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', ew], ['i64->val', kw], pkw]
                                        ],
                                        [
                                            'if',
                                            ['>=', kl, 8],
                                            [
                                                'let',
                                                [
                                                    [
                                                        eq,
                                                        b1,
                                                        [
                                                            '==',
                                                            [
                                                                'or',
                                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                                ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [ret, [select, eq, [load, val, ['i64->ptr', ew], 15], [nil]]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['>=', kl, 4],
                                            [
                                                'let',
                                                [
                                                    [
                                                        eq,
                                                        b1,
                                                        [
                                                            '==',
                                                            [
                                                                'or',
                                                                [
                                                                    'xor',
                                                                    [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                                    [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                                ],
                                                                [
                                                                    'xor',
                                                                    [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                                    [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                                ]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [ret, [select, eq, [load, val, ['i64->ptr', ew], 15], [nil]]]
                                            ]
                                        ],
                                        ['if', ['==', kl, 0], [ret, [load, val, ['i64->ptr', ew], 15]]],
                                        [
                                            'let',
                                            [
                                                [
                                                    d,
                                                    i64,
                                                    [
                                                        'or',
                                                        [
                                                            'xor',
                                                            [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                            [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                                        ],
                                                        [
                                                            'or',
                                                            [
                                                                'xor',
                                                                [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                                [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                                            ],
                                                            [
                                                                'xor',
                                                                [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                                [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [ret, [select, ['==', d, 0], [load, val, ['i64->ptr', ew], 15], [nil]]]
                                        ]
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
                        [[bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]]],
                        [
                            'if',
                            ['==', ['and', bm, bit], 0],
                            [
                                'if',
                                ['!=', [shr, bm, 32], 0],
                                [tailcall, "rt_w1d_map_str_coll", ['i64->val', cur_w], ['i64->val', kw], 1],
                                [ret, [nil]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                                [ew, i64, ['val->i64', [loadx, val, ['i64->ptr', cur_w], slot_idx, 8, 11]]]
                            ],
                            ['if', ['==', ['and', ew, 4], 0], [progn, ['set!', cur_w, ew], [break]]],
                            ['set!', cur_w, ew],
                            ['set!', h, [shr, h, 5]],
                            ['set!', bm, [load, i64, ['i64->ptr', cur_w], 3]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[pkw, i64, ['val->i64', [load, val, ['i64->ptr', cur_w], 7]]]],
                    ['if', ['==', pkw, kw], [ret, [load, val, ['i64->ptr', cur_w], 15]]],
                    ['if', ['!=', ['and', pkw, 7], 2], [ret, [nil]]],
                    [
                        'let',
                        [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                        ['if', ['!=', [load, i64, ['i64->ptr', pkw], 6], kl], [ret, [nil]]],
                        [
                            'if',
                            ['u>', kl, 16],
                            [tailcall, "rt_w1d_map_str_leaf_get", ['i64->val', cur_w], ['i64->val', kw], pkw]
                        ],
                        [
                            'if',
                            ['>=', kl, 8],
                            [
                                'let',
                                [
                                    [
                                        eq,
                                        b1,
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], kl, 1, 6], [loadx, i64, ['i64->ptr', kw], kl, 1, 6]]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [ret, [select, eq, [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', kl, 4],
                            [
                                'let',
                                [
                                    [
                                        eq,
                                        b1,
                                        [
                                            '==',
                                            [
                                                'or',
                                                [
                                                    'xor',
                                                    [zext, i64, [load, i32, ['i64->ptr', pkw], 14]],
                                                    [zext, i64, [load, i32, ['i64->ptr', kw], 14]]
                                                ],
                                                [
                                                    'xor',
                                                    [zext, i64, [loadx, i32, ['i64->ptr', pkw], kl, 1, 10]],
                                                    [zext, i64, [loadx, i32, ['i64->ptr', kw], kl, 1, 10]]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [ret, [select, eq, [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                            ]
                        ],
                        ['if', ['==', kl, 0], [ret, [load, val, ['i64->ptr', cur_w], 15]]],
                        [
                            'let',
                            [
                                [
                                    d,
                                    i64,
                                    [
                                        'or',
                                        [
                                            'xor',
                                            [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                            [zext, i64, [load, i8, ['i64->ptr', kw], 14]]
                                        ],
                                        [
                                            'or',
                                            [
                                                'xor',
                                                [zext, i64, [loadx, i8, ['i64->ptr', pkw], kl, 1, 13]],
                                                [zext, i64, [loadx, i8, ['i64->ptr', kw], kl, 1, 13]]
                                            ],
                                            [
                                                'xor',
                                                [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, kl, 1], 1, 14]],
                                                [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, kl, 1], 1, 14]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, [select, ['==', d, 0], [load, val, ['i64->ptr', cur_w], 15], [nil]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
%% `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_16() ->
    [
        [
            routine,
            "rt_w1d_hnode_put",
            [[hn, val], [h_rem, i64], [depth, i64], [k, val], [v, val]],
            '->',
            [val, i64],
            [
                'let',
                [[bm, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 8]]],
                [
                    'if',
                    ['!=', [shr, bm, 32], 0],
                    [
                        'let*',
                        [
                            [hdr, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0]],
                            [ns, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, ns],
                            [
                                'let*',
                                [
                                    [pr, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], i, 8, 16]],
                                    [pk, val, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 8]]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_w1d_key_eq", pk, k], 0],
                                    [
                                        'let',
                                        [[pv, val, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 16]]],
                                        ['if', ['==', ['val->i64', pv], ['val->i64', v]], [ret, hn, 0]],
                                        ['let', [[nhn, val, [call, "rt_w1d_hnode_replace_kv", hn, i, k, v]]], [ret, nhn, 0]]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['let', [[nhn, val, [call, "rt_w1d_hnode_insert_kv", hn, ns, 4294967296, k, v]]], [ret, nhn, 1]]
                    ]
                ],
                [
                    'let*',
                    [
                        [
                            bit,
                            i64,
                            [
                                zext,
                                i64,
                                [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h_rem, 31], 4, 0]
                            ]
                        ],
                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                    ],
                    [
                        'if',
                        ['==', ['and', bm, bit], 0],
                        [
                            'let',
                            [[nhn, val, [call, "rt_w1d_hnode_insert_kv", hn, slot_idx, ['or', bm, bit], k, v]]],
                            [ret, nhn, 1]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], slot_idx, 8, 16]],
                            [ew, i64, ['val->i64', el]]
                        ],
                        [
                            'if',
                            ['!=', ['and', ew, 4], 0],
                            [
                                'let-mv',
                                [[nc, val], [added, i64]],
                                [call, "rt_w1d_hnode_put", el, [shr, h_rem, 5], ['+', depth, 5], k, v],
                                ['if', ['==', ['val->i64', nc], ['val->i64', el]], [ret, hn, 0]],
                                ['let', [[nhn, val, [call, "rt_w1d_hnode_replace", hn, slot_idx, nc]]], [ret, nhn, added]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [pk, val, [load, val, ['i64->ptr', ew], 7]],
                                [pkw, i64, ['val->i64', pk]],
                                [kw, i64, ['val->i64', k]],
                                [ktg, i64, ['and', kw, 7]],
                                [matched, i64, 0],
                                [h_old, i64, 0],
                                [have_h, i64, 0]
                            ],
                            [
                                'if',
                                ['or', ['==', ktg, 3], ['==', ktg, 0], ['==', ktg, 7]],
                                ['if', ['==', pkw, kw], ['set!', matched, 1]],
                                [
                                    'if',
                                    ['and', ['==', ktg, 2], ['!=', ['tc-load', sandbox], 2]],
                                    [
                                        'if',
                                        ['==', pkw, kw],
                                        ['set!', matched, 1],
                                        [
                                            'if',
                                            ['==', ['and', pkw, 7], 2],
                                            [
                                                'let',
                                                [[kl, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                                [
                                                    'if',
                                                    ['==', [load, i64, ['i64->ptr', pkw], 6], kl],
                                                    ['set!', matched, [call, "rt_w1d_eq_bytes_raw", ['+', pkw, 14], kl, ['+', kw, 14], kl]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', matched, [call, "rt_w1d_key_eq_rem", pk, k, 1025, -1]]
                                ]
                            ],
                            [
                                'if',
                                ['==', matched, 1],
                                [
                                    'let',
                                    [[pv, val, [load, val, ['i64->ptr', ['val->i64', el]], 15]]],
                                    ['if', ['==', ['val->i64', pv], ['val->i64', v]], [ret, hn, 0]],
                                    ['let', [[nhn, val, [call, "rt_w1d_hnode_replace_kv", hn, slot_idx, k, v]]], [ret, nhn, 0]]
                                ]
                            ],
                            [
                                'if',
                                ['==', matched, 2],
                                [
                                    progn,
                                    ['set!', h_old, [call, "rt_val_hash", pk]],
                                    ['set!', have_h, 1],
                                    [
                                        'if',
                                        ['==', ['if', ['<', depth, 64], [shr, h_old, depth], 0], h_rem],
                                        ['call-void', "rt_err_depth"]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [npr, val, [call, "rt_b_cons", k, v]],
                                    [pk2, val, [load, val, ['i64->ptr', ['val->i64', el]], 7]],
                                    [pk2w, i64, ['val->i64', pk2]],
                                    [pk2t, i64, ['and', pk2w, 7]],
                                    [h0, i64, 0]
                                ],
                                [
                                    'if',
                                    ['!=', have_h, 0],
                                    ['set!', h0, h_old],
                                    [
                                        'if',
                                        ['==', pk2t, 3],
                                        ['set!', h0, [load, i64, ['i64->ptr', pk2w], 13]],
                                        [
                                            'if',
                                            ['or', ['==', pk2t, 0], ['==', pk2t, 7]],
                                            [
                                                'let*',
                                                [
                                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                                    [x, i64, ['xor', pk2w, seed]],
                                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                                ],
                                                ['set!', h0, ['xor', z, [shr, z, 31]]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['==', pk2t, 2], ['!=', ['tc-load', sandbox], 2]],
                                                ['set!', h0, [call, "rt_w1d_hash_bytes_raw", ['+', pk2w, 14], [load, i64, ['i64->ptr', pk2w], 6]]],
                                                ['set!', h0, [call, "rt_val_hash", pk2]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [ndepth, i64, ['+', depth, 5]],
                                        [h0_next, i64, ['if', ['<', ndepth, 64], [shr, h0, ndepth], 0]],
                                        [sub, val, [call, "rt_w1d_hnode_merge2", el, npr, h0_next, [shr, h_rem, 5], ndepth]],
                                        [nhn, val, [call, "rt_w1d_hnode_replace", hn, slot_idx, sub]]
                                    ],
                                    [ret, nhn, 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_root_split_do",
            [[m, val], [k, val], [v, val], [slot_idx, i64], [i01, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [totb, i64, [shr, [load, i64, ['i64->ptr', rw], -5], 8]]
                ],
                [
                    'if',
                    ['u>', ['+', ['hp-get'], ['+', totb, 80]], ['hl-get']],
                    [tailcall, "rt_w1d_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', ['+', cur, ['+', totb, 80]]],
                    [store, i64, pp, 0, 6152],
                    [store, val, pp, 8, k],
                    [store, val, pp, 16, v],
                    [
                        'let*',
                        [
                            [i0, i64, ['and', i01, 31]],
                            [i1, i64, [shr, i01, 8]],
                            [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]],
                            [cbm, i64, ['or', [zext, i64, [loadx, i32, bt, i0, 4, 0]], [zext, i64, [loadx, i32, bt, i1, 4, 0]]]],
                            [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                            [old_el, val, [loadx, val, ['i64->ptr', r_src], slot_idx, 8, 16]],
                            [new_pr, val, ['i64->val', ['+', cur, 1]]]
                        ],
                        [store, i64, pp, 24, 8424],
                        [store, i64, pp, 32, cbm],
                        [
                            'if',
                            ['<', i0, i1],
                            [progn, [store, val, pp, 40, old_el], [store, val, pp, 48, new_pr]],
                            [progn, [store, val, pp, 40, new_pr], [store, val, pp, 48, old_el]]
                        ],
                        [
                            'let*',
                            [[rt_p, i64, ['+', cur, 56]], [mp_new, i64, ['+', rt_p, totb]], [np, ptr, ['i64->ptr', mp_new]]],
                            [store, i64, np, 0, 6312],
                            [store, i64, np, 8, ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]],
                            [store, val, np, 16, ['i64->val', ['+', rt_p, 5]]],
                            [
                                'let',
                                [[cd, ptr, ['i64->ptr', rt_p]], [cs, ptr, ['i64->ptr', r_src]]],
                                [
                                    'if',
                                    ['>', totb, 32],
                                    [
                                        'let',
                                        [[end32, i64, ['-', mp_new, 32]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 0, [vload, [vec, i8, 16], cs, ['-', totb, 32]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 16, [vload, [vec, i8, 16], cs, ['-', totb, 16]]],
                                        [
                                            while,
                                            ['u<', ['ptr->i64', cd], end32],
                                            [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                            [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                            ['set!', cd, ['ptr+', cd, 32]],
                                            ['set!', cs, ['ptr+', cs, 32]]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                        [vstore, [vec, i8, 16], cd, ['-', totb, 16], [vload, [vec, i8, 16], cs, ['-', totb, 16]]]
                                    ]
                                ]
                            ],
                            [storex, val, ['i64->ptr', rt_p], slot_idx, 8, 16, ['i64->val', ['+', cur, 29]]],
                            [ret, ['i64->val', ['+', mp_new, 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
%% xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
xa_air_rt_w1d_hamt_a_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_hamt_part_01(),
            [xa_air_rt_w1d_hash_d_form()],
            xa_air_rt_w1d_hamt_part_02(),
            xa_air_rt_w1d_hamt_part_03(),
            xa_air_rt_w1d_hamt_part_04(),
            xa_air_rt_w1d_hamt_part_05(),
            xa_air_rt_w1d_hamt_part_06(),
            xa_air_rt_w1d_hamt_part_07(),
            xa_air_rt_w1d_hamt_part_08(),
            xa_air_rt_w1d_hamt_part_09(),
            xa_air_rt_w1d_hamt_part_10(),
            xa_air_rt_w1d_hamt_part_11(),
            xa_air_rt_w1d_hamt_part_11b(),
            xa_air_rt_w1d_hamt_part_11c(),
            xa_air_rt_w1d_hamt_part_12(),
            xa_air_rt_w1d_hamt_part_13(),
            xa_air_rt_w1d_hamt_part_14(),
            xa_air_rt_w1d_hamt_part_15(),
            xa_air_rt_w1d_hamt_part_15b(),
            xa_air_rt_w1d_hamt_part_15c(),
            xa_air_rt_w1d_hamt_part_16()
        ]
    ).

%% Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints.
xa_air_rt_w1d_ext_bytes_f32_beam_api() ->
    [
        [
            routine,
            "rt_w1d_eb_beam_chk",
            [[q, val], [eb, val], [meta, val], [s, val]],
            '->',
            [i64],
            [
                'let',
                [
                    [wq, i64, ['val->i64', q]],
                    [we, i64, ['val->i64', eb]],
                    [wm, i64, ['val->i64', meta]],
                    [ws, i64, ['val->i64', s]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wq, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wq], -5], 248], 88]],
                    [progn, ['call-void', "rt_err_not_f32v", wq], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', we, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', we], -5], 248], 64]],
                    [progn, ['call-void', "rt_err_type"], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wm, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', wm], -5], 248], 136]],
                    [progn, ['call-void', "rt_err_not_i64v", wm], [ret, 0]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', ws, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ws], -5], 248], 56]],
                    [progn, ['call-void', "rt_err_not_f64v", ws], [ret, 0]]
                ],
                [
                    'let-mv',
                    [['_base', i64], [blen, i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'let',
                        [
                            [mlen, i64, [load, i64, ['i64->ptr', wm], 3]],
                            [slen, i64, [load, i64, ['i64->ptr', ws], 3]],
                            [qlen, i64, [load, i64, ['i64->ptr', wq], 3]]
                        ],
                        ['if', ['or', ['<', mlen, 9], ['<', slen, 4]], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
                        [
                            'let*',
                            [
                                [mp, ptr, ['i64->ptr', ['+', wm, 11]]],
                                [vec_off, i64, [load, i64, mp, 0]],
                                [dim, i64, [load, i64, mp, 8]],
                                [n, i64, [load, i64, mp, 16]],
                                [opos, i64, [load, i64, mp, 24]],
                                [npos, i64, [load, i64, mp, 32]],
                                [e0, i64, [load, i64, mp, 40]],
                                [pk_off, i64, [load, i64, mp, 48]],
                                [su, i64, [load, i64, mp, 56]],
                                [ef, i64, [load, i64, mp, 64]],
                                [ccap, i64, ['f64->i64', [load, f64, ['i64->ptr', ['+', ws, 11]], 16]]],
                                [vw, i64, [shr, ['+', n, 63], 6]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', dim, 1],
                                    ['>', dim, qlen],
                                    ['>', dim, 268435456],
                                    ['<', n, 1],
                                    ['>', n, 2147483647],
                                    ['<', su, 0],
                                    ['>=', su, n],
                                    ['<', ef, 1],
                                    ['>', ef, n],
                                    ['>', ef, 4096],
                                    ['<', ccap, 1],
                                    ['>', ccap, 1048576],
                                    ['<', e0, 0],
                                    ['>', e0, 268435456],
                                    ['<', vec_off, 0],
                                    ['>', vec_off, blen],
                                    ['>', n, [udiv, ['-', blen, vec_off], [shl, dim, 2]]],
                                    ['<', opos, 0],
                                    ['>', opos, blen],
                                    ['>', ['+', n, 1], [udiv, ['-', blen, opos], 4]],
                                    ['<', npos, 0],
                                    ['>', npos, blen],
                                    ['>', e0, [udiv, ['-', blen, npos], 4]],
                                    ['<', pk_off, 0],
                                    ['>', pk_off, blen],
                                    ['>', n, [udiv, ['-', blen, pk_off], 24]],
                                    ['>', ['+', ['+', 4, [shl, ['+', ef, ccap], 1]], vw], slen]
                                ],
                                [progn, ['call-void', "rt_prim_oob"], [ret, 0]]
                            ],
                            [ret, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_ext_bytes_f32_beam_search",
            [[q, val], [eb, val], [meta, val], [s, val]],
            '->',
            [val],
            ['if', ['==', [call, "rt_w1d_eb_beam_chk", q, eb, meta, s], 0], [ret, [nil]]],
            [
                'let',
                [[c, val, [call, "rt_w1d_f64v_copy", s]]],
                [
                    'let-mv',
                    [[base, i64], ['_blen', i64]],
                    [call, "rt_ext_bytes_resolve", eb],
                    [
                        'if',
                        ['==', [call, "rt_w1d_eb_beam_run", ['val->i64', q], base, ['val->i64', meta], ['val->i64', c]], 0],
                        [ret, [nil]]
                    ]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_fbip_ext_bytes_f32_beam_search",
            [[q, val], [eb, val], [meta, val], [s, val]],
            '->',
            [val],
            [
                'if',
                ['==', [call, "rt_w1d_f64v_inplace", s], 0],
                [tailcall, "rt_b_ext_bytes_f32_beam_search", q, eb, meta, s]
            ],
            ['if', ['==', [call, "rt_w1d_eb_beam_chk", q, eb, meta, s], 0], [ret, [nil]]],
            [
                'let-mv',
                [[base, i64], ['_blen', i64]],
                [call, "rt_ext_bytes_resolve", eb],
                [
                    'if',
                    ['==', [call, "rt_w1d_eb_beam_run", ['val->i64', q], base, ['val->i64', meta], ['val->i64', s]], 0],
                    [ret, [nil]]
                ]
            ],
            [ret, s]
        ]
    ].

%% Alien semantics helpers

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

