% [Alien pure view (erlang) | 28 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1d_map_routines/0]).

%% Part 17 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_root_split` .. `rt_w1d_map_put_root_ins` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_17() ->
    [
        [
            routine,
            "rt_w1d_map_put_root_split",
            [[m, val], [k, val], [v, val], [h, i64], [sflag, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [slot_idx, i64, ['and', sflag, 31]],
                    [fbip, i64, ['and', sflag, 65536]],
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [el, val, [loadx, val, ['i64->ptr', rw], slot_idx, 8, 11]],
                    [pkw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', el]], 7]]],
                    [ptg, i64, ['and', pkw, 7]],
                    [h0, i64, 0]
                ],
                [
                    'if',
                    ['==', ptg, 2],
                    [
                        'let',
                        [[plen, i64, [load, i64, ['i64->ptr', pkw], 6]]],
                        [
                            'if',
                            ['or', ['==', ['tc-load', sandbox], 2], ['u>', plen, 32]],
                            [
                                'if',
                                ['!=', fbip, 0],
                                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                                [tailcall, "rt_w1d_map_put_h", m, k, v, h]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                [sn, i64, ['*', ['xor', seed, plen], -1800455987208640293]]
                            ],
                            [
                                'if',
                                ['>=', plen, 8],
                                [
                                    'if',
                                    ['<=', plen, 16],
                                    [
                                        'let*',
                                        [
                                            [a, i64, ['xor', [load, i64, ['i64->ptr', pkw], 14], seed]],
                                            [b, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, 6], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a, b], [umulh, a, b]]]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [a0, i64, ['xor', [load, i64, ['i64->ptr', pkw], 14], seed]],
                                            [b0, i64, ['xor', [load, i64, ['i64->ptr', pkw], 22], sn]],
                                            [h1, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                                            [a1, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, -2], h1]],
                                            [b1, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, 6], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', plen, 4],
                                    [
                                        'let*',
                                        [
                                            [a, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', pkw], 14]], seed]],
                                            [b, i64, ['xor', [zext, i64, [loadx, i32, ['i64->ptr', pkw], plen, 1, 10]], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a, b], [umulh, a, b]]]
                                    ],
                                    [
                                        'if',
                                        ['>', plen, 0],
                                        [
                                            'let*',
                                            [
                                                [
                                                    w,
                                                    i64,
                                                    [
                                                        'or',
                                                        [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                        [
                                                            'or',
                                                            [shl, [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, plen, 1], 1, 14]], 8],
                                                            [shl, [zext, i64, [loadx, i8, ['i64->ptr', pkw], plen, 1, 13]], 16]
                                                        ]
                                                    ]
                                                ],
                                                [a, i64, ['xor', w, seed]]
                                            ],
                                            ['set!', h0, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                        ],
                                        ['set!', h0, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ptg, 3],
                        ['set!', h0, [load, i64, ['i64->ptr', pkw], 13]],
                        [
                            'if',
                            ['or', ['==', ptg, 0], ['==', ptg, 7]],
                            [
                                'let*',
                                [
                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                    [x, i64, ['xor', pkw, seed]],
                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                ],
                                ['set!', h0, ['xor', z, [shr, z, 31]]]
                            ],
                            [
                                'if',
                                ['!=', fbip, 0],
                                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                                [tailcall, "rt_w1d_map_put_h", m, k, v, h]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[i0, i64, ['and', [shr, h0, 5], 31]], [i1, i64, ['and', [shr, h, 5], 31]]],
                    [
                        'if',
                        ['==', i0, i1],
                        [
                            'if',
                            ['!=', fbip, 0],
                            [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                            [tailcall, "rt_w1d_map_put_h", m, k, v, h]
                        ]
                    ],
                    [
                        'if',
                        ['!=', fbip, 0],
                        [tailcall, "rt_w1d_fbip_map_put_root_split_do", m, k, v, slot_idx, ['or', i0, [shl, i1, 8]]],
                        [tailcall, "rt_w1d_map_put_root_split_do", m, k, v, slot_idx, ['or', i0, [shl, i1, 8]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_root_ins",
            [[m, val], [k, val], [v, val], [slot_idx, i64], [nbmap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [need, i64, ['+', [shr, [load, i64, ['i64->ptr', rw], -5], 8], 56]]
                ],
                ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_map_put_slow", m, k, v]],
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
                            [new_totb, i64, ['-', need, 48]],
                            [pre_b, i64, [shl, slot_idx, 3]],
                            [sp, ptr, ['i64->ptr', ['-', rw, 5]]]
                        ],
                        [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                        [store, val, dp, ['+', 16, pre_b], ['i64->val', ['+', cur, 1]]],
                        [
                            'let',
                            [[np, ptr, ['i64->ptr', ['+', hn_p, new_totb]]]],
                            [store, i64, np, 0, 6312],
                            [store, i64, np, 8, ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]],
                            [store, val, np, 16, ['i64->val', ['+', hn_p, 5]]]
                        ],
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
                        [ret, ['i64->val', ['+', ['+', hn_p, new_totb], 5]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 18 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_root_upd` .. `rt_w1d_map_put_lvl2_upd` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_18() ->
    [
        [
            routine,
            "rt_w1d_map_put_root_upd",
            [[m, val], [k, val], [v, val], [slot_idx, i64]],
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
                    ['u>', ['+', ['hp-get'], ['+', totb, 48]], ['hl-get']],
                    [tailcall, "rt_w1d_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, ['+', totb, 48]]], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', nxt],
                    [store, i64, pp, 0, 6152],
                    [store, val, pp, 8, k],
                    [store, val, pp, 16, v],
                    [
                        'let*',
                        [
                            [hn_p, i64, ['+', cur, 24]],
                            [cd, ptr, ['i64->ptr', hn_p]],
                            [cs, ptr, ['i64->ptr', ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]]],
                            [mp_new, i64, ['+', hn_p, totb]],
                            [np, ptr, ['i64->ptr', mp_new]]
                        ],
                        [store, i64, np, 0, 6312],
                        [store, i64, np, 8, [load, i64, ['i64->ptr', ['val->i64', m]], 3]],
                        [store, val, np, 16, ['i64->val', ['or', hn_p, 5]]],
                        [
                            'if',
                            ['>', totb, 64],
                            [
                                'let',
                                [[end64, i64, ['-', mp_new, 64]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 0, [vload, [vec, i8, 16], cs, ['-', totb, 64]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 16, [vload, [vec, i8, 16], cs, ['-', totb, 48]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 32, [vload, [vec, i8, 16], cs, ['-', totb, 32]]],
                                [vstore, [vec, i8, 16], ['i64->ptr', end64], 48, [vload, [vec, i8, 16], cs, ['-', totb, 16]]],
                                [
                                    while,
                                    ['u<', ['ptr->i64', cd], end64],
                                    [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                    [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                    [vstore, [vec, i8, 16], cd, 32, [vload, [vec, i8, 16], cs, 32]],
                                    [vstore, [vec, i8, 16], cd, 48, [vload, [vec, i8, 16], cs, 48]],
                                    ['set!', cd, ['ptr+', cd, 64]],
                                    ['set!', cs, ['ptr+', cs, 64]]
                                ]
                            ],
                            [
                                'if',
                                ['>', totb, 32],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                    [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                    [vstore, [vec, i8, 16], cd, ['-', totb, 32], [vload, [vec, i8, 16], cs, ['-', totb, 32]]],
                                    [vstore, [vec, i8, 16], cd, ['-', totb, 16], [vload, [vec, i8, 16], cs, ['-', totb, 16]]]
                                ],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                    [vstore, [vec, i8, 16], cd, ['-', totb, 16], [vload, [vec, i8, 16], cs, ['-', totb, 16]]]
                                ]
                            ]
                        ],
                        [storex, val, ['i64->ptr', hn_p], slot_idx, 8, 16, ['i64->val', ['or', cur, 1]]],
                        [ret, ['i64->val', ['or', mp_new, 5]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_child_slow",
            [[m, val], [k, val], [v, val], [h, i64], [r_slot, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]],
                    [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', root], 5]], r_slot, 8, 16]]
                ],
                [
                    'let-mv',
                    [[nc, val], [added, i64]],
                    [call, "rt_w1d_hnode_put", el, [shr, h, 5], 5, k, v],
                    ['if', ['==', ['val->i64', nc], ['val->i64', el]], [ret, m]],
                    [
                        'let*',
                        [
                            [root2, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]],
                            [nroot, val, [call, "rt_w1d_hnode_replace", root2, r_slot, nc]],
                            [cnt, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', m], 5]], 8]]
                        ],
                        [tailcall, "rt_w1d_map_alloc", ['+', cnt, added], nroot]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_lvl2_upd",
            [[m, val], [k, val], [v, val], [slots, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [cw, i64, ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]]],
                    [
                        need,
                        i64,
                        [
                            '+',
                            ['+', [shr, [load, i64, ['i64->ptr', rw], -5], 8], [shr, [load, i64, ['i64->ptr', cw], -5], 8]],
                            48
                        ]
                    ]
                ],
                ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_map_put_slow", m, k, v]],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', ['+', cur, need]],
                    [store, i64, pp, 0, 6152],
                    [store, val, pp, 8, k],
                    [store, val, pp, 16, v],
                    [
                        'let*',
                        [
                            [ch_p, i64, ['+', cur, 24]],
                            [
                                c_src,
                                i64,
                                [
                                    '-',
                                    [
                                        'val->i64',
                                        [
                                            loadx,
                                            val,
                                            ['i64->ptr', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                                            ['and', slots, 255],
                                            8,
                                            11
                                        ]
                                    ],
                                    5
                                ]
                            ],
                            [c_totb, i64, [shr, [load, i64, ['i64->ptr', c_src], 0], 8]]
                        ],
                        [
                            'let',
                            [[cd, ptr, ['i64->ptr', ch_p]], [cs, ptr, ['i64->ptr', c_src]]],
                            [
                                'if',
                                ['>', c_totb, 32],
                                [
                                    'let',
                                    [['rem', i64, c_totb]],
                                    [
                                        while,
                                        ['>', 'rem', 32],
                                        [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                        [vstore, [vec, i8, 16], cd, 16, [vload, [vec, i8, 16], cs, 16]],
                                        ['set!', cd, ['ptr+', cd, 32]],
                                        ['set!', cs, ['ptr+', cs, 32]],
                                        ['set!', 'rem', ['-', 'rem', 32]]
                                    ],
                                    [
                                        vstore,
                                        [vec, i8, 16],
                                        ['i64->ptr', ch_p],
                                        ['-', c_totb, 32],
                                        [vload, [vec, i8, 16], ['i64->ptr', c_src], ['-', c_totb, 32]]
                                    ],
                                    [
                                        vstore,
                                        [vec, i8, 16],
                                        ['i64->ptr', ch_p],
                                        ['-', c_totb, 16],
                                        [vload, [vec, i8, 16], ['i64->ptr', c_src], ['-', c_totb, 16]]
                                    ]
                                ],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], cd, 0, [vload, [vec, i8, 16], cs, 0]],
                                    [vstore, [vec, i8, 16], cd, ['-', c_totb, 16], [vload, [vec, i8, 16], cs, ['-', c_totb, 16]]]
                                ]
                            ]
                        ],
                        [storex, val, ['i64->ptr', ch_p], [shr, slots, 8], 8, 16, ['i64->val', ['-', ch_p, 23]]],
                        [
                            'let*',
                            [
                                [rt_p, i64, ['+', ch_p, c_totb]],
                                [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                                [r_totb, i64, [shr, [load, i64, ['i64->ptr', r_src], 0], 8]],
                                [mp_new, i64, ['+', rt_p, r_totb]],
                                [np, ptr, ['i64->ptr', mp_new]]
                            ],
                            [store, i64, np, 0, 6312],
                            [store, i64, np, 8, [load, i64, ['i64->ptr', ['val->i64', m]], 3]],
                            [store, val, np, 16, ['i64->val', ['+', rt_p, 5]]],
                            [
                                'let',
                                [[rd, ptr, ['i64->ptr', rt_p]], [rs, ptr, ['i64->ptr', r_src]]],
                                [
                                    'if',
                                    ['>', r_totb, 32],
                                    [
                                        'let',
                                        [[end32, i64, ['-', mp_new, 32]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 0, [vload, [vec, i8, 16], rs, ['-', r_totb, 32]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 16, [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]],
                                        [
                                            while,
                                            ['u<', ['ptr->i64', rd], end32],
                                            [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                            [vstore, [vec, i8, 16], rd, 16, [vload, [vec, i8, 16], rs, 16]],
                                            ['set!', rd, ['ptr+', rd, 32]],
                                            ['set!', rs, ['ptr+', rs, 32]]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                        [vstore, [vec, i8, 16], rd, ['-', r_totb, 16], [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]]
                                    ]
                                ]
                            ],
                            [storex, val, ['i64->ptr', rt_p], ['and', slots, 255], 8, 16, ['i64->val', ['+', ch_p, 5]]],
                            [ret, ['i64->val', ['+', mp_new, 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 19 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_lvl2_ins`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_19() ->
    [[
        routine,
        "rt_w1d_map_put_lvl2_ins",
        [[m, val], [k, val], [v, val], [slots, i64], [nbmap, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                [cw, i64, ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]]],
                [
                    need,
                    i64,
                    [
                        '+',
                        ['+', [shr, [load, i64, ['i64->ptr', rw], -5], 8], [shr, [load, i64, ['i64->ptr', cw], -5], 8]],
                        56
                    ]
                ]
            ],
            ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_map_put_slow", m, k, v]],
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
                        [ch_p, i64, ['+', cur, 24]],
                        [dp, ptr, ['i64->ptr', ch_p]],
                        [
                            c_src,
                            i64,
                            [
                                '-',
                                [
                                    'val->i64',
                                    [
                                        loadx,
                                        val,
                                        ['i64->ptr', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                                        ['and', slots, 255],
                                        8,
                                        11
                                    ]
                                ],
                                5
                            ]
                        ],
                        [sp, ptr, ['i64->ptr', c_src]],
                        [c_old, i64, [shr, [load, i64, sp, 0], 8]],
                        [pre_b, i64, [shl, [shr, slots, 8], 3]]
                    ],
                    [store, i64, dp, 0, ['or', [shl, ['+', c_old, 8], 8], 232]],
                    [store, val, dp, ['+', 16, pre_b], ['i64->val', ['-', ch_p, 23]]],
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
                        [[tail_b, i64, ['-', ['-', c_old, 16], pre_b]]],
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
                                    [vstore, [vec, i8, 16], dp, ['-', c_old, 24], [vload, [vec, i8, 16], sp, ['-', c_old, 32]]],
                                    [vstore, [vec, i8, 16], dp, ['-', c_old, 8], [vload, [vec, i8, 16], sp, ['-', c_old, 16]]]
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
                    [
                        'let*',
                        [
                            [rt_p, i64, ['+', ch_p, ['+', c_old, 8]]],
                            [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                            [r_totb, i64, [shr, [load, i64, ['i64->ptr', r_src], 0], 8]],
                            [mp_new, i64, ['+', rt_p, r_totb]],
                            [np, ptr, ['i64->ptr', mp_new]]
                        ],
                        [store, i64, np, 0, 6312],
                        [store, i64, np, 8, ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]],
                        [store, val, np, 16, ['i64->val', ['+', rt_p, 5]]],
                        [
                            'let',
                            [[rd, ptr, ['i64->ptr', rt_p]], [rs, ptr, ['i64->ptr', r_src]]],
                            [
                                'if',
                                ['>', r_totb, 32],
                                [
                                    'let',
                                    [[end32, i64, ['-', mp_new, 32]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end32], 0, [vload, [vec, i8, 16], rs, ['-', r_totb, 32]]],
                                    [vstore, [vec, i8, 16], ['i64->ptr', end32], 16, [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]],
                                    [
                                        while,
                                        ['u<', ['ptr->i64', rd], end32],
                                        [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                        [vstore, [vec, i8, 16], rd, 16, [vload, [vec, i8, 16], rs, 16]],
                                        ['set!', rd, ['ptr+', rd, 32]],
                                        ['set!', rs, ['ptr+', rs, 32]]
                                    ]
                                ],
                                [
                                    progn,
                                    [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                    [vstore, [vec, i8, 16], rd, ['-', r_totb, 16], [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]]
                                ]
                            ]
                        ],
                        [storex, val, ['i64->ptr', rt_p], ['and', slots, 255], 8, 16, ['i64->val', ['+', ch_p, 5]]],
                        [ret, ['i64->val', ['+', mp_new, 5]]]
                    ]
                ]
            ]
        ]
    ]].

%% Part 20 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_lvl2_split_do` .. `rt_w1d_map_put_lvl2_split` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_20() ->
    [
        [
            routine,
            "rt_w1d_map_put_lvl2_split_do",
            [[m, val], [k, val], [v, val], [slots, i64], [i01, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [cw, i64, ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]]],
                    [
                        need,
                        i64,
                        [
                            '+',
                            ['+', [shr, [load, i64, ['i64->ptr', rw], -5], 8], [shr, [load, i64, ['i64->ptr', cw], -5], 8]],
                            80
                        ]
                    ]
                ],
                ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_map_put_slow", m, k, v]],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [pp, ptr, ['i64->ptr', cur]]],
                    ['hp-set', ['+', cur, need]],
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
                            [c_src, i64, ['-', ['val->i64', [loadx, val, ['i64->ptr', r_src], ['and', slots, 255], 8, 16]], 5]],
                            [old_cel, val, [loadx, val, ['i64->ptr', c_src], [shr, slots, 8], 8, 16]],
                            [new_pr, val, ['i64->val', ['+', cur, 1]]]
                        ],
                        [store, i64, pp, 24, 8424],
                        [store, i64, pp, 32, cbm],
                        [
                            'if',
                            ['<', i0, i1],
                            [progn, [store, val, pp, 40, old_cel], [store, val, pp, 48, new_pr]],
                            [progn, [store, val, pp, 40, new_pr], [store, val, pp, 48, old_cel]]
                        ],
                        [
                            'let*',
                            [[ch_p, i64, ['+', cur, 56]], [c_totb, i64, [shr, [load, i64, ['i64->ptr', c_src], 0], 8]]],
                            [
                                'let',
                                [[cd, ptr, ['i64->ptr', ch_p]], [cs, ptr, ['i64->ptr', c_src]]],
                                [
                                    'if',
                                    ['>', c_totb, 32],
                                    [
                                        'let',
                                        [[end32, i64, ['+', ch_p, ['-', c_totb, 32]]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 0, [vload, [vec, i8, 16], cs, ['-', c_totb, 32]]],
                                        [vstore, [vec, i8, 16], ['i64->ptr', end32], 16, [vload, [vec, i8, 16], cs, ['-', c_totb, 16]]],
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
                                        [vstore, [vec, i8, 16], cd, ['-', c_totb, 16], [vload, [vec, i8, 16], cs, ['-', c_totb, 16]]]
                                    ]
                                ]
                            ],
                            [storex, val, ['i64->ptr', ch_p], [shr, slots, 8], 8, 16, ['i64->val', ['+', cur, 29]]],
                            [
                                'let*',
                                [
                                    [rt_p, i64, ['+', ch_p, c_totb]],
                                    [r_totb, i64, [shr, [load, i64, ['i64->ptr', r_src], 0], 8]],
                                    [mp_new, i64, ['+', rt_p, r_totb]],
                                    [np, ptr, ['i64->ptr', mp_new]]
                                ],
                                [store, i64, np, 0, 6312],
                                [store, i64, np, 8, ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]],
                                [store, val, np, 16, ['i64->val', ['+', rt_p, 5]]],
                                [
                                    'let',
                                    [[rd, ptr, ['i64->ptr', rt_p]], [rs, ptr, ['i64->ptr', r_src]]],
                                    [
                                        'if',
                                        ['>', r_totb, 32],
                                        [
                                            'let',
                                            [[end32, i64, ['-', mp_new, 32]]],
                                            [vstore, [vec, i8, 16], ['i64->ptr', end32], 0, [vload, [vec, i8, 16], rs, ['-', r_totb, 32]]],
                                            [vstore, [vec, i8, 16], ['i64->ptr', end32], 16, [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]],
                                            [
                                                while,
                                                ['u<', ['ptr->i64', rd], end32],
                                                [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                                [vstore, [vec, i8, 16], rd, 16, [vload, [vec, i8, 16], rs, 16]],
                                                ['set!', rd, ['ptr+', rd, 32]],
                                                ['set!', rs, ['ptr+', rs, 32]]
                                            ]
                                        ],
                                        [
                                            progn,
                                            [vstore, [vec, i8, 16], rd, 0, [vload, [vec, i8, 16], rs, 0]],
                                            [vstore, [vec, i8, 16], rd, ['-', r_totb, 16], [vload, [vec, i8, 16], rs, ['-', r_totb, 16]]]
                                        ]
                                    ]
                                ],
                                [storex, val, ['i64->ptr', rt_p], ['and', slots, 255], 8, 16, ['i64->val', ['+', ch_p, 5]]],
                                [ret, ['i64->val', ['+', mp_new, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_lvl2_split",
            [[m, val], [k, val], [v, val], [h, i64], [sflag, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [r_slot, i64, ['and', sflag, 255]],
                    [c_slot, i64, ['and', [shr, sflag, 8], 255]],
                    [fbip, i64, ['and', sflag, 65536]],
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [cw, i64, ['val->i64', [loadx, val, ['i64->ptr', rw], r_slot, 8, 11]]],
                    [cel, val, [loadx, val, ['i64->ptr', cw], c_slot, 8, 11]],
                    [pkw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', cel]], 7]]],
                    [ptg, i64, ['and', pkw, 7]],
                    [h0, i64, 0]
                ],
                [
                    'if',
                    ['==', ptg, 2],
                    [
                        'let',
                        [[plen, i64, [load, i64, ['i64->ptr', pkw], 6]]],
                        [
                            'if',
                            ['or', ['==', ['tc-load', sandbox], 2], ['u>', plen, 32]],
                            [
                                'if',
                                ['!=', fbip, 0],
                                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                                [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, r_slot]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                [sn, i64, ['*', ['xor', seed, plen], -1800455987208640293]]
                            ],
                            [
                                'if',
                                ['>=', plen, 8],
                                [
                                    'if',
                                    ['<=', plen, 16],
                                    [
                                        'let*',
                                        [
                                            [a, i64, ['xor', [load, i64, ['i64->ptr', pkw], 14], seed]],
                                            [b, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, 6], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a, b], [umulh, a, b]]]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [a0, i64, ['xor', [load, i64, ['i64->ptr', pkw], 14], seed]],
                                            [b0, i64, ['xor', [load, i64, ['i64->ptr', pkw], 22], sn]],
                                            [h1, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                                            [a1, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, -2], h1]],
                                            [b1, i64, ['xor', [loadx, i64, ['i64->ptr', pkw], plen, 1, 6], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', plen, 4],
                                    [
                                        'let*',
                                        [
                                            [a, i64, ['xor', [zext, i64, [load, i32, ['i64->ptr', pkw], 14]], seed]],
                                            [b, i64, ['xor', [zext, i64, [loadx, i32, ['i64->ptr', pkw], plen, 1, 10]], sn]]
                                        ],
                                        ['set!', h0, ['xor', ['*', a, b], [umulh, a, b]]]
                                    ],
                                    [
                                        'if',
                                        ['>', plen, 0],
                                        [
                                            'let*',
                                            [
                                                [
                                                    w,
                                                    i64,
                                                    [
                                                        'or',
                                                        [zext, i64, [load, i8, ['i64->ptr', pkw], 14]],
                                                        [
                                                            'or',
                                                            [shl, [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, plen, 1], 1, 14]], 8],
                                                            [shl, [zext, i64, [loadx, i8, ['i64->ptr', pkw], plen, 1, 13]], 16]
                                                        ]
                                                    ]
                                                ],
                                                [a, i64, ['xor', w, seed]]
                                            ],
                                            ['set!', h0, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                        ],
                                        ['set!', h0, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ptg, 3],
                        ['set!', h0, [load, i64, ['i64->ptr', pkw], 13]],
                        [
                            'if',
                            ['or', ['==', ptg, 0], ['==', ptg, 7]],
                            [
                                'let*',
                                [
                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                    [x, i64, ['xor', pkw, seed]],
                                    [y, i64, ['*', ['xor', x, [shr, x, 30]], -4658895280553007687]],
                                    [z, i64, ['*', ['xor', y, [shr, y, 27]], -7723592293110705685]]
                                ],
                                ['set!', h0, ['xor', z, [shr, z, 31]]]
                            ],
                            [
                                'if',
                                ['!=', fbip, 0],
                                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                                [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, r_slot]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[i0, i64, ['and', [shr, h0, 10], 31]], [i1, i64, ['and', [shr, h, 10], 31]]],
                    [
                        'if',
                        ['==', i0, i1],
                        [
                            'if',
                            ['!=', fbip, 0],
                            [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
                            [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, r_slot]
                        ]
                    ],
                    [
                        'if',
                        ['!=', fbip, 0],
                        [
                            tailcall,
                            "rt_w1d_fbip_map_put_lvl2_split_do",
                            m,
                            k,
                            v,
                            ['and', sflag, 65535],
                            ['or', i0, [shl, i1, 8]]
                        ],
                        [tailcall, "rt_w1d_map_put_lvl2_split_do", m, k, v, ['and', sflag, 65535], ['or', i0, [shl, i1, 8]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 21 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_lvl2` .. `rt_w1d_map_put_str_lvl2` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_21() ->
    [[
        routine,
        "rt_w1d_map_put_lvl2",
        [[m, val], [k, val], [v, val], [h, i64], [r_slot, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [root, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]],
                [el, val, [loadx, val, ['i64->ptr', ['val->i64', root]], r_slot, 8, 11]],
                [cp, ptr, ['i64->ptr', ['-', ['val->i64', el], 5]]],
                [bm, i64, [load, i64, cp, 8]],
                [bit, i64, [shl, 1, ['and', [shr, h, 5], 31]]]
            ],
            [
                'if',
                ['==', ['and', bm, bit], 0],
                [
                    'let',
                    [[c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]],
                    [tailcall, "rt_w1d_map_put_lvl2_ins", m, k, v, ['or', r_slot, [shl, c_slot, 8]], ['or', bm, bit]]
                ]
            ],
            [
                'let*',
                [
                    [c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                    [cel, val, [loadx, val, cp, c_slot, 8, 16]],
                    [cew, i64, ['val->i64', cel]]
                ],
                [
                    'if',
                    ['==', ['and', cew, 4], 0],
                    [
                        'if',
                        ['==', ['val->i64', [load, val, ['i64->ptr', cew], 7]], ['val->i64', k]],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', cew], 15]], ['val->i64', v]],
                            [ret, m],
                            [tailcall, "rt_w1d_map_put_lvl2_upd", m, k, v, ['or', r_slot, [shl, c_slot, 8]]]
                        ],
                        [tailcall, "rt_w1d_map_put_lvl2_split", m, k, v, h, ['or', r_slot, [shl, c_slot, 8]]]
                    ]
                ]
            ],
            [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, r_slot]
        ]
    ], [
        routine,
        "rt_w1d_map_put_empty_slow",
        [[h, i64], [k, val], [v, val]],
        '->',
        [val],
        [
            'let*',
            [
                [pr, val, [call, "rt_b_cons", k, v]],
                [
                    hn,
                    val,
                    [
                        call,
                        "rt_w1d_hnode_mk1",
                        [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h, 31], 4, 0]],
                        pr
                    ]
                ]
            ],
            [tailcall, "rt_w1d_map_alloc", 1, hn]
        ]
    ], [
        routine,
        "rt_w1d_map_put_h",
        [[m, val], [k, val], [v, val], [h, i64]],
        '->',
        [val],
        [
            'let',
            [[root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]]],
            ['if', ['==', ['val->i64', root], 7], [tailcall, "rt_w1d_map_put_empty_slow", h, k, v]],
            [
                'let-mv',
                [[nroot, val], [added, i64]],
                [call, "rt_w1d_hnode_put", root, h, 0, k, v],
                ['if', ['==', ['val->i64', nroot], ['val->i64', root]], [ret, m]],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', m], 5]], 8]]],
                    [tailcall, "rt_w1d_map_alloc", ['+', cnt, added], nroot]
                ]
            ]
        ]
    ], [
        routine,
        "rt_w1d_map_put_slow",
        [[m, val], [k, val], [v, val]],
        '->',
        [val],
        ['let', [[h, i64, [call, "rt_val_hash", k]]], [tailcall, "rt_w1d_map_put_h", m, k, v, h]]
    ], [routine, "rt_w1d_map_put_str_leaf_lvl2", [[m, val], [k, val], [v, val], [h, i64], [sflag, i64], [cel, val]], '->', [val], [attrs, noguard], [
        'let*',
        [
            [cew, i64, ['val->i64', cel]],
            [pkw, i64, ['val->i64', [load, val, ['i64->ptr', cew], 7]]],
            [kw, i64, ['val->i64', k]],
            [fbip, i64, ['and', sflag, 65536]]
        ],
        [
            'if',
            ['!=', ['tc-load', sandbox], 2],
            [
                'let',
                [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                ['if', ['!=', ['and', pkw, 7], 2], [tailcall, "rt_w1d_map_put_lvl2_split", m, k, v, h, sflag]],
                [
                    'if',
                    ['u<=', slen, 32],
                    [
                        progn,
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', pkw], 6], slen],
                            [tailcall, "rt_w1d_map_put_lvl2_split", m, k, v, h, sflag]
                        ],
                        [
                            'let',
                            [[eq, i64, 0]],
                            [
                                'if',
                                ['>=', slen, 8],
                                [
                                    'if',
                                    ['<=', slen, 16],
                                    [
                                        'if',
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                            ],
                                            0
                                        ],
                                        ['set!', eq, 1]
                                    ],
                                    [
                                        'if',
                                        [
                                            'and',
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                    ['xor', [load, i64, ['i64->ptr', pkw], 22], [load, i64, ['i64->ptr', kw], 22]]
                                                ],
                                                0
                                            ],
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, -2], [loadx, i64, ['i64->ptr', kw], slen, 1, -2]],
                                                    ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                                ],
                                                0
                                            ]
                                        ],
                                        ['set!', eq, 1]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', slen, 4],
                                    [
                                        'if',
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
                                        ],
                                        ['set!', eq, 1]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', slen, 0],
                                            [
                                                '==',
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
                                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, slen, 1], 1, 14]],
                                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, slen, 1], 1, 14]]
                                                        ]
                                                    ]
                                                ],
                                                0
                                            ]
                                        ],
                                        ['set!', eq, 1]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', eq, 0],
                                [
                                    progn,
                                    ['if', ['==', ['val->i64', [load, val, ['i64->ptr', cew], 15]], ['val->i64', v]], [ret, m]],
                                    [
                                        'if',
                                        ['!=', fbip, 0],
                                        [
                                            'let',
                                            [[cel_i, i64, ['-', cew, 1]], [own_lo, i64, ['-', ['val->i64', m], 4]]],
                                            [
                                                'if',
                                                ['and', ['u>=', cel_i, own_lo], ['u<', cel_i, ['tc-load', 'nursery-end']]],
                                                [progn, [store, val, ['i64->ptr', cel_i], 8, k], [store, val, ['i64->ptr', cel_i], 16, v], [ret, m]]
                                            ],
                                            [tailcall, "rt_w1d_fbip_map_put_lvl2_upd", m, k, v, ['and', sflag, 65535]]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_map_put_lvl2_upd", m, k, v, ['and', sflag, 65535]]
                                ],
                                [tailcall, "rt_w1d_map_put_lvl2_split", m, k, v, h, sflag]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['!=', fbip, 0],
            [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
            [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, ['and', sflag, 255]]
        ]
    ]], [
        routine,
        "rt_w1d_map_put_str_lvl2",
        [[m, val], [k, val], [v, val], [h, i64], [r_slot, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [root, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]],
                [el, val, [loadx, val, ['i64->ptr', ['val->i64', root]], r_slot, 8, 11]],
                [cp, ptr, ['i64->ptr', ['-', ['val->i64', el], 5]]],
                [bm, i64, [load, i64, cp, 8]],
                [bit, i64, [shl, 1, ['and', [shr, h, 5], 31]]]
            ],
            [
                'if',
                ['==', ['and', bm, bit], 0],
                [
                    'let',
                    [[c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]],
                    [tailcall, "rt_w1d_map_put_lvl2_ins", m, k, v, ['or', r_slot, [shl, c_slot, 8]], ['or', bm, bit]]
                ]
            ],
            [
                'let*',
                [
                    [c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                    [cel, val, [loadx, val, cp, c_slot, 8, 16]],
                    [cew, i64, ['val->i64', cel]]
                ],
                [
                    'if',
                    ['==', ['and', cew, 4], 0],
                    [
                        'if',
                        ['==', ['val->i64', [load, val, ['i64->ptr', cew], 7]], ['val->i64', k]],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', cew], 15]], ['val->i64', v]],
                            [ret, m],
                            [tailcall, "rt_w1d_map_put_lvl2_upd", m, k, v, ['or', r_slot, [shl, c_slot, 8]]]
                        ],
                        [tailcall, "rt_w1d_map_put_str_leaf_lvl2", m, k, v, h, ['or', r_slot, [shl, c_slot, 8]], cel]
                    ]
                ]
            ],
            [tailcall, "rt_w1d_map_put_child_slow", m, k, v, h, r_slot]
        ]
    ]].

%% Part 22 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_str_leaf_root` .. `rt_w1d_map_put_str_mid` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_22() ->
    [[routine, "rt_w1d_map_put_str_leaf_root", [[m, val], [k, val], [v, val], [h, i64], [sflag, i64], [el, val]], '->', [val], [attrs, noguard], [
        'let*',
        [
            [ew, i64, ['val->i64', el]],
            [pkw, i64, ['val->i64', [load, val, ['i64->ptr', ew], 7]]],
            [kw, i64, ['val->i64', k]],
            [fbip, i64, ['and', sflag, 65536]]
        ],
        [
            'if',
            ['!=', ['tc-load', sandbox], 2],
            [
                'let',
                [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                ['if', ['!=', ['and', pkw, 7], 2], [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, sflag]],
                [
                    'if',
                    ['u<=', slen, 32],
                    [
                        progn,
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', pkw], 6], slen],
                            [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, sflag]
                        ],
                        [
                            'let',
                            [[eq, i64, 0]],
                            [
                                'if',
                                ['>=', slen, 8],
                                [
                                    'if',
                                    ['<=', slen, 16],
                                    [
                                        'if',
                                        [
                                            '==',
                                            [
                                                'or',
                                                ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                            ],
                                            0
                                        ],
                                        ['set!', eq, 1]
                                    ],
                                    [
                                        'if',
                                        [
                                            'and',
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [load, i64, ['i64->ptr', pkw], 14], [load, i64, ['i64->ptr', kw], 14]],
                                                    ['xor', [load, i64, ['i64->ptr', pkw], 22], [load, i64, ['i64->ptr', kw], 22]]
                                                ],
                                                0
                                            ],
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, -2], [loadx, i64, ['i64->ptr', kw], slen, 1, -2]],
                                                    ['xor', [loadx, i64, ['i64->ptr', pkw], slen, 1, 6], [loadx, i64, ['i64->ptr', kw], slen, 1, 6]]
                                                ],
                                                0
                                            ]
                                        ],
                                        ['set!', eq, 1]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', slen, 4],
                                    [
                                        'if',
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
                                        ],
                                        ['set!', eq, 1]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', slen, 0],
                                            [
                                                '==',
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
                                                            [zext, i64, [loadx, i8, ['i64->ptr', pkw], [shr, slen, 1], 1, 14]],
                                                            [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, slen, 1], 1, 14]]
                                                        ]
                                                    ]
                                                ],
                                                0
                                            ]
                                        ],
                                        ['set!', eq, 1]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', eq, 0],
                                [
                                    progn,
                                    ['if', ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]], [ret, m]],
                                    [
                                        'if',
                                        ['!=', fbip, 0],
                                        [
                                            'let',
                                            [[el_i, i64, ['-', ew, 1]], [own_lo, i64, ['-', ['val->i64', m], 4]]],
                                            [
                                                'if',
                                                ['and', ['u>=', el_i, own_lo], ['u<', el_i, ['tc-load', 'nursery-end']]],
                                                [progn, [store, val, ['i64->ptr', el_i], 8, k], [store, val, ['i64->ptr', el_i], 16, v], [ret, m]]
                                            ],
                                            [tailcall, "rt_w1d_fbip_map_put_root_upd", m, k, v, ['and', sflag, 31]]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_map_put_root_upd", m, k, v, ['and', sflag, 31]]
                                ],
                                [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, sflag]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['!=', fbip, 0],
            [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h],
            [tailcall, "rt_w1d_map_put_h", m, k, v, h]
        ]
    ]], [
        routine,
        "rt_w1d_map_put_str_h",
        [[m, val], [k, val], [v, val], [h, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[root, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
            [
                'let',
                [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                [
                    'if',
                    ['==', ['val->i64', root], 7],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 72]]],
                        [
                            'if',
                            ['u<=', nxt, ['hl-get']],
                            [
                                progn,
                                ['hp-set', nxt],
                                [
                                    'let',
                                    [[p0, ptr, ['i64->ptr', cur]]],
                                    [store, i64, p0, 0, 6152],
                                    [store, val, p0, 8, k],
                                    [store, val, p0, 16, v],
                                    [store, i64, p0, 24, 6376],
                                    [store, i64, p0, 32, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                    [store, val, p0, 40, ['i64->val', ['or', cur, 1]]],
                                    [store, i64, p0, 48, 6312],
                                    [store, i64, p0, 56, 1],
                                    [store, val, p0, 64, ['i64->val', ['or', ['+', cur, 24], 5]]],
                                    [ret, ['i64->val', ['or', ['+', cur, 48], 5]]]
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1d_map_put_empty_slow", h, k, v]
                    ]
                ],
                [
                    'let*',
                    [
                        [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                        [bm, i64, [load, i64, cp, 8]],
                        [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                    ],
                    [
                        'if',
                        ['==', ['and', bm, bit], 0],
                        [tailcall, "rt_w1d_map_put_root_ins", m, k, v, slot_idx, ['or', bm, bit]]
                    ],
                    [
                        'let*',
                        [[el, val, [loadx, val, cp, slot_idx, 8, 16]], [ew, i64, ['val->i64', el]]],
                        ['if', ['!=', ['and', ew, 4], 0], [tailcall, "rt_w1d_map_put_str_lvl2", m, k, v, h, slot_idx]],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], ['val->i64', k]],
                            [
                                'if',
                                ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]],
                                [ret, m],
                                [tailcall, "rt_w1d_map_put_root_upd", m, k, v, slot_idx]
                            ],
                            [tailcall, "rt_w1d_map_put_str_leaf_root", m, k, v, h, slot_idx, el]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        routine,
        "rt_w1d_map_put_str_long",
        [[m, val], [k, val], [v, val]],
        '->',
        [val],
        [
            'let*',
            [
                [kw, i64, ['val->i64', k]],
                [h, i64, [call, "rt_w1d_hash_bytes", ['+', kw, 14], [load, i64, ['i64->ptr', kw], 6]]]
            ],
            [tailcall, "rt_w1d_map_put_str_h", m, k, v, h]
        ]
    ], [
        routine,
        "rt_w1d_map_put_str_mid",
        [[m, val], [k, val], [v, val], [slen, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [kw, i64, ['val->i64', k]],
                [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                [a0, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                [b0, i64, ['xor', [load, i64, ['i64->ptr', kw], 22], sn]],
                [h0, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                [a1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, -2], h0]],
                [b1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]],
                [h, i64, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
            ],
            [tailcall, "rt_w1d_map_put_str_h", m, k, v, h]
        ]
    ]].

%% Part 23 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_map_put_str` .. `rt_w1d_map_put_unchecked` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_23() ->
    [
        [
            routine,
            "rt_w1d_map_put_str",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1d_map_put_slow", m, k, v]],
            [
                'let*',
                [[kw, i64, ['val->i64', k]], [slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                [
                    'if',
                    ['u>', slen, 16],
                    [
                        'if',
                        ['u<=', slen, 32],
                        [tailcall, "rt_w1d_map_put_str_mid", m, k, v, slen],
                        [tailcall, "rt_w1d_map_put_str_long", m, k, v]
                    ]
                ],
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
                            'let*',
                            [
                                [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                [b, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                            ],
                            ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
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
                    [tailcall, "rt_w1d_map_put_str_h", m, k, v, h]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_put_unchecked",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [mp, ptr, ['i64->ptr', ['-', ['val->i64', m], 5]]],
                    [kw, i64, ['val->i64', k]],
                    [tg, i64, ['and', kw, 7]],
                    [h, i64, 0]
                ],
                ['if', ['==', tg, 2], [tailcall, "rt_w1d_map_put_str", m, k, v]],
                [
                    'let',
                    [[root, val, [load, val, mp, 16]]],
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
                            [tailcall, "rt_w1d_map_put_slow", m, k, v]
                        ]
                    ],
                    [
                        'let',
                        [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                        [
                            'if',
                            ['==', ['val->i64', root], 7],
                            [
                                'let*',
                                [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 72]]],
                                [
                                    'if',
                                    ['u<=', nxt, ['hl-get']],
                                    [
                                        progn,
                                        ['hp-set', nxt],
                                        [
                                            'let',
                                            [[p0, ptr, ['i64->ptr', cur]]],
                                            [store, i64, p0, 0, 6152],
                                            [store, val, p0, 8, k],
                                            [store, val, p0, 16, v],
                                            [store, i64, p0, 24, 6376],
                                            [store, i64, p0, 32, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                            [store, val, p0, 40, ['i64->val', ['or', cur, 1]]],
                                            [store, i64, p0, 48, 6312],
                                            [store, i64, p0, 56, 1],
                                            [store, val, p0, 64, ['i64->val', ['or', ['+', cur, 24], 5]]],
                                            [ret, ['i64->val', ['or', ['+', cur, 48], 5]]]
                                        ]
                                    ]
                                ],
                                [tailcall, "rt_w1d_map_put_empty_slow", h, k, v]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                                [bm, i64, [load, i64, cp, 8]],
                                [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                            ],
                            [
                                'if',
                                ['==', ['and', bm, bit], 0],
                                [tailcall, "rt_w1d_map_put_root_ins", m, k, v, slot_idx, ['or', bm, bit]]
                            ],
                            [
                                'let*',
                                [[el, val, [loadx, val, cp, slot_idx, 8, 16]], [ew, i64, ['val->i64', el]]],
                                ['if', ['!=', ['and', ew, 4], 0], [tailcall, "rt_w1d_map_put_lvl2", m, k, v, h, slot_idx]],
                                [
                                    'if',
                                    ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                    [
                                        'if',
                                        ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]],
                                        [ret, m],
                                        [tailcall, "rt_w1d_map_put_root_upd", m, k, v, slot_idx]
                                    ],
                                    [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, slot_idx]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 24 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_b_map_put`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_24() ->
    [
        [
            routine,
            "rt_b_map_put",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                [
                    'let',
                    [[mp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', [load, i64, mp, 0], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                    [
                        'let*',
                        [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                        ['if', ['==', tg, 2], [tailcall, "rt_w1d_map_put_str", m, k, v]],
                        [
                            'let',
                            [[root, val, [load, val, mp, 16]]],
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
                                    [tailcall, "rt_w1d_map_put_slow", m, k, v]
                                ]
                            ],
                            [
                                'let',
                                [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                                [
                                    'if',
                                    ['==', ['val->i64', root], 7],
                                    [
                                        'let*',
                                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 72]]],
                                        [
                                            'if',
                                            ['u<=', nxt, ['hl-get']],
                                            [
                                                progn,
                                                ['hp-set', nxt],
                                                [
                                                    'let',
                                                    [[p0, ptr, ['i64->ptr', cur]]],
                                                    [store, i64, p0, 0, 6152],
                                                    [store, val, p0, 8, k],
                                                    [store, val, p0, 16, v],
                                                    [store, i64, p0, 24, 6376],
                                                    [store, i64, p0, 32, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                                    [store, val, p0, 40, ['i64->val', ['or', cur, 1]]],
                                                    [store, i64, p0, 48, 6312],
                                                    [store, i64, p0, 56, 1],
                                                    [store, val, p0, 64, ['i64->val', ['or', ['+', cur, 24], 5]]],
                                                    [ret, ['i64->val', ['or', ['+', cur, 48], 5]]]
                                                ]
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_map_put_empty_slow", h, k, v]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                                        [bm, i64, [load, i64, cp, 8]],
                                        [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', bm, bit], 0],
                                        [tailcall, "rt_w1d_map_put_root_ins", m, k, v, slot_idx, ['or', bm, bit]]
                                    ],
                                    [
                                        'let*',
                                        [[el, val, [loadx, val, cp, slot_idx, 8, 16]], [ew, i64, ['val->i64', el]]],
                                        ['if', ['!=', ['and', ew, 4], 0], [tailcall, "rt_w1d_map_put_lvl2", m, k, v, h, slot_idx]],
                                        [
                                            'if',
                                            ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                            [
                                                'if',
                                                ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]],
                                                [ret, m],
                                                [tailcall, "rt_w1d_map_put_root_upd", m, k, v, slot_idx]
                                            ],
                                            [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, slot_idx]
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

%% Cold collision-bucket helper for `rt_w1d_fbip_hnode_put` (depth 65), kept out of the hot trie-node frame.
% local
xa_air_rt_w1d_fbip_hnode_put_coll_form() ->
    [
        routine,
        "rt_w1d_fbip_hnode_put_coll",
        [[hn, val], [k, val], [v, val], [own_lo, i64]],
        '->',
        [val, i64],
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
                            [
                                'let*',
                                [
                                    [ns0, i64, ['tc-load', 'nursery-start']],
                                    [ab0, i64, ['tc-load', 'arena-base']],
                                    [ne0, i64, ['tc-load', 'nursery-end']],
                                    [lo0a, i64, [select, ['u<', ns0, ab0], ab0, ns0]],
                                    [lo0, i64, [select, ['u<', lo0a, own_lo], own_lo, lo0a]],
                                    [pr_i, i64, ['-', ['val->i64', pr], 1]]
                                ],
                                [
                                    'if',
                                    ['and', ['u>=', pr_i, lo0], ['u<', pr_i, ne0]],
                                    [
                                        progn,
                                        ['if', ['!=', ['val->i64', pk], ['val->i64', k]], [store, val, ['i64->ptr', pr_i], 8, k]],
                                        [store, val, ['i64->ptr', pr_i], 16, v],
                                        [ret, hn, 0]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [npr, val, [call, "rt_b_cons", k, v]],
                                    [ns1, i64, ['tc-load', 'nursery-start']],
                                    [ab1, i64, ['tc-load', 'arena-base']],
                                    [ne1, i64, ['tc-load', 'nursery-end']],
                                    [lo1a, i64, [select, ['u<', ns1, ab1], ab1, ns1]],
                                    [lo1, i64, [select, ['u<', lo1a, own_lo], own_lo, lo1a]],
                                    [hn_i, i64, ['-', ['val->i64', hn], 5]]
                                ],
                                [
                                    'if',
                                    ['and', ['u>=', hn_i, lo1], ['u<', hn_i, ne1]],
                                    [progn, [storex, val, ['i64->ptr', hn_i], i, 8, 16, npr], [ret, hn, 0]]
                                ],
                                ['let', [[nhn, val, [call, "rt_w1d_hnode_replace", hn, i, npr]]], [ret, nhn, 0]]
                            ]
                        ]
                    ]
                ],
                ['set!', i, ['+', i, 1]]
            ],
            ['let', [[nhn, val, [call, "rt_w1d_hnode_insert_kv", hn, ns, 4294967296, k, v]]], [ret, nhn, 1]]
        ]
    ].

%% Hot trie-node routine `rt_w1d_fbip_hnode_put` for depth >= 2 and non-owned FBIP updates (under 150 LOC cap).
% local
xa_air_rt_w1d_fbip_hnode_put_form() ->
    [routine, "rt_w1d_fbip_hnode_put", [[hn, val], [h_rem, i64], [depth, i64], [k, val], [v, val], [own_lo, i64]], '->', [val, i64], ['let', [[bm, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 8]]], ['if', ['!=', [shr, bm, 32], 0], [tailcall, "rt_w1d_fbip_hnode_put_coll", hn, k, v, own_lo]], [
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
                    [call, "rt_w1d_fbip_hnode_put", el, [shr, h_rem, 5], ['+', depth, 5], k, v, own_lo],
                    ['if', ['==', ['val->i64', nc], ['val->i64', el]], [ret, hn, added]],
                    [
                        'let*',
                        [
                            [ns1, i64, ['tc-load', 'nursery-start']],
                            [ab1, i64, ['tc-load', 'arena-base']],
                            [ne1, i64, ['tc-load', 'nursery-end']],
                            [lo1a, i64, [select, ['u<', ns1, ab1], ab1, ns1]],
                            [lo1, i64, [select, ['u<', lo1a, own_lo], own_lo, lo1a]],
                            [hn_i, i64, ['-', ['val->i64', hn], 5]]
                        ],
                        [
                            'if',
                            ['and', ['u>=', hn_i, lo1], ['u<', hn_i, ne1]],
                            [progn, [storex, val, ['i64->ptr', hn_i], slot_idx, 8, 16, nc], [ret, hn, added]]
                        ]
                    ],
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
                        ['==', ktg, 2],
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
                        [[pv, val, [load, val, ['i64->ptr', ['-', ['val->i64', el], 1]], 16]]],
                        ['if', ['==', ['val->i64', pv], ['val->i64', v]], [ret, hn, 0]],
                        [
                            'let*',
                            [
                                [ns0, i64, ['tc-load', 'nursery-start']],
                                [ab0, i64, ['tc-load', 'arena-base']],
                                [ne0, i64, ['tc-load', 'nursery-end']],
                                [lo0a, i64, [select, ['u<', ns0, ab0], ab0, ns0]],
                                [lo0, i64, [select, ['u<', lo0a, own_lo], own_lo, lo0a]],
                                [el_i, i64, ['-', ['val->i64', el], 1]]
                            ],
                            [
                                'if',
                                ['and', ['u>=', el_i, lo0], ['u<', el_i, ne0]],
                                [
                                    progn,
                                    ['if', ['!=', ['val->i64', pk], ['val->i64', k]], [store, val, ['i64->ptr', el_i], 8, k]],
                                    [store, val, ['i64->ptr', el_i], 16, v],
                                    [ret, hn, 0]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [npr, val, [call, "rt_b_cons", k, v]],
                                [ns1, i64, ['tc-load', 'nursery-start']],
                                [ab1, i64, ['tc-load', 'arena-base']],
                                [ne1, i64, ['tc-load', 'nursery-end']],
                                [lo1a, i64, [select, ['u<', ns1, ab1], ab1, ns1]],
                                [lo1, i64, [select, ['u<', lo1a, own_lo], own_lo, lo1a]],
                                [hn_i, i64, ['-', ['val->i64', hn], 5]]
                            ],
                            [
                                'if',
                                ['and', ['u>=', hn_i, lo1], ['u<', hn_i, ne1]],
                                [progn, [storex, val, ['i64->ptr', hn_i], slot_idx, 8, 16, npr], [ret, hn, 0]]
                            ],
                            ['let', [[nhn, val, [call, "rt_w1d_hnode_replace", hn, slot_idx, npr]]], [ret, nhn, 0]]
                        ]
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
                                    ['==', pk2t, 2],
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
                            [ns1, i64, ['tc-load', 'nursery-start']],
                            [ab1, i64, ['tc-load', 'arena-base']],
                            [ne1, i64, ['tc-load', 'nursery-end']],
                            [lo1a, i64, [select, ['u<', ns1, ab1], ab1, ns1]],
                            [lo1, i64, [select, ['u<', lo1a, own_lo], own_lo, lo1a]],
                            [hn_i, i64, ['-', ['val->i64', hn], 5]]
                        ],
                        [
                            'if',
                            ['and', ['u>=', hn_i, lo1], ['u<', hn_i, ne1]],
                            [progn, [storex, val, ['i64->ptr', hn_i], slot_idx, 8, 16, sub], [ret, hn, 1]]
                        ],
                        ['let', [[nhn, val, [call, "rt_w1d_hnode_replace", hn, slot_idx, sub]]], [ret, nhn, 1]]
                    ]
                ]
            ]
        ]
    ]]].

%% Part 25a of the Group B HAMT map routine bundle: frameless FBIP single-bump root insert/update/split helpers.
% local
xa_air_rt_w1d_hamt_part_25a() ->
    [
        [
            routine,
            "rt_w1d_fbip_map_put_root_ins",
            [[m, val], [k, val], [v, val], [slot_idx, i64], [nbmap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [need, i64, ['+', [shr, [load, i64, ['i64->ptr', rw], -5], 8], 32]]
                ],
                ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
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
                            [pre_b, i64, [shl, slot_idx, 3]],
                            [sp, ptr, ['i64->ptr', ['-', rw, 5]]]
                        ],
                        [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                        [store, val, dp, ['+', 16, pre_b], ['i64->val', ['+', cur, 1]]],
                        [
                            'let',
                            [[mp, ptr, ['i64->ptr', ['-', ['val->i64', m], 5]]]],
                            [store, i64, mp, 8, ['+', [load, i64, mp, 8], 1]],
                            [store, val, mp, 16, ['i64->val', ['+', hn_p, 5]]]
                        ],
                        [
                            'if',
                            ['>', pre_b, 0],
                            [
                                'if',
                                ['>', pre_b, 32],
                                [
                                    'let',
                                    [[off, i64, 16]],
                                    [
                                        while,
                                        ['<', off, ['-', pre_b, 16]],
                                        [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], sp, off]],
                                        [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], sp, ['+', off, 16]]],
                                        ['set!', off, ['+', off, 32]]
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
                                    'let',
                                    [[dt, ptr, ['ptr+', dp, ['+', 24, pre_b]]], [st, ptr, ['ptr+', sp, ['+', 16, pre_b]]]],
                                    [
                                        'if',
                                        ['>', tail_b, 32],
                                        [
                                            'let',
                                            [[off, i64, 0]],
                                            [
                                                while,
                                                ['<', off, ['-', tail_b, 32]],
                                                [vstore, [vec, i8, 16], dt, off, [vload, [vec, i8, 16], st, off]],
                                                [vstore, [vec, i8, 16], dt, ['+', off, 16], [vload, [vec, i8, 16], st, ['+', off, 16]]],
                                                ['set!', off, ['+', off, 32]]
                                            ],
                                            [vstore, [vec, i8, 16], dt, ['-', tail_b, 32], [vload, [vec, i8, 16], st, ['-', tail_b, 32]]],
                                            [vstore, [vec, i8, 16], dt, ['-', tail_b, 16], [vload, [vec, i8, 16], st, ['-', tail_b, 16]]]
                                        ],
                                        [
                                            'if',
                                            ['>=', tail_b, 16],
                                            [
                                                progn,
                                                [vstore, [vec, i8, 16], dt, 0, [vload, [vec, i8, 16], st, 0]],
                                                [vstore, [vec, i8, 16], dt, ['-', tail_b, 16], [vload, [vec, i8, 16], st, ['-', tail_b, 16]]]
                                            ],
                                            [store, i64, dt, 0, [load, i64, st, 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_root_upd",
            [[m, val], [k, val], [v, val], [slot_idx, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                    [own_lo, i64, ['-', ['val->i64', m], 4]]
                ],
                [
                    'if',
                    ['or', ['u<', r_src, own_lo], ['u>=', r_src, ['tc-load', 'nursery-end']]],
                    [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                    ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
                    ['hp-set', nxt],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        [store, i64, pp, 0, 6152],
                        [store, val, pp, 8, k],
                        [store, val, pp, 16, v],
                        [storex, val, ['i64->ptr', r_src], slot_idx, 8, 16, ['i64->val', ['+', cur, 1]]],
                        [ret, m]
                    ]
                ]
            ]
        ]
    ].

%% Part 25b of the Group B HAMT map routine bundle: frameless FBIP root/lvl2 split and lvl2 insert helpers.
% local
xa_air_rt_w1d_hamt_part_25b() ->
    [
        [
            routine,
            "rt_w1d_fbip_map_put_root_split_do",
            [[m, val], [k, val], [v, val], [slot_idx, i64], [i01, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                    [own_lo, i64, ['-', ['val->i64', m], 4]]
                ],
                [
                    'if',
                    ['or', ['u<', r_src, own_lo], ['u>=', r_src, ['tc-load', 'nursery-end']]],
                    [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 56]]],
                    ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
                    ['hp-set', nxt],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        [store, i64, pp, 0, 6152],
                        [store, val, pp, 8, k],
                        [store, val, pp, 16, v],
                        [store, i64, pp, 24, 8424],
                        [
                            'let*',
                            [
                                [i0, i64, ['and', i01, 31]],
                                [i1, i64, [shr, i01, 8]],
                                [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                            ],
                            [
                                store,
                                i64,
                                pp,
                                32,
                                ['or', [zext, i64, [loadx, i32, bt, i0, 4, 0]], [zext, i64, [loadx, i32, bt, i1, 4, 0]]]
                            ],
                            [
                                'let',
                                [[old_el, val, [loadx, val, ['i64->ptr', r_src], slot_idx, 8, 16]]],
                                [
                                    'if',
                                    ['<', i0, i1],
                                    [progn, [store, val, pp, 40, old_el], [store, val, pp, 48, ['i64->val', ['+', cur, 1]]]],
                                    [progn, [store, val, pp, 40, ['i64->val', ['+', cur, 1]]], [store, val, pp, 48, old_el]]
                                ]
                            ]
                        ],
                        [storex, val, ['i64->ptr', r_src], slot_idx, 8, 16, ['i64->val', ['+', cur, 29]]],
                        [
                            store,
                            i64,
                            ['i64->ptr', ['val->i64', m]],
                            3,
                            ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]
                        ],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_lvl2_ins",
            [[m, val], [k, val], [v, val], [slots, i64], [nbmap, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [cw, i64, ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]]],
                    [need, i64, ['+', [shr, [load, i64, ['i64->ptr', cw], -5], 8], 32]]
                ],
                ['if', ['u>', ['+', ['hp-get'], need], ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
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
                            [ch_p, i64, ['+', cur, 24]],
                            [dp, ptr, ['i64->ptr', ch_p]],
                            [new_totb, i64, ['-', need, 24]],
                            [r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]],
                            [
                                sp,
                                ptr,
                                ['i64->ptr', ['-', ['val->i64', [loadx, val, ['i64->ptr', r_src], ['and', slots, 255], 8, 16]], 5]]
                            ]
                        ],
                        [store, i64, dp, 0, ['or', [shl, new_totb, 8], 232]],
                        [storex, val, ['i64->ptr', r_src], ['and', slots, 255], 8, 16, ['i64->val', ['+', ch_p, 5]]],
                        [
                            store,
                            i64,
                            ['i64->ptr', ['val->i64', m]],
                            3,
                            ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]
                        ],
                        [
                            'let',
                            [[pre_b, i64, [shl, [shr, slots, 8], 3]]],
                            [store, val, dp, ['+', 16, pre_b], ['i64->val', ['-', ch_p, 23]]],
                            [
                                'if',
                                ['>', pre_b, 0],
                                [
                                    'if',
                                    ['>', pre_b, 32],
                                    [
                                        'let',
                                        [[off, i64, 16]],
                                        [
                                            while,
                                            ['<', off, ['-', pre_b, 16]],
                                            [vstore, [vec, i8, 16], dp, off, [vload, [vec, i8, 16], sp, off]],
                                            [vstore, [vec, i8, 16], dp, ['+', off, 16], [vload, [vec, i8, 16], sp, ['+', off, 16]]],
                                            ['set!', off, ['+', off, 32]]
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
                                        'let',
                                        [[dt, ptr, ['ptr+', dp, ['+', 24, pre_b]]], [st, ptr, ['ptr+', sp, ['+', 16, pre_b]]]],
                                        [
                                            'if',
                                            ['>', tail_b, 32],
                                            [
                                                'let',
                                                [[off, i64, 0]],
                                                [
                                                    while,
                                                    ['<', off, ['-', tail_b, 32]],
                                                    [vstore, [vec, i8, 16], dt, off, [vload, [vec, i8, 16], st, off]],
                                                    [vstore, [vec, i8, 16], dt, ['+', off, 16], [vload, [vec, i8, 16], st, ['+', off, 16]]],
                                                    ['set!', off, ['+', off, 32]]
                                                ],
                                                [vstore, [vec, i8, 16], dt, ['-', tail_b, 32], [vload, [vec, i8, 16], st, ['-', tail_b, 32]]],
                                                [vstore, [vec, i8, 16], dt, ['-', tail_b, 16], [vload, [vec, i8, 16], st, ['-', tail_b, 16]]]
                                            ],
                                            [
                                                'if',
                                                ['>=', tail_b, 16],
                                                [
                                                    progn,
                                                    [vstore, [vec, i8, 16], dt, 0, [vload, [vec, i8, 16], st, 0]],
                                                    [vstore, [vec, i8, 16], dt, ['-', tail_b, 16], [vload, [vec, i8, 16], st, ['-', tail_b, 16]]]
                                                ],
                                                [store, i64, dt, 0, [load, i64, st, 0]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [ret, m]
                    ]
                ]
            ]
        ]
    ].

%% Part 25c of the Group B HAMT map routine bundle: frameless FBIP lvl2 split-do & lvl2 probes.
% local
xa_air_rt_w1d_hamt_part_25c() ->
    [
        [
            routine,
            "rt_w1d_fbip_map_put_lvl2_split_do",
            [[m, val], [k, val], [v, val], [slots, i64], [i01, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [c_src, i64, ['-', ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]], 5]],
                    [own_lo, i64, ['-', ['val->i64', m], 4]]
                ],
                [
                    'if',
                    ['or', ['u<', c_src, own_lo], ['u>=', c_src, ['tc-load', 'nursery-end']]],
                    [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 56]]],
                    ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
                    ['hp-set', nxt],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        [store, i64, pp, 0, 6152],
                        [store, val, pp, 8, k],
                        [store, val, pp, 16, v],
                        [store, i64, pp, 24, 8424],
                        [
                            'let*',
                            [
                                [i0, i64, ['and', i01, 31]],
                                [i1, i64, [shr, i01, 8]],
                                [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                            ],
                            [
                                store,
                                i64,
                                pp,
                                32,
                                ['or', [zext, i64, [loadx, i32, bt, i0, 4, 0]], [zext, i64, [loadx, i32, bt, i1, 4, 0]]]
                            ],
                            [
                                'let*',
                                [[c_slot, i64, [shr, slots, 8]], [old_cel, val, [loadx, val, ['i64->ptr', c_src], c_slot, 8, 16]]],
                                [
                                    'if',
                                    ['<', i0, i1],
                                    [progn, [store, val, pp, 40, old_cel], [store, val, pp, 48, ['i64->val', ['+', cur, 1]]]],
                                    [progn, [store, val, pp, 40, ['i64->val', ['+', cur, 1]]], [store, val, pp, 48, old_cel]]
                                ],
                                [storex, val, ['i64->ptr', c_src], c_slot, 8, 16, ['i64->val', ['+', cur, 29]]]
                            ]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ['val->i64', m]],
                            3,
                            ['+', [load, i64, ['i64->ptr', ['val->i64', m]], 3], 1]
                        ],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_lvl2_upd",
            [[m, val], [k, val], [v, val], [slots, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [rw, i64, ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                    [c_src, i64, ['-', ['val->i64', [loadx, val, ['i64->ptr', rw], ['and', slots, 255], 8, 11]], 5]],
                    [own_lo, i64, ['-', ['val->i64', m], 4]]
                ],
                [
                    'if',
                    ['or', ['u<', c_src, own_lo], ['u>=', c_src, ['tc-load', 'nursery-end']]],
                    [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]
                ],
                [
                    'let*',
                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 24]]],
                    ['if', ['u>', nxt, ['hl-get']], [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]],
                    ['hp-set', nxt],
                    [
                        'let',
                        [[pp, ptr, ['i64->ptr', cur]]],
                        [store, i64, pp, 0, 6152],
                        [store, val, pp, 8, k],
                        [store, val, pp, 16, v],
                        [storex, val, ['i64->ptr', c_src], [shr, slots, 8], 8, 16, ['i64->val', ['+', cur, 1]]],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_lvl2",
            [[m, val], [k, val], [v, val], [h, i64], [r_slot, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [
                        c_src,
                        i64,
                        [
                            '-',
                            [
                                'val->i64',
                                [
                                    loadx,
                                    val,
                                    ['i64->ptr', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                                    r_slot,
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    [bm, i64, [load, i64, ['i64->ptr', c_src], 8]],
                    [bit, i64, [shl, 1, ['and', [shr, h, 5], 31]]]
                ],
                [
                    'if',
                    ['==', ['and', bm, bit], 0],
                    [
                        'let',
                        [[r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]]],
                        [
                            'if',
                            ['and', ['u>=', r_src, ['-', ['val->i64', m], 4]], ['u<', r_src, ['tc-load', 'nursery-end']]],
                            [
                                tailcall,
                                "rt_w1d_fbip_map_put_lvl2_ins",
                                m,
                                k,
                                v,
                                ['or', r_slot, [shl, [popcnt, ['and', bm, ['-', bit, 1]]], 8]],
                                ['or', bm, bit]
                            ]
                        ],
                        [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
                    ]
                ],
                [
                    'let*',
                    [
                        [c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                        [cel, val, [loadx, val, ['i64->ptr', c_src], c_slot, 8, 16]],
                        [cew, i64, ['val->i64', cel]]
                    ],
                    [
                        'if',
                        ['==', ['and', cew, 4], 0],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', cew], 7]], ['val->i64', k]],
                            [
                                progn,
                                ['if', ['==', ['val->i64', [load, val, ['i64->ptr', cew], 15]], ['val->i64', v]], [ret, m]],
                                [
                                    'let',
                                    [[cel_i, i64, ['-', cew, 1]]],
                                    [
                                        'if',
                                        ['and', ['u>=', cel_i, ['-', ['val->i64', m], 4]], ['u<', cel_i, ['tc-load', 'nursery-end']]],
                                        [progn, [store, val, ['i64->ptr', cel_i], 16, v], [ret, m]]
                                    ],
                                    [tailcall, "rt_w1d_fbip_map_put_lvl2_upd", m, k, v, ['or', r_slot, [shl, c_slot, 8]]]
                                ]
                            ],
                            [tailcall, "rt_w1d_map_put_lvl2_split", m, k, v, h, ['or', ['or', r_slot, [shl, c_slot, 8]], 65536]]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_str_lvl2",
            [[m, val], [k, val], [v, val], [h, i64], [r_slot, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [
                        c_src,
                        i64,
                        [
                            '-',
                            [
                                'val->i64',
                                [
                                    loadx,
                                    val,
                                    ['i64->ptr', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]]],
                                    r_slot,
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    [bm, i64, [load, i64, ['i64->ptr', c_src], 8]],
                    [bit, i64, [shl, 1, ['and', [shr, h, 5], 31]]]
                ],
                [
                    'if',
                    ['==', ['and', bm, bit], 0],
                    [
                        'let',
                        [[r_src, i64, ['-', ['val->i64', [load, val, ['i64->ptr', ['val->i64', m]], 11]], 5]]],
                        [
                            'if',
                            ['and', ['u>=', r_src, ['-', ['val->i64', m], 4]], ['u<', r_src, ['tc-load', 'nursery-end']]],
                            [
                                tailcall,
                                "rt_w1d_fbip_map_put_lvl2_ins",
                                m,
                                k,
                                v,
                                ['or', r_slot, [shl, [popcnt, ['and', bm, ['-', bit, 1]]], 8]],
                                ['or', bm, bit]
                            ]
                        ],
                        [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
                    ]
                ],
                [
                    'let*',
                    [
                        [c_slot, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                        [cel, val, [loadx, val, ['i64->ptr', c_src], c_slot, 8, 16]],
                        [cew, i64, ['val->i64', cel]]
                    ],
                    [
                        'if',
                        ['==', ['and', cew, 4], 0],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', cew], 7]], ['val->i64', k]],
                            [
                                progn,
                                ['if', ['==', ['val->i64', [load, val, ['i64->ptr', cew], 15]], ['val->i64', v]], [ret, m]],
                                [
                                    'let',
                                    [[cel_i, i64, ['-', cew, 1]]],
                                    [
                                        'if',
                                        ['and', ['u>=', cel_i, ['-', ['val->i64', m], 4]], ['u<', cel_i, ['tc-load', 'nursery-end']]],
                                        [progn, [store, val, ['i64->ptr', cel_i], 16, v], [ret, m]]
                                    ],
                                    [tailcall, "rt_w1d_fbip_map_put_lvl2_upd", m, k, v, ['or', r_slot, [shl, c_slot, 8]]]
                                ]
                            ],
                            [
                                tailcall,
                                "rt_w1d_map_put_str_leaf_lvl2",
                                m,
                                k,
                                v,
                                h,
                                ['or', ['or', r_slot, [shl, c_slot, 8]], 65536],
                                cel
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
            ]
        ]
    ].

%% Part 25 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_fbip_map_put_h` .. `rt_w1d_fbip_map_put_str_long` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_25() ->
    [
        [
            routine,
            "rt_w1d_fbip_map_put_h",
            [[m, val], [k, val], [v, val], [h, i64]],
            '->',
            [val],
            [
                'let',
                [[root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]]],
                [
                    'if',
                    ['==', ['val->i64', root], 7],
                    [
                        'let*',
                        [
                            [pr, val, [call, "rt_b_cons", k, v]],
                            [
                                hn,
                                val,
                                [
                                    call,
                                    "rt_w1d_hnode_mk1",
                                    [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h, 31], 4, 0]],
                                    pr
                                ]
                            ],
                            [ns1, i64, ['tc-load', 'nursery-start']],
                            [ab1, i64, ['tc-load', 'arena-base']],
                            [ne1, i64, ['tc-load', 'nursery-end']],
                            [lo1, i64, [select, ['u<', ns1, ab1], ab1, ns1]],
                            [m_i, i64, ['-', ['val->i64', m], 5]]
                        ],
                        [
                            'if',
                            ['and', ['u>=', m_i, lo1], ['u<', m_i, ne1]],
                            [progn, [store, i64, ['i64->ptr', m_i], 8, 1], [store, val, ['i64->ptr', m_i], 16, hn], [ret, m]]
                        ],
                        [tailcall, "rt_w1d_map_alloc", 1, hn]
                    ]
                ],
                [
                    'let',
                    [[own_lo, i64, ['+', ['-', ['val->i64', m], 5], 1]]],
                    [
                        'let-mv',
                        [[nroot, val], [added, i64]],
                        [call, "rt_w1d_fbip_hnode_put", root, h, 0, k, v, own_lo],
                        ['if', ['and', ['==', ['val->i64', nroot], ['val->i64', root]], ['==', added, 0]], [ret, m]],
                        [
                            'let*',
                            [
                                [m_i, i64, ['-', ['val->i64', m], 5]],
                                [cnt, i64, [load, i64, ['i64->ptr', m_i], 8]],
                                [ns1, i64, ['tc-load', 'nursery-start']],
                                [ab1, i64, ['tc-load', 'arena-base']],
                                [ne1, i64, ['tc-load', 'nursery-end']],
                                [lo1, i64, [select, ['u<', ns1, ab1], ab1, ns1]]
                            ],
                            [
                                'if',
                                ['and', ['u>=', m_i, lo1], ['u<', m_i, ne1]],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', m_i], 8, ['+', cnt, added]],
                                    [store, val, ['i64->ptr', m_i], 16, nroot],
                                    [ret, m]
                                ]
                            ],
                            [tailcall, "rt_w1d_map_alloc", ['+', cnt, added], nroot]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_slow",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            ['let', [[h, i64, [call, "rt_val_hash", k]]], [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_str_h",
            [[m, val], [k, val], [v, val], [h, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [root, val, [load, val, ['i64->ptr', ['val->i64', m]], 11]],
                    [bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]
                ],
                [
                    'if',
                    ['==', ['val->i64', root], 7],
                    [
                        'let*',
                        [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 48]]],
                        [
                            'if',
                            ['u<=', nxt, ['hl-get']],
                            [
                                progn,
                                ['hp-set', nxt],
                                [
                                    'let',
                                    [[p0, ptr, ['i64->ptr', cur]], [mp, ptr, ['i64->ptr', ['-', ['val->i64', m], 5]]]],
                                    [store, i64, p0, 0, 6152],
                                    [store, val, p0, 8, k],
                                    [store, val, p0, 16, v],
                                    [store, i64, p0, 24, 6376],
                                    [store, i64, p0, 32, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                    [store, val, p0, 40, ['i64->val', ['+', cur, 1]]],
                                    [store, i64, mp, 8, 1],
                                    [store, val, mp, 16, ['i64->val', ['+', cur, 29]]],
                                    [ret, m]
                                ]
                            ]
                        ],
                        [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
                    ]
                ],
                [
                    'let*',
                    [
                        [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                        [bm, i64, [load, i64, cp, 8]],
                        [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                        [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                    ],
                    [
                        'if',
                        ['==', ['and', bm, bit], 0],
                        [tailcall, "rt_w1d_fbip_map_put_root_ins", m, k, v, slot_idx, ['or', bm, bit]]
                    ],
                    [
                        'let*',
                        [[el, val, [loadx, val, cp, slot_idx, 8, 16]], [ew, i64, ['val->i64', el]]],
                        ['if', ['!=', ['and', ew, 4], 0], [tailcall, "rt_w1d_fbip_map_put_str_lvl2", m, k, v, h, slot_idx]],
                        [
                            'if',
                            ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], ['val->i64', k]],
                            [
                                progn,
                                ['if', ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]], [ret, m]],
                                [
                                    'let',
                                    [[el_i, i64, ['-', ew, 1]], [own_lo, i64, ['-', ['val->i64', m], 4]]],
                                    [
                                        'if',
                                        ['and', ['u>=', el_i, own_lo], ['u<', el_i, ['tc-load', 'nursery-end']]],
                                        [progn, [store, val, ['i64->ptr', el_i], 16, v], [ret, m]]
                                    ],
                                    [tailcall, "rt_w1d_fbip_map_put_root_upd", m, k, v, slot_idx]
                                ]
                            ],
                            [tailcall, "rt_w1d_map_put_str_leaf_root", m, k, v, h, ['or', slot_idx, 65536], el]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_str_long",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [kw, i64, ['val->i64', k]],
                    [h, i64, [call, "rt_w1d_hash_bytes_raw", ['+', kw, 14], [load, i64, ['i64->ptr', kw], 6]]]
                ],
                [tailcall, "rt_w1d_fbip_map_put_str_h", m, k, v, h]
            ]
        ]
    ].

%% Part 26a of the Group B HAMT map routine bundle: `rt_w1d_fbip_map_put_str_mid` and `rt_w1d_fbip_map_put_str`.
% local
xa_air_rt_w1d_hamt_part_26a() ->
    [
        [
            routine,
            "rt_w1d_fbip_map_put_str_mid",
            [[m, val], [k, val], [v, val], [slen, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [kw, i64, ['val->i64', k]],
                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                    [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]],
                    [a0, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                    [b0, i64, ['xor', [load, i64, ['i64->ptr', kw], 22], sn]],
                    [h0, i64, ['xor', ['*', a0, b0], [umulh, a0, b0]]],
                    [a1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, -2], h0]],
                    [b1, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]],
                    [h, i64, ['xor', ['*', a1, b1], [umulh, a1, b1]]]
                ],
                [tailcall, "rt_w1d_fbip_map_put_str_h", m, k, v, h]
            ]
        ],
        [
            routine,
            "rt_w1d_fbip_map_put_str",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[kw, i64, ['val->i64', k]], [slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                [
                    'if',
                    ['u>', slen, 16],
                    [
                        'if',
                        ['u<=', slen, 32],
                        [tailcall, "rt_w1d_fbip_map_put_str_mid", m, k, v, slen],
                        [tailcall, "rt_w1d_fbip_map_put_str_long", m, k, v]
                    ]
                ],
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
                            'let*',
                            [
                                [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                [b, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                            ],
                            ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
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
                    [tailcall, "rt_w1d_fbip_map_put_str_h", m, k, v, h]
                ]
            ]
        ]
    ].

%% Part 26 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_fbip_map_put`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_26() ->
    [
        [
            routine,
            "rt_fbip_map_put",
            [[m, val], [k, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_b_map_put", m, k, v]],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                ['if', ['!=', [load, i64, ['i64->ptr', w], -5], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                [
                    'let*',
                    [
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ab, i64, ['tc-load', 'arena-base']],
                        [lo, i64, [select, ['u<', ns, ab], ab, ns]]
                    ],
                    [
                        'if',
                        ['or', ['u<', ['-', w, 5], lo], ['u>=', ['-', w, 5], ['tc-load', 'nursery-end']]],
                        [tailcall, "rt_b_map_put", m, k, v]
                    ]
                ],
                [
                    'let*',
                    [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                    ['if', ['==', tg, 2], [tailcall, "rt_w1d_fbip_map_put_str", m, k, v]],
                    [
                        'let',
                        [[root, val, [load, val, ['i64->ptr', w], 11]]],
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
                                [tailcall, "rt_w1d_fbip_map_put_slow", m, k, v]
                            ]
                        ],
                        [
                            'let',
                            [[bt, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]]]],
                            [
                                'if',
                                ['==', ['val->i64', root], 7],
                                [
                                    'let*',
                                    [[cur, i64, ['hp-get']], [nxt, i64, ['+', cur, 48]]],
                                    [
                                        'if',
                                        ['u<=', nxt, ['hl-get']],
                                        [
                                            progn,
                                            ['hp-set', nxt],
                                            [
                                                'let',
                                                [[p0, ptr, ['i64->ptr', cur]]],
                                                [store, i64, p0, 0, 6152],
                                                [store, val, p0, 8, k],
                                                [store, val, p0, 16, v],
                                                [store, i64, p0, 24, 6376],
                                                [store, i64, p0, 32, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                                [store, val, p0, 40, ['i64->val', ['+', cur, 1]]],
                                                [store, i64, ['i64->ptr', w], 3, 1],
                                                [store, val, ['i64->ptr', w], 11, ['i64->val', ['+', cur, 29]]],
                                                [ret, m]
                                            ]
                                        ]
                                    ],
                                    [tailcall, "rt_w1d_fbip_map_put_h", m, k, v, h]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                                    [bm, i64, [load, i64, cp, 8]],
                                    [bit, i64, [zext, i64, [loadx, i32, bt, ['and', h, 31], 4, 0]]],
                                    [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', bm, bit], 0],
                                    [tailcall, "rt_w1d_fbip_map_put_root_ins", m, k, v, slot_idx, ['or', bm, bit]]
                                ],
                                [
                                    'let*',
                                    [[el, val, [loadx, val, cp, slot_idx, 8, 16]], [ew, i64, ['val->i64', el]]],
                                    ['if', ['!=', ['and', ew, 4], 0], [tailcall, "rt_w1d_fbip_map_put_lvl2", m, k, v, h, slot_idx]],
                                    [
                                        'if',
                                        ['==', ['val->i64', [load, val, ['i64->ptr', ew], 7]], kw],
                                        [
                                            progn,
                                            ['if', ['==', ['val->i64', [load, val, ['i64->ptr', ew], 15]], ['val->i64', v]], [ret, m]],
                                            [
                                                'let',
                                                [[el_i, i64, ['-', ew, 1]], [own_lo, i64, ['-', w, 4]]],
                                                [
                                                    'if',
                                                    ['and', ['u>=', el_i, own_lo], ['u<', el_i, ['tc-load', 'nursery-end']]],
                                                    [progn, [store, val, ['i64->ptr', el_i], 16, v], [ret, m]]
                                                ],
                                                [tailcall, "rt_w1d_fbip_map_put_root_upd", m, k, v, slot_idx]
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_map_put_root_split", m, k, v, h, ['or', slot_idx, 65536]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 27 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_hnode_del` .. `rt_b_map_del` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_27() ->
    [
        [
            routine,
            "rt_w1d_hnode_del",
            [[hn, val], [h_rem, i64], [depth, i64], [k, val]],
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
                                        progn,
                                        ['if', ['<=', ns, 1], [ret, [nil], 1]],
                                        [
                                            'if',
                                            ['==', ns, 2],
                                            [
                                                'let',
                                                [[other_idx, i64, ['if', ['==', i, 0], 1, 0]]],
                                                [ret, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], other_idx, 8, 16], 1]
                                            ]
                                        ],
                                        ['let', [[nhn, val, [call, "rt_w1d_hnode_remove", hn, i, 4294967296]]], [ret, nhn, 1]]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, hn, 0]
                    ]
                ],
                [
                    'let',
                    [
                        [
                            bit,
                            i64,
                            [
                                zext,
                                i64,
                                [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h_rem, 31], 4, 0]
                            ]
                        ]
                    ],
                    ['if', ['==', ['and', bm, bit], 0], [ret, hn, 0]],
                    [
                        'let*',
                        [
                            [slot_idx, i64, [popcnt, ['and', bm, ['-', bit, 1]]]],
                            [hdr, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0]],
                            [ns, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], slot_idx, 8, 16]],
                            [ew, i64, ['val->i64', el]]
                        ],
                        [
                            'if',
                            ['==', ['and', ew, 4], 0],
                            [
                                'let*',
                                [
                                    [pk, val, [load, val, ['i64->ptr', ew], 7]],
                                    [pkw, i64, ['val->i64', pk]],
                                    [kw, i64, ['val->i64', k]],
                                    [ktg, i64, ['and', kw, 7]],
                                    [matched, i64, 0]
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
                                        progn,
                                        ['if', ['<=', ns, 1], [ret, [nil], 1]],
                                        [
                                            'if',
                                            ['==', ns, 2],
                                            [
                                                'let*',
                                                [
                                                    [other_idx, i64, ['if', ['==', slot_idx, 0], 1, 0]],
                                                    ['rem', val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], other_idx, 8, 16]]
                                                ],
                                                ['if', ['==', ['and', ['val->i64', 'rem'], 7], 1], [ret, 'rem', 1]]
                                            ]
                                        ],
                                        ['let', [[nhn, val, [call, "rt_w1d_hnode_remove", hn, slot_idx, ['xor', bm, bit]]]], [ret, nhn, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', matched, 2],
                                    [
                                        'if',
                                        ['==', ['if', ['<', depth, 64], [shr, [call, "rt_val_hash", pk], depth], 0], h_rem],
                                        ['call-void', "rt_err_depth"]
                                    ]
                                ],
                                [ret, hn, 0]
                            ]
                        ],
                        [
                            'let-mv',
                            [[nc, val], [deld, i64]],
                            [call, "rt_w1d_hnode_del", el, [shr, h_rem, 5], ['+', depth, 5], k],
                            ['if', ['==', deld, 0], [ret, hn, 0]],
                            [
                                'if',
                                ['==', ['val->i64', nc], 7],
                                [
                                    progn,
                                    ['if', ['<=', ns, 1], [ret, [nil], 1]],
                                    [
                                        'if',
                                        ['==', ns, 2],
                                        [
                                            'let*',
                                            [
                                                [other_idx, i64, ['if', ['==', slot_idx, 0], 1, 0]],
                                                ['rem', val, [loadx, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], other_idx, 8, 16]]
                                            ],
                                            ['if', ['==', ['and', ['val->i64', 'rem'], 7], 1], [ret, 'rem', 1]]
                                        ]
                                    ],
                                    ['let', [[nhn, val, [call, "rt_w1d_hnode_remove", hn, slot_idx, ['xor', bm, bit]]]], [ret, nhn, 1]]
                                ]
                            ],
                            ['if', ['and', ['==', ns, 1], ['==', ['and', ['val->i64', nc], 7], 1]], [ret, nc, 1]],
                            ['let', [[nhn, val, [call, "rt_w1d_hnode_replace", hn, slot_idx, nc]]], [ret, nhn, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_del_h",
            [[m, val], [h, i64], [k, val]],
            '->',
            [val],
            [
                'let',
                [[root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]]],
                [
                    'let-mv',
                    [[nroot, val], [deld, i64]],
                    [call, "rt_w1d_hnode_del", root, h, 0, k],
                    ['if', ['==', deld, 0], [ret, m]],
                    ['if', ['==', ['val->i64', nroot], 7], [tailcall, "rt_b_make_map"]],
                    [
                        'if',
                        ['==', ['and', ['val->i64', nroot], 7], 1],
                        [
                            'let*',
                            [
                                [hk, i64, [call, "rt_val_hash", [load, val, ['i64->ptr', ['-', ['val->i64', nroot], 1]], 8]]],
                                [wrapped, val, [call, "rt_w1d_hnode_mk1", [shl, 1, ['and', hk, 31]], nroot]],
                                [cnt, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', m], 5]], 8]]
                            ],
                            [tailcall, "rt_w1d_map_alloc", ['-', cnt, 1], wrapped]
                        ]
                    ],
                    [
                        'let',
                        [[cnt, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', m], 5]], 8]]],
                        [tailcall, "rt_w1d_map_alloc", ['-', cnt, 1], nroot]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_map_del_slow",
            [[m, val], [k, val]],
            '->',
            [val],
            ['let', [[h, i64, [call, "rt_val_hash", k]]], [tailcall, "rt_w1d_map_del_h", m, h, k]]
        ],
        [
            routine,
            "rt_b_map_del",
            [[m, val], [k, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                [
                    'let',
                    [[mp, ptr, ['i64->ptr', ['-', w, 5]]]],
                    ['if', ['!=', [load, i64, mp, 0], 6312], [tailcall, "rt_w1d_err_not_map_val"]],
                    [
                        'let',
                        [[root, val, [load, val, mp, 16]]],
                        ['if', ['==', ['val->i64', root], 7], [ret, m]],
                        [
                            'let*',
                            [[kw, i64, ['val->i64', k]], [tg, i64, ['and', kw, 7]], [h, i64, 0]],
                            [
                                'if',
                                ['==', tg, 3],
                                ['set!', h, [load, i64, ['i64->ptr', kw], 13]],
                                [
                                    'if',
                                    ['or', ['==', tg, 0], ['==', tg, 7]],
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
                                        ['and', ['==', tg, 2], ['!=', ['tc-load', sandbox], 2]],
                                        [
                                            'let',
                                            [[slen, i64, [load, i64, ['i64->ptr', kw], 6]]],
                                            ['if', ['u>', slen, 16], [tailcall, "rt_w1d_map_del_slow", m, k]],
                                            [
                                                'let*',
                                                [
                                                    [seed, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0]],
                                                    [sn, i64, ['*', ['xor', seed, slen], -1800455987208640293]]
                                                ],
                                                [
                                                    'if',
                                                    ['>=', slen, 8],
                                                    [
                                                        'let*',
                                                        [
                                                            [a, i64, ['xor', [load, i64, ['i64->ptr', kw], 14], seed]],
                                                            [b, i64, ['xor', [loadx, i64, ['i64->ptr', kw], slen, 1, 6], sn]]
                                                        ],
                                                        ['set!', h, ['xor', ['*', a, b], [umulh, a, b]]]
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
                                                                    [wv, i64, ['or', [zext, i64, [load, i8, ['i64->ptr', kw], 14]], ['or', [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], [shr, slen, 1], 1, 14]], 8], [shl, [zext, i64, [loadx, i8, ['i64->ptr', kw], slen, 1, 13]], 16]]]],
                                                                    [a, i64, ['xor', wv, seed]]
                                                                ],
                                                                ['set!', h, ['xor', ['*', a, sn], [umulh, a, sn]]]
                                                            ],
                                                            ['set!', h, ['xor', ['*', seed, sn], [umulh, seed, sn]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [tailcall, "rt_w1d_map_del_slow", m, k]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [cp, ptr, ['i64->ptr', ['-', ['val->i64', root], 5]]],
                                    [bm, i64, [load, i64, cp, 8]],
                                    [
                                        bit,
                                        i64,
                                        [zext, i64, [loadx, i32, ['i64->ptr', ['val->i64', [data, "rt_d_bit32"]]], ['and', h, 31], 4, 0]]
                                    ]
                                ],
                                ['if', ['==', ['and', bm, bit], 0], [ret, m]],
                                [tailcall, "rt_w1d_map_del_h", m, h, k]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 28 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_key_rank` .. `rt_w1d_cmp_f64` (4 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_28() ->
    [
        [
            routine,
            "rt_w1d_key_rank",
            [[v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', tg, 6]], [ret, 0]],
                ['if', ['==', tg, 2], [ret, 2]],
                ['if', ['==', tg, 3], [ret, 3]],
                ['if', ['==', w, 7], [ret, 4]],
                ['if', ['==', tg, 1], [ret, 5]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['==', sub, 216], [ret, 1]],
                        ['if', ['or', ['==', sub, 104], ['==', sub, 120], ['==', sub, 152]], [ret, 6]],
                        ['if', ['==', sub, 168], [ret, 7]],
                        ['if', ['==', sub, 200], [ret, 8]],
                        ['if', ['==', sub, 136], [ret, 9]],
                        ['if', ['==', sub, 56], [ret, 11]],
                        ['if', ['==', sub, 88], [ret, 12]],
                        ['if', ['==', sub, 184], [ret, 13]],
                        ['if', ['==', sub, 248], [ret, 14]]
                    ]
                ],
                [ret, 10]
            ]
        ],
        [
            routine,
            "rt_w1d_cmp_i64",
            [[a, i64], [b, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['if', ['<', a, b], -1, ['if', ['>', a, b], 1, 0]]]
        ],
        [
            routine,
            "rt_w1d_cmp_num",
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
                    ['and', ['==', ta, 0], ['==', tb, 0]],
                    [tailcall, "rt_w1d_cmp_i64", [sar, wa, 3], [sar, wb, 3]]
                ],
                [
                    'let*',
                    [
                        [
                            sa,
                            i64,
                            ['if', ['==', ta, 0], ['if', ['<', wa, 0], -1, 1], [load, i64, ['i64->ptr', ['-', wa, 6]], 8]]
                        ],
                        [
                            sb,
                            i64,
                            ['if', ['==', tb, 0], ['if', ['<', wb, 0], -1, 1], [load, i64, ['i64->ptr', ['-', wb, 6]], 8]]
                        ]
                    ],
                    ['if', ['<', sa, sb], [ret, -1]],
                    ['if', ['>', sa, sb], [ret, 1]],
                    ['if', ['==', ta, 0], [ret, ['if', ['>', sa, 0], -1, 1]]],
                    ['if', ['==', tb, 0], [ret, ['if', ['>', sa, 0], 1, -1]]],
                    [
                        'let*',
                        [
                            [pa, ptr, ['i64->ptr', ['-', wa, 6]]],
                            [pb, ptr, ['i64->ptr', ['-', wb, 6]]],
                            [la, i64, [load, i64, pa, 16]],
                            [lb, i64, [load, i64, pb, 16]],
                            [mag_cmp, i64, 0]
                        ],
                        [
                            'if',
                            ['<', la, lb],
                            ['set!', mag_cmp, -1],
                            [
                                'if',
                                ['>', la, lb],
                                ['set!', mag_cmp, 1],
                                [
                                    'let',
                                    [[i, i64, ['-', la, 1]]],
                                    [
                                        while,
                                        ['>=', i, 0],
                                        [
                                            'let',
                                            [
                                                [da, i64, [zext, i64, [loadx, i32, pa, i, 4, 24]]],
                                                [db, i64, [zext, i64, [loadx, i32, pb, i, 4, 24]]]
                                            ],
                                            ['if', ['u<', da, db], [progn, ['set!', mag_cmp, -1], [break]]],
                                            ['if', ['u>', da, db], [progn, ['set!', mag_cmp, 1], [break]]]
                                        ],
                                        ['set!', i, ['-', i, 1]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, ['if', ['<', sa, 0], ['-', 0, mag_cmp], mag_cmp]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_cmp_f64",
            [[a, f64], [b, f64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['f<', a, b], [ret, -1]],
            ['if', ['f>', a, b], [ret, 1]],
            [
                'if',
                ['f==', a, b],
                [
                    'let',
                    [[ba, i64, ['f64->bits', a]], [bb, i64, ['f64->bits', b]]],
                    ['if', ['<', ba, bb], [ret, -1]],
                    ['if', ['>', ba, bb], [ret, 1]],
                    [ret, 0]
                ]
            ],
            ['if', ['f-ord', a, a], [ret, -1]],
            ['if', ['f-ord', b, b], [ret, 1]],
            [ret, 0]
        ]
    ].

%% Part 29 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_cmp_str` .. `rt_w1d_key_cache_sync` (9 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_29() ->
    [
        [
            routine,
            "rt_w1d_cmp_str",
            [[a, val], [b, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [oa, i64, ['-', ['val->i64', a], 2]],
                    [ob, i64, ['-', ['val->i64', b], 2]],
                    [la, i64, [load, i64, ['i64->ptr', oa], 8]],
                    [lb, i64, [load, i64, ['i64->ptr', ob], 8]],
                    [m, i64, ['if', ['<', la, lb], la, lb]]
                ],
                [
                    'if',
                    ['and', ['==', ['tc-load', sandbox], 2], ['>=', m, 64]],
                    ['call-void', "rt_w1d_sb_charge", [shr, m, 6]]
                ],
                [tailcall, "rt_w1d_cmp_bytes", ['+', oa, 16], la, ['+', ob, 16], lb]
            ]
        ],
        [
            routine,
            "rt_w1d_key_cmp_push",
            [[a, val], [b, val], [index, i64], [pending, val]],
            '->',
            [val],
            ['if', ['==', ['val->i64', a], ['val->i64', b]], [ret, pending]],
            [
                'let*',
                [
                    [pair, val, [call, "rt_b_cons", a, b]],
                    [entry, val, [call, "rt_b_cons", pair, ['fix-word', [shl, index, 3]]]]
                ],
                [tailcall, "rt_b_cons", entry, pending]
            ]
        ],
        [
            routine,
            "rt_w1d_key_cmp_map_push",
            [[maps, val], [ka, val], [kb, val], [pending, val]],
            '->',
            [val],
            ['if', ['==', ['val->i64', ka], 7], [ret, pending]],
            [
                'let*',
                [
                    [keys, val, [call, "rt_b_cons", ka, kb]],
                    [payload, val, [call, "rt_b_cons", maps, keys]],
                    [entry, val, [call, "rt_b_cons", payload, ['fix-word', -8]]]
                ],
                [tailcall, "rt_b_cons", entry, pending]
            ]
        ],
        [
            routine,
            "rt_w1d_key_cache_new",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [cache, val, [call, "rt_w1d_alloc_nil_vec", 4]],
                    [table, val, [call, "rt_w1d_alloc_nil_vec", 8]],
                    [meta, i64, ['-', ['val->i64', cache], 5]]
                ],
                [store, i64, ['i64->ptr', meta], 24, 0],
                [store, i64, ['i64->ptr', meta], 40, 0],
                ['call-void', "rt_w1d_key_store", ['+', meta, 16], table],
                ['call-void', "rt_w1d_key_cache_reindex", cache, table],
                [ret, cache]
            ]
        ],
        [
            routine,
            "rt_w1d_key_store",
            [[addr, i64], [v, val]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_rem_slot", addr, ['val->i64', v]]
        ],
        [
            routine,
            "rt_w1d_key_bucket",
            [[table, val], [v, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [word, i64, [shr, ['val->i64', v], 3]],
                    [p, i64, ['-', ['val->i64', table], 5]],
                    [mask, i64, ['-', [load, i64, ['i64->ptr', p], 8], 1]],
                    [slot, i64, ['and', ['*', ['xor', word, [shr, word, 17]], -7046029254386353131], mask]]
                ],
                [ret, ['+', p, ['+', 16, [shl, slot, 3]]]]
            ]
        ],
        [
            routine,
            "rt_w1d_key_bucket_insert",
            [[table, val], [record, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [p, i64, ['-', ['val->i64', record], 5]],
                    [v, val, [load, val, ['i64->ptr', p], 16]],
                    [bucket, i64, [call, "rt_w1d_key_bucket", table, v]],
                    [next, val, [load, val, ['i64->ptr', bucket], 0]]
                ],
                ['call-void', "rt_w1d_key_store", ['+', p, 32], next],
                ['call-void', "rt_w1d_key_store", bucket, record]
            ]
        ],
        [
            routine,
            "rt_w1d_key_cache_reindex",
            [[cache, val], [table, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tp, i64, ['-', ['val->i64', table], 5]],
                    [cap, i64, [load, i64, ['i64->ptr', tp], 8]],
                    [mask, i64, ['-', cap, 1]],
                    [p, i64, ['-', ['val->i64', cache], 5]],
                    [count, i64, [shr, [load, i64, ['i64->ptr', p], 24], 3]],
                    [cur, val, [load, val, ['i64->ptr', p], 40]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [nsz, i64, ['-', ['tc-load', 'nursery-end'], ns]],
                    [adepth, i64, ['tc-load', 'arena-depth']],
                    [tbl_in_nurs, b1, ['and', ['==', adepth, 0], ['u<', ['-', tp, ns], nsz]]]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', cap, count], 6]]]
                ],
                [memset, ['i64->ptr', ['+', tp, 16]], [trunc, i8, 0], [shl, cap, 3]],
                [
                    store,
                    i64,
                    ['i64->ptr', p],
                    32,
                    [shl, ['+', ['tc-load', 'gc-major-cnt'], ['tc-load', 'gc-minor-cnt']], 3]
                ],
                [
                    while,
                    ['!=', ['val->i64', cur], 0],
                    [
                        'let*',
                        [
                            [cw, i64, ['val->i64', cur]],
                            [cp, i64, ['-', cw, 5]],
                            [vw, i64, [load, i64, ['i64->ptr', cp], 16]],
                            [word, i64, [shr, vw, 3]],
                            [slot, i64, ['and', ['*', ['xor', word, [shr, word, 17]], -7046029254386353131], mask]],
                            [bucket, i64, ['+', tp, ['+', 16, [shl, slot, 3]]]],
                            [next, val, [load, val, ['i64->ptr', bucket], 0]],
                            [nw, i64, ['val->i64', next]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['==', adepth, 0],
                                ['or', ['u<', ['-', cp, ns], nsz], ['==', nw, 0], ['u>=', ['-', ['-', nw, 5], ns], nsz]]
                            ],
                            [store, val, ['i64->ptr', cp], 32, next],
                            ['call-void', "rt_rem_slot", ['+', cp, 32], nw]
                        ],
                        [
                            'if',
                            ['or', tbl_in_nurs, ['and', ['==', adepth, 0], ['u>=', ['-', cp, ns], nsz]]],
                            [store, val, ['i64->ptr', bucket], 0, cur],
                            ['call-void', "rt_rem_slot", bucket, cw]
                        ],
                        ['set!', cur, [load, val, ['i64->ptr', cp], 40]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_key_cache_sync",
            [[cache, val], [table, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    '!=',
                    [load, i64, ['i64->ptr', ['-', ['val->i64', cache], 5]], 32],
                    [shl, ['+', ['tc-load', 'gc-major-cnt'], ['tc-load', 'gc-minor-cnt']], 3]
                ],
                ['call-void', "rt_w1d_key_cache_reindex", cache, table]
            ]
        ]
    ].

%% Part 30 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_key_cache_visit` .. `rt_w1d_key_prepare_push` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_30() ->
    [
        [
            routine,
            "rt_w1d_key_cache_visit",
            [[cache, val], [v, val]],
            '->',
            [val, i64],
            [
                'let*',
                [
                    [mp0, i64, ['-', ['val->i64', cache], 5]],
                    [table, val, [load, val, ['i64->ptr', mp0], 16]],
                    [epoch, i64, [shl, ['+', ['tc-load', 'gc-major-cnt'], ['tc-load', 'gc-minor-cnt']], 3]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', mp0], 32], epoch],
                    ['call-void', "rt_w1d_key_cache_reindex", cache, table]
                ],
                [
                    'let*',
                    [
                        [tp0, i64, ['-', ['val->i64', table], 5]],
                        [cap0, i64, [load, i64, ['i64->ptr', tp0], 8]],
                        [word0, i64, [shr, ['val->i64', v], 3]],
                        [slot0, i64, ['and', ['*', ['xor', word0, [shr, word0, 17]], -7046029254386353131], ['-', cap0, 1]]],
                        [bucket0, i64, ['+', tp0, ['+', 16, [shl, slot0, 3]]]],
                        [cur, val, [load, val, ['i64->ptr', bucket0], 0]],
                        [steps, i64, 0]
                    ],
                    [
                        while,
                        ['!=', ['val->i64', cur], 0],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ['-', ['val->i64', cur], 5]]]],
                            ['if', ['==', [load, i64, p, 16], ['val->i64', v]], [ret, cur, 0]],
                            ['set!', cur, [load, val, p, 32]]
                        ],
                        ['set!', steps, ['+', steps, 1]],
                        [
                            'if',
                            ['==', steps, 64],
                            [
                                progn,
                                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
                                ['set!', steps, 0]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [count0, i64, [shr, [load, i64, ['i64->ptr', mp0], 24], 3]],
                            [hp0, i64, ['hp-get']],
                            [lim, i64, ['hl-get']],
                            [nxt, i64, ['+', hp0, 48]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['<', count0, cap0],
                                ['==', ['tc-load', 'arena-depth'], 0],
                                ['u>=', nxt, hp0],
                                ['u<=', nxt, lim]
                            ],
                            [
                                progn,
                                ['hp-set', nxt],
                                [
                                    'let*',
                                    [
                                        [rp, ptr, ['i64->ptr', hp0]],
                                        [record, val, ['i64->val', ['or', hp0, 5]]],
                                        [head, val, [load, val, ['i64->ptr', mp0], 40]],
                                        [bnext, val, [load, val, ['i64->ptr', bucket0], 0]],
                                        [ns, i64, ['tc-load', 'nursery-start']],
                                        [nsz, i64, ['-', ['tc-load', 'nursery-end'], ns]]
                                    ],
                                    [store, i64, rp, 0, 12392],
                                    [store, i64, rp, 8, 4],
                                    [store, val, rp, 16, v],
                                    [store, val, rp, 24, [nil]],
                                    [store, val, rp, 32, bnext],
                                    [store, val, rp, 40, head],
                                    [store, i64, ['i64->ptr', mp0], 24, [shl, ['+', count0, 1], 3]],
                                    [
                                        'if',
                                        ['u<', ['-', mp0, ns], nsz],
                                        [store, val, ['i64->ptr', mp0], 40, record],
                                        ['call-void', "rt_rem_slot", ['+', mp0, 40], ['val->i64', record]]
                                    ],
                                    [
                                        'if',
                                        ['u<', ['-', tp0, ns], nsz],
                                        [store, val, ['i64->ptr', bucket0], 0, record],
                                        ['call-void', "rt_rem_slot", bucket0, ['val->i64', record]]
                                    ],
                                    [ret, record, 1]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [record, val, [call, "rt_w1d_alloc_nil_vec", 4]],
                        [count, i64, [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', cache], 5]], 24], 3]],
                        [cap, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', table], 5]], 8]]
                    ],
                    [
                        'if',
                        ['and', ['==', count, cap], ['<', cap, 16777216]],
                        [
                            'let',
                            [[ncap, i64, ['if', ['<=', cap, 4194304], [shl, cap, 2], 16777216]]],
                            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ncap, 6]]]],
                            ['set!', table, [call, "rt_w1d_alloc_nil_vec", ncap]],
                            ['call-void', "rt_w1d_key_store", ['+', ['-', ['val->i64', cache], 5], 16], table],
                            ['call-void', "rt_w1d_key_cache_reindex", cache, table]
                        ],
                        ['call-void', "rt_w1d_key_cache_sync", cache, table]
                    ],
                    [
                        'let*',
                        [
                            [mp, i64, ['-', ['val->i64', cache], 5]],
                            [p, i64, ['-', ['val->i64', record], 5]],
                            [head, val, [load, val, ['i64->ptr', mp], 40]]
                        ],
                        [store, i64, ['i64->ptr', mp], 24, [shl, ['+', count, 1], 3]],
                        ['call-void', "rt_w1d_key_store", ['+', p, 16], v],
                        ['call-void', "rt_w1d_key_store", ['+', p, 40], head],
                        ['call-void', "rt_w1d_key_store", ['+', mp, 40], record],
                        ['call-void', "rt_w1d_key_bucket_insert", table, record]
                    ],
                    [ret, record, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_key_prepare_push",
            [[v, val], [pending, val]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', tg, 1], [tailcall, "rt_b_cons", v, pending]],
                [
                    'if',
                    ['==', tg, 5],
                    [
                        'let',
                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]]],
                        ['if', ['or', ['==', sub, 104], ['==', sub, 168]], [tailcall, "rt_b_cons", v, pending]]
                    ]
                ],
                [ret, pending]
            ]
        ]
    ].

%% Part 31 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_key_prepare`, verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_31() ->
    [[routine, "rt_w1d_key_prepare", [[m, val], [cache, val]], '->', [val], ['let-mv', [[root, val], [fresh, i64]], [call, "rt_w1d_key_cache_visit", cache, m], ['if', ['==', fresh, 0], [ret, root]], [
        'let',
        [[pending, val, [nil]], [cur, val, m], [has_cur, i64, 1], [is_root, i64, 1]],
        [
            while,
            ['or', ['!=', has_cur, 0], ['!=', ['val->i64', pending], 7]],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
            [
                'if',
                ['==', has_cur, 0],
                [
                    'let',
                    [[top, val, [load, val, ['i64->ptr', ['-', ['val->i64', pending], 1]], 8]]],
                    ['set!', pending, [load, val, ['i64->ptr', ['-', ['val->i64', pending], 1]], 16]],
                    [
                        'if',
                        ['==', ['val->i64', top], 8],
                        [
                            'let*',
                            [
                                [record, val, [load, val, ['i64->ptr', ['-', ['val->i64', pending], 1]], 8]],
                                [p1, val, [load, val, ['i64->ptr', ['-', ['val->i64', pending], 1]], 16]],
                                [raw, val, [load, val, ['i64->ptr', ['-', ['val->i64', p1], 1]], 8]]
                            ],
                            ['set!', pending, [load, val, ['i64->ptr', ['-', ['val->i64', p1], 1]], 16]],
                            [
                                'let*',
                                [
                                    [map_val, val, [load, val, ['i64->ptr', ['-', ['val->i64', record], 5]], 16]],
                                    [n, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', map_val], 5]], 8]],
                                    [sorted, val, [call, "rt_w1d_sort_keys", raw, n, cache]]
                                ],
                                ['call-void', "rt_w1d_key_store", ['+', ['-', ['val->i64', record], 5], 24], sorted]
                            ],
                            [continue]
                        ],
                        [progn, ['set!', cur, top], ['set!', has_cur, 1]]
                    ]
                ]
            ],
            ['set!', has_cur, 0],
            [
                'let',
                [[memo, val, root]],
                [
                    'if',
                    ['==', is_root, 0],
                    [
                        'let-mv',
                        [[record, val], [added, i64]],
                        [call, "rt_w1d_key_cache_visit", cache, cur],
                        ['if', ['==', added, 0], [continue]],
                        ['set!', memo, record]
                    ],
                    ['set!', is_root, 0]
                ],
                [
                    'let*',
                    [[cw, i64, ['val->i64', cur]], [tg, i64, ['and', cw, 7]]],
                    [
                        'if',
                        ['==', tg, 1],
                        [
                            'let*',
                            [
                                [a, val, [load, val, ['i64->ptr', ['-', cw, 1]], 8]],
                                [b, val, [load, val, ['i64->ptr', ['-', cw, 1]], 16]],
                                [aw, i64, ['val->i64', a]],
                                [atg, i64, ['and', aw, 7]],
                                [bw, i64, ['val->i64', b]],
                                [btg, i64, ['and', bw, 7]],
                                [a_cont, i64, 0],
                                [b_cont, i64, 0]
                            ],
                            [
                                'if',
                                ['==', atg, 1],
                                ['set!', a_cont, 1],
                                [
                                    'if',
                                    ['==', atg, 5],
                                    [
                                        'let',
                                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', aw, 5]], 0], 248]]],
                                        ['if', ['or', ['==', sub, 104], ['==', sub, 168]], ['set!', a_cont, 1]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', btg, 1],
                                ['set!', b_cont, 1],
                                [
                                    'if',
                                    ['==', btg, 5],
                                    [
                                        'let',
                                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', bw, 5]], 0], 248]]],
                                        ['if', ['or', ['==', sub, 104], ['==', sub, 168]], ['set!', b_cont, 1]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', a_cont, 0],
                                [
                                    progn,
                                    ['if', ['!=', b_cont, 0], ['set!', pending, [call, "rt_b_cons", b, pending]]],
                                    ['set!', cur, a],
                                    ['set!', has_cur, 1]
                                ],
                                ['if', ['!=', b_cont, 0], [progn, ['set!', cur, b], ['set!', has_cur, 1]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', ['and', [load, i64, ['i64->ptr', ['-', cw, 5]], 0], 248], 104],
                            [
                                'let',
                                [[vnode, val, cur], [i, i64, [load, i64, ['i64->ptr', ['-', cw, 5]], 8]]],
                                [
                                    while,
                                    ['>', i, 0],
                                    ['set!', i, ['-', i, 1]],
                                    [
                                        'let*',
                                        [
                                            [item, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', vnode], 5]], i, 8, 16]],
                                            [iw, i64, ['val->i64', item]],
                                            [itg, i64, ['and', iw, 7]],
                                            [ic, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['==', itg, 1],
                                            ['set!', ic, 1],
                                            [
                                                'if',
                                                ['==', itg, 5],
                                                [
                                                    'let',
                                                    [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', iw, 5]], 0], 248]]],
                                                    ['if', ['or', ['==', sub, 104], ['==', sub, 168]], ['set!', ic, 1]]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['!=', ic, 0],
                                            [
                                                'if',
                                                ['==', has_cur, 0],
                                                [progn, ['set!', cur, item], ['set!', has_cur, 1]],
                                                [progn, ['set!', pending, [call, "rt_b_cons", cur, pending]], ['set!', cur, item]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let*',
                                [[raw, val, [call, "rt_w1d_map_keys_raw", cur]], [mcur, val, raw], [mval, val, cur]],
                                ['set!', pending, [call, "rt_b_cons", raw, pending]],
                                ['set!', pending, [call, "rt_b_cons", memo, pending]],
                                ['set!', pending, [call, "rt_b_cons", ['fix-word', 8], pending]],
                                [
                                    while,
                                    ['!=', ['val->i64', mcur], 7],
                                    [
                                        'let*',
                                        [
                                            [k, val, [load, val, ['i64->ptr', ['-', ['val->i64', mcur], 1]], 8]],
                                            [value, val, [call, "rt_b_map_get_raw", mval, k]]
                                        ],
                                        ['set!', pending, [call, "rt_w1d_key_prepare_push", value, pending]],
                                        ['set!', pending, [call, "rt_w1d_key_prepare_push", k, pending]],
                                        ['set!', mcur, [load, val, ['i64->ptr', ['-', ['val->i64', mcur], 1]], 16]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [ret, root]
    ]]]].

%% Part 32 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_key_cmp` .. `rt_w1d_key_cmp_charge` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_32() ->
    [[routine, "rt_w1d_key_cmp", [[a, val], [b, val], [initial, val]], '->', [i64], ['let', [[left, val, a], [right, val, b], [pending, val, [nil]], [cache, val, initial]], [
        while,
        ['==', 1, 1],
        ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", 1]],
        [
            'if',
            ['!=', ['val->i64', left], ['val->i64', right]],
            [
                'let',
                [[ra, i64, [call, "rt_w1d_key_rank", left]], [rb, i64, [call, "rt_w1d_key_rank", right]]],
                ['if', ['<', ra, rb], [ret, -1]],
                ['if', ['>', ra, rb], [ret, 1]],
                [
                    'if',
                    ['==', ra, 5],
                    [
                        'let',
                        [
                            [lt, val, [load, val, ['i64->ptr', ['-', ['val->i64', left], 1]], 16]],
                            [rt, val, [load, val, ['i64->ptr', ['-', ['val->i64', right], 1]], 16]],
                            [lh, val, [load, val, ['i64->ptr', ['-', ['val->i64', left], 1]], 8]],
                            [rh, val, [load, val, ['i64->ptr', ['-', ['val->i64', right], 1]], 8]]
                        ],
                        [
                            'if',
                            ['==', ['val->i64', lh], ['val->i64', rh]],
                            [progn, ['set!', left, lt], ['set!', right, rt]],
                            [
                                progn,
                                ['set!', pending, [call, "rt_w1d_key_cmp_push", lt, rt, 0, pending]],
                                ['set!', left, lh],
                                ['set!', right, rh]
                            ]
                        ],
                        [continue]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', ra, 6], ['==', ra, 7]],
                    [
                        'let',
                        [
                            [
                                la,
                                i64,
                                [
                                    'if',
                                    ['==', ra, 6],
                                    [sar, ['val->i64', [call, "rt_b_vec_len", left]], 3],
                                    [load, i64, ['i64->ptr', ['-', ['val->i64', left], 5]], 8]
                                ]
                            ],
                            [
                                lb,
                                i64,
                                [
                                    'if',
                                    ['==', ra, 6],
                                    [sar, ['val->i64', [call, "rt_b_vec_len", right]], 3],
                                    [load, i64, ['i64->ptr', ['-', ['val->i64', right], 5]], 8]
                                ]
                            ]
                        ],
                        ['if', ['<', la, lb], [ret, -1]],
                        ['if', ['>', la, lb], [ret, 1]],
                        [
                            'if',
                            ['>', la, 0],
                            [
                                'if',
                                ['==', ra, 6],
                                [
                                    progn,
                                    ['if', ['>', la, 1], ['set!', pending, [call, "rt_w1d_key_cmp_push", left, right, 1, pending]]],
                                    ['set!', left, [call, "rt_b_vec_ref", left, ['fix-word', 0]]],
                                    ['set!', right, [call, "rt_b_vec_ref", right, ['fix-word', 0]]],
                                    [continue]
                                ],
                                [
                                    'let',
                                    [[ka, val, [nil]], [kb, val, [nil]]],
                                    [
                                        'if',
                                        ['==', la, 1],
                                        [
                                            progn,
                                            ['set!', ka, [call, "rt_w1d_map_keys_raw", left]],
                                            ['set!', kb, [call, "rt_w1d_map_keys_raw", right]]
                                        ],
                                        [
                                            progn,
                                            ['if', ['==', ['val->i64', cache], 7], ['set!', cache, [call, "rt_w1d_key_cache_new"]]],
                                            [
                                                'let',
                                                [
                                                    [a_record, val, [call, "rt_w1d_key_prepare", left, cache]],
                                                    [b_record, val, [call, "rt_w1d_key_prepare", right, cache]]
                                                ],
                                                ['set!', ka, [load, val, ['i64->ptr', ['-', ['val->i64', a_record], 5]], 24]],
                                                ['set!', kb, [load, val, ['i64->ptr', ['-', ['val->i64', b_record], 5]], 24]]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[maps, val, [call, "rt_b_cons", left, right]]],
                                        ['set!', pending, [call, "rt_w1d_key_cmp_map_push", maps, ka, kb, pending]]
                                    ],
                                    ['set!', left, ka],
                                    ['set!', right, kb],
                                    [continue]
                                ]
                            ]
                        ]
                    ],
                    ['let', [[c, i64, [call, "rt_w1d_key_cmp_atom", left, right, ra]]], ['if', ['!=', c, 0], [ret, c]]]
                ]
            ]
        ],
        ['if', ['==', ['val->i64', pending], 7], [ret, 0]],
        [
            'let*',
            [
                [p, ptr, ['i64->ptr', ['-', ['val->i64', pending], 1]]],
                [item, val, [load, val, p, 8]],
                [ip, ptr, ['i64->ptr', ['-', ['val->i64', item], 1]]],
                [pair, val, [load, val, ip, 8]],
                [index, i64, [sar, [load, i64, ip, 16], 3]],
                [values_ptr, ptr, ['i64->ptr', ['-', ['val->i64', pair], 1]]]
            ],
            ['set!', pending, [load, val, p, 16]],
            [
                'if',
                ['<', index, 0],
                [
                    'let*',
                    [
                        [maps, val, [load, val, values_ptr, 8]],
                        [keys, val, [load, val, values_ptr, 16]],
                        [kp, ptr, ['i64->ptr', ['-', ['val->i64', keys], 1]]],
                        [ka, val, [load, val, kp, 8]],
                        [kb, val, [load, val, kp, 16]],
                        [ap, ptr, ['i64->ptr', ['-', ['val->i64', ka], 1]]],
                        [bp, ptr, ['i64->ptr', ['-', ['val->i64', kb], 1]]],
                        [k_a, val, [load, val, ap, 8]],
                        [k_b, val, [load, val, bp, 8]],
                        [next_a, val, [load, val, ap, 16]],
                        [next_b, val, [load, val, bp, 16]]
                    ],
                    [
                        'set!',
                        left,
                        [call, "rt_b_map_get_raw", [load, val, ['i64->ptr', ['-', ['val->i64', maps], 1]], 8], k_a]
                    ],
                    [
                        'set!',
                        right,
                        [call, "rt_b_map_get_raw", [load, val, ['i64->ptr', ['-', ['val->i64', maps], 1]], 16], k_b]
                    ],
                    ['set!', pending, [call, "rt_w1d_key_cmp_map_push", maps, next_a, next_b, pending]]
                ],
                [
                    progn,
                    ['set!', left, [load, val, values_ptr, 8]],
                    ['set!', right, [load, val, values_ptr, 16]],
                    [
                        'if',
                        ['>', index, 0],
                        [
                            'let',
                            [
                                [n, i64, [sar, ['val->i64', [call, "rt_b_vec_len", left]], 3]],
                                [idx, val, ['fix-word', [shl, index, 3]]]
                            ],
                            [
                                'if',
                                ['<', ['+', index, 1], n],
                                ['set!', pending, [call, "rt_w1d_key_cmp_push", left, right, ['+', index, 1], pending]]
                            ],
                            ['set!', left, [call, "rt_b_vec_ref", left, idx]],
                            ['set!', right, [call, "rt_b_vec_ref", right, idx]]
                        ]
                    ]
                ]
            ]
        ]
    ], [ret, 0]]], [
        routine,
        "rt_w1d_key_cmp_charge",
        [[a, val], [b, val], [ra, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[wa, i64, ['val->i64', a]], [wb, i64, ['val->i64', b]], [sh, i64, -1], [m, i64, 0]],
            [
                'if',
                ['and', ['==', ra, 0], ['==', ['and', wa, 7], 6], ['==', ['and', wb, 7], 6]],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', ['-', wa, 6]], 16]]],
                    ['if', ['==', na, [load, i64, ['i64->ptr', ['-', wb, 6]], 16]], ['set!', m, [shl, na, 2]]]
                ]
            ],
            [
                'if',
                ['==', ra, 8],
                [
                    'let',
                    [
                        [la, i64, [load, i64, ['i64->ptr', ['-', wa, 5]], 24]],
                        [lb, i64, [load, i64, ['i64->ptr', ['-', wb, 5]], 24]]
                    ],
                    ['set!', m, ['if', ['<', la, lb], la, lb]]
                ]
            ],
            ['if', ['or', ['==', ra, 9], ['==', ra, 11]], ['set!', sh, 3]],
            ['if', ['or', ['==', ra, 12], ['==', ra, 13]], ['set!', sh, 2]],
            ['if', ['==', ra, 14], ['set!', sh, 0]],
            [
                'if',
                ['>=', sh, 0],
                [
                    'let',
                    [[na, i64, [load, i64, ['i64->ptr', ['-', wa, 5]], 8]]],
                    ['if', ['==', na, [load, i64, ['i64->ptr', ['-', wb, 5]], 8]], ['set!', m, [shl, na, sh]]]
                ]
            ],
            ['if', ['>=', m, 64], ['call-void', "rt_w1d_sb_charge", [shr, m, 6]]],
            [ret]
        ]
    ]].

%% Part 33 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_key_cmp_atom` .. `rt_w1d_alloc_nil_vec` (2 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_33() ->
    [
        [
            routine,
            "rt_w1d_key_cmp_atom",
            [[a, val], [b, val], [ra, i64]],
            '->',
            [i64],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['or', ['==', ra, 0], ['>=', ra, 8]]],
                ['call-void', "rt_w1d_key_cmp_charge", a, b, ra]
            ],
            ['if', ['==', ra, 0], [tailcall, "rt_w1d_cmp_num", a, b]],
            [
                'if',
                ['==', ra, 1],
                [
                    'let',
                    [
                        [fa, f64, [load, f64, ['i64->ptr', ['-', ['val->i64', a], 5]], 8]],
                        [fb, f64, [load, f64, ['i64->ptr', ['-', ['val->i64', b], 5]], 8]]
                    ],
                    [tailcall, "rt_w1d_cmp_f64", fa, fb]
                ]
            ],
            ['if', ['==', ra, 2], [tailcall, "rt_w1d_cmp_str", a, b]],
            [
                'if',
                ['==', ra, 3],
                [
                    'let',
                    [
                        [sa, val, [load, val, ['i64->ptr', ['val->i64', a]], 5]],
                        [sb, val, [load, val, ['i64->ptr', ['val->i64', b]], 5]]
                    ],
                    [tailcall, "rt_w1d_cmp_str", sa, sb]
                ]
            ],
            ['if', ['==', ra, 4], [ret, 0]],
            [
                'if',
                ['==', ra, 8],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [sa, val, [load, val, oa, 8]],
                        [sb, val, [load, val, ob, 8]]
                    ],
                    [
                        tailcall,
                        "rt_w1d_cmp_bytes",
                        ['+', ['-', ['val->i64', sa], 2], ['+', 16, [load, i64, oa, 16]]],
                        [load, i64, oa, 24],
                        ['+', ['-', ['val->i64', sb], 2], ['+', 16, [load, i64, ob, 16]]],
                        [load, i64, ob, 24]
                    ]
                ]
            ],
            [
                'if',
                ['==', ra, 9],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, la],
                            [
                                'let',
                                [[va, i64, [loadx, i64, oa, i, 8, 16]], [vb, i64, [loadx, i64, ob, i, 8, 16]]],
                                ['if', ['<', va, vb], [ret, -1]],
                                ['if', ['>', va, vb], [ret, 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'if',
                ['==', ra, 11],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, la],
                            [
                                'let*',
                                [
                                    [fa, f64, [loadx, f64, oa, i, 8, 16]],
                                    [fb, f64, [loadx, f64, ob, i, 8, 16]],
                                    [cf, i64, [call, "rt_w1d_cmp_f64", fa, fb]]
                                ],
                                ['if', ['!=', cf, 0], [ret, cf]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'if',
                ['==', ra, 12],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, la],
                            [
                                'let*',
                                [
                                    [fa, f64, ['f32->f64', [loadx, f32, oa, i, 4, 16]]],
                                    [fb, f64, ['f32->f64', [loadx, f32, ob, i, 4, 16]]],
                                    [cf, i64, [call, "rt_w1d_cmp_f64", fa, fb]]
                                ],
                                ['if', ['!=', cf, 0], [ret, cf]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'if',
                ['==', ra, 13],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, la],
                            [
                                'let',
                                [
                                    [va, i64, [sext, i64, [loadx, i32, oa, i, 4, 16]]],
                                    [vb, i64, [sext, i64, [loadx, i32, ob, i, 4, 16]]]
                                ],
                                ['if', ['<', va, vb], [ret, -1]],
                                ['if', ['>', va, vb], [ret, 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'if',
                ['==', ra, 14],
                [
                    'let*',
                    [
                        [oa, ptr, ['i64->ptr', ['-', ['val->i64', a], 5]]],
                        [ob, ptr, ['i64->ptr', ['-', ['val->i64', b], 5]]],
                        [la, i64, [load, i64, oa, 8]],
                        [lb, i64, [load, i64, ob, 8]]
                    ],
                    ['if', ['<', la, lb], [ret, -1]],
                    ['if', ['>', la, lb], [ret, 1]],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, la],
                            [
                                'let',
                                [
                                    [va, i64, [zext, i64, [loadx, i8, oa, i, 1, 16]]],
                                    [vb, i64, [zext, i64, [loadx, i8, ob, i, 1, 16]]]
                                ],
                                ['if', ['<', va, vb], [ret, -1]],
                                ['if', ['>', va, vb], [ret, 1]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'let*',
                [[sa, val, [call, "rt_b_str", a]], [sb, val, [call, "rt_b_str", b]]],
                [tailcall, "rt_w1d_cmp_str", sa, sb]
            ]
        ],
        [
            routine,
            "rt_w1d_alloc_nil_vec",
            [[n, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [totb, i64, ['+', 16, ['*', n, 8]]],
                    [p, i64, [call, "rt_alloc", totb]],
                    [pp, ptr, ['i64->ptr', p]],
                    [i, i64, 0]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 104]],
                [store, i64, pp, 8, n],
                [while, ['<', i, n], [storex, val, pp, i, 8, 16, [nil]], ['set!', i, ['+', i, 1]]],
                [ret, ['i64->val', ['or', p, 5]]]
            ]
        ]
    ].

%% Part 34a of the Group B HAMT map routine bundle: `rt_w1d_hnode_fill_keys`, `rt_w1d_sort_keys_vec`, `rt_w1d_sort_keys`.
% local
xa_air_rt_w1d_hamt_part_34a() ->
    [
        [
            routine,
            "rt_w1d_hnode_fill_keys",
            [[hn, val], [dst, val], [idx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hp, ptr, ['i64->ptr', ['-', ['val->i64', hn], 5]]],
                    [ns, i64, [shr, ['-', [shr, [load, i64, hp, 0], 8], 16], 3]],
                    [dp, ptr, ['i64->ptr', ['-', ['val->i64', dst], 5]]],
                    [lim, i64, [load, i64, dp, 8]],
                    [pos, i64, idx],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    [
                        'let*',
                        [[el, val, [loadx, val, hp, i, 8, 16]], [ew, i64, ['val->i64', el]]],
                        [
                            'if',
                            ['==', ['and', ew, 4], 0],
                            [
                                'if',
                                ['<', pos, lim],
                                [
                                    progn,
                                    [storex, val, dp, pos, 8, 16, [load, val, ['i64->ptr', ew], 7]],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ],
                            ['set!', pos, [call, "rt_w1d_hnode_fill_keys", el, dst, pos]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, pos]
            ]
        ],
        [
            routine,
            "rt_w1d_sort_keys_vec",
            [[v0, val], [v1, val], [n, i64], [cache, val]],
            '->',
            [val],
            [
                'let',
                [[src, val, v0], [dst, val, v1], [width, i64, 1], [is_sb, b1, ['==', ['tc-load', sandbox], 2]]],
                [
                    while,
                    ['<', width, n],
                    [
                        'let',
                        [[lo, i64, 0]],
                        [
                            while,
                            ['<', lo, n],
                            [
                                'let*',
                                [[mid, i64, ['+', lo, width]], [hi, i64, ['+', mid, width]]],
                                ['if', ['>', mid, n], ['set!', mid, n]],
                                ['if', ['>', hi, n], ['set!', hi, n]],
                                ['if', is_sb, ['call-void', "rt_w1d_sb_charge", ['-', hi, lo]]],
                                [
                                    'let',
                                    [[il, i64, lo], [ir, i64, mid], [ok, i64, lo]],
                                    [
                                        while,
                                        ['and', ['<', il, mid], ['<', ir, hi]],
                                        [
                                            'let*',
                                            [
                                                [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', src], 5]], il, 8, 16]],
                                                [er, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', src], 5]], ir, 8, 16]],
                                                [wl, i64, ['val->i64', el]],
                                                [wr, i64, ['val->i64', er]],
                                                [c, i64, 0]
                                            ],
                                            [
                                                'if',
                                                is_sb,
                                                ['set!', c, [call, "rt_w1d_key_cmp", el, er, cache]],
                                                [
                                                    'if',
                                                    ['==', ['and', ['or', wl, wr], 7], 0],
                                                    ['set!', c, ['if', ['<=', wl, wr], 0, 1]],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', wl, 7], 2], ['==', ['and', wr, 7], 2]],
                                                        [
                                                            'if',
                                                            ['!=', wl, wr],
                                                            [
                                                                'set!',
                                                                c,
                                                                [
                                                                    call,
                                                                    "rt_w1d_cmp_bytes",
                                                                    ['+', wl, 14],
                                                                    [load, i64, ['i64->ptr', wl], 6],
                                                                    ['+', wr, 14],
                                                                    [load, i64, ['i64->ptr', wr], 6]
                                                                ]
                                                            ]
                                                        ],
                                                        ['set!', c, [call, "rt_w1d_key_cmp", el, er, cache]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['<=', c, 0],
                                                [
                                                    progn,
                                                    [storex, val, ['i64->ptr', ['-', ['val->i64', dst], 5]], ok, 8, 16, el],
                                                    ['set!', il, ['+', il, 1]]
                                                ],
                                                [
                                                    progn,
                                                    [storex, val, ['i64->ptr', ['-', ['val->i64', dst], 5]], ok, 8, 16, er],
                                                    ['set!', ir, ['+', ir, 1]]
                                                ]
                                            ],
                                            ['set!', ok, ['+', ok, 1]]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [
                                            [sp, ptr, ['i64->ptr', ['-', ['val->i64', src], 5]]],
                                            [dp, ptr, ['i64->ptr', ['-', ['val->i64', dst], 5]]]
                                        ],
                                        [
                                            while,
                                            ['<', il, mid],
                                            [storex, val, dp, ok, 8, 16, [loadx, val, sp, il, 8, 16]],
                                            ['set!', il, ['+', il, 1]],
                                            ['set!', ok, ['+', ok, 1]]
                                        ],
                                        [
                                            while,
                                            ['<', ir, hi],
                                            [storex, val, dp, ok, 8, 16, [loadx, val, sp, ir, 8, 16]],
                                            ['set!', ir, ['+', ir, 1]],
                                            ['set!', ok, ['+', ok, 1]]
                                        ]
                                    ]
                                ],
                                ['set!', lo, ['+', lo, [shl, width, 1]]]
                            ]
                        ]
                    ],
                    ['let', [[tmp, val, src]], ['set!', src, dst], ['set!', dst, tmp]],
                    ['set!', width, [shl, width, 1]]
                ],
                [
                    'let*',
                    [[totc, i64, ['+', [shl, n, 4], [shl, n, 3]]], [cur, i64, ['hp-get']], [nxt, i64, ['+', cur, totc]]],
                    [
                        'if',
                        ['u<=', nxt, ['hl-get']],
                        [
                            progn,
                            ['hp-set', nxt],
                            [
                                'let',
                                [
                                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', src], 5]]],
                                    [out, val, [nil]],
                                    [p, i64, cur],
                                    [j, i64, ['-', n, 1]]
                                ],
                                [
                                    while,
                                    ['>=', j, 0],
                                    [
                                        'let',
                                        [[cp, ptr, ['i64->ptr', p]]],
                                        [store, i64, cp, 0, 6152],
                                        [store, val, cp, 8, [loadx, val, sp, j, 8, 16]],
                                        [store, val, cp, 16, out],
                                        ['set!', out, ['i64->val', ['or', p, 1]]],
                                        ['set!', p, ['+', p, 24]],
                                        ['set!', j, ['-', j, 1]]
                                    ]
                                ],
                                [ret, out]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[out, val, [nil]], [j, i64, ['-', n, 1]]],
                        [
                            while,
                            ['>=', j, 0],
                            [
                                'set!',
                                out,
                                [call, "rt_b_cons", [loadx, val, ['i64->ptr', ['-', ['val->i64', src], 5]], j, 8, 16], out]
                            ],
                            ['set!', j, ['-', j, 1]]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_sort_keys",
            [[ks, val], [n, i64], [cache, val]],
            '->',
            [val],
            ['if', ['<=', n, 1], [ret, ks]],
            [
                'let*',
                [
                    [v0, val, [call, "rt_w1d_alloc_nil_vec", n]],
                    [v1, val, [call, "rt_w1d_alloc_nil_vec", n]],
                    [cur, val, ks],
                    [idx, i64, 0]
                ],
                [
                    while,
                    ['<', idx, n],
                    [
                        'let',
                        [[k, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                        [storex, val, ['i64->ptr', ['-', ['val->i64', v0], 5]], idx, 8, 16, k],
                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                        ['set!', idx, ['+', idx, 1]]
                    ]
                ],
                [tailcall, "rt_w1d_sort_keys_vec", v0, v1, n, cache]
            ]
        ]
    ].

%% Part 34 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_hnode_keys` .. `rt_w1d_hnode_merge_into` (6 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_34() ->
    [
        [
            routine,
            "rt_w1d_hnode_keys",
            [[hn, val], [acc, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [ns, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3]],
                    [cur, val, acc],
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
                                'let',
                                [[k, val, [load, val, ['i64->ptr', ['-', ew, 1]], 8]]],
                                ['set!', cur, [call, "rt_b_cons", k, cur]]
                            ],
                            ['set!', cur, [call, "rt_w1d_hnode_keys", el, cur]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, cur]
            ]
        ],
        [
            routine,
            "rt_w1d_map_keys_raw",
            [[m, val]],
            '->',
            [val],
            [
                'let',
                [[root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]]],
                ['if', ['==', ['val->i64', root], 7], [ret, [nil]]],
                [tailcall, "rt_w1d_hnode_keys", root, [nil]]
            ]
        ],
        [
            routine,
            "rt_b_map_keys",
            [[m, val]],
            '->',
            [val],
            [
                'let',
                [[w, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', w, 7], 5], [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', w], -5], 6312],
                    [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['<=', cnt, 1], [tailcall, "rt_w1d_map_keys_raw", m]],
                    [
                        'let*',
                        [
                            [v0, val, [call, "rt_w1d_alloc_nil_vec", cnt]],
                            [v1, val, [call, "rt_w1d_alloc_nil_vec", cnt]],
                            [root, val, [load, val, ['i64->ptr', ['-', ['val->i64', m], 5]], 16]],
                            ['_n', i64, [call, "rt_w1d_hnode_fill_keys", root, v0, 0]]
                        ],
                        [tailcall, "rt_w1d_sort_keys_vec", v0, v1, cnt, [nil]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_map_new",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', argc, 1], 0],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_msg_map_odd"]], [ret, [nil]]]
            ],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]], [acc, val, [call, "rt_b_make_map"]], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        'let',
                        [
                            [k, val, [loadx, val, ['i64->ptr', av], i, 8, 0]],
                            [v, val, [loadx, val, ['i64->ptr', av], ['+', i, 1], 8, 0]]
                        ],
                        ['set!', acc, [call, "rt_fbip_map_put", acc, k, v]]
                    ],
                    ['set!', i, ['+', i, 2]]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_b_map_from_pairs",
            [[pairs, val]],
            '->',
            [val],
            [
                'let',
                [[cur, val, pairs], [acc, val, [call, "rt_b_make_map"]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]],
                            [pr, val, [load, val, cp, 8]],
                            [tl, val, [load, val, cp, 16]],
                            [pw, i64, ['val->i64', pr]]
                        ],
                        ['if', ['!=', ['and', pw, 7], 1], [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]],
                        [
                            'let',
                            [
                                [pk, val, [load, val, ['i64->ptr', ['-', pw, 1]], 8]],
                                [pv, val, [load, val, ['i64->ptr', ['-', pw, 1]], 16]]
                            ],
                            ['set!', acc, [call, "rt_fbip_map_put", acc, pk, pv]],
                            ['set!', cur, tl]
                        ]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w1d_hnode_merge_into",
            [[hn, val], [m, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [ns, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3]],
                    [acc, val, m],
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
                            ['==', ['and', ew, 4], 0],
                            [
                                'let',
                                [[pk, val, [load, val, ['i64->ptr', ew], 7]], [pv, val, [load, val, ['i64->ptr', ew], 15]]],
                                ['set!', acc, [call, "rt_fbip_map_put", acc, pk, pv]]
                            ],
                            ['set!', acc, [call, "rt_w1d_hnode_merge_into", el, acc]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, acc]
            ]
        ]
    ].

%% Part 35 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_b_map_merge` .. `rt_map_get_str_range` (3 routines), verbatim in template order.
% local
xa_air_rt_w1d_hamt_part_35() ->
    [
        [
            routine,
            "rt_b_map_merge",
            [[m1, val], [m2, val]],
            '->',
            [val],
            [
                'let',
                [[w1, i64, ['val->i64', m1]], [w2, i64, ['val->i64', m2]]],
                ['if', ['!=', ['and', w1, 7], 5], [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', w1], -5], 6312],
                    [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', w2, 7], 5], [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', w2], -5], 6312],
                    [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[r1, val, [load, val, ['i64->ptr', w1], 11]]],
                    ['if', ['==', ['val->i64', r1], 7], [ret, m2]],
                    [
                        'let',
                        [[r2, val, [load, val, ['i64->ptr', ['val->i64', m2]], 11]]],
                        ['if', ['==', ['val->i64', r2], 7], [ret, m1]],
                        [
                            'let*',
                            [
                                [cnt1, i64, [load, i64, ['i64->ptr', ['val->i64', m1]], 3]],
                                [acc, val, [call, "rt_w1d_map_alloc", cnt1, r1]],
                                [r2b, val, [load, val, ['i64->ptr', ['val->i64', m2]], 11]]
                            ],
                            [tailcall, "rt_w1d_hnode_merge_into", r2b, acc]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1d_slice_eq_range",
            [[sl, val], [b2, i64], [len2, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sw, i64, ['val->i64', sl]]],
                ['if', ['!=', ['and', sw, 7], 5], [ret, 0]],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['-', sw, 5]]]],
                    ['if', ['!=', ['and', [load, i64, sp, 0], 248], 200], [ret, 0]],
                    ['if', ['!=', [load, i64, sp, 24], len2], [ret, 0]],
                    [
                        'let*',
                        [
                            [bstr, val, [load, val, sp, 8]],
                            [off, i64, [load, i64, sp, 16]],
                            [b1, i64, ['+', ['+', ['-', ['val->i64', bstr], 2], 16], off]]
                        ],
                        ['if', ['==', b1, b2], [ret, 1]],
                        [tailcall, "rt_w1d_eq_bytes_raw", b1, len2, b2, len2]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_map_get_str_range",
            [[m, val], [s, val], [i, val], [j, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[wi, i64, ['val->i64', i]], [wj, i64, ['val->i64', j]]],
                ['if', ['or', ['!=', ['and', wi, 7], 0], ['!=', ['and', wj, 7], 0]], [tailcall, "rt_prim_oob_val"]],
                [
                    'let*',
                    [
                        [si, i64, [sar, wi, 3]],
                        [sj, i64, [sar, wj, 3]],
                        [ws, i64, ['val->i64', s]],
                        [ts, i64, ['and', ws, 7]],
                        [base, i64, 0],
                        [slen, i64, 0]
                    ],
                    [
                        'if',
                        ['==', ts, 2],
                        [
                            'let',
                            [[os, i64, ['-', ws, 2]]],
                            ['set!', slen, [load, i64, ['i64->ptr', os], 8]],
                            ['set!', base, ['+', os, 16]]
                        ],
                        [
                            'if',
                            ['and', ['==', ts, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', ws, 5]], 0], 248], 200]],
                            [
                                'let*',
                                [
                                    [sp, ptr, ['i64->ptr', ['-', ws, 5]]],
                                    [bstr, val, [load, val, sp, 8]],
                                    [off, i64, [load, i64, sp, 16]]
                                ],
                                ['set!', slen, [load, i64, sp, 24]],
                                ['set!', base, ['+', ['+', ['-', ['val->i64', bstr], 2], 16], off]]
                            ],
                            [tailcall, "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    ['if', ['or', ['<', si, 0], ['>', si, sj], ['>', sj, slen]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let',
                        [[wm, i64, ['val->i64', m]]],
                        ['if', ['!=', ['and', wm, 7], 5], [tailcall, "rt_w1d_err_not_map_val"]],
                        [
                            'if',
                            ['!=', ['and', [load, i64, ['i64->ptr', ['-', wm, 5]], 0], 248], 168],
                            [tailcall, "rt_w1d_err_not_map_val"]
                        ],
                        [
                            'let',
                            [[cur, val, [load, val, ['i64->ptr', ['-', wm, 5]], 16]]],
                            ['if', ['==', ['val->i64', cur], 7], [ret, [nil]]],
                            [
                                'let*',
                                [
                                    [rptr, i64, ['+', base, si]],
                                    [rlen, i64, ['-', sj, si]],
                                    [h, i64, [call, "rt_w1d_hash_bytes", rptr, rlen]]
                                ],
                                ['call-void', "rt_w1d_sb_fuel_chk"],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let*',
                                        [[cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 5]]], [bm, i64, [load, i64, cp, 8]]],
                                        [
                                            'if',
                                            ['!=', [shr, bm, 32], 0],
                                            [
                                                'let*',
                                                [[hdr, i64, [load, i64, cp, 0]], [ns, i64, [shr, ['-', [shr, hdr, 8], 16], 3]], [idx, i64, 0]],
                                                [
                                                    while,
                                                    ['<', idx, ns],
                                                    [
                                                        'let*',
                                                        [
                                                            [pr, val, [loadx, val, cp, idx, 8, 16]],
                                                            [pk, val, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 8]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['!=', [call, "rt_w1d_slice_eq_range", pk, rptr, rlen], 0],
                                                            [ret, [load, val, ['i64->ptr', ['-', ['val->i64', pr], 1]], 16]]
                                                        ]
                                                    ],
                                                    ['set!', idx, ['+', idx, 1]]
                                                ],
                                                [ret, [nil]]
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
                                            ['if', ['==', ['and', bm, bit], 0], [ret, [nil]]],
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
                                                        'let',
                                                        [[pk, val, [load, val, ['i64->ptr', ['-', ew, 1]], 8]]],
                                                        [
                                                            'if',
                                                            ['!=', [call, "rt_w1d_slice_eq_range", pk, rptr, rlen], 0],
                                                            [ret, [load, val, ['i64->ptr', ['-', ew, 1]], 16]],
                                                            [ret, [nil]]
                                                        ]
                                                    ]
                                                ],
                                                ['set!', cur, el],
                                                ['set!', h, [shr, h, 5]]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 36 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
%% `rt_w1d_hnode_fold` and `rt_b_map_fold` (unordered zero-allocation HAMT traversal).
% local
xa_air_rt_w1d_hamt_part_36() ->
    [
        [
            routine,
            "rt_w1d_hnode_fold",
            [[hn, val], [fn, val], [acc, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [ns, i64, [shr, ['-', [shr, [load, i64, ['i64->ptr', ['-', ['val->i64', hn], 5]], 0], 8], 16], 3]],
                    [cur, val, acc],
                    [i, i64, 0]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', ns, 1]]],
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
                                [[pp, ptr, ['i64->ptr', ['-', ew, 1]]], [k, val, [load, val, pp, 8]], [v, val, [load, val, pp, 16]]],
                                ['set!', cur, ['call-clo', fn, cur, k, v]]
                            ],
                            ['set!', cur, [call, "rt_w1d_hnode_fold", el, fn, cur]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, cur]
            ]
        ],
        [
            routine,
            "rt_b_map_fold",
            [[fn, val], [init, val], [m, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', fn], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [
                'let',
                [[wm, i64, ['val->i64', m]]],
                ['if', ['!=', ['and', wm, 7], 5], [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]],
                [
                    'let',
                    [[mp, ptr, ['i64->ptr', ['-', wm, 5]]]],
                    [
                        'if',
                        ['!=', ['and', [load, i64, mp, 0], 248], 168],
                        [progn, ['call-void', "rt_err_not_map"], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[root, val, [load, val, mp, 16]]],
                        ['if', ['==', ['val->i64', root], 7], [ret, init]],
                        [tailcall, "rt_w1d_hnode_fold", root, fn, init]
                    ]
                ]
            ]
        ]
    ].

%% Returns Wave 1 Data persistent 32-way HAMT map routines, structural hashing,
%% FBIP in-place map updates, and total-order key sorting/range-lookup primitives.
xa_air_rt_w1d_map_routines() ->
    xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_hamt_a_routines(),
            xa_air_rt_w1d_hamt_part_17(),
            xa_air_rt_w1d_hamt_part_18(),
            xa_air_rt_w1d_hamt_part_19(),
            xa_air_rt_w1d_hamt_part_20(),
            xa_air_rt_w1d_hamt_part_21(),
            xa_air_rt_w1d_hamt_part_22(),
            xa_air_rt_w1d_hamt_part_23(),
            xa_air_rt_w1d_hamt_part_24(),
            [xa_air_rt_w1d_fbip_hnode_put_coll_form(), xa_air_rt_w1d_fbip_hnode_put_form()],
            xa_air_rt_w1d_hamt_part_25a(),
            xa_air_rt_w1d_hamt_part_25b(),
            xa_air_rt_w1d_hamt_part_25c(),
            xa_air_rt_w1d_hamt_part_25(),
            xa_air_rt_w1d_hamt_part_26a(),
            xa_air_rt_w1d_hamt_part_26(),
            xa_air_rt_w1d_hamt_part_27(),
            xa_air_rt_w1d_hamt_part_28(),
            [xa_air_rt_w1d_cmp_bytes_routine(), xa_air_rt_w1d_eq_bytes_raw_routine()],
            xa_air_rt_w1d_hamt_part_29(),
            xa_air_rt_w1d_hamt_part_30(),
            xa_air_rt_w1d_hamt_part_31(),
            xa_air_rt_w1d_hamt_part_32(),
            xa_air_rt_w1d_hamt_part_33(),
            xa_air_rt_w1d_hamt_part_34a(),
            xa_air_rt_w1d_hamt_part_34(),
            xa_air_rt_w1d_hamt_part_35(),
            xa_air_rt_w1d_hamt_part_36()
        ]
    ).

