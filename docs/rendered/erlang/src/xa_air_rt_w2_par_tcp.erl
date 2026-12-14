% [Alien pure view (erlang) | 28 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w2p_xfer_routines/0, xa_air_rt_w2p_tcp_routines/0, xa_air_rt_w2p_pool_grow_routines/0]).

%% Part 1 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_zero_qwords .. rt_w2p_xf_blk_release (5 routines).
% local
xa_air_rt_w2p_xfer_part_01() ->
    [
        [
            routine,
            "rt_w2p_zero_qwords",
            [[base, i64], [nbytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, i64, base], [e, i64, ['+', base, nbytes]]],
                [
                    impl,
                    [
                        'x86-64',
                        [
                            'let',
                            [[z, [vec, i64, 2], [vzero, [vec, i64, 2]]]],
                            [
                                while,
                                ['u<', p, e],
                                [
                                    'let',
                                    [[pp, ptr, ['i64->ptr', p]]],
                                    [vstore, [vec, i64, 2], pp, 0, z],
                                    [vstore, [vec, i64, 2], pp, 16, z],
                                    [vstore, [vec, i64, 2], pp, 32, z],
                                    [vstore, [vec, i64, 2], pp, 48, z]
                                ],
                                ['set!', p, ['+', p, 64]]
                            ]
                        ]
                    ],
                    [
                        aarch64,
                        [
                            'let',
                            [[z, [vec, i64, 2], [vzero, [vec, i64, 2]]]],
                            [
                                while,
                                ['u<', p, e],
                                [
                                    'let',
                                    [[pp, ptr, ['i64->ptr', p]]],
                                    [vstore, [vec, i64, 2], pp, 0, z],
                                    [vstore, [vec, i64, 2], pp, 16, z],
                                    [vstore, [vec, i64, 2], pp, 32, z],
                                    [vstore, [vec, i64, 2], pp, 48, z]
                                ],
                                ['set!', p, ['+', p, 64]]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [
                            while,
                            ['u<', p, e],
                            [
                                'let',
                                [[pp, ptr, ['i64->ptr', p]]],
                                [store, i64, pp, 0, 0],
                                [store, i64, pp, 8, 0],
                                [store, i64, pp, 16, 0],
                                [store, i64, pp, 24, 0],
                                [store, i64, pp, 32, 0],
                                [store, i64, pp, 40, 0],
                                [store, i64, pp, 48, 0],
                                [store, i64, pp, 56, 0]
                            ],
                            ['set!', p, ['+', p, 64]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_fields",
            [[obj, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                    [sub, i64, ['and', hdr, 248]],
                    [totb, i64, [shr, hdr, 8]],
                    [fs, i64, 0],
                    [fe, i64, 0]
                ],
                [
                    'if',
                    ['==', sub, 8],
                    [progn, ['set!', fs, 8], ['set!', fe, 24]],
                    [
                        'if',
                        [
                            'or',
                            ['==', sub, 24],
                            ['==', sub, 40],
                            ['==', sub, 64],
                            ['==', sub, 120],
                            ['==', sub, 152],
                            ['==', sub, 176],
                            ['==', sub, 200]
                        ],
                        [progn, ['set!', fs, 8], ['set!', fe, 16]],
                        [
                            'if',
                            ['==', sub, 32],
                            [progn, ['set!', fs, 32], ['set!', fe, totb]],
                            [
                                'if',
                                ['==', sub, 104],
                                [progn, ['set!', fs, 16], ['set!', fe, ['+', 16, [shl, [load, i64, ['i64->ptr', obj], 8], 3]]]],
                                [
                                    'if',
                                    ['==', sub, 168],
                                    [progn, ['set!', fs, 16], ['set!', fe, 24]],
                                    ['if', ['==', sub, 232], [progn, ['set!', fs, 16], ['set!', fe, totb]]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['u>', fe, totb], ['set!', fe, totb]],
                [ret, fs, fe]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_blk_cls",
            [[bytes, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', bytes, 65536], [ret, 0]],
            ['if', ['==', bytes, 262144], [ret, 1]],
            ['if', ['==', bytes, 1048576], [ret, 2]],
            ['if', ['==', bytes, 4194304], [ret, 3]],
            ['if', ['==', bytes, 16777216], [ret, 4]],
            [ret, -1]
        ],
        [
            routine,
            "rt_w2p_xf_blk_get",
            [[bytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cls, i64, [call, "rt_w2p_xf_blk_cls", bytes]]],
                ['if', ['<', cls, 0], [ret, 0]],
                [
                    'let*',
                    [
                        [lk, i64, ['sym-addr', "rt_xf_blk_lock"]],
                        [lkp, ptr, ['i64->ptr', lk]],
                        [off, i64, [shl, cls, 3]],
                        [hd_a, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_xf_blk_head"], off]]],
                        [cnt_a, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_xf_blk_cnt"], off]]]
                    ],
                    ['if', ['!=', [xchg, i64, lkp, 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                    [
                        'let',
                        [[b, i64, [load, i64, hd_a, 0]]],
                        [
                            'if',
                            ['!=', b, 0],
                            [
                                progn,
                                [store, i64, hd_a, 0, [load, i64, ['i64->ptr', b], 0]],
                                [store, i64, cnt_a, 0, ['-', [load, i64, cnt_a, 0], 1]]
                            ]
                        ],
                        ['store-rel', i64, lkp, 0, 0],
                        [ret, b]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_blk_cap4m",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [impl, [static, [ret, 24]], [portable, [ret, 8]]]
        ],
        [
            routine,
            "rt_w2p_xf_blk_release",
            [[m, i64], [bytes, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[cls, i64, [call, "rt_w2p_xf_blk_cls", bytes]]],
                [
                    'if',
                    ['>=', cls, 0],
                    [
                        'let*',
                        [
                            [
                                cap,
                                i64,
                                [
                                    'if',
                                    ['==', cls, 0],
                                    32,
                                    ['if', ['==', cls, 3], [call, "rt_w2p_xf_blk_cap4m"], ['if', ['==', cls, 4], 4, 16]]
                                ]
                            ],
                            [lk, i64, ['sym-addr', "rt_xf_blk_lock"]],
                            [lkp, ptr, ['i64->ptr', lk]],
                            [off, i64, [shl, cls, 3]],
                            [hd_a, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_xf_blk_head"], off]]],
                            [cnt_a, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_xf_blk_cnt"], off]]]
                        ],
                        ['if', ['!=', [xchg, i64, lkp, 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                        [
                            'let',
                            [[cnt, i64, [load, i64, cnt_a, 0]]],
                            [
                                'if',
                                ['<', cnt, cap],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', m], 0, [load, i64, hd_a, 0]],
                                    [store, i64, hd_a, 0, m],
                                    [store, i64, cnt_a, 0, ['+', cnt, 1]],
                                    ['store-rel', i64, lkp, 0, 0],
                                    [ret]
                                ]
                            ]
                        ],
                        ['store-rel', i64, lkp, 0, 0]
                    ]
                ]
            ],
            [
                impl,
                [apple, ['call-void', "rt_pal_munmap_raw", m, bytes]],
                [portable, ['sys-void', munmap, m, bytes]]
            ]
        ]
    ].

%% Part 2 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_reserve .. rt_w2p_xf_addref (3 routines).
% local
xa_air_rt_w2p_xfer_part_02() ->
    [
        [
            routine,
            "rt_w2p_xf_reserve",
            [[st, i64], [need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [used, i64, [load, i64, ['i64->ptr', st], 16]],
                    [total, i64, ['+', used, need]],
                    [cap, i64, [load, i64, ['i64->ptr', st], 8]]
                ],
                [
                    'if',
                    ['or', ['u<', total, used], ['u>', ['+', total, [load, i64, ['i64->ptr', st], 112]], 536870912]],
                    [progn, [store, i64, ['i64->ptr', st], 48, 3], [ret, 0]]
                ],
                ['if', ['u<=', ['+', total, 48], cap], [ret, 1]],
                [
                    'let*',
                    [
                        [ncap0, i64, ['and', ['+', total, 4143], -4096]],
                        [grown, i64, ['if', ['u<', cap, 16777216], [shl, cap, 2], [shl, cap, 1]]],
                        [ncap1, i64, ['if', ['u>', grown, 65536], grown, 65536]],
                        [ncap2, i64, ['if', ['u>', ncap1, 536875008], 536875008, ncap1]],
                        [ncap, i64, ['if', ['u>', ncap2, ncap0], ncap2, ncap0]]
                    ],
                    [
                        'if',
                        ['u<=', ncap, 16777216],
                        [
                            'if',
                            ['u<=', ncap, 65536],
                            ['set!', ncap, 65536],
                            [
                                'if',
                                ['u<=', ncap, 262144],
                                ['set!', ncap, 262144],
                                [
                                    'if',
                                    ['u<=', ncap, 1048576],
                                    ['set!', ncap, 1048576],
                                    ['if', ['u<=', ncap, 4194304], ['set!', ncap, 4194304], ['set!', ncap, 16777216]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [nb0, i64, [call, "rt_w2p_xf_blk_get", ncap]],
                            [nb, i64, ['if', ['!=', nb0, 0], nb0, [sys, mmap, 0, ncap, 3, 34, -1, 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<=', nb, 0], ['u>', nb, -4096]],
                            [progn, [store, i64, ['i64->ptr', st], 48, 2], [ret, 0]]
                        ],
                        [memcpy, ['i64->ptr', nb], ['i64->ptr', [load, i64, ['i64->ptr', st], 0]], ['+', used, 48]],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', st], 56], 0],
                            ['call-void', "rt_w2p_xf_blk_release", [load, i64, ['i64->ptr', st], 0], cap]
                        ],
                        [store, i64, ['i64->ptr', st], 0, nb],
                        [store, i64, ['i64->ptr', st], 8, ncap],
                        [store, i64, ['i64->ptr', st], 56, 1],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_htgrow",
            [[st, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stp, ptr, ['i64->ptr', st]],
                    [ht, i64, [load, i64, stp, 24]],
                    [cap, i64, [load, i64, stp, 32]],
                    [old_vals, ptr, ['i64->ptr', ['+', ht, [shl, cap, 3]]]],
                    [old_keys, ptr, ['i64->ptr', ht]],
                    [ncap, i64, 0],
                    [nt, i64, 0],
                    [nt_mmap, i64, 0]
                ],
                [
                    'if',
                    ['==', cap, 32],
                    [
                        progn,
                        ['set!', ncap, 512],
                        ['set!', nt, [load, i64, stp, 104]],
                        ['call-void', "rt_w2p_zero_qwords", nt, 4096]
                    ],
                    [
                        'let*',
                        [
                            [ncap0, i64, ['if', ['u>', [shl, cap, 2], 4096], [shl, cap, 2], 4096]],
                            [nbytes, i64, [shl, ncap0, 4]],
                            [kbytes, i64, [shl, ncap0, 3]],
                            [nt0, i64, [call, "rt_w2p_xf_blk_get", nbytes]],
                            [nt1, i64, ['if', ['!=', nt0, 0], nt0, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<=', nt1, 0], ['u>', nt1, -4096]],
                            [progn, [store, i64, ['i64->ptr', st], 48, 2], [ret, 0]]
                        ],
                        [
                            'if',
                            ['!=', nt0, 0],
                            ['call-void', "rt_w2p_zero_qwords", nt1, kbytes],
                            [
                                'let',
                                [[poff, i64, 0]],
                                [
                                    while,
                                    ['u<', poff, kbytes],
                                    [store, i64, ['i64->ptr', ['+', nt1, poff]], 0, 0],
                                    ['set!', poff, ['+', poff, 4096]]
                                ]
                            ]
                        ],
                        ['set!', ncap, ncap0],
                        ['set!', nt, nt1],
                        ['set!', nt_mmap, 1]
                    ]
                ],
                [
                    'let*',
                    [
                        [mask, i64, ['-', ncap, 1]],
                        [new_keys, ptr, ['i64->ptr', nt]],
                        [new_vals, ptr, ['i64->ptr', ['+', nt, [shl, ncap, 3]]]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, cap],
                        [
                            'let',
                            [[k, i64, [loadx, i64, old_keys, i, 8, 0]]],
                            [
                                'if',
                                ['!=', k, 0],
                                [
                                    'let',
                                    [[j, i64, ['and', [shr, ['*', [shr, k, 3], -7046029254386353131], 32], mask]]],
                                    [while, ['!=', [loadx, i64, new_keys, j, 8, 0], 0], ['set!', j, ['and', ['+', j, 1], mask]]],
                                    [storex, i64, new_keys, j, 8, 0, k],
                                    [storex, i64, new_vals, j, 8, 0, [loadx, i64, old_vals, i, 8, 0]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', st], 64], 0],
                    ['call-void', "rt_w2p_xf_blk_release", ht, [shl, cap, 4]]
                ],
                [
                    'let',
                    [[stp2, ptr, ['i64->ptr', st]]],
                    [store, i64, stp2, 24, nt],
                    [store, i64, stp2, 32, ncap],
                    [store, i64, stp2, 64, nt_mmap],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_addref",
            [[st, i64], [r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[n, i64, [load, i64, ['i64->ptr', st], 88]], [cap, i64, [load, i64, ['i64->ptr', st], 80]]],
                [
                    'if',
                    ['>=', n, cap],
                    [
                        'let*',
                        [
                            [ncap, i64, ['if', ['u>', [shl, cap, 1], 512], [shl, cap, 1], 512]],
                            [nr, i64, [sys, mmap, 0, [shl, ncap, 3], 3, 34, -1, 0]]
                        ],
                        [
                            'if',
                            ['or', ['<=', nr, 0], ['u>', nr, -4096]],
                            [progn, [store, i64, ['i64->ptr', st], 48, 2], [ret, 0]]
                        ],
                        [memcpy, ['i64->ptr', nr], ['i64->ptr', [load, i64, ['i64->ptr', st], 72]], [shl, n, 3]],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', st], 96], 0],
                            ['sys-void', munmap, [load, i64, ['i64->ptr', st], 72], [shl, cap, 3]]
                        ],
                        [store, i64, ['i64->ptr', st], 72, nr],
                        [store, i64, ['i64->ptr', st], 80, ncap],
                        [store, i64, ['i64->ptr', st], 96, 1]
                    ]
                ],
                [storex, i64, ['i64->ptr', [load, i64, ['i64->ptr', st], 72]], n, 8, 0, r],
                [store, i64, ['i64->ptr', st], 88, ['+', n, 1]],
                [ret, 1]
            ]
        ]
    ].

%% Shared references, leaf snapshots and the packing slow path.
% local
xa_air_rt_w2p_xfer_part_03() ->
    [
        [
            routine,
            "rt_w2p_xf_release_refs",
            [[refs, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [e, i64, [loadx, i64, ['i64->ptr', refs], i, 8, 0]],
                            [k, i64, ['and', e, 7]],
                            [p, i64, ['-', e, k]]
                        ],
                        [
                            'if',
                            ['or', ['==', k, 1], ['==', k, 3]],
                            ['call-void', "rt_w2p_sbin_drop", p],
                            ['if', ['==', k, 2], ['call-void', "rt_w2p_fut_release_blk", p]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_map_bytes",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bytes, i64, 65536]],
                [while, ['and', ['u<', bytes, need], ['u<', bytes, 16777216]], ['set!', bytes, [shl, bytes, 2]]],
                ['if', ['u>=', bytes, need], [ret, bytes]],
                [
                    'let',
                    [[mask, i64, ['if', ['==', ['arch-id'], 1], 16383, 4095]]],
                    [ret, ['and', ['+', need, mask], ['xor', mask, -1]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_leaf_snapshot",
            [[st, i64], [obj, i64], [hdr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [totb, i64, [shr, hdr, 8]],
                    [sub, i64, ['and', hdr, 248]],
                    [sb, i64, ['tc-load', sandbox]],
                    [out, i64, 0]
                ],
                [
                    'if',
                    [
                        'and',
                        ['u>=', totb, 1048576],
                        ['u<=', totb, 536870912],
                        ['u>=', ['-', sb, 1], 2],
                        [
                            'or',
                            ['==', sub, 16],
                            ['==', sub, 56],
                            ['==', sub, 88],
                            ['==', sub, 136],
                            ['==', sub, 184],
                            ['==', sub, 248]
                        ]
                    ],
                    [
                        'let*',
                        [[sp, ptr, ['i64->ptr', st]], [total, i64, ['+', [load, i64, sp, 112], totb]]],
                        [
                            'if',
                            ['u<=', ['+', total, [load, i64, sp, 16]], 536870912],
                            [
                                'let*',
                                [
                                    [bytes, i64, [call, "rt_w1s_slab_leaf_bytes", ['+', totb, 24]]],
                                    [m, i64, [call, "rt_w1s_slab_pool_op", 0, bytes, 1]]
                                ],
                                [
                                    'if',
                                    ['!=', m, 0],
                                    [
                                        'let',
                                        [[mp, ptr, ['i64->ptr', m]]],
                                        [store, i64, mp, 0, bytes],
                                        [store, i64, mp, 8, 1],
                                        [store, i64, mp, 16, ['or', hdr, 4]],
                                        [memcpy, ['i64->ptr', ['+', m, 24]], ['i64->ptr', ['+', obj, 8]], ['-', totb, 8]],
                                        [store, i64, mp, ['+', totb, 16], 0],
                                        [store, i64, ['i64->ptr', st], 112, total],
                                        ['set!', out, m]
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
            "rt_w2p_xf_leaf_valid",
            [[obj, i64], [hdr, i64]],
            '->',
            [b1],
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', obj, 4095], 16],
                    ['u<', ['-', obj, ['tc-load', 'nursery-start']], ['-', ['hp-get'], ['tc-load', 'nursery-start']]],
                    [
                        'u<',
                        ['-', obj, ['tc-load', 'old-start']],
                        ['-', ['tc-load', 'old-bump'], ['tc-load', 'old-start']]
                    ]
                ],
                [ret, ['==', 0, 1]]
            ],
            [
                'let*',
                [
                    [got, i64, [load, i64, ['i64->ptr', obj], -16]],
                    [need, i64, ['+', [shr, hdr, 8], 24]],
                    [mask, i64, ['if', ['==', ['arch-id'], 1], 16383, 4095]],
                    [pg_bytes, i64, ['and', ['+', need, mask], ['xor', mask, -1]]]
                ],
                [ret, ['or', ['==', got, pg_bytes], ['==', got, [call, "rt_w1s_slab_leaf_bytes", need]]]]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_val_slow",
            [[st, i64], [w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', tg, 7], ['==', tg, 3]], [ret, w]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, tg]],
                        [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                        [sub, i64, ['and', hdr, 248]],
                        [is_leaf, b1, ['!=', ['and', hdr, 4], 0]],
                        [is_sbin, b1, ['or', is_leaf, ['and', ['==', tg, 2], ['==', sub, 144]]]]
                    ],
                    [
                        'if',
                        ['and', is_leaf, ['not', [call, "rt_w2p_xf_leaf_valid", obj, hdr]]],
                        [progn, [store, i64, ['i64->ptr', st], 48, 4], [ret, 0]]
                    ],
                    ['if', ['==', sub, 40], [progn, [store, i64, ['i64->ptr', st], 48, 1], [ret, 0]]],
                    [
                        'if',
                        ['and', ['==', sub, 64], ['==', [load, i64, ['i64->ptr', obj], 8], 7]],
                        [progn, [store, i64, ['i64->ptr', st], 48, 1], [ret, 0]]
                    ],
                    [
                        'if',
                        ['and', ['not', is_sbin], ['!=', ['and', hdr, 1799], 0]],
                        [progn, [store, i64, ['i64->ptr', st], 48, 4], [ret, 0]]
                    ],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let*',
                            [
                                [stp, ptr, ['i64->ptr', st]],
                                [ht, i64, [load, i64, stp, 24]],
                                [cap, i64, [load, i64, stp, 32]],
                                [keys, ptr, ['i64->ptr', ht]],
                                [vals, ptr, ['i64->ptr', ['+', ht, [shl, cap, 3]]]],
                                [mask, i64, ['-', cap, 1]],
                                [j, i64, ['and', [shr, ['*', [shr, obj, 3], -7046029254386353131], 32], mask]],
                                [k, i64, [loadx, i64, keys, j, 8, 0]]
                            ],
                            [
                                while,
                                ['and', ['!=', k, 0], ['!=', k, obj]],
                                ['set!', j, ['and', ['+', j, 1], mask]],
                                ['set!', k, [loadx, i64, keys, j, 8, 0]]
                            ],
                            ['if', ['==', k, obj], [ret, [loadx, i64, vals, j, 8, 0]]],
                            [
                                'if',
                                ['u<=', [shl, ['+', [load, i64, stp, 40], 1], 1], cap],
                                [
                                    'let*',
                                    [
                                        [totb, i64, [shr, hdr, 8]],
                                        [
                                            snap,
                                            i64,
                                            [
                                                'if',
                                                ['and', ['not', is_sbin], ['u>=', totb, 1048576]],
                                                [call, "rt_w2p_xf_leaf_snapshot", st, obj, hdr],
                                                0
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['or', is_sbin, ['!=', snap, 0]],
                                        [
                                            'let*',
                                            [
                                                [m, i64, ['if', is_sbin, ['-', obj, 16], snap]],
                                                [xw, i64, ['or', ['+', m, 16], tg]],
                                                [rk, i64, ['if', ['and', is_sbin, ['not', is_leaf]], 1, 3]]
                                            ],
                                            [
                                                'if',
                                                is_leaf,
                                                [store, i64, ['i64->ptr', st], 112, ['+', [load, i64, ['i64->ptr', st], 112], totb]]
                                            ],
                                            [
                                                'if',
                                                ['==', [call, "rt_w2p_xf_addref", st, ['or', m, rk]], 0],
                                                [progn, ['if', ['!=', snap, 0], ['call-void', "rt_w2p_sbin_drop", snap]], [ret, 0]]
                                            ],
                                            ['if', is_sbin, [xadd, i64, ['i64->ptr', m], 8, 1]],
                                            [storex, i64, keys, j, 8, 0, obj],
                                            [storex, i64, vals, j, 8, 0, xw],
                                            [store, i64, ['i64->ptr', st], 40, ['+', [load, i64, ['i64->ptr', st], 40], 1]],
                                            [ret, xw]
                                        ]
                                    ],
                                    ['if', ['u<', totb, 16], [progn, [store, i64, ['i64->ptr', st], 48, 4], [ret, 0]]],
                                    ['if', ['==', [call, "rt_w2p_xf_reserve", st, totb], 0], [ret, 0]],
                                    [
                                        'let*',
                                        [
                                            [stp2, ptr, ['i64->ptr', st]],
                                            [off, i64, [load, i64, stp2, 16]],
                                            [ref, i64, ['or', ['or', off, tg], -9223372036854775808]]
                                        ],
                                        [memcpy, ['i64->ptr', ['+', ['+', [load, i64, stp2, 0], 48], off]], ['i64->ptr', obj], totb],
                                        [store, i64, stp2, 16, ['+', off, totb]],
                                        [storex, i64, keys, j, 8, 0, obj],
                                        [storex, i64, vals, j, 8, 0, ref],
                                        [store, i64, stp2, 40, ['+', [load, i64, stp2, 40], 1]],
                                        [
                                            'if',
                                            ['==', sub, 176],
                                            [
                                                'let',
                                                [[pend, i64, ['load-acq', i64, ['i64->ptr', obj], 16]]],
                                                [
                                                    'if',
                                                    ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                                    [
                                                        progn,
                                                        ['if', ['==', [call, "rt_w2p_xf_addref", st, ['or', pend, 2]], 0], [ret, 0]],
                                                        ['store-rel', i64, ['i64->ptr', ['+', pend, 64]], 0, 1],
                                                        [xadd, i64, ['i64->ptr', ['+', pend, 56]], 0, 1]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [ret, ref]
                                    ]
                                ]
                            ],
                            ['if', ['==', [call, "rt_w2p_xf_htgrow", st], 0], [ret, 0]]
                        ]
                    ],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Return the small-object packing fast path separately to keep the routine bundles bounded.
% local
xa_air_rt_w2p_xfer_fast_value() ->
    [
        [
            routine,
            "rt_w2p_xf_val",
            [[st, i64], [w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['==', ['and', w, 7], 0], ['==', ['and', w, 3], 3]], [ret, w]],
            [
                'let*',
                [
                    [obj, i64, ['and', w, -8]],
                    [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                    [sub, i64, ['and', hdr, 248]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', sub, 40],
                        ['==', sub, 64],
                        ['==', sub, 144],
                        ['==', sub, 176],
                        ['!=', ['and', hdr, 1799], 0]
                    ],
                    [tailcall, "rt_w2p_xf_val_slow", st, w]
                ],
                [
                    'let*',
                    [
                        [stp, ptr, ['i64->ptr', st]],
                        [keys, ptr, ['i64->ptr', [load, i64, stp, 24]]],
                        [cap, i64, [load, i64, stp, 32]],
                        [mask, i64, ['-', cap, 1]],
                        [j, i64, ['and', [shr, ['*', [shr, obj, 3], -7046029254386353131], 32], mask]],
                        [k, i64, [loadx, i64, keys, j, 8, 0]]
                    ],
                    [
                        while,
                        ['and', ['!=', k, 0], ['!=', k, obj]],
                        ['set!', j, ['and', ['+', j, 1], mask]],
                        ['set!', k, [loadx, i64, keys, j, 8, 0]]
                    ],
                    ['if', ['==', k, obj], [ret, [loadx, i64, keys, ['+', j, cap], 8, 0]]],
                    [
                        'let*',
                        [
                            [cnt, i64, [load, i64, stp, 40]],
                            [totb, i64, [shr, hdr, 8]],
                            [used, i64, [load, i64, stp, 16]],
                            [bcap, i64, [load, i64, stp, 8]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['u>=', cnt, [shr, cap, 1]],
                                ['u<', totb, 16],
                                ['u>', totb, 64],
                                ['u>', ['+', ['+', used, totb], 48], bcap]
                            ],
                            [tailcall, "rt_w2p_xf_val_slow", st, w]
                        ],
                        [
                            'let*',
                            [
                                [dst, ptr, ['i64->ptr', ['+', ['+', [load, i64, stp, 0], 48], used]]],
                                [src, ptr, ['i64->ptr', obj]],
                                [ref, i64, ['or', ['or', used, ['and', w, 7]], -9223372036854775808]]
                            ],
                            [
                                'if',
                                ['==', totb, 24],
                                [
                                    progn,
                                    [store, i64, dst, 0, [load, i64, src, 0]],
                                    [store, i64, dst, 8, [load, i64, src, 8]],
                                    [store, i64, dst, 16, [load, i64, src, 16]]
                                ],
                                [
                                    'let',
                                    [[off, i64, 0]],
                                    [
                                        while,
                                        ['u<', off, totb],
                                        [store, i64, dst, off, [load, i64, src, off]],
                                        ['set!', off, ['+', off, 8]]
                                    ]
                                ]
                            ],
                            [store, i64, stp, 16, ['+', used, totb]],
                            [storex, i64, keys, j, 8, 0, obj],
                            [storex, i64, keys, ['+', j, cap], 8, 0, ref],
                            [store, i64, stp, 40, ['+', cnt, 1]],
                            [ret, ref]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 4 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_pack_loop (1 routine).
% local
xa_air_rt_w2p_xfer_part_04() ->
    [
        [
            routine,
            "rt_w2p_xf_pack_loop",
            [[st, i64], [scan_in, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stp, ptr, ['i64->ptr', st]],
                    [buf_base, i64, ['+', [load, i64, stp, 0], 48]],
                    [used, i64, [load, i64, stp, 16]],
                    [keys, ptr, ['i64->ptr', [load, i64, stp, 24]]],
                    [cap, i64, [load, i64, stp, 32]],
                    [cnt, i64, [load, i64, stp, 40]],
                    [mask, i64, ['-', cap, 1]],
                    [scan, i64, scan_in]
                ],
                [
                    while,
                    ['u<', scan, used],
                    [
                        'let*',
                        [
                            [obj_p, ptr, ['i64->ptr', ['+', buf_base, scan]]],
                            [hdr, i64, [load, i64, obj_p, 0]],
                            [sub, i64, ['and', hdr, 248]],
                            [totb, i64, [shr, hdr, 8]],
                            [fs, i64, 0],
                            [fe, i64, 0]
                        ],
                        [
                            'if',
                            ['==', sub, 8],
                            [progn, ['set!', fs, 8], ['set!', fe, 24]],
                            [
                                'if',
                                ['==', sub, 16],
                                [progn, ['set!', scan, ['+', scan, totb]], [continue]],
                                [
                                    'if',
                                    ['==', sub, 104],
                                    [progn, ['set!', fs, 16], ['set!', fe, ['+', 16, [shl, [load, i64, obj_p, 8], 3]]]],
                                    [
                                        'if',
                                        ['==', sub, 232],
                                        [progn, ['set!', fs, 16], ['set!', fe, totb]],
                                        [
                                            'if',
                                            ['==', sub, 168],
                                            [progn, ['set!', fs, 16], ['set!', fe, 24]],
                                            [
                                                'if',
                                                ['==', sub, 32],
                                                [progn, ['set!', fs, 32], ['set!', fe, totb]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', sub, 24],
                                                        ['==', sub, 40],
                                                        ['==', sub, 64],
                                                        ['==', sub, 120],
                                                        ['==', sub, 152],
                                                        ['==', sub, 176],
                                                        ['==', sub, 200]
                                                    ],
                                                    [progn, ['set!', fs, 8], ['set!', fe, 16]],
                                                    [progn, ['set!', scan, ['+', scan, totb]], [continue]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['u>', fe, totb], ['set!', fe, totb]],
                        [
                            'let',
                            [[f, i64, fs]],
                            [
                                while,
                                ['u<', f, fe],
                                [
                                    'let',
                                    [[fw, i64, [load, i64, obj_p, f]]],
                                    [
                                        'if',
                                        ['and', ['>', fw, 0], ['!=', ['and', fw, 7], 0], ['!=', ['and', fw, 3], 3]],
                                        [
                                            'let*',
                                            [
                                                [cobj, i64, ['and', fw, -8]],
                                                [chdr, i64, [load, i64, ['i64->ptr', cobj], 0]],
                                                [csub, i64, ['and', chdr, 248]]
                                            ],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['==', csub, 40],
                                                    ['==', csub, 64],
                                                    ['==', csub, 144],
                                                    ['==', csub, 176],
                                                    ['!=', ['and', chdr, 1799], 0]
                                                ],
                                                [progn, [store, i64, stp, 16, used], [store, i64, stp, 40, cnt], [ret, scan, f]]
                                            ],
                                            [
                                                'let',
                                                [[j, i64, ['and', [shr, ['*', [shr, cobj, 3], -7046029254386353131], 32], mask]], [k, i64, 0]],
                                                ['set!', k, [loadx, i64, keys, j, 8, 0]],
                                                [
                                                    while,
                                                    ['and', ['!=', k, 0], ['!=', k, cobj]],
                                                    ['set!', j, ['and', ['+', j, 1], mask]],
                                                    ['set!', k, [loadx, i64, keys, j, 8, 0]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', k, cobj],
                                                    [store, i64, obj_p, f, [loadx, i64, keys, ['+', j, cap], 8, 0]],
                                                    [
                                                        'let',
                                                        [[ctotb, i64, [shr, chdr, 8]]],
                                                        [
                                                            'if',
                                                            [
                                                                'or',
                                                                ['u>=', cnt, [shr, cap, 1]],
                                                                ['u<', ctotb, 16],
                                                                ['u>', ctotb, 64],
                                                                ['u>', ['+', ['+', used, ctotb], 48], [load, i64, stp, 8]]
                                                            ],
                                                            [progn, [store, i64, stp, 16, used], [store, i64, stp, 40, cnt], [ret, scan, f]]
                                                        ],
                                                        [
                                                            'let*',
                                                            [
                                                                [dst, ptr, ['i64->ptr', ['+', buf_base, used]]],
                                                                [src, ptr, ['i64->ptr', cobj]],
                                                                [ref, i64, ['or', ['or', used, ['and', fw, 7]], -9223372036854775808]]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', ctotb, 24],
                                                                [
                                                                    progn,
                                                                    [store, i64, dst, 0, [load, i64, src, 0]],
                                                                    [store, i64, dst, 8, [load, i64, src, 8]],
                                                                    [store, i64, dst, 16, [load, i64, src, 16]]
                                                                ],
                                                                [
                                                                    'let',
                                                                    [[off, i64, 0]],
                                                                    [
                                                                        while,
                                                                        ['u<', off, ctotb],
                                                                        [store, i64, dst, off, [load, i64, src, off]],
                                                                        ['set!', off, ['+', off, 8]]
                                                                    ]
                                                                ]
                                                            ],
                                                            [storex, i64, keys, j, 8, 0, cobj],
                                                            [storex, i64, keys, ['+', j, cap], 8, 0, ref],
                                                            [store, i64, obj_p, f, ref],
                                                            ['set!', used, ['+', used, ctotb]],
                                                            ['set!', cnt, ['+', cnt, 1]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', f, ['+', f, 8]]
                            ]
                        ],
                        ['set!', scan, ['+', scan, totb]]
                    ]
                ],
                [store, i64, stp, 16, used],
                [store, i64, stp, 40, cnt],
                [ret, scan, 0]
            ]
        ]
    ].

%% Per-context pool output arenas: task result images bump-allocated from refcounted chunks of the block cache.
% local
xa_air_rt_w2p_xfer_poa_routines() ->
    [
        [
            routine,
            "rt_w2p_poa_state",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', 'non-main'], 2], [ret, 0]],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [sb, i64, [load, i64, ['i64->ptr', ['+', tc, 69632]], 0]]],
                ['if', ['==', sb, 0], [ret, ['+', tc, 69952]]],
                ['if', ['!=', [load, i64, ['i64->ptr', sb], 2376], 0], [ret, 0]],
                [ret, ['+', [load, i64, ['i64->ptr', sb], 200], 2672]]
            ]
        ],
        [
            routine,
            "rt_w2p_poa_unref",
            [[ch, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['==', [xadd, i64, ['i64->ptr', ch], 0, -1], 1],
                [tailcall, "rt_w2p_xf_blk_release", ch, [load, i64, ['i64->ptr', ch], 8]]
            ]
        ],
        [
            routine,
            "rt_w2p_poa_drop",
            [[st, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ch, i64, [load, i64, ['i64->ptr', st], 0]]],
                [store, i64, ['i64->ptr', st], 0, 0],
                [store, i64, ['i64->ptr', st], 8, 0],
                ['if', ['!=', ch, 0], [tailcall, "rt_w2p_poa_unref", ch]]
            ]
        ],
        [
            routine,
            "rt_w2p_poa_alloc",
            [[st, i64], [need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sz, i64, ['and', ['+', need, 63], -64]]],
                ['if', ['or', ['==', st, 0], ['u>', sz, 1398080]], [ret, 0]],
                [
                    'let',
                    [[ch, i64, [load, i64, ['i64->ptr', st], 0]], [top, i64, [load, i64, ['i64->ptr', st], 8]]],
                    [
                        'if',
                        ['or', ['==', ch, 0], ['u>', ['+', top, sz], [load, i64, ['i64->ptr', ch], 8]]],
                        [
                            'let*',
                            [
                                [cb, i64, ['if', ['u<=', sz, 349504], 1048576, 4194304]],
                                [c0, i64, [call, "rt_w2p_xf_blk_get", cb]],
                                [c, i64, ['if', ['!=', c0, 0], c0, [sys, mmap, 0, cb, 3, 34, -1, 0]]]
                            ],
                            ['if', ['or', ['<=', c, 0], ['u>', c, -4096]], [ret, 0]],
                            ['call-void', "rt_w2p_poa_drop", st],
                            [store, i64, ['i64->ptr', c], 0, 1],
                            [store, i64, ['i64->ptr', c], 8, cb],
                            [store, i64, ['i64->ptr', st], 0, c],
                            ['set!', ch, c],
                            ['set!', top, 64]
                        ]
                    ],
                    [xadd, i64, ['i64->ptr', ch], 0, 1],
                    [store, i64, ['i64->ptr', st], 8, ['+', top, sz]],
                    [
                        'let',
                        [[m, i64, ['+', ch, top]]],
                        [store, i64, ['i64->ptr', m], 0, ch],
                        [store, i64, ['i64->ptr', m], 8, 1],
                        [store, i64, ['i64->ptr', m], 16, 0],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_small_msg",
            [[poa, i64], [allow_small, i64], [plen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[am, i64, [call, "rt_w2p_poa_alloc", poa, ['+', 24, plen]]]],
                ['if', ['!=', am, 0], [ret, am]]
            ],
            ['if', ['and', ['!=', allow_small, 0], ['u<=', plen, 232]], [tailcall, "rt_w2p_smsg_alloc"]],
            [tailcall, "rt_w2p_msg_alloc", plen]
        ]
    ].

%% Part 5 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_smsg_alloc (1 routine).
% local
xa_air_rt_w2p_xfer_part_05() ->
    [
        [
            routine,
            "rt_w2p_smsg_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sc, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                ['if', ['==', sc, 0], [tailcall, "rt_w2p_msg_alloc", 232]],
                [
                    'let*',
                    [
                        [slk, i64, ['+', sc, 2128]],
                        [slkp, ptr, ['i64->ptr', slk]],
                        [shd_a, ptr, ['i64->ptr', ['+', sc, 2136]]],
                        [stot_a, ptr, ['i64->ptr', ['+', sc, 2144]]]
                    ],
                    ['if', ['!=', [xchg, i64, slkp, 0, 1], 0], ['call-void', "rt_spin_lock", slk]],
                    [
                        'let',
                        [[n, i64, [load, i64, shd_a, 0]]],
                        [
                            'if',
                            ['!=', n, 0],
                            [
                                progn,
                                [store, i64, shd_a, 0, [load, i64, ['i64->ptr', n], 0]],
                                ['store-rel', i64, slkp, 0, 0],
                                [store, i64, ['i64->ptr', n], 0, 0],
                                [store, i64, ['i64->ptr', n], 8, 256],
                                [store, i64, ['i64->ptr', n], 16, 0],
                                [ret, n]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[tot, i64, [load, i64, stot_a, 0]]],
                        [
                            'if',
                            ['>=', tot, 4096],
                            [progn, ['store-rel', i64, slkp, 0, 0], [tailcall, "rt_w2p_msg_alloc", 232]]
                        ],
                        [store, i64, stot_a, 0, ['+', tot, 64]],
                        ['store-rel', i64, slkp, 0, 0]
                    ],
                    [
                        'let',
                        [[bm, i64, [sys, mmap, 0, 16384, 3, 34, -1, 0]]],
                        [
                            'if',
                            ['or', ['<=', bm, 0], ['u>', bm, -4096]],
                            [
                                progn,
                                ['if', ['!=', [xchg, i64, slkp, 0, 1], 0], ['call-void', "rt_spin_lock", slk]],
                                [store, i64, stot_a, 0, ['-', [load, i64, stot_a, 0], 64]],
                                ['store-rel', i64, slkp, 0, 0],
                                [ret, 0]
                            ]
                        ],
                        [
                            'let',
                            [[k, i64, 1]],
                            [
                                while,
                                ['<', k, 63],
                                [store, i64, ['i64->ptr', ['+', bm, [shl, k, 8]]], 0, ['+', bm, [shl, ['+', k, 1], 8]]],
                                ['set!', k, ['+', k, 1]]
                            ]
                        ],
                        ['if', ['!=', [xchg, i64, slkp, 0, 1], 0], ['call-void', "rt_spin_lock", slk]],
                        [
                            'let',
                            [[ci, i64, [load, i64, ['i64->ptr', ['+', sc, 2152]], 0]]],
                            [
                                'if',
                                ['<', ci, 64],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', ['+', sc, 2160], [shl, ci, 3]]], 0, bm],
                                    [store, i64, ['i64->ptr', ['+', sc, 2152]], 0, ['+', ci, 1]]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', bm, 16128]], 0, [load, i64, shd_a, 0]],
                        [store, i64, shd_a, 0, ['+', bm, 256]],
                        ['store-rel', i64, slkp, 0, 0],
                        [store, i64, ['i64->ptr', bm], 0, 0],
                        [store, i64, ['i64->ptr', bm], 8, 256],
                        [store, i64, ['i64->ptr', bm], 16, 0],
                        [ret, bm]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_pack_medium",
            [[obj, i64], [tg, i64], [totb, i64], [poa, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[am, i64, [call, "rt_w2p_poa_alloc", poa, ['+', 48, totb]]]],
                [
                    'if',
                    ['!=', am, 0],
                    [
                        'let',
                        [[ap, ptr, ['i64->ptr', am]]],
                        [store, i64, ap, 16, ['+', 24, totb]],
                        [store, i64, ap, 24, ['or', tg, -9223372036854775808]],
                        [store, i64, ap, 32, totb],
                        [store, i64, ap, 40, 0],
                        [memcpy, ['i64->ptr', ['+', am, 48]], ['i64->ptr', obj], totb],
                        [ret, am, 0]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [bytes, i64, [call, "rt_w2p_xf_map_bytes", ['+', 48, totb]]],
                    [cached, i64, [call, "rt_w2p_xf_blk_get", bytes]],
                    [msg, i64, ['if', ['!=', cached, 0], cached, [sys, mmap, 0, bytes, 3, 34, -1, 0]]]
                ],
                ['if', ['or', ['<=', msg, 0], ['u>', msg, -4096]], [ret, 0, 2]],
                [
                    'let',
                    [[mp, ptr, ['i64->ptr', msg]]],
                    [store, i64, mp, 0, 0],
                    [store, i64, mp, 8, bytes],
                    [store, i64, mp, 16, ['+', 24, totb]],
                    [store, i64, mp, 24, ['or', tg, -9223372036854775808]],
                    [store, i64, mp, 32, totb],
                    [store, i64, mp, 40, 0],
                    [memcpy, ['i64->ptr', ['+', msg, 48]], ['i64->ptr', obj], totb],
                    [ret, msg, 0]
                ]
            ]
        ]
    ].

%% Piece 1 of rt_w2p_xfer_pack_opt: header, attrs, and fast-path transfer check.
% local
xa_air_rt_w2p_xfer_pack_opt_piece_1() ->
    [
        routine,
        "rt_w2p_xfer_pack_opt",
        [[v, val], [allow_small, i64]],
        '->',
        [i64, i64],
        [attrs, noguard],
        ['if', ['!=', [call, "rt_ext_bytes_prescan_no_host_chk", ['val->i64', v]], 0], [ret, 0, 4]],
        [
            'let*',
            [
                [vw, i64, ['val->i64', v]],
                [vtg, i64, ['and', vw, 7]],
                [poa, i64, ['if', ['!=', allow_small, 0], [call, "rt_w2p_poa_state"], 0]]
            ],
            [
                'if',
                ['or', ['==', vtg, 0], ['==', ['and', vtg, 3], 3]],
                [
                    'let',
                    [[msg0, i64, [call, "rt_w2p_xf_small_msg", poa, allow_small, 24]]],
                    ['if', ['==', msg0, 0], [ret, 0, 2]],
                    [
                        'let',
                        [[mp, ptr, ['i64->ptr', msg0]]],
                        [store, i64, mp, 16, 24],
                        [store, i64, mp, 24, vw],
                        [store, i64, mp, 32, 0],
                        [store, i64, mp, 40, 0],
                        [ret, msg0, 0]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [vobj, i64, ['-', vw, vtg]],
                    [vhdr, i64, [load, i64, ['i64->ptr', vobj], 0]],
                    [vsub, i64, ['and', vhdr, 248]],
                    [vtotb, i64, [shr, vhdr, 8]]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', vhdr, 1799], 0],
                        ['u>=', vtotb, 16],
                        ['u<=', vtotb, 4048],
                        [
                            'or',
                            ['==', vsub, 16],
                            ['==', vsub, 72],
                            ['==', vsub, 216],
                            ['==', vsub, 48],
                            ['==', vsub, 56],
                            ['==', vsub, 88],
                            ['==', vsub, 136],
                            ['==', vsub, 184],
                            ['==', vsub, 248]
                        ]
                    ],
                    [
                        'let',
                        [[msg1, i64, [call, "rt_w2p_xf_small_msg", poa, allow_small, ['+', 24, vtotb]]]],
                        ['if', ['==', msg1, 0], [ret, 0, 2]],
                        [
                            'let',
                            [[mp, ptr, ['i64->ptr', msg1]]],
                            [memcpy, ['i64->ptr', ['+', msg1, 48]], ['i64->ptr', vobj], vtotb],
                            [store, i64, mp, 16, ['+', 24, vtotb]],
                            [store, i64, mp, 24, ['or', vtg, -9223372036854775808]],
                            [store, i64, mp, 32, vtotb],
                            [store, i64, mp, 40, 0],
                            [ret, msg1, 0]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['and', vhdr, 1799], 0],
                        ['u>', vtotb, 4048],
                        ['u<', vtotb, 1048576],
                        [
                            'or',
                            ['==', vsub, 16],
                            ['==', vsub, 56],
                            ['==', vsub, 88],
                            ['==', vsub, 136],
                            ['==', vsub, 184],
                            ['==', vsub, 248]
                        ]
                    ],
                    [tailcall, "rt_w2p_xf_pack_medium", vobj, vtg, vtotb, poa]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', vtg, 5],
                        ['==', vsub, 104],
                        ['==', ['and', vhdr, 1799], 0],
                        ['u>=', vtotb, 16],
                        ['u<=', vtotb, 4048]
                    ],
                    [
                        'let*',
                        [[vlen, i64, [load, i64, ['i64->ptr', vobj], 8]], [fe, i64, ['+', 16, [shl, vlen, 3]]]],
                        [
                            'if',
                            ['u<=', fe, vtotb],
                            [
                                'let',
                                [[f, i64, 16], [all_imm, i64, 1]],
                                [
                                    while,
                                    ['u<', f, fe],
                                    [
                                        'let',
                                        [[el, i64, [load, i64, ['i64->ptr', vobj], f]]],
                                        [
                                            'if',
                                            ['not', ['or', ['==', ['and', el, 7], 0], ['and', ['>=', el, 0], ['==', ['and', el, 3], 3]]]],
                                            [progn, ['set!', all_imm, 0], [break]]
                                        ]
                                    ],
                                    ['set!', f, ['+', f, 8]]
                                ],
                                [
                                    'if',
                                    ['!=', all_imm, 0],
                                    [
                                        'let',
                                        [[msg2, i64, [call, "rt_w2p_xf_small_msg", poa, allow_small, ['+', 24, vtotb]]]],
                                        ['if', ['==', msg2, 0], [ret, 0, 2]],
                                        [
                                            'let',
                                            [[mp, ptr, ['i64->ptr', msg2]]],
                                            [memcpy, ['i64->ptr', ['+', msg2, 48]], ['i64->ptr', vobj], vtotb],
                                            [store, i64, mp, 16, ['+', 24, vtotb]],
                                            [store, i64, mp, 24, ['or', vtg, -9223372036854775808]],
                                            [store, i64, mp, 32, vtotb],
                                            [store, i64, mp, 40, 0],
                                            [ret, msg2, 0]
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

%% Piece 2 of rt_w2p_xfer_pack_opt: full deep-copy transfer buffer pack loop.
% local
xa_air_rt_w2p_xfer_pack_opt_piece_2() ->
    [
        [
            'let*',
            [
                [st, i64, ['ptr->i64', [alloca, 120]]],
                [sbuf, i64, ['ptr->i64', [alloca, 4096]]],
                [sht0, i64, ['ptr->i64', [alloca, 512]]],
                [sht1, i64, ['ptr->i64', [alloca, 8192]]],
                [sref, i64, ['ptr->i64', [alloca, 256]]],
                [stp, ptr, ['i64->ptr', st]],
                [root, i64, 0],
                [scan, i64, 0]
            ],
            [store, i64, stp, 0, sbuf],
            [store, i64, stp, 8, 4096],
            [store, i64, stp, 16, 0],
            [store, i64, stp, 24, sht0],
            [store, i64, stp, 32, 32],
            [store, i64, stp, 40, 0],
            [store, i64, stp, 48, 0],
            [store, i64, stp, 56, 0],
            [store, i64, stp, 64, 0],
            [store, i64, stp, 72, sref],
            [store, i64, stp, 80, 32],
            [store, i64, stp, 88, 0],
            [store, i64, stp, 96, 0],
            [store, i64, stp, 104, sht1],
            [store, i64, stp, 112, 0],
            ['call-void', "rt_w2p_zero_qwords", sht0, 256],
            ['set!', root, [call, "rt_w2p_xf_val", st, ['val->i64', v]]],
            [
                while,
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', st], 48], 0],
                    ['u<', scan, [load, i64, ['i64->ptr', st], 16]]
                ],
                [
                    'let-mv',
                    [[next_scan, i64], [field, i64]],
                    [call, "rt_w2p_xf_pack_loop", st, scan],
                    ['set!', scan, next_scan],
                    [
                        'if',
                        ['!=', field, 0],
                        [
                            'let*',
                            [
                                [obj_p, i64, ['+', ['+', [load, i64, ['i64->ptr', st], 0], 48], scan]],
                                [totb, i64, [shr, [load, i64, ['i64->ptr', obj_p], 0], 8]]
                            ],
                            [
                                'let-mv',
                                [[fs, i64], [fe, i64]],
                                [call, "rt_w2p_xf_fields", obj_p],
                                [
                                    'let',
                                    [[f, i64, field]],
                                    [
                                        while,
                                        ['and', ['==', [load, i64, ['i64->ptr', st], 48], 0], ['u<', f, fe]],
                                        [
                                            'let*',
                                            [
                                                [fa, i64, ['+', ['+', ['+', [load, i64, ['i64->ptr', st], 0], 48], scan], f]],
                                                [fw, i64, [load, i64, ['i64->ptr', fa], 0]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['>', fw, 0], ['!=', ['and', fw, 7], 0], ['!=', ['and', fw, 3], 3]],
                                                [
                                                    'let',
                                                    [[nw, i64, [call, "rt_w2p_xf_val", st, fw]]],
                                                    [
                                                        store,
                                                        i64,
                                                        ['i64->ptr', ['+', ['+', ['+', [load, i64, ['i64->ptr', st], 0], 48], scan], f]],
                                                        0,
                                                        nw
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['set!', f, ['+', f, 8]]
                                    ]
                                ]
                            ],
                            ['set!', scan, ['+', scan, totb]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', st], 48], 0],
                    ['or', ['!=', [load, i64, ['i64->ptr', st], 56], 0], ['!=', [load, i64, ['i64->ptr', st], 112], 0]]
                ],
                [call, "rt_w2p_xf_reserve", st, [shl, [load, i64, ['i64->ptr', st], 88], 3]]
            ],
            [
                'let*',
                [
                    [status, i64, [load, i64, ['i64->ptr', st], 48]],
                    [used, i64, [load, i64, ['i64->ptr', st], 16]],
                    [nref, i64, [load, i64, ['i64->ptr', st], 88]],
                    [plen, i64, ['+', ['+', 24, used], [shl, nref, 3]]],
                    [need, i64, ['and', ['+', plen, 4119], -4096]],
                    [
                        msg,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['==', status, 0],
                                ['==', nref, 0],
                                ['!=', allow_small, 0],
                                ['or', ['==', [load, i64, ['i64->ptr', st], 56], 0], ['u<=', plen, 262144]]
                            ],
                            [call, "rt_w2p_poa_alloc", [call, "rt_w2p_poa_state"], ['+', 24, plen]],
                            0
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', msg, 0],
                    [
                        memcpy,
                        ['i64->ptr', ['+', msg, 48]],
                        ['i64->ptr', ['+', [load, i64, ['i64->ptr', st], 0], 48]],
                        used
                    ],
                    [
                        'if',
                        ['and', ['==', status, 0], ['!=', [load, i64, ['i64->ptr', st], 56], 0]],
                        [
                            'let',
                            [[cap, i64, [load, i64, ['i64->ptr', st], 8]]],
                            ['set!', msg, [load, i64, ['i64->ptr', st], 0]],
                            [store, i64, ['i64->ptr', st], 56, 0],
                            [
                                'let',
                                [[keep, i64, ['if', ['==', ['arch-id'], 1], ['and', ['+', need, 16383], -16384], need]]],
                                [
                                    'if',
                                    ['and', ['<', [call, "rt_w2p_xf_blk_cls", cap], 0], ['>=', ['-', cap, keep], 65536]],
                                    [progn, ['sys-void', munmap, ['+', msg, keep], ['-', cap, keep]], ['set!', cap, keep]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', msg], 0, 0],
                            [store, i64, ['i64->ptr', msg], 8, cap]
                        ],
                        [
                            'if',
                            ['==', status, 0],
                            [
                                progn,
                                [
                                    'set!',
                                    msg,
                                    [
                                        'if',
                                        ['and', ['!=', allow_small, 0], ['u<=', plen, 232]],
                                        [call, "rt_w2p_smsg_alloc"],
                                        [call, "rt_w2p_msg_alloc", plen]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', msg, 0],
                                    ['set!', status, 2],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['>', need, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                                            [progn, [store, i64, ['i64->ptr', msg], 0, 0], [store, i64, ['i64->ptr', msg], 8, need]]
                                        ],
                                        [
                                            memcpy,
                                            ['i64->ptr', ['+', msg, 48]],
                                            ['i64->ptr', ['+', [load, i64, ['i64->ptr', st], 0], 48]],
                                            used
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', status, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', msg], 16, ['if', ['>', nref, 0], ['or', plen, 288230376151711744], plen]],
                        [store, i64, ['i64->ptr', msg], 24, root],
                        [store, i64, ['i64->ptr', msg], 32, used],
                        [store, i64, ['i64->ptr', msg], 40, nref],
                        [
                            'if',
                            ['>', nref, 0],
                            [
                                memcpy,
                                ['i64->ptr', ['+', ['+', msg, 48], used]],
                                ['i64->ptr', [load, i64, ['i64->ptr', st], 72]],
                                [shl, nref, 3]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w2p_xf_release_refs", [load, i64, ['i64->ptr', st], 72], nref]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', st], 56], 0],
                    [
                        'call-void',
                        "rt_w2p_xf_blk_release",
                        [load, i64, ['i64->ptr', st], 0],
                        [load, i64, ['i64->ptr', st], 8]
                    ]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', st], 64], 0],
                    [
                        'call-void',
                        "rt_w2p_xf_blk_release",
                        [load, i64, ['i64->ptr', st], 24],
                        [shl, [load, i64, ['i64->ptr', st], 32], 4]
                    ]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', st], 96], 0],
                    ['sys-void', munmap, [load, i64, ['i64->ptr', st], 72], [shl, [load, i64, ['i64->ptr', st], 80], 3]]
                ],
                [ret, msg, status]
            ]
        ]
    ].

%% Rebuilds rt_w2p_xfer_pack_opt from two quoted pieces under the function size cap.
% local
xa_air_rt_w2p_xfer_pack_opt_form() ->
    xa_air_rt_w2p_concat([xa_air_rt_w2p_xfer_pack_opt_piece_1(), xa_air_rt_w2p_xfer_pack_opt_piece_2()]).

%% Transfer wrapper, errors and the regular in-heap relocation scan.
% local
xa_air_rt_w2p_xfer_part_06() ->
    [
        [
            routine,
            "rt_w2p_xfer_pack",
            [[v, val]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [tailcall, "rt_w2p_xfer_pack_opt", v, 0]
        ],
        [
            routine,
            "rt_w2p_xfer_fail_msg",
            [[status, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', status, 4], [ret, [data, "rt_d_w2p_eb_escape"]]],
            ['if', ['==', status, 3], [ret, [data, "rt_d_w2p_msg_xfer_big"]]],
            ['if', ['==', status, 1], [ret, [data, "rt_d_w2p_msg_xfer_cell"]]],
            [ret, [data, "rt_d_w2p_msg_xfer_bad"]]
        ],
        [
            routine,
            "rt_w2p_xfer_raise",
            [[status, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['if', ['==', status, 2], ['call-void', "rt_gc_oom"]],
            ['let', [[m, val, [call, "rt_w2p_xfer_fail_msg", status]]], [tailcall, "rt_fatal_str", m]]
        ],
        [
            routine,
            "rt_w2p_xf_reloc_range",
            [[dst, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [p, i64, dst],
                    ['end', i64, ['+', dst, n]],
                    [bias, i64, ['xor', dst, -9223372036854775808]],
                    [has_fut, i64, 0]
                ],
                [
                    while,
                    ['u<', p, 'end'],
                    [
                        'let*',
                        [
                            [pp, ptr, ['i64->ptr', p]],
                            [hdr, i64, [load, i64, pp, 0]],
                            [sub, i64, ['and', hdr, 248]],
                            [totb, i64, [shr, hdr, 8]]
                        ],
                        [
                            'if',
                            ['==', sub, 8],
                            [
                                'let',
                                [[w0, i64, [load, i64, pp, 8]], [w1, i64, [load, i64, pp, 16]]],
                                ['if', ['and', ['<', w0, 0], ['!=', ['and', w0, 7], 0]], [store, i64, pp, 8, ['+', w0, bias]]],
                                ['if', ['and', ['<', w1, 0], ['!=', ['and', w1, 7], 0]], [store, i64, pp, 16, ['+', w1, bias]]]
                            ],
                            [
                                'if',
                                ['!=', sub, 16],
                                [
                                    'if',
                                    ['==', sub, 104],
                                    [
                                        'let*',
                                        [
                                            [fe0, i64, ['+', 16, [shl, [load, i64, pp, 8], 3]]],
                                            [fe, i64, ['if', ['u>', fe0, totb], totb, fe0]],
                                            [f, i64, 16]
                                        ],
                                        [
                                            while,
                                            ['u<', f, fe],
                                            [
                                                'let',
                                                [[w, i64, [load, i64, pp, f]]],
                                                ['if', ['and', ['<', w, 0], ['!=', ['and', w, 7], 0]], [store, i64, pp, f, ['+', w, bias]]]
                                            ],
                                            ['set!', f, ['+', f, 8]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', sub, 232],
                                        [
                                            'let',
                                            [[f, i64, 16]],
                                            [
                                                while,
                                                ['u<', f, totb],
                                                [
                                                    'let',
                                                    [[w, i64, [load, i64, pp, f]]],
                                                    ['if', ['and', ['<', w, 0], ['!=', ['and', w, 7], 0]], [store, i64, pp, f, ['+', w, bias]]]
                                                ],
                                                ['set!', f, ['+', f, 8]]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', sub, 168],
                                            [
                                                'let',
                                                [[w, i64, [load, i64, pp, 16]]],
                                                ['if', ['and', ['<', w, 0], ['!=', ['and', w, 7], 0]], [store, i64, pp, 16, ['+', w, bias]]]
                                            ],
                                            [
                                                'if',
                                                ['==', sub, 32],
                                                [
                                                    'let',
                                                    [[f, i64, 32]],
                                                    [
                                                        while,
                                                        ['u<', f, totb],
                                                        [
                                                            'let',
                                                            [[w, i64, [load, i64, pp, f]]],
                                                            ['if', ['and', ['<', w, 0], ['!=', ['and', w, 7], 0]], [store, i64, pp, f, ['+', w, bias]]]
                                                        ],
                                                        ['set!', f, ['+', f, 8]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', sub, 24],
                                                        ['==', sub, 40],
                                                        ['==', sub, 64],
                                                        ['==', sub, 120],
                                                        ['==', sub, 152],
                                                        ['==', sub, 176],
                                                        ['==', sub, 200]
                                                    ],
                                                    [
                                                        progn,
                                                        [
                                                            'let',
                                                            [[w, i64, [load, i64, pp, 8]]],
                                                            ['if', ['and', ['<', w, 0], ['!=', ['and', w, 7], 0]], [store, i64, pp, 8, ['+', w, bias]]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['==', sub, 176],
                                                            [
                                                                'let',
                                                                [[pend, i64, [load, i64, pp, 16]]],
                                                                ['if', ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]], ['set!', has_fut, 1]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', p, ['+', p, totb]]
                    ]
                ],
                [ret, has_fut]
            ]
        ]
    ].

%% Unpack moving objects and retain shared leaves (or copy them into a capped heap).
% local
xa_air_rt_w2p_xfer_unpack_routines() ->
    [
        [
            routine,
            "rt_w2p_xf_leaf_sum",
            [[refs, i64], [nref, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sum, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, nref],
                    [
                        'let',
                        [[r, i64, [loadx, i64, ['i64->ptr', refs], i, 8, 0]]],
                        [
                            'if',
                            ['==', ['and', r, 7], 3],
                            ['set!', sum, ['+', sum, [shr, [load, i64, ['i64->ptr', ['and', r, -8]], 16], 8]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, sum]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_leaf_rebase",
            [[w, i64], [refs, i64], [nref, i64], [start, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', w, 7]]],
                ['if', ['or', ['<=', w, 0], ['not', ['or', ['==', tg, 2], ['==', tg, 5]]]], [ret, w]],
                [
                    'let',
                    [[obj, i64, ['-', w, tg]]],
                    ['if', ['==', ['and', [load, i64, ['i64->ptr', obj], 0], 4], 0], [ret, w]],
                    [
                        'let',
                        [[i, i64, 0], [p, i64, start]],
                        [
                            while,
                            ['<', i, nref],
                            [
                                'let',
                                [[r, i64, [loadx, i64, ['i64->ptr', refs], i, 8, 0]]],
                                [
                                    'if',
                                    ['==', ['and', r, 7], 3],
                                    [
                                        'let',
                                        [[m, i64, ['-', r, 3]]],
                                        ['if', ['==', ['+', m, 16], obj], [ret, ['or', p, tg]]],
                                        ['set!', p, ['+', p, [shr, [load, i64, ['i64->ptr', m], 16], 8]]]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ]
                ],
                [ret, w]
            ]
        ],
        [
            routine,
            "rt_w2p_xf_leaf_copy",
            [[dst, i64], [n, i64], [refs, i64], [nref, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [['end', i64, ['+', dst, n]], [p, i64, 'end'], [i, i64, 0]],
                [
                    while,
                    ['<', i, nref],
                    [
                        'let',
                        [[r, i64, [loadx, i64, ['i64->ptr', refs], i, 8, 0]]],
                        [
                            'if',
                            ['==', ['and', r, 7], 3],
                            [
                                'let*',
                                [
                                    [obj, i64, ['+', ['-', r, 3], 16]],
                                    [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                                    [sz, i64, [shr, hdr, 8]]
                                ],
                                [memcpy, ['i64->ptr', p], ['i64->ptr', obj], sz],
                                [store, i64, ['i64->ptr', p], 0, ['and', hdr, -5]],
                                ['set!', p, ['+', p, sz]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['set!', p, dst],
                [
                    while,
                    ['u<', p, 'end'],
                    [
                        'let-mv',
                        [[fs, i64], [fe, i64]],
                        [call, "rt_w2p_xf_fields", p],
                        [
                            while,
                            ['u<', fs, fe],
                            [
                                'let*',
                                [[slot, i64, ['+', p, fs]], [w, i64, [load, i64, ['i64->ptr', slot], 0]]],
                                [store, i64, ['i64->ptr', slot], 0, [call, "rt_w2p_xf_leaf_rebase", w, refs, nref, 'end']]
                            ],
                            ['set!', fs, ['+', fs, 8]]
                        ]
                    ],
                    ['set!', p, ['+', p, [shr, [load, i64, ['i64->ptr', p], 0], 8]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xfer_unpack",
            [[msg, i64]],
            '->',
            [val],
            ['if', ['==', msg, 0], [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]],
            [
                'let*',
                [[mp, ptr, ['i64->ptr', msg]], [nref, i64, [load, i64, mp, 40]]],
                ['if', ['!=', nref, 0], [tailcall, "rt_w2p_xfer_unpack_refs", msg]],
                [
                    'let',
                    [[root, i64, [load, i64, mp, 24]], [n, i64, [load, i64, mp, 32]]],
                    ['if', ['==', n, 0], [ret, ['i64->val', root]]],
                    [
                        'let',
                        [[dst, i64, [call, "rt_alloc", n]]],
                        [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', msg, 48]], n],
                        [call, "rt_w2p_xf_reloc_range", dst, n],
                        [
                            'if',
                            ['and', ['<', root, 0], ['!=', ['and', root, 7], 0]],
                            [ret, ['i64->val', ['+', root, ['xor', dst, -9223372036854775808]]]]
                        ],
                        [ret, ['i64->val', root]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_xfer_unpack_refs",
            [[msg, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [mp, ptr, ['i64->ptr', msg]],
                    [root, i64, [load, i64, mp, 24]],
                    [n, i64, [load, i64, mp, 32]],
                    [nref, i64, [load, i64, mp, 40]],
                    [refs, i64, ['+', ['+', msg, 48], n]],
                    [sb, i64, ['tc-load', sandbox]],
                    [capped, b1, ['or', ['==', sb, 1], ['==', sb, 2]]],
                    [extra, i64, ['if', ['and', capped, ['>', nref, 0]], [call, "rt_w2p_xf_leaf_sum", refs, nref], 0]],
                    [i, i64, 0]
                ],
                ['if', ['and', ['>', nref, 0], ['not', capped]], ['call-void', "rt_w2p_hold_gc_pressure"]],
                [
                    'let*',
                    [[total, i64, ['+', n, extra]], [dst, i64, ['if', ['==', total, 0], 0, [call, "rt_alloc", total]]]],
                    ['if', ['>', n, 0], [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', msg, 48]], n]],
                    [
                        'if',
                        ['>', extra, 0],
                        [
                            progn,
                            ['call-void', "rt_w2p_xf_leaf_copy", dst, n, refs, nref],
                            ['set!', root, [call, "rt_w2p_xf_leaf_rebase", root, refs, nref, ['+', dst, n]]]
                        ]
                    ],
                    [
                        while,
                        ['<', i, nref],
                        [
                            'let*',
                            [[e, i64, [loadx, i64, ['i64->ptr', refs], i, 8, 0]], [k, i64, ['and', e, 7]]],
                            [
                                'if',
                                ['or', ['==', k, 1], ['and', ['==', k, 3], ['not', capped]]],
                                ['if', ['==', [call, "rt_w2p_sbin_register", ['-', e, k]], 0], ['call-void', "rt_gc_oom"]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['==', n, 0], [ret, ['i64->val', root]]],
                    [
                        'if',
                        ['!=', [call, "rt_w2p_xf_reloc_range", dst, n], 0],
                        [
                            'let',
                            [[p, i64, dst], ['end', i64, ['+', dst, n]]],
                            [
                                while,
                                ['u<', p, 'end'],
                                [
                                    'let',
                                    [[hdr, i64, [load, i64, ['i64->ptr', p], 0]]],
                                    [
                                        'if',
                                        ['==', ['and', hdr, 248], 176],
                                        [
                                            'let',
                                            [[pend, i64, [load, i64, ['i64->ptr', p], 16]]],
                                            [
                                                'if',
                                                ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                                [
                                                    'if',
                                                    ['==', [call, "rt_w1s_fut_weak_reg", p, pend, 0], 0],
                                                    ['call-void', "rt_gc_oom"],
                                                    [xadd, i64, ['i64->ptr', ['+', pend, 56]], 0, 1]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', p, ['+', p, [shr, hdr, 8]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['<', root, 0], ['!=', ['and', root, 7], 0]],
                        [ret, ['i64->val', ['+', root, ['xor', dst, -9223372036854775808]]]]
                    ],
                    [ret, ['i64->val', root]]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Parallel 5-class transfer block cache and cross-thread pack/unpack routines.
xa_air_rt_w2p_xfer_routines() ->
    xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_xfer_part_01(),
            xa_air_rt_w2p_xfer_part_02(),
            xa_air_rt_w2p_xfer_part_03(),
            xa_air_rt_w2p_xfer_fast_value(),
            xa_air_rt_w2p_xfer_part_04(),
            xa_air_rt_w2p_xfer_poa_routines(),
            xa_air_rt_w2p_xfer_part_05(),
            [xa_air_rt_w2p_xfer_pack_opt_form()],
            xa_air_rt_w2p_xfer_part_06(),
            xa_air_rt_w2p_xfer_unpack_routines()
        ]
    ).

%% Part 1 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_env_get .. rt_w2p_ct_eq (7 routines).
% local
xa_air_rt_w2p_tcp_part_01() ->
    [
        [
            routine,
            "rt_w2p_env_get",
            [[key_ptr, i64], [key_len, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[ep, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]],
                ['if', ['==', ep, 0], [ret, 0, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[ent, i64, [load, i64, ['i64->ptr', ep], 0]]],
                        ['if', ['==', ent, 0], [ret, 0, 0]],
                        [
                            'let',
                            [[match, i64, 1], [i, i64, 0]],
                            [
                                while,
                                ['<', i, key_len],
                                [
                                    'let',
                                    [
                                        [ce, i64, [zext, i64, [load, i8, ['i64->ptr', ent], i]]],
                                        [ck, i64, [zext, i64, [load, i8, ['i64->ptr', key_ptr], i]]]
                                    ],
                                    ['if', ['or', ['==', ce, 0], ['!=', ce, ck]], [progn, ['set!', match, 0], [break]]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [
                                'if',
                                ['!=', match, 0],
                                [
                                    'let',
                                    [[vptr, i64, ['+', ent, key_len]], [vlen, i64, 0]],
                                    [
                                        while,
                                        ['!=', [zext, i64, [load, i8, ['i64->ptr', vptr], vlen]], 0],
                                        ['set!', vlen, ['+', vlen, 1]]
                                    ],
                                    [ret, vptr, vlen]
                                ]
                            ]
                        ]
                    ],
                    ['set!', ep, ['+', ep, 8]]
                ],
                [ret, 0, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_cookie_get",
            nil,
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let-mv',
                [[vp, i64], [vl, i64]],
                [call, "rt_w2p_env_get", ['val->i64', [data, "rt_d_w2p_env_cookie"]], 18],
                ['if', ['or', ['==', vp, 0], ['<', vl, 16], ['>', vl, 256]], [ret, 0, 0]],
                [ret, vp, vl]
            ]
        ],
        [
            routine,
            "rt_w2p_parse_ipv4",
            [[s_ptr, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', slen, 9],
                [
                    'let',
                    [[lc, i64, ['val->i64', [data, "rt_d_w2p_localhost"]]], [eq_p, i64, 1], [k, i64, 0]],
                    [
                        while,
                        ['<', k, 9],
                        [
                            'if',
                            [
                                '!=',
                                [zext, i64, [load, i8, ['i64->ptr', s_ptr], k]],
                                [zext, i64, [load, i8, ['i64->ptr', lc], k]]
                            ],
                            [progn, ['set!', eq_p, 0], [break]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['!=', eq_p, 0], [ret, 16777343]]
                ]
            ],
            [
                'let',
                [[out, i64, 0], [shift, i64, 0], [pos, i64, 0], [oct, i64, 0]],
                [
                    while,
                    ['<', oct, 4],
                    ['if', ['>=', pos, slen], [ret, -1]],
                    [
                        'let',
                        [[d0, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 48]]],
                        ['if', ['or', ['<', d0, 0], ['>', d0, 9]], [ret, -1]],
                        [
                            'let',
                            [[val_o, i64, d0]],
                            ['set!', pos, ['+', pos, 1]],
                            [
                                while,
                                ['<', pos, slen],
                                [
                                    'let',
                                    [[d, i64, ['-', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 48]]],
                                    ['if', ['or', ['<', d, 0], ['>', d, 9]], [break]],
                                    ['set!', val_o, ['+', ['*', val_o, 10], d]],
                                    ['if', ['>', val_o, 255], [ret, -1]],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ],
                            ['set!', out, ['or', out, [shl, val_o, shift]]],
                            ['set!', shift, ['+', shift, 8]],
                            ['set!', oct, ['+', oct, 1]],
                            [
                                'if',
                                ['<', oct, 4],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['or', ['>=', pos, slen], ['!=', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 46]],
                                        [ret, -1]
                                    ],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['!=', pos, slen], [ret, -1]],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w2p_bind_addr",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[vp, i64], [vl, i64]],
                [call, "rt_w2p_env_get", ['val->i64', [data, "rt_d_w2p_env_bind"]], 16],
                ['if', ['or', ['==', vp, 0], ['==', vl, 0]], [ret, 16777343]],
                [
                    'let',
                    [[ip, i64, [call, "rt_w2p_parse_ipv4", vp, vl]]],
                    ['if', ['<', ip, 0], ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_bind"]]],
                    [ret, ip]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_hmac_sha256_raw",
            [[k_ptr, i64], [k_len, i64], [m_ptr, i64], [m_len, i64], [out32, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_hmac_sha256_raw", k_ptr, k_len, m_ptr, m_len, out32]
        ],
        [
            routine,
            "rt_w2p_mac",
            [[lbl8_ptr, i64], [n1_ptr, i64], [n2_ptr, i64], [out32, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[ck_p, i64], [ck_l, i64]],
                [call, "rt_w2p_cookie_get"],
                ['if', ['==', ck_p, 0], [ret, 0]],
                [
                    'let',
                    [[buf, ptr, [alloca, 72]]],
                    [memcpy, buf, ['i64->ptr', lbl8_ptr], 8],
                    [memcpy, ['ptr+', buf, 8], ['i64->ptr', n1_ptr], 32],
                    [memcpy, ['ptr+', buf, 40], ['i64->ptr', n2_ptr], 32],
                    ['call-void', "rt_w2p_hmac_sha256_raw", ck_p, ck_l, ['ptr->i64', buf], 72, out32],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_ct_eq",
            [[a, i64], [b, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[acc, i64, 0], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'set!',
                        acc,
                        [
                            'or',
                            acc,
                            ['xor', [zext, i64, [load, i8, ['i64->ptr', a], i]], [zext, i64, [load, i8, ['i64->ptr', b], i]]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, ['if', ['==', acc, 0], 1, 0]]
            ]
        ]
    ].

%% Part 2 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_hs_reg .. rt_w2p_cpend_claim (3 routines).
% local
xa_air_rt_w2p_tcp_part_02() ->
    [
        [
            routine,
            "rt_w2p_hs_reg",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[slots, i64, ['sym-addr', "rt_hs_slots"]], [v, i64, ['+', fd, 1]], [e_bit, i64, [shl, 1, 40]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', ['+', slots, [shl, i, 3]]]]],
                                [
                                    'if',
                                    ['==', ['load-acq', i64, sp, 0], 0],
                                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, sp, 0, 0, v], ['if', ok, [ret, 1]]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [start, i64, ['and', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_hs_next"]], 0, 1], 31]],
                            [d, i64, 0],
                            [ev_done, i64, 0]
                        ],
                        [
                            while,
                            ['<', d, 32],
                            [
                                'let*',
                                [
                                    [idx, i64, ['and', ['+', start, d], 31]],
                                    [sp, ptr, ['i64->ptr', ['+', slots, [shl, idx, 3]]]],
                                    [cur, i64, ['load-acq', i64, sp, 0]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', cur, 0], ['u<', cur, e_bit]],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, sp, 0, cur, ['or', cur, e_bit]],
                                        [
                                            'if',
                                            ok,
                                            [
                                                progn,
                                                ['sys-void', shutdown, ['-', cur, 1], 2],
                                                ['store-rel', i64, sp, 0, ['or', cur, [shl, 1, 41]]],
                                                [
                                                    'let',
                                                    [[wt, i64, 0]],
                                                    [
                                                        while,
                                                        ['and', ['<', wt, 100000], ['!=', ['load-acq', i64, sp, 0], 0]],
                                                        ['sys-void', sched_yield],
                                                        ['set!', wt, ['+', wt, 1]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['==', ['load-acq', i64, sp, 0], 0],
                                                    ['let-mv', [[o2, i64], [ok2, b1]], [cas, i64, sp, 0, 0, v], ['if', ok2, [ret, 1]]]
                                                ],
                                                ['set!', ev_done, 1],
                                                [break]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', d, ['+', d, 1]]
                        ],
                        ['if', ['==', ev_done, 0], [ret, 0]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_hs_rel",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [slots, i64, ['sym-addr', "rt_hs_slots"]],
                    [v, i64, ['+', fd, 1]],
                    [e_bit, i64, [shl, 1, 40]],
                    [d_bit, i64, [shl, 1, 41]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, 32],
                    [
                        'let*',
                        [[sp, ptr, ['i64->ptr', ['+', slots, [shl, i, 3]]]], [cur, i64, ['load-acq', i64, sp, 0]]],
                        [
                            'if',
                            ['or', ['==', cur, v], ['==', cur, ['or', v, e_bit]], ['==', cur, ['or', v, d_bit]]],
                            [
                                while,
                                ['==', 1, 1],
                                ['set!', cur, ['load-acq', i64, sp, 0]],
                                [
                                    'if',
                                    ['==', cur, v],
                                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, sp, 0, v, 0], ['if', ok, [ret, 1]]]
                                ],
                                ['if', ['!=', ['and', cur, e_bit], 0], [progn, ['sys-void', sched_yield], [continue]]],
                                ['if', ['!=', ['and', cur, d_bit], 0], [progn, ['store-rel', i64, sp, 0, 0], [ret, 0]]],
                                [ret, 0]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_cpend_claim",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tbl, i64, ['sym-addr', "rt_conn_pend"]],
                    [s0, i64, ['and', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_cpend_next"]], 0, 1], 255]],
                    [idx, i64, ['if', ['==', s0, 0], 1, s0]],
                    [d, i64, 0]
                ],
                [
                    while,
                    ['<', d, 255],
                    [
                        'let*',
                        [[sp, ptr, ['i64->ptr', ['+', tbl, [shl, idx, 3]]]], [cur, i64, ['load-acq', i64, sp, 0]]],
                        [
                            'if',
                            ['==', ['and', [shr, cur, 62], 1], 0],
                            [
                                'let*',
                                [[ng, i64, ['and', ['+', [shr, cur, 48], 1], 8191]], [nv, i64, ['or', [shl, ng, 48], [shl, 1, 62]]]],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, sp, 0, cur, nv],
                                    ['if', ok, [ret, ['or', [shl, ng, 8], idx]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', idx, ['+', idx, 1]],
                    ['if', ['>=', idx, 256], ['set!', idx, 1]],
                    ['set!', d, ['+', d, 1]]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 3 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_read_exact .. rt_w2p_tcp_lock_until (3 routines).
% local
xa_air_rt_w2p_tcp_part_03() ->
    [
        [
            routine,
            "rt_w2p_read_exact",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [off, i64, 0],
                    [pfd, ptr, [alloca, 8]],
                    [ts, ptr, [alloca, 16]],
                    [apfd, i64, ['ptr->i64', [alloca, 8]]],
                    [ats, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [
                    while,
                    ['<', off, n],
                    [
                        impl,
                        [static, [progn]],
                        [
                            linux,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0], [ret, 0]],
                            [store, i32, pfd, 0, [trunc, i32, fd]],
                            [store, i16, pfd, 4, [trunc, i16, 1]],
                            [store, i16, pfd, 6, [trunc, i16, 0]],
                            [store, i64, ts, 0, 0],
                            [store, i64, ts, 8, 100000000],
                            [
                                'let',
                                [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                                ['if', ['or', ['==', prc, 0], ['==', prc, -4]], [continue]]
                            ]
                        ],
                        [
                            android,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0], [ret, 0]],
                            [store, i32, pfd, 0, [trunc, i32, fd]],
                            [store, i16, pfd, 4, [trunc, i16, 1]],
                            [store, i16, pfd, 6, [trunc, i16, 0]],
                            [store, i64, ts, 0, 0],
                            [store, i64, ts, 8, 100000000],
                            [
                                'let',
                                [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                                ['if', ['or', ['==', prc, 0], ['==', prc, -4]], [continue]]
                            ]
                        ],
                        [
                            apple,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0], [ret, 0]],
                            [store, i32, ['i64->ptr', apfd], 0, [trunc, i32, fd]],
                            [store, i16, ['i64->ptr', apfd], 4, [trunc, i16, 1]],
                            [store, i16, ['i64->ptr', apfd], 6, [trunc, i16, 0]],
                            [store, i64, ['i64->ptr', ats], 0, 0],
                            [store, i64, ['i64->ptr', ats], 8, 100000000],
                            [
                                'let',
                                [[prc, i64, [sys, ppoll, apfd, 1, ats, 0, 8]]],
                                ['if', ['or', ['==', prc, 0], ['==', prc, -4]], [continue]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[rc, i64, [sys, read, fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['<=', rc, 0], [ret, 0]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w2p_tcp_write_until",
            [[fd, i64], [buf, i64], [cnt, i64], [dl_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[off, i64, 0], [pfd, ptr, [alloca, 8]], [ts, ptr, [alloca, 16]]],
                [
                    while,
                    ['<', off, cnt],
                    [
                        'let',
                        [[rc, i64, [sys, sendto, fd, ['+', buf, off], ['-', cnt, off], 16448, 0, 0]]],
                        ['if', ['>', rc, 0], [progn, ['set!', off, ['+', off, rc]], [continue]]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['!=', rc, -11], [ret, -1]],
                        [
                            'let',
                            [[now, i64, [call, "rt_w1s_now_ns"]]],
                            ['if', ['or', ['<', now, 0], ['>=', now, dl_ns]], [ret, -1]],
                            [
                                'let',
                                [['rem', i64, ['-', dl_ns, now]]],
                                [store, i64, ts, 0, [udiv, 'rem', 1000000000]],
                                [store, i64, ts, 8, [urem, 'rem', 1000000000]],
                                [store, i32, pfd, 0, [trunc, i32, fd]],
                                [store, i16, pfd, 4, [trunc, i16, 4]],
                                [store, i16, pfd, 6, [trunc, i16, 0]],
                                [
                                    'let',
                                    [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                                    ['if', ['==', prc, -4], [continue]],
                                    ['if', ['<=', prc, 0], [ret, -1]],
                                    [
                                        'let',
                                        [[rev, i64, ['and', [zext, i64, [load, i16, pfd, 6]], 65535]]],
                                        ['if', ['!=', ['and', rev, 56], 0], [ret, -1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_tcp_lock_until",
            [[lock_ptr, i64], [dl_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lp, ptr, ['i64->ptr', lock_ptr]], [ts, ptr, [alloca, 16]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['==', ['load-acq', i64, lp, 0], 0],
                        ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [ret, 0]]]
                    ],
                    [
                        'let',
                        [[now, i64, [call, "rt_w1s_now_ns"]]],
                        ['if', ['or', ['<', now, 0], ['>=', now, dl_ns]], [ret, -1]],
                        [store, i64, ts, 0, 0],
                        [store, i64, ts, 8, 100000],
                        ['sys-void', nanosleep, ['ptr->i64', ts], 0]
                    ]
                ],
                [ret, -1]
            ]
        ]
    ].

%% Part 4 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_nsec_server_hs .. rt_w2p_peer_lookup (3 routines).
% local
xa_air_rt_w2p_tcp_part_04() ->
    [
        [
            routine,
            "rt_w2p_nsec_server_hs",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tv, ptr, [alloca, 16]]],
                [store, i64, tv, 0, 5],
                [store, i64, tv, 8, 0],
                ['if', ['<', [sys, setsockopt, fd, 1, 20, ['ptr->i64', tv], 16], 0], [ret, 0]],
                [
                    'let-mv',
                    [[ck_p, i64], [ck_l, i64]],
                    [call, "rt_w2p_cookie_get"],
                    ['if', ['==', ck_p, 0], [ret, 0]]
                ],
                [
                    'let*',
                    [
                        [sbuf, ptr, [alloca, 40]],
                        [ns_p, i64, ['+', ['ptr->i64', sbuf], 8]],
                        [cbuf, ptr, [alloca, 64]],
                        [nc_p, i64, ['ptr->i64', cbuf]],
                        [cmac_p, i64, ['+', nc_p, 32]],
                        [exp_p, i64, ['ptr->i64', [alloca, 32]]],
                        [smac_p, i64, ['ptr->i64', [alloca, 32]]]
                    ],
                    [memcpy, sbuf, ['i64->ptr', ['val->i64', [data, "rt_d_w2p_nsec_magic"]]], 8],
                    ['if', ['!=', [sys, getrandom, ns_p, 32, 0], 32], [ret, 0]],
                    [
                        'let',
                        [[wn1, i64, [call, "rt_w1s_now_ns"]]],
                        ['if', ['<', wn1, 0], [ret, 0]],
                        [
                            'if',
                            ['<', [call, "rt_w2p_tcp_write_until", fd, ['ptr->i64', sbuf], 40, ['+', wn1, 5000000000]], 0],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let',
                        [[rrc, i64, -4]],
                        [while, ['==', rrc, -4], ['set!', rrc, [sys, recvfrom, fd, nc_p, 64, 256, 0, 0]]],
                        ['if', ['!=', rrc, 64], [ret, 0]]
                    ],
                    [
                        'if',
                        ['==', [call, "rt_w2p_mac", ['val->i64', [data, "rt_d_w2p_nsec_lbl_c"]], ns_p, nc_p, exp_p], 0],
                        [ret, 0]
                    ],
                    ['if', ['==', [call, "rt_w2p_ct_eq", exp_p, cmac_p, 32], 0], [ret, 0]],
                    [
                        'if',
                        ['==', [call, "rt_w2p_mac", ['val->i64', [data, "rt_d_w2p_nsec_lbl_s"]], nc_p, ns_p, smac_p], 0],
                        [ret, 0]
                    ],
                    ['if', ['==', [call, "rt_w2p_hs_rel", fd], 0], [ret, 0]],
                    [
                        'let*',
                        [[cnt_p, ptr, ['i64->ptr', ['sym-addr', "rt_tcp_conn_cnt"]]], [prev, i64, [xadd, i64, cnt_p, 0, 1]]],
                        [
                            'if',
                            ['u>=', prev, 128],
                            [
                                progn,
                                [xadd, i64, cnt_p, 0, -1],
                                [
                                    'let',
                                    [[wn_c, i64, [call, "rt_w1s_now_ns"]]],
                                    [
                                        'if',
                                        ['>=', wn_c, 0],
                                        [
                                            call,
                                            "rt_w2p_tcp_write_until",
                                            fd,
                                            ['val->i64', [data, "rt_d_w2p_nsec_magic"]],
                                            8,
                                            ['+', wn_c, 5000000000]
                                        ]
                                    ]
                                ],
                                [ret, 0]
                            ]
                        ],
                        [
                            'let',
                            [[wn2, i64, [call, "rt_w1s_now_ns"]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', wn2, 0],
                                    ['<', [call, "rt_w2p_tcp_write_until", fd, smac_p, 32, ['+', wn2, 5000000000]], 0]
                                ],
                                [progn, [xadd, i64, cnt_p, 0, -1], [ret, 0]]
                            ]
                        ],
                        [store, i64, tv, 0, 30],
                        [store, i64, tv, 8, 0],
                        [
                            'if',
                            ['<', [sys, setsockopt, fd, 1, 20, ['ptr->i64', tv], 16], 0],
                            [progn, [xadd, i64, cnt_p, 0, -1], [ret, 0]]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_nsec_client_hs",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tv, ptr, [alloca, 16]]],
                [store, i64, tv, 0, 5],
                [store, i64, tv, 8, 0],
                ['if', ['<', [sys, setsockopt, fd, 1, 20, ['ptr->i64', tv], 16], 0], [ret, 0]],
                [
                    'let-mv',
                    [[ck_p, i64], [ck_l, i64]],
                    [call, "rt_w2p_cookie_get"],
                    ['if', ['==', ck_p, 0], [ret, 0]]
                ],
                [
                    'let*',
                    [
                        [sbuf, ptr, [alloca, 40]],
                        [ns_p, i64, ['+', ['ptr->i64', sbuf], 8]],
                        [cbuf, ptr, [alloca, 64]],
                        [nc_p, i64, ['ptr->i64', cbuf]],
                        [cmac_p, i64, ['+', nc_p, 32]],
                        [smac_rx, i64, ['ptr->i64', [alloca, 32]]],
                        [smac_exp, i64, ['ptr->i64', [alloca, 32]]]
                    ],
                    [
                        'let',
                        [[r1, i64, -4]],
                        [while, ['==', r1, -4], ['set!', r1, [sys, recvfrom, fd, ['ptr->i64', sbuf], 40, 256, 0, 0]]],
                        [
                            'if',
                            ['!=', r1, 40],
                            [
                                progn,
                                ['if', ['==', r1, 0], [ret, 2]],
                                ['if', ['>', r1, 0], [ret, 4]],
                                ['if', ['==', r1, -11], [ret, 3]],
                                [ret, 5]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            '!=',
                            [load, i64, sbuf, 0],
                            [load, i64, ['i64->ptr', ['val->i64', [data, "rt_d_w2p_nsec_magic"]]], 0]
                        ],
                        [ret, 0]
                    ],
                    ['if', ['!=', [sys, getrandom, nc_p, 32, 0], 32], [ret, 0]],
                    [
                        'if',
                        ['==', [call, "rt_w2p_mac", ['val->i64', [data, "rt_d_w2p_nsec_lbl_c"]], ns_p, nc_p, cmac_p], 0],
                        [ret, 0]
                    ],
                    [
                        'let',
                        [[wn3, i64, [call, "rt_w1s_now_ns"]]],
                        ['if', ['<', wn3, 0], [ret, 0]],
                        ['if', ['<', [call, "rt_w2p_tcp_write_until", fd, nc_p, 64, ['+', wn3, 5000000000]], 0], [ret, 0]]
                    ],
                    [
                        'let',
                        [[r2, i64, -4]],
                        [while, ['==', r2, -4], ['set!', r2, [sys, recvfrom, fd, smac_rx, 32, 256, 0, 0]]],
                        ['if', ['!=', r2, 32], [ret, ['if', ['>', r2, 0], 2, 0]]]
                    ],
                    [
                        'if',
                        ['==', [call, "rt_w2p_mac", ['val->i64', [data, "rt_d_w2p_nsec_lbl_s"]], nc_p, ns_p, smac_exp], 0],
                        [ret, 0]
                    ],
                    ['if', ['==', [call, "rt_w2p_ct_eq", smac_exp, smac_rx, 32], 0], [ret, 0]],
                    [store, i64, tv, 0, 0],
                    [store, i64, tv, 8, 0],
                    ['if', ['<', [sys, setsockopt, fd, 1, 20, ['ptr->i64', tv], 16], 0], [ret, 0]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_peer_lookup",
            [[nid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [plk, i64, ['sym-addr', "rt_peer_lock"]],
                    [bkt, i64, ['and', nid, 255]],
                    [bkts, ptr, ['i64->ptr', ['sym-addr', "rt_peer_buckets"]]]
                ],
                ['call-void', "rt_spin_lock", plk],
                [
                    'let',
                    [[cur, i64, [loadx, i64, bkts, bkt, 8, 0]]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', cur], 0], nid],
                            [progn, ['call-void', "rt_spin_unlock", plk], [ret, cur]]
                        ],
                        ['set!', cur, [load, i64, ['i64->ptr', cur], 24]]
                    ],
                    ['call-void', "rt_spin_unlock", plk],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Part 5 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_validate_wire (1 routine).
% local
xa_air_rt_w2p_tcp_part_05() ->
    [
        [
            routine,
            "rt_w2p_validate_wire",
            [[cur, i64], ['end', i64], [depth, i64], [sym_bgt_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['>=', depth, 256], ['u>=', cur, 'end']], [ret, 0]],
            [
                'let*',
                [[bp, ptr, ['i64->ptr', sym_bgt_ptr]], [nb, i64, ['-', [load, i64, bp, 8], 1]]],
                ['if', ['<', nb, 0], [ret, 0]],
                [store, i64, bp, 8, nb]
            ],
            [
                'let',
                [[op, i64, [zext, i64, [load, i8, ['i64->ptr', cur], 0]]]],
                ['set!', cur, ['+', cur, 1]],
                [
                    'if',
                    ['==', op, 1],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 8], 'end'], [ret, 0]],
                        [
                            'let',
                            [[xv, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            ['if', ['!=', [sar, [shl, xv, 3], 3], xv], [ret, 0]],
                            [ret, ['+', cur, 8]]
                        ]
                    ]
                ],
                ['if', ['==', op, 0], [ret, cur]],
                [
                    'if',
                    ['==', op, 5],
                    [
                        'let',
                        [[c, i64, cur], [bp, ptr, ['i64->ptr', sym_bgt_ptr]], [d1, i64, ['+', depth, 1]]],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[handled, i64, 0]],
                                [
                                    'if',
                                    ['and', ['<', d1, 256], ['u<', c, 'end']],
                                    [
                                        'let',
                                        [[eop, i64, [zext, i64, [load, i8, ['i64->ptr', c], 0]]]],
                                        [
                                            'if',
                                            ['==', eop, 0],
                                            [
                                                'let',
                                                [[nb1, i64, ['-', [load, i64, bp, 8], 1]]],
                                                ['if', ['<', nb1, 0], [ret, 0]],
                                                [store, i64, bp, 8, nb1],
                                                ['set!', c, ['+', c, 1]],
                                                ['set!', handled, 1]
                                            ],
                                            [
                                                'if',
                                                ['and', ['==', eop, 1], ['u<=', ['+', c, 9], 'end']],
                                                [
                                                    'let',
                                                    [[nb1, i64, ['-', [load, i64, bp, 8], 1]], [xv, i64, [load, i64, ['i64->ptr', c], 1]]],
                                                    ['if', ['or', ['<', nb1, 0], ['!=', [sar, [shl, xv, 3], 3], xv]], [ret, 0]],
                                                    [store, i64, bp, 8, nb1],
                                                    ['set!', c, ['+', c, 9]],
                                                    ['set!', handled, 1]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['==', handled, 0], ['set!', c, [call, "rt_w2p_validate_wire", c, 'end', d1, sym_bgt_ptr]]]
                            ],
                            ['if', ['or', ['==', c, 0], ['u>=', c, 'end']], [ret, 0]],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', c], 0]], 5],
                                [
                                    'let',
                                    [[nb2, i64, ['-', [load, i64, bp, 8], 1]]],
                                    ['if', ['<', nb2, 0], [ret, 0]],
                                    [store, i64, bp, 8, nb2],
                                    ['set!', c, ['+', c, 1]]
                                ],
                                [
                                    'if',
                                    ['and', ['<', d1, 256], ['==', [zext, i64, [load, i8, ['i64->ptr', c], 0]], 0]],
                                    [
                                        'let',
                                        [[nb3, i64, ['-', [load, i64, bp, 8], 1]]],
                                        ['if', ['<', nb3, 0], [ret, 0]],
                                        [store, i64, bp, 8, nb3],
                                        [ret, ['+', c, 1]]
                                    ],
                                    [ret, [call, "rt_w2p_validate_wire", c, 'end', d1, sym_bgt_ptr]]
                                ]
                            ]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 3], ['==', op, 22]],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let',
                            [[n, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                            [ret, ['if', ['u>', n, ['-', 'end', p0]], 0, ['+', p0, n]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 4],
                    [
                        progn,
                        [
                            'let',
                            [[bgt, i64, [load, i64, ['i64->ptr', sym_bgt_ptr], 0]]],
                            ['if', ['<=', bgt, 0], [ret, 0]],
                            [store, i64, ['i64->ptr', sym_bgt_ptr], 0, ['-', bgt, 1]]
                        ],
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let',
                            [[n, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                            ['if', ['or', ['u>', n, 4096], ['u>', n, ['-', 'end', p0]]], [ret, 0]],
                            [ret, ['+', p0, n]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 6], ['==', op, 7]],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let*',
                            [
                                [cnt0, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                                [p0, i64, ['+', cur, 4]],
                                ['rem', i64, ['-', 'end', p0]]
                            ],
                            [
                                'if',
                                ['==', op, 7],
                                [
                                    'let',
                                    [[mb, i64, ['-', [load, i64, ['i64->ptr', sym_bgt_ptr], 16], cnt0]]],
                                    ['if', ['or', ['<', mb, 0], ['u>', cnt0, [shr, 'rem', 1]]], [ret, 0]],
                                    [store, i64, ['i64->ptr', sym_bgt_ptr], 16, mb],
                                    ['set!', cnt0, [shl, cnt0, 1]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', cnt0, 'rem'], ['u>', cnt0, [load, i64, ['i64->ptr', sym_bgt_ptr], 8]]],
                                    [ret, 0]
                                ]
                            ],
                            [
                                'let',
                                [[c, i64, p0], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, cnt0],
                                    ['set!', c, [call, "rt_w2p_validate_wire", c, 'end', ['+', depth, 1], sym_bgt_ptr]],
                                    ['if', ['==', c, 0], [ret, 0]],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [ret, c]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 8], ['==', op, 11]],
                    [ret, ['if', ['u>', ['+', cur, 8], 'end'], 0, ['+', cur, 8]]]
                ],
                [
                    'if',
                    ['==', op, 2],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 12], 'end'], [ret, 0]],
                        [
                            'let*',
                            [
                                [sg, i64, [load, i64, ['i64->ptr', cur], 0]],
                                [nl, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 8]]],
                                [p0, i64, ['+', cur, 12]],
                                [lb, i64, [shl, nl, 2]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['and', ['!=', sg, 1], ['!=', sg, -1]],
                                    ['==', nl, 0],
                                    ['u>', nl, 65536],
                                    ['u>', lb, ['-', 'end', p0]]
                                ],
                                [ret, 0]
                            ],
                            ['if', ['==', [loadx, i32, ['i64->ptr', p0], ['-', nl, 1], 4, 0], 0], [ret, 0]],
                            [ret, ['+', p0, lb]]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', op, 12],
                        ['==', op, 21],
                        ['==', op, 15],
                        ['==', op, 16],
                        ['==', op, 17],
                        ['==', op, 18]
                    ],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let*',
                            [
                                [cnt, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                                [p0, i64, ['+', cur, 4]],
                                [
                                    eb,
                                    i64,
                                    [
                                        'if',
                                        ['or', ['==', op, 12], ['==', op, 21]],
                                        8,
                                        ['if', ['or', ['==', op, 16], ['==', op, 17]], 4, 1]
                                    ]
                                ],
                                [
                                    maxc,
                                    i64,
                                    [
                                        'if',
                                        ['or', ['==', op, 12], ['==', op, 21]],
                                        33554430,
                                        [
                                            'if',
                                            ['or', ['==', op, 16], ['==', op, 17]],
                                            134217724,
                                            ['if', ['==', op, 15], 67108864, 268435456]
                                        ]
                                    ]
                                ],
                                [db, i64, ['*', cnt, eb]]
                            ],
                            ['if', ['or', ['u>', cnt, maxc], ['u>', db, ['-', 'end', p0]]], [ret, 0]],
                            [ret, ['+', p0, db]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 13], ['==', op, 14]],
                    [
                        progn,
                        ['if', ['u>=', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let',
                            [
                                [nf, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                                [top, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', cur, 4]], 0]]]
                            ],
                            ['if', ['or', ['u>', nf, 33554432], ['!=', top, 4]], [ret, 0]],
                            [
                                'let',
                                [
                                    [c, i64, [call, "rt_w2p_validate_wire", ['+', cur, 4], 'end', ['+', depth, 1], sym_bgt_ptr]],
                                    [db, i64, [shl, nf, 3]]
                                ],
                                ['if', ['or', ['==', c, 0], ['u>', db, ['-', 'end', c]]], [ret, 0]],
                                [ret, ['+', c, db]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 6 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcl_reserve (1 routine).
% local
xa_air_rt_w2p_tcp_part_06() ->
    [
        [
            routine,
            "rt_w2p_tcl_reserve",
            [[fd, i64], [tok, i64], [plen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [raw_ab, i64, ['and', ['+', plen, 4119], -4096]],
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [ab, i64, ['if', ['<=', raw_ab, nsz], nsz, raw_ab]],
                    [idx, i64, ['and', tok, 255]],
                    [gen, i64, [shr, tok, 8]],
                    [cslot, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_conn_pend"], [shl, idx, 3]]]],
                    [gptr, ptr, ['i64->ptr', ['sym-addr', "rt_remote_pend"]]],
                    [bms, i64, 1],
                    [waited, i64, 0],
                    [t0, i64, [call, "rt_w1s_now_ns"]],
                    [pfd, ptr, [alloca, 8]],
                    [ts, ptr, [alloca, 16]],
                    [avail, ptr, [alloca, 8]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[c_ok, i64, 0], [after_c, i64, 0]],
                        [
                            'if',
                            ['==', idx, 0],
                            ['set!', c_ok, 1],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let*',
                                    [
                                        [cur, i64, ['load-acq', i64, cslot, 0]],
                                        [cgen, i64, ['and', [shr, cur, 48], 8191]],
                                        [cnt, i64, ['and', cur, 1099511627775]]
                                    ],
                                    ['if', ['!=', cgen, gen], [progn, ['set!', c_ok, 1], [break]]],
                                    ['if', ['and', ['!=', cnt, 0], ['u>', ['+', cnt, ab], 16777216]], [break]],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, cslot, 0, cur, ['+', cur, ab]],
                                        ['if', ok, [progn, ['set!', c_ok, 1], ['set!', after_c, ['+', cnt, ab]], [break]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', c_ok, 0],
                            [
                                'let*',
                                [
                                    [gp, i64, [xadd, i64, gptr, 0, ab]],
                                    [gtot, i64, ['+', gp, ab]],
                                    [cap, i64, ['if', ['and', ['!=', idx, 0], ['u<=', after_c, 262144]], 301989888, 268435456]]
                                ],
                                ['if', ['u<=', gtot, cap], [ret, 1]],
                                [xadd, i64, gptr, 0, ['-', 0, ab]],
                                [
                                    'if',
                                    ['!=', idx, 0],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let*',
                                            [
                                                [cur, i64, ['load-acq', i64, cslot, 0]],
                                                [cgen, i64, ['and', [shr, cur, 48], 8191]],
                                                [cnt, i64, ['and', cur, 1099511627775]]
                                            ],
                                            ['if', ['or', ['!=', cgen, gen], ['u<', cnt, ab]], [break]],
                                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, cslot, 0, cur, ['-', cur, ab]], ['if', ok, [break]]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[now, i64, [call, "rt_w1s_now_ns"]]],
                            [
                                'if',
                                ['and', ['>=', t0, 0], ['>=', now, 0]],
                                ['if', ['>=', ['-', now, t0], 30000000000], [ret, 0]],
                                ['if', ['>=', waited, 30000], [ret, 0]]
                            ]
                        ],
                        [store, i32, pfd, 0, [trunc, i32, fd]],
                        [
                            impl,
                            [apple, [store, i16, pfd, 4, [trunc, i16, 0]]],
                            [portable, [store, i16, pfd, 4, [trunc, i16, 8192]]]
                        ],
                        [store, i16, pfd, 6, [trunc, i16, 0]],
                        [store, i64, ts, 0, 0],
                        [store, i64, ts, 8, ['*', bms, 1000000]],
                        [
                            'let',
                            [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                            ['if', ['==', prc, -4], [continue]],
                            ['if', ['<', prc, 0], [ret, 0]],
                            [
                                'if',
                                ['>', prc, 0],
                                [
                                    'let',
                                    [[rev, i64, ['and', [zext, i64, [load, i16, pfd, 6]], 65535]]],
                                    ['if', ['!=', ['and', rev, 56], 0], [ret, 0]],
                                    [
                                        'if',
                                        ['!=', ['and', rev, 8192], 0],
                                        [
                                            progn,
                                            [store, i64, avail, 0, 0],
                                            [
                                                'let',
                                                [[irc, i64, [sys, ioctl, fd, 21531, ['ptr->i64', avail]]]],
                                                ['if', ['and', ['>=', irc, 0], ['u<', [zext, i64, [load, i32, avail, 0]], plen]], [ret, 0]]
                                            ],
                                            [store, i64, ts, 0, 0],
                                            [store, i64, ts, 8, ['*', bms, 1000000]],
                                            ['sys-void', nanosleep, ['ptr->i64', ts], 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', waited, ['+', waited, bms]],
                        ['set!', bms, [shl, bms, 1]],
                        ['if', ['>', bms, 50], ['set!', bms, 50]]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 7 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_conn_loop (1 routine).
% local
xa_air_rt_w2p_tcp_part_07() ->
    [
        [
            routine,
            "rt_w2p_tcp_conn_loop",
            [[fd, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cnt_a_i, i64, ['sym-addr', "rt_tcp_conn_cnt"]], [hs_ok, i64, 0], [tok, i64, 0], [claimed, i64, 0]],
                [
                    'if',
                    ['u<', ['load-acq', i64, ['i64->ptr', cnt_a_i], 0], 128],
                    ['set!', hs_ok, [call, "rt_w2p_nsec_server_hs", fd]]
                ],
                [
                    'if',
                    ['!=', hs_ok, 1],
                    [call, "rt_w2p_hs_rel", fd],
                    [
                        progn,
                        ['set!', tok, [call, "rt_w2p_cpend_claim"]],
                        ['set!', claimed, 1],
                        [
                            'let',
                            [[hdr_i, i64, ['ptr->i64', [alloca, 16]]], [bgt_i, i64, ['ptr->i64', [alloca, 24]]]],
                            [
                                while,
                                ['==', 1, 1],
                                ['if', ['==', [call, "rt_w2p_read_exact", fd, hdr_i, 12], 0], [break]],
                                [
                                    'let*',
                                    [
                                        [hp, ptr, ['i64->ptr', hdr_i]],
                                        [plen, i64, [zext, i64, [load, i32, hp, 0]]],
                                        [dst_pid, i64, [load, i64, hp, 4]]
                                    ],
                                    ['if', ['u>', plen, 16777216], [break]],
                                    ['if', ['==', [call, "rt_w2p_tcl_reserve", fd, tok, plen], 0], [break]],
                                    [
                                        'let',
                                        [[msg, i64, [call, "rt_w2p_msg_alloc", plen]]],
                                        [
                                            'if',
                                            ['==', msg, 0],
                                            [
                                                'let*',
                                                [
                                                    [raw_ab, i64, ['and', ['+', plen, 4119], -4096]],
                                                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                                                    [ab, i64, ['if', ['<=', raw_ab, nsz], nsz, raw_ab]],
                                                    [cidx, i64, ['and', tok, 255]],
                                                    [cgen0, i64, [shr, tok, 8]]
                                                ],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "rt_remote_pend"]], 0, ['-', 0, ab]],
                                                [
                                                    'if',
                                                    ['!=', cidx, 0],
                                                    [
                                                        'let',
                                                        [[csp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_conn_pend"], [shl, cidx, 3]]]]],
                                                        [
                                                            while,
                                                            ['==', 1, 1],
                                                            [
                                                                'let*',
                                                                [
                                                                    [cur, i64, ['load-acq', i64, csp, 0]],
                                                                    [cg, i64, ['and', [shr, cur, 48], 8191]],
                                                                    [cnt, i64, ['and', cur, 1099511627775]]
                                                                ],
                                                                ['if', ['or', ['!=', cg, cgen0], ['u<', cnt, ab]], [break]],
                                                                ['let-mv', [[old, i64], [ok, b1]], [cas, i64, csp, 0, cur, ['-', cur, ab]], ['if', ok, [break]]]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [break]
                                            ]
                                        ],
                                        [store, i64, ['i64->ptr', msg], 16, ['or', [shl, 1, 62], [shl, 1, 61], [shl, tok, 32], plen]],
                                        [
                                            'if',
                                            ['and', ['>', plen, 0], ['==', [call, "rt_w2p_read_exact", fd, ['+', msg, 24], plen], 0]],
                                            [progn, ['call-void', "rt_w2p_msg_free", msg], [break]]
                                        ],
                                        [store, i64, ['i64->ptr', bgt_i], 0, 1024],
                                        [store, i64, ['i64->ptr', bgt_i], 8, 262144],
                                        [store, i64, ['i64->ptr', bgt_i], 16, 65536],
                                        [
                                            'let',
                                            [[vend, i64, [call, "rt_w2p_validate_wire", ['+', msg, 24], ['+', ['+', msg, 24], plen], 0, bgt_i]]],
                                            [
                                                'if',
                                                ['!=', vend, ['+', ['+', msg, 24], plen]],
                                                [progn, ['call-void', "rt_w2p_msg_free", msg], [break]]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [
                                                [dst_node, i64, [shr, dst_pid, 32]],
                                                [dst_local, i64, ['and', dst_pid, 4294967295]],
                                                [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                                            ],
                                            [
                                                'if',
                                                ['==', dst_node, my_node],
                                                [
                                                    'let',
                                                    [[act, i64, [call, "rt_w2p_actor_lookup", dst_local]]],
                                                    [
                                                        'if',
                                                        ['or', ['==', act, 0], ['==', [call, "rt_w2p_actor_send_if_alive", act, msg], 0]],
                                                        ['call-void', "rt_w2p_msg_free", msg]
                                                    ]
                                                ],
                                                ['call-void', "rt_w2p_msg_free", msg]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', claimed, 0], ['!=', ['and', tok, 255], 0]],
                    [
                        'let*',
                        [
                            [idx, i64, ['and', tok, 255]],
                            [sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_conn_pend"], [shl, idx, 3]]]]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, sp, 0]]],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, sp, 0, cur, ['and', cur, ['xor', -1, [shl, 1, 62]]]],
                                    ['if', ok, [break]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['==', hs_ok, 1], [xadd, i64, ['i64->ptr', cnt_a_i], 0, -1]],
                ['sys-void', close, fd],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [sb, i64, [load, i64, ['i64->ptr', tc], 584]],
                        [ssz, i64, [load, i64, ['i64->ptr', tc], 592]],
                        [tid, i64, [call, "rt_pal_thread_handle"]]
                    ],
                    ['call-void', "rt_w2p_dead_push", sb, ssz, tc, tid]
                ]
            ]
        ]
    ].

%% Part 8 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_accept_loop (1 routine).
% local
xa_air_rt_w2p_tcp_part_08() ->
    [
        [
            routine,
            "rt_w2p_tcp_accept_loop",
            [[lfd, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [one_i, i64, ['ptr->i64', [alloca, 4]]],
                    [ts_i, i64, ['ptr->i64', [alloca, 16]]],
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [pts, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                [store, i64, ['i64->ptr', ts_i], 0, 0],
                [store, i64, ['i64->ptr', ts_i], 8, 50000000],
                [impl, [apple, ['call-void', "rt_pal_fcntl_nonblock", lfd, 1]], [portable, [progn]]],
                [
                    while,
                    ['==', 1, 1],
                    ['call-void', "rt_w2p_reap_dead_threads"],
                    [
                        impl,
                        [
                            apple,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0], [break]],
                            [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, lfd]],
                            [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, 1]],
                            [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                            [store, i64, ['i64->ptr', pts], 0, 0],
                            [store, i64, ['i64->ptr', pts], 8, 100000000],
                            [
                                'let',
                                [[prc, i64, [sys, ppoll, pfd, 1, pts, 0, 8]]],
                                ['if', ['or', ['==', prc, 0], ['==', prc, -4]], [continue]]
                            ],
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0], [break]]
                        ],
                        [portable, [progn]]
                    ],
                    [
                        'let',
                        [[cfd, i64, [sys, accept4, lfd, 0, 0, 524288]]],
                        ['if', ['==', cfd, -4], [continue]],
                        [impl, [apple, ['if', ['==', cfd, -11], [continue]]], [portable, [progn]]],
                        [
                            'if',
                            ['<', cfd, 0],
                            [
                                progn,
                                ['if', ['or', ['==', cfd, -9], ['==', cfd, -22], ['==', cfd, -88]], [break]],
                                ['sys-void', nanosleep, ts_i, 0],
                                [continue]
                            ]
                        ],
                        ['if', ['==', [call, "rt_w2p_hs_reg", cfd], 0], [progn, ['sys-void', close, cfd], [continue]]],
                        ['sys-void', setsockopt, cfd, 6, 1, one_i, 4],
                        [
                            impl,
                            [
                                apple,
                                [
                                    'let',
                                    [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                    ['if', ['==', tc, 0], [progn, [call, "rt_w2p_hs_rel", cfd], ['sys-void', close, cfd], [continue]]],
                                    [store, i64, ['i64->ptr', tc], 584, 0],
                                    [store, i64, ['i64->ptr', tc], 592, 0],
                                    [
                                        'let',
                                        [
                                            [
                                                tid,
                                                i64,
                                                [
                                                    call,
                                                    "rt_pal_thread_spawn_tc_lib",
                                                    ['sym-addr', "rt_w2p_tcp_conn_loop"],
                                                    cfd,
                                                    tc,
                                                    ['ptr->i64', [alloca, 8]],
                                                    1
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['<', tid, 0],
                                            [progn, ['sys-void', munmap, tc, 131072], [call, "rt_w2p_hs_rel", cfd], ['sys-void', close, cfd]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[stk, i64, [sys, mmap, 0, 2097152, 3, 34, -1, 0]]],
                                    [
                                        'if',
                                        ['or', ['<=', stk, 0], ['u>', stk, -4096]],
                                        [progn, [call, "rt_w2p_hs_rel", cfd], ['sys-void', close, cfd], [continue]]
                                    ],
                                    ['sys-void', mprotect, stk, 4096, 0],
                                    [
                                        'let',
                                        [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, ['+', stk, 131072], 0, 0, 0]]],
                                        [
                                            'if',
                                            ['==', tc, 0],
                                            [
                                                progn,
                                                ['sys-void', munmap, stk, 2097152],
                                                [call, "rt_w2p_hs_rel", cfd],
                                                ['sys-void', close, cfd],
                                                [continue]
                                            ]
                                        ],
                                        [store, i64, ['i64->ptr', tc], 584, stk],
                                        [store, i64, ['i64->ptr', tc], 592, 2097152],
                                        [
                                            'let',
                                            [
                                                [
                                                    tid,
                                                    i64,
                                                    [call, "rt_pal_spawn_thread", ['sym-addr', "rt_w2p_tcp_conn_loop"], cfd, stk, 2097152, tc, 1]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['u>', tid, -4096],
                                                [
                                                    progn,
                                                    ['sys-void', munmap, tc, 131072],
                                                    ['sys-void', munmap, stk, 2097152],
                                                    [call, "rt_w2p_hs_rel", cfd],
                                                    ['sys-void', close, cfd]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[tc, i64, ['tc-load', base]]],
                    [
                        'call-void',
                        "rt_w2p_dead_push",
                        [load, i64, ['i64->ptr', tc], 584],
                        [load, i64, ['i64->ptr', tc], 592],
                        tc,
                        [call, "rt_pal_thread_handle"]
                    ]
                ]
            ]
        ]
    ].

%% Part 9 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_listen (1 routine).
% local
xa_air_rt_w2p_tcp_part_09() ->
    [
        [
            routine,
            "rt_b_node_listen",
            [[node_id, val], [port, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]], [ret, [nil]]]
            ],
            [
                'let',
                [[wn, i64, ['val->i64', node_id]], [wp, i64, ['val->i64', port]]],
                [
                    'if',
                    ['or', ['!=', ['and', wn, 7], 0], ['!=', ['and', wp, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[ni, i64, [sar, wn, 3]], [pi, i64, [sar, wp, 3]]],
                    [
                        'if',
                        ['or', ['==', ni, 0], ['==', ni, 4294967295]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_id0"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['or', ['<', ni, 0], ['u>', ni, 4294967295], ['<', pi, 0], ['>', pi, 65535]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let-mv',
                        [[ck_p, i64], [ck_l, i64]],
                        [call, "rt_w2p_cookie_get"],
                        [
                            'if',
                            ['==', ck_p, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_cookie"]], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let',
                        [[baddr, i64, [call, "rt_w2p_bind_addr"]]],
                        ['call-void', "rt_w2p_enter_multicore"],
                        [call, "rt_w2p_actor_ensure_self"],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0, ni],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_listen_port"]], 0, pi],
                        [
                            'let',
                            [[lid, i64, ['and', ['tc-load', 'thread-kind'], 4294967295]]],
                            ['tc-store', 'thread-kind', ['or', [shl, ni, 32], lid]]
                        ],
                        [
                            'let',
                            [[fd, i64, [sys, socket, 2, 524289, 0]]],
                            [
                                'if',
                                ['<', fd, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[one, ptr, [alloca, 4]], [sa, ptr, [alloca, 16]]],
                                [store, i32, one, 0, [trunc, i32, 1]],
                                ['sys-void', setsockopt, fd, 1, 2, ['ptr->i64', one], 4],
                                [memset, sa, [trunc, i8, 0], 16],
                                [store, i16, sa, 0, [trunc, i16, 2]],
                                [store, i8, sa, 2, [trunc, i8, [shr, pi, 8]]],
                                [store, i8, sa, 3, [trunc, i8, pi]],
                                [store, i32, sa, 4, [trunc, i32, baddr]],
                                [
                                    'if',
                                    ['<', [sys, bind, fd, ['ptr->i64', sa], 16], 0],
                                    [
                                        progn,
                                        ['sys-void', close, fd],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['<', [sys, listen, fd, 64], 0],
                                    [
                                        progn,
                                        ['sys-void', close, fd],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]],
                                        [ret, [nil]]
                                    ]
                                ],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0, fd],
                                [
                                    impl,
                                    [
                                        apple,
                                        [
                                            'let',
                                            [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                            [
                                                'if',
                                                ['==', tc, 0],
                                                [
                                                    progn,
                                                    ['sys-void', close, fd],
                                                    ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                                    [ret, [nil]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [
                                                    [
                                                        tid,
                                                        i64,
                                                        [
                                                            call,
                                                            "rt_pal_thread_spawn_tc_lib",
                                                            ['sym-addr', "rt_w2p_tcp_accept_loop"],
                                                            fd,
                                                            tc,
                                                            ['ptr->i64', [alloca, 8]],
                                                            1
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['<', tid, 0],
                                                    [
                                                        progn,
                                                        ['sys-void', munmap, tc, 131072],
                                                        ['sys-void', close, fd],
                                                        ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                                        [ret, [nil]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [ret, ['$alien:sym:true']]
                                    ],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[stk, i64, [sys, mmap, 0, 2097152, 3, 34, -1, 0]]],
                                            [
                                                'if',
                                                ['or', ['<=', stk, 0], ['u>', stk, -4096]],
                                                [
                                                    progn,
                                                    ['sys-void', close, fd],
                                                    ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                                    [ret, [nil]]
                                                ]
                                            ],
                                            ['sys-void', mprotect, stk, 4096, 0],
                                            [
                                                'let',
                                                [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, ['+', stk, 131072], 0, 0, 0]]],
                                                [
                                                    'if',
                                                    ['==', tc, 0],
                                                    [
                                                        progn,
                                                        ['sys-void', munmap, stk, 2097152],
                                                        ['sys-void', close, fd],
                                                        ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                                        [ret, [nil]]
                                                    ]
                                                ],
                                                [store, i64, ['i64->ptr', tc], 584, stk],
                                                [store, i64, ['i64->ptr', tc], 592, 2097152],
                                                [
                                                    'let',
                                                    [
                                                        [
                                                            tid,
                                                            i64,
                                                            [call, "rt_pal_spawn_thread", ['sym-addr', "rt_w2p_tcp_accept_loop"], fd, stk, 2097152, tc, 1]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['u>', tid, -4096],
                                                        [
                                                            progn,
                                                            ['sys-void', munmap, tc, 131072],
                                                            ['sys-void', munmap, stk, 2097152],
                                                            ['sys-void', close, fd],
                                                            ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                                            [ret, [nil]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [ret, ['$alien:sym:true']]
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

%% Part 10 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_connect (1 routine).
% local
xa_air_rt_w2p_tcp_part_10() ->
    [
        [
            routine,
            "rt_b_node_connect",
            [[node_id, val], [host, val], [port, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]], [ret, [nil]]]
            ],
            [
                'let',
                [[wn, i64, ['val->i64', node_id]], [wh, i64, ['val->i64', host]], [wp, i64, ['val->i64', port]]],
                [
                    'if',
                    ['or', ['!=', ['and', wn, 7], 0], ['!=', ['and', wp, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wh, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[ni, i64, [sar, wn, 3]], [pi, i64, [sar, wp, 3]]],
                    [
                        'if',
                        ['or', ['==', ni, 0], ['==', ni, 4294967295]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_id0"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['or', ['<', ni, 0], ['u>', ni, 4294967295], ['<', pi, 1], ['>', pi, 65535]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let-mv',
                        [[ck_p, i64], [ck_l, i64]],
                        [call, "rt_w2p_cookie_get"],
                        [
                            'if',
                            ['==', ck_p, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_cookie"]], [ret, [nil]]]
                        ]
                    ],
                    ['call-void', "rt_w2p_enter_multicore"],
                    [call, "rt_w2p_actor_ensure_self"],
                    [
                        'let*',
                        [
                            [ho, i64, ['-', ['val->i64', host], 2]],
                            [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
                            [ip, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]
                        ],
                        [
                            'if',
                            ['<', ip, 0],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[fd, i64, [sys, socket, 2, 524289, 0]]],
                            [
                                'if',
                                ['<', fd, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[one, ptr, [alloca, 4]], [sa, ptr, [alloca, 16]]],
                                [store, i32, one, 0, [trunc, i32, 1]],
                                ['sys-void', setsockopt, fd, 6, 1, ['ptr->i64', one], 4],
                                [memset, sa, [trunc, i8, 0], 16],
                                [store, i16, sa, 0, [trunc, i16, 2]],
                                [store, i8, sa, 2, [trunc, i8, [shr, pi, 8]]],
                                [store, i8, sa, 3, [trunc, i8, pi]],
                                [store, i32, sa, 4, [trunc, i32, ip]],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[crc, i64, [sys, connect, fd, ['ptr->i64', sa], 16]]],
                                        ['if', ['==', crc, -4], [continue]],
                                        [
                                            'if',
                                            ['<', crc, 0],
                                            [
                                                progn,
                                                ['sys-void', close, fd],
                                                ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_net_err"]],
                                                [ret, [nil]]
                                            ]
                                        ],
                                        [break]
                                    ]
                                ],
                                [
                                    'let',
                                    [[hrc, i64, [call, "rt_w2p_nsec_client_hs", fd]]],
                                    [
                                        'if',
                                        ['!=', hrc, 1],
                                        [
                                            progn,
                                            ['sys-void', close, fd],
                                            [
                                                'let',
                                                [[emsg, val, [data, "rt_d_w2p_msg_auth"]]],
                                                ['if', ['==', hrc, 2], ['set!', emsg, [data, "rt_d_w2p_msg_nc_cap"]]],
                                                ['if', ['==', hrc, 3], ['set!', emsg, [data, "rt_d_w2p_msg_nc_to"]]],
                                                ['if', ['==', hrc, 4], ['set!', emsg, [data, "rt_d_w2p_msg_nc_sh"]]],
                                                ['if', ['==', hrc, 5], ['set!', emsg, [data, "rt_d_w2p_msg_nc_rst"]]],
                                                ['call-void', "rt_fatal_str", emsg]
                                            ],
                                            [ret, [nil]]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [plk, i64, ['sym-addr', "rt_peer_lock"]],
                                        [bkt, i64, ['and', ni, 255]],
                                        [bkts_i, i64, ['sym-addr', "rt_peer_buckets"]],
                                        [new_p, i64, 0]
                                    ],
                                    ['call-void', "rt_spin_lock", plk],
                                    ['call-void', "rt_w2p_tc_lock_set", 64],
                                    [
                                        'let',
                                        [[cur, i64, [loadx, i64, ['i64->ptr', bkts_i], bkt, 8, 0]]],
                                        [
                                            while,
                                            ['!=', cur, 0],
                                            ['if', ['==', [load, i64, ['i64->ptr', cur], 0], ni], [break]],
                                            ['set!', cur, [load, i64, ['i64->ptr', cur], 24]]
                                        ],
                                        [
                                            'if',
                                            ['!=', cur, 0],
                                            [
                                                progn,
                                                ['call-void', "rt_w2p_tc_lock_clr", 64],
                                                ['call-void', "rt_spin_unlock", plk],
                                                ['call-void', "rt_spin_lock", ['+', cur, 16]],
                                                [
                                                    'let',
                                                    [[old_fd, i64, ['load-acq', i64, ['i64->ptr', cur], 8]]],
                                                    ['store-rel', i64, ['i64->ptr', cur], 8, fd],
                                                    ['if', ['>=', old_fd, 0], ['sys-void', close, old_fd]]
                                                ],
                                                ['call-void', "rt_spin_unlock", ['+', cur, 16]],
                                                [ret, ['$alien:sym:true']]
                                            ]
                                        ],
                                        ['set!', new_p, [call, "rt_perm_alloc_try", 32]],
                                        [
                                            'if',
                                            ['==', new_p, 0],
                                            [
                                                progn,
                                                ['call-void', "rt_w2p_tc_lock_clr", 64],
                                                ['call-void', "rt_spin_unlock", plk],
                                                ['sys-void', close, fd],
                                                ['call-void', "rt_gc_oom"],
                                                [ret, [nil]]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[np, ptr, ['i64->ptr', new_p]]],
                                            [store, i64, np, 0, ni],
                                            ['store-rel', i64, np, 8, fd],
                                            [store, i64, np, 16, 0],
                                            [store, i64, np, 24, [loadx, i64, ['i64->ptr', bkts_i], bkt, 8, 0]],
                                            [storex, i64, ['i64->ptr', bkts_i], bkt, 8, 0, new_p]
                                        ],
                                        ['call-void', "rt_w2p_tc_lock_clr", 64],
                                        ['call-void', "rt_spin_unlock", plk],
                                        [ret, ['$alien:sym:true']]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Parallel authenticated TCP handshake, wire validation, and node transport routines.
xa_air_rt_w2p_tcp_routines() ->
    xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_tcp_part_01(),
            xa_air_rt_w2p_tcp_part_02(),
            xa_air_rt_w2p_tcp_part_03(),
            xa_air_rt_w2p_tcp_part_04(),
            xa_air_rt_w2p_tcp_part_05(),
            xa_air_rt_w2p_tcp_part_06(),
            xa_air_rt_w2p_tcp_part_07(),
            xa_air_rt_w2p_tcp_part_08(),
            xa_air_rt_w2p_tcp_part_09(),
            xa_air_rt_w2p_tcp_part_10()
        ]
    ).

%% Part 1 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_cap_of .. rt_w2p_pool_chunk_workers (2 routines).
% local
xa_air_rt_w2p_grow_part_01() ->
    [
        [
            routine,
            "rt_w2p_pool_cap_of",
            [[ncpu, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lim, i64, 7]],
                [impl, [static, ['set!', lim, 15]], [portable, [progn]]],
                [ret, ['if', ['<=', ncpu, 1], 1, ['if', ['>', ncpu, lim], lim, ['-', ncpu, 1]]]]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_chunk_workers",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cap, i64, [shr, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 8]]],
                [ret, ['if', ['>', cap, 15], 15, ['if', ['<', cap, 1], 1, cap]]]
            ]
        ]
    ].

%% Part 2 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_grow (1 routine).
% local
xa_air_rt_w2p_grow_part_02() ->
    [
        [
            routine,
            "rt_w2p_pool_grow",
            [[want, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [iv, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0]],
                    [cap, i64, [shr, iv, 8]],
                    [tgt, i64, ['if', ['<', want, cap], want, cap]]
                ],
                ['if', ['<=', tgt, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]], [ret]],
                [
                    'let',
                    [[plk, i64, ['sym-addr', "rt_pool_lock"]]],
                    ['call-void', "rt_spin_lock", plk],
                    [
                        'let-mv',
                        [[wsz0, i64], [mfl0, i64]],
                        [call, "rt_w2p_pool_nursery_sz"],
                        [
                            'let',
                            [
                                [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                [nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]],
                                [failed, i64, 0]
                            ],
                            [
                                while,
                                ['<', nw, tgt],
                                [
                                    'let',
                                    [
                                        [blk, i64, [sys, mmap, 0, 2228224, 3, 34, -1, 0]],
                                        [ns, i64, 0],
                                        [wsz, i64, wsz0],
                                        [mfl, i64, mfl0]
                                    ],
                                    ['if', ['or', ['<=', blk, 0], ['u>', blk, -4096]], [progn, ['set!', failed, 1], [break]]],
                                    [
                                        'if',
                                        ['<', [sys, mprotect, blk, 4096, 0], 0],
                                        [progn, ['sys-void', munmap, blk, 2228224], ['set!', failed, 1], [break]]
                                    ],
                                    ['set!', ns, [sys, mmap, 0, wsz, 3, mfl, -1, 0]],
                                    [
                                        'if',
                                        ['and', ['or', ['<=', ns, 0], ['u>', ns, -4096]], ['!=', mfl, 34]],
                                        [progn, ['set!', wsz, 16777216], ['set!', mfl, 34], ['set!', ns, [sys, mmap, 0, wsz, 3, 34, -1, 0]]]
                                    ],
                                    [
                                        'if',
                                        ['or', ['<=', ns, 0], ['u>', ns, -4096]],
                                        [progn, ['sys-void', munmap, blk, 2228224], ['set!', failed, 1], [break]]
                                    ],
                                    ['if', ['==', mfl, 16418], ['call-void', "rt_w1s_thp_hint", ns, wsz, 0]],
                                    [
                                        'let',
                                        [[os, i64, 0], [oe, i64, 0]],
                                        [
                                            'if',
                                            ['==', mfl, 16418],
                                            [
                                                'let*',
                                                [[osz, i64, [shl, wsz, 1]], [om, i64, [sys, mmap, 0, osz, 3, 16418, -1, 0]]],
                                                [
                                                    'if',
                                                    ['and', ['>', om, 0], ['u<=', om, -4096]],
                                                    [progn, ['set!', os, om], ['set!', oe, ['+', om, osz]]]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [lid, i64, [call, "rt_w2p_alloc_local_id"]],
                                                [tc, i64, ['+', blk, 2097152]],
                                                [tp, ptr, ['i64->ptr', tc]]
                                            ],
                                            [store, i64, tp, 0, tc],
                                            [store, i64, tp, 8, ['or', [shl, nid, 32], ['and', lid, 4294967295]]],
                                            [store, i64, tp, 16, ns],
                                            [store, i64, tp, 24, ['+', ns, wsz]],
                                            [store, i64, tp, 32, wsz],
                                            [store, i64, tp, 40, os],
                                            [store, i64, tp, 48, oe],
                                            [store, i64, tp, 56, os],
                                            [store, i64, tp, 64, 0],
                                            [store, i64, tp, 72, 0],
                                            [store, i64, tp, 80, wsz],
                                            [store, i64, tp, 120, 0],
                                            [store, i64, tp, 136, 0],
                                            [store, val, tp, 232, [nil]],
                                            [store, val, tp, 240, [nil]],
                                            [store, val, tp, 248, [nil]],
                                            [store, val, tp, 256, [nil]],
                                            [store, i64, tp, 272, 2],
                                            [store, i64, tp, 504, ['+', blk, 131072]],
                                            [store, val, tp, 65480, [nil]],
                                            [store, i64, tp, 69648, 0],
                                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, ['+', nw, 1]],
                                            [
                                                'let',
                                                [[tid, i64, 0]],
                                                [
                                                    impl,
                                                    [
                                                        apple,
                                                        [
                                                            'let*',
                                                            [
                                                                [hout, i64, ['ptr->i64', [alloca, 8]]],
                                                                [
                                                                    rc,
                                                                    i64,
                                                                    [call, "rt_pal_thread_spawn_tc_lib", ['sym-addr', "rt_pool_worker_entry"], 0, tc, hout, 0]
                                                                ]
                                                            ],
                                                            [
                                                                'set!',
                                                                tid,
                                                                [
                                                                    'if',
                                                                    ['<', rc, 0],
                                                                    rc,
                                                                    [
                                                                        'if',
                                                                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0],
                                                                        0,
                                                                        ['or', [load, i64, ['i64->ptr', hout], 0], [shl, 1, 63]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        android,
                                                        [
                                                            'let*',
                                                            [
                                                                [hout, i64, ['ptr->i64', [alloca, 8]]],
                                                                [rc, i64, [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_pool_worker_entry"], 0, tc, hout]]
                                                            ],
                                                            ['set!', tid, ['if', ['<', rc, 0], rc, [load, i64, ['i64->ptr', hout], 0]]]
                                                        ]
                                                    ],
                                                    [
                                                        portable,
                                                        [
                                                            'set!',
                                                            tid,
                                                            [call, "rt_pal_spawn_thread", ['sym-addr', "rt_pool_worker_entry"], 0, blk, 2097152, tc, 0]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['u>', tid, -4096],
                                                    [
                                                        progn,
                                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, nw],
                                                        ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['sys-void', munmap, os, ['-', oe, os]]],
                                                        ['sys-void', munmap, ns, wsz],
                                                        ['sys-void', munmap, blk, 2228224],
                                                        ['set!', failed, 1],
                                                        [break]
                                                    ]
                                                ],
                                                [
                                                    impl,
                                                    [static, [progn]],
                                                    [
                                                        linux,
                                                        [
                                                            'let',
                                                            [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, nw, 4]]]]],
                                                            [store, i64, ep, 0, tid],
                                                            [store, i64, ep, 8, tc]
                                                        ]
                                                    ],
                                                    [
                                                        android,
                                                        [
                                                            'let',
                                                            [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, nw, 4]]]]],
                                                            [store, i64, ep, 0, tid],
                                                            [store, i64, ep, 8, tc]
                                                        ]
                                                    ],
                                                    [
                                                        apple,
                                                        [
                                                            'if',
                                                            ['!=', tid, 0],
                                                            [
                                                                'let',
                                                                [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, nw, 4]]]]],
                                                                [store, i64, ep, 0, tid],
                                                                [store, i64, ep, 8, tc]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', nw, ['+', nw, 1]]
                                ]
                            ],
                            [
                                'if',
                                ['!=', failed, 0],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, ['or', 1, [shl, nw, 8]]]
                            ],
                            ['call-void', "rt_spin_unlock", plk]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 3 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_park_trim (1 routine).
% local
xa_air_rt_w2p_grow_part_03() ->
    [
        [
            routine,
            "rt_w2p_pool_park_trim",
            [[trim_gen, i64], [gen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [impl, [static, [progn]], [portable, [ret, -1]]],
            ['if', ['or', ['<', trim_gen, 0], ['==', trim_gen, gen]], [ret, trim_gen]],
            ['if', ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0], [ret, -1]],
            [
                'let*',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [os, i64, ['tc-load', 'old-start']],
                    [oe, i64, ['tc-load', 'old-end']],
                    [ks, i64, ['and', ['+', ns, 3145727], -2097152]],
                    [nlen, i64, ['and', ['-', ne, ks], -4096]],
                    [olen, i64, ['and', ['-', oe, os], -4096]]
                ],
                ['if', ['==', ns, 0], [ret, -1]],
                [
                    'if',
                    ['and', ['u>', ne, ks], ['>', nlen, 0]],
                    ['if', ['!=', [sys, madvise, ks, nlen, 4], 0], [ret, -1]]
                ],
                [
                    'if',
                    ['and', ['!=', os, 0], ['u>', oe, os], ['>', olen, 0]],
                    ['if', ['!=', [sys, madvise, os, olen, 4], 0], [ret, -1]]
                ],
                ['call-void', "rt_w2p_poa_drop", ['+', ['tc-load', base], 69952]],
                [ret, gen]
            ]
        ]
    ].

%% Returns Wave 2 Parallel dynamic work-steal pool growth and idle worker parking routines.
xa_air_rt_w2p_pool_grow_routines() ->
    xa_air_rt_w2p_concat([xa_air_rt_w2p_grow_part_01(), xa_air_rt_w2p_grow_part_02(), xa_air_rt_w2p_grow_part_03()]).

