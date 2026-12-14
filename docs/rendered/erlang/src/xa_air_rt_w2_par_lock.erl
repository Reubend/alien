% [Alien pure view (erlang) | 28 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w2p_lock_codec_routines/0]).

%% Part 1 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_spin_lock .. rt_w2p_tc_lock_clr (4 routines).
% local
xa_air_rt_w2p_lock_part_01() ->
    [
        [
            routine,
            "rt_spin_lock",
            [[lock_ptr, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[lp, ptr, ['i64->ptr', lock_ptr]]],
                ['if', ['==', [xchg, i64, lp, 0, 1], 0], [ret]],
                [
                    while,
                    ['==', 1, 1],
                    [while, ['!=', ['load-acq', i64, lp, 0], 0], ['spin-hint']],
                    ['if', ['==', [xchg, i64, lp, 0, 1], 0], [ret]]
                ]
            ]
        ],
        [
            routine,
            "rt_spin_unlock",
            [[lock_ptr, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['store-rel', i64, ['i64->ptr', lock_ptr], 0, 0]
        ],
        [
            routine,
            "rt_w2p_tc_lock_set",
            [[bit, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[lp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                [store, i64, lp, 0, ['or', [load, i64, lp, 0], bit]]
            ]
        ],
        [
            routine,
            "rt_w2p_tc_lock_clr",
            [[bit, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[lp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                [store, i64, lp, 0, ['and', [load, i64, lp, 0], ['xor', -1, bit]]]
            ]
        ]
    ].

%% Part 2 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_perm_alloc_try .. rt_perm_alloc (2 routines).
% local
xa_air_rt_w2p_lock_part_02() ->
    [
        [
            routine,
            "rt_perm_alloc_try",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [ret, 0]],
            [
                'let*',
                [
                    [sz, i64, ['if', ['<=', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                    [tc, i64, ['tc-load', base]],
                    [sb, i64, [load, i64, ['i64->ptr', ['+', tc, 320]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', sb, 2], ['u<=', sz, 4096]],
                    [
                        'let',
                        [
                            [tp, i64, [load, i64, ['i64->ptr', ['+', tc, 69936]], 0]],
                            [te, i64, [load, i64, ['i64->ptr', ['+', tc, 69944]], 0]]
                        ],
                        [
                            'if',
                            ['and', ['u<=', tp, te], ['u<=', sz, ['-', te, tp]]],
                            [progn, [store, i64, ['i64->ptr', ['+', tc, 69936]], 0, ['+', tp, sz]], [ret, tp]]
                        ],
                        [
                            'let*',
                            [
                                [laddr, i64, ['sym-addr', "rt_perm_lock"]],
                                [lp, ptr, ['i64->ptr', laddr]],
                                [tlp, ptr, ['i64->ptr', ['+', tc, 432]]]
                            ],
                            ['if', ['!=', [xchg, i64, lp, 0, 1], 0], ['call-void', "rt_spin_lock", laddr]],
                            [store, i64, tlp, 0, ['or', [load, i64, tlp, 0], 1]],
                            [
                                'let*',
                                [
                                    [pp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]]],
                                    [pe_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_end"]]],
                                    [p, i64, [load, i64, pp_addr, 0]],
                                    [pend, i64, [load, i64, pe_addr, 0]]
                                ],
                                [
                                    'if',
                                    ['u>', ['+', p, 32768], pend],
                                    [
                                        'let',
                                        [[m, i64, [sys, mmap, 0, 8388608, 3, 34, -1, 0]]],
                                        [
                                            'if',
                                            ['or', ['<=', m, 0], ['u>', m, -4096]],
                                            [
                                                progn,
                                                [store, i64, tlp, 0, ['and', [load, i64, tlp, 0], -2]],
                                                ['store-rel', i64, lp, 0, 0],
                                                [ret, 0]
                                            ]
                                        ],
                                        [
                                            impl,
                                            [static, ['set!', p, m], ['set!', pend, ['+', m, 8388608]], [store, i64, pe_addr, 0, pend]],
                                            [
                                                portable,
                                                [
                                                    'let',
                                                    [[hp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]]]],
                                                    [store, i64, ['i64->ptr', m], 0, [load, i64, hp_addr, 0]],
                                                    [store, i64, ['i64->ptr', m], 8, 8388608],
                                                    [store, i64, hp_addr, 0, m]
                                                ],
                                                ['set!', p, ['+', m, 16]],
                                                ['set!', pend, ['+', m, 8388608]],
                                                [store, i64, pe_addr, 0, pend]
                                            ]
                                        ]
                                    ]
                                ],
                                [store, i64, pp_addr, 0, ['+', p, 32768]],
                                [store, i64, tlp, 0, ['and', [load, i64, tlp, 0], -2]],
                                ['store-rel', i64, lp, 0, 0],
                                [store, i64, ['i64->ptr', ['+', tc, 69936]], 0, ['+', p, sz]],
                                [store, i64, ['i64->ptr', ['+', tc, 69944]], 0, ['+', p, 32768]],
                                [ret, p]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [cur_hp, i64, ['hp-get']],
                            [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]],
                            [used, i64, ['if', ['u>', cur_hp, sbhp], ['-', cur_hp, sbhp], 0]],
                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                        ],
                        [
                            'if',
                            ['or', ['u>', used, mlft], ['u>', sz, ['-', mlft, used]]],
                            [progn, ['call-void', "rt_sandbox_mem_err"], [ret, 0]]
                        ],
                        [
                            'let*',
                            [
                                [nrem, i64, ['-', ['-', mlft, used], sz]],
                                [orig_hl, i64, [load, i64, ['i64->ptr', ['+', tc, 368]], 0]],
                                [avail, i64, ['if', ['u>=', orig_hl, cur_hp], ['-', orig_hl, cur_hp], 0]]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 336]], 0, nrem],
                            [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp],
                            [store, i64, ['i64->ptr', ['+', tc, 416]], 0, cur_hp],
                            ['hl-set', ['if', ['u<', nrem, avail], ['+', cur_hp, nrem], orig_hl]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [laddr, i64, ['sym-addr', "rt_perm_lock"]],
                        [lp, ptr, ['i64->ptr', laddr]],
                        [tlp, ptr, ['i64->ptr', ['+', tc, 432]]]
                    ],
                    ['if', ['!=', [xchg, i64, lp, 0, 1], 0], ['call-void', "rt_spin_lock", laddr]],
                    [store, i64, tlp, 0, ['or', [load, i64, tlp, 0], 1]],
                    [
                        'let*',
                        [
                            [pp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]]],
                            [pe_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_end"]]],
                            [p, i64, [load, i64, pp_addr, 0]],
                            [pend, i64, [load, i64, pe_addr, 0]]
                        ],
                        [
                            'if',
                            ['u>', ['+', p, sz], pend],
                            [
                                'let*',
                                [
                                    [need, i64, ['+', sz, 16]],
                                    [chunk, i64, ['if', ['u<', need, 8388608], 8388608, ['and', ['+', need, 4095], -4096]]],
                                    [m, i64, [sys, mmap, 0, chunk, 3, 34, -1, 0]]
                                ],
                                [
                                    'if',
                                    ['or', ['<=', m, 0], ['u>', m, -4096]],
                                    [
                                        progn,
                                        [store, i64, tlp, 0, ['and', [load, i64, tlp, 0], -2]],
                                        ['store-rel', i64, lp, 0, 0],
                                        [ret, 0]
                                    ]
                                ],
                                [
                                    impl,
                                    [static, ['set!', p, m], ['set!', pend, ['+', m, chunk]], [store, i64, pe_addr, 0, pend]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[hp_addr, ptr, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]]]],
                                            [store, i64, ['i64->ptr', m], 0, [load, i64, hp_addr, 0]],
                                            [store, i64, ['i64->ptr', m], 8, chunk],
                                            [store, i64, hp_addr, 0, m]
                                        ],
                                        ['set!', p, ['+', m, 16]],
                                        ['set!', pend, ['+', m, chunk]],
                                        [store, i64, pe_addr, 0, pend]
                                    ]
                                ]
                            ]
                        ],
                        [store, i64, pp_addr, 0, ['+', p, sz]],
                        [store, i64, tlp, 0, ['and', [load, i64, tlp, 0], -2]],
                        ['store-rel', i64, lp, 0, 0],
                        [ret, p]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_perm_alloc",
            [[nbytes, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', nbytes, 536870912], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
            [
                'let',
                [[p, i64, [call, "rt_perm_alloc_try", nbytes]]],
                ['if', ['==', p, 0], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
                [ret, p]
            ]
        ]
    ].

%% Part 3 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_local_id .. rt_w2p_perm_alloc_sym (8 routines).
% local
xa_air_rt_w2p_lock_part_03() ->
    [
        [
            routine,
            "rt_w2p_alloc_local_id",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ap, ptr, ['i64->ptr', ['sym-addr', "rt_next_local_id"]]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [cur, i64, ['load-acq', i64, ap, 0]],
                            [base, i64, ['if', ['<', cur, 2], 2, cur]],
                            [nxt, i64, ['+', base, 1]]
                        ],
                        ['let-mv', [[old, i64], [ok, b1]], [cas, i64, ap, 0, cur, nxt], ['if', ok, [ret, base]]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_semi_sz",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0]]],
                [ret, ['if', ['<=', s, 0], 33554432, s]]
            ]
        ],
        [
            routine,
            "rt_w2p_sym_find_range",
            [[cur_in, i64], [stop, i64], [src_bytes, i64], [slen, i64], [h, i64], [downcase_src, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [
                    [m80, i64, -9187201950435737472],
                    [c3f, i64, 4557430888798830399],
                    [c25, i64, 2676586395008836901],
                    [cur, i64, cur_in]
                ],
                [
                    while,
                    ['and', ['!=', cur, 0], ['!=', cur, stop]],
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
                                    [[sb, i64, ['+', no, 16]], [k, i64, 0], [ok, i64, 1]],
                                    [
                                        while,
                                        ['<=', ['+', k, 8], slen],
                                        [
                                            'let',
                                            [
                                                [q1, i64, [load, i64, ['i64->ptr', ['+', src_bytes, k]], 0]],
                                                [q2, i64, [load, i64, ['i64->ptr', ['+', sb, k]], 0]]
                                            ],
                                            [
                                                'if',
                                                ['!=', q1, q2],
                                                [
                                                    'if',
                                                    ['and', ['!=', downcase_src, 0], ['==', ['and', q1, m80], 0]],
                                                    [
                                                        'let',
                                                        [[up, i64, ['and', ['xor', ['+', q1, c3f], ['+', q1, c25]], m80]]],
                                                        ['if', ['!=', ['or', q1, [shr, up, 2]], q2], [progn, ['set!', ok, 0], [break]]]
                                                    ],
                                                    ['if', ['==', downcase_src, 0], [progn, ['set!', ok, 0], [break]], [break]]
                                                ]
                                            ]
                                        ],
                                        ['set!', k, ['+', k, 8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ok, 0],
                                        [
                                            while,
                                            ['<', k, slen],
                                            [
                                                'let',
                                                [
                                                    [c1, i64, [zext, i64, [load, i8, ['i64->ptr', src_bytes], k]]],
                                                    [c2, i64, [zext, i64, [load, i8, ['i64->ptr', sb], k]]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', c1, c2],
                                                    [
                                                        'if',
                                                        ['or', ['==', downcase_src, 0], ['u>=', ['-', c1, 65], 26], ['!=', ['+', c1, 32], c2]],
                                                        [progn, ['set!', ok, 0], [break]]
                                                    ]
                                                ],
                                                ['set!', k, ['+', k, 1]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['!=', ok, 0], [ret, ['i64->val', ['or', cur, 3]]]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 24]]
                ],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_w2p_sym_find_bucket",
            [[bkt, i64], [src_bytes, i64], [slen, i64], [h, i64], [downcase_src, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [
                    [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                    [cur, i64, ['load-acq', i64, ['i64->ptr', ['+', bkts, [shl, bkt, 3]]], 0]]
                ],
                [tailcall, "rt_w2p_sym_find_range", cur, 0, src_bytes, slen, h, downcase_src]
            ]
        ],
        [
            routine,
            "rt_w2p_copy_lower",
            [[dst, i64], [buf, i64], [slen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [m80, i64, -9187201950435737472],
                    [c3f, i64, 4557430888798830399],
                    [c25, i64, 2676586395008836901],
                    [j, i64, 0]
                ],
                [
                    while,
                    ['<=', ['+', j, 8], slen],
                    [
                        'let',
                        [[w, i64, [load, i64, ['i64->ptr', ['+', buf, j]], 0]]],
                        [
                            'if',
                            ['==', ['and', w, m80], 0],
                            [
                                'let',
                                [[up, i64, ['and', ['xor', ['+', w, c3f], ['+', w, c25]], m80]]],
                                [store, i64, ['i64->ptr', ['+', dst, j]], 0, ['or', w, [shr, up, 2]]]
                            ],
                            [
                                'let',
                                [[e8, i64, ['+', j, 8]], [k, i64, j]],
                                [
                                    while,
                                    ['<', k, e8],
                                    [
                                        'let',
                                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', buf], k]]]],
                                        ['if', ['u<', ['-', c, 65], 26], ['set!', c, ['+', c, 32]]],
                                        [store, i8, ['i64->ptr', dst], k, [trunc, i8, c]],
                                        ['set!', k, ['+', k, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', j, ['+', j, 8]]
                ],
                [
                    while,
                    ['<', j, slen],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', buf], j]]]],
                        ['if', ['u<', ['-', c, 65], 26], ['set!', c, ['+', c, 32]]],
                        [store, i8, ['i64->ptr', dst], j, [trunc, i8, c]],
                        ['set!', j, ['+', j, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_perm_sym_str_ptr",
            [[buf, i64], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stot, i64, ['and', ['+', ['+', 16, slen], 8], -8]],
                    [sp, i64, [call, "rt_perm_alloc", stot]],
                    [spp, ptr, ['i64->ptr', sp]]
                ],
                ['if', ['==', sp, 0], [ret, 0]],
                [store, i64, spp, 0, ['or', [shl, stot, 8], 16]],
                [store, i64, spp, 8, slen],
                ['call-void', "rt_w2p_copy_lower", ['+', sp, 16], buf, slen],
                [store, i8, ['i64->ptr', ['+', sp, 16]], slen, [trunc, i8, 0]],
                [ret, sp]
            ]
        ],
        [
            routine,
            "rt_w2p_perm_sym_str",
            [[s, val], [slen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[os3, i64, ['-', ['val->i64', s], 2]]],
                [tailcall, "rt_w2p_perm_sym_str_ptr", ['+', os3, 16], slen]
            ]
        ],
        [
            routine,
            "rt_w2p_perm_alloc_sym",
            [[tot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['u<=', tot, 64],
                [
                    'let*',
                    [[tc, i64, ['tc-load', base]], [sb, i64, [load, i64, ['i64->ptr', ['+', tc, 320]], 0]]],
                    [
                        'if',
                        ['!=', sb, 2],
                        [
                            'let*',
                            [
                                [tp, i64, [load, i64, ['i64->ptr', ['+', tc, 69936]], 0]],
                                [te, i64, [load, i64, ['i64->ptr', ['+', tc, 69944]], 0]],
                                [ap, i64, ['and', ['+', tp, 63], -64]]
                            ],
                            [
                                'if',
                                ['and', ['u>=', ap, tp], ['u<=', ['+', ap, 64], te]],
                                [progn, [store, i64, ['i64->ptr', ['+', tc, 69936]], 0, ['+', ap, 64]], [ret, ap]]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_perm_alloc", tot]
        ]
    ].

%% Part 4 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_intern_buf_miss (1 routine).
% local
xa_air_rt_w2p_lock_part_04() ->
    [
        [
            routine,
            "rt_intern_buf_miss",
            [[buf, i64], [n, i64], [bkt, i64], [h, i64]],
            '->',
            [val],
            [
                'if',
                ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                [
                    'let*',
                    [
                        [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                        [slot_a, i64, ['+', bkts, [shl, bkt, 3]]],
                        [head0, i64, ['load-acq', i64, ['i64->ptr', slot_a], 0]]
                    ],
                    [
                        'if',
                        ['!=', head0, 0],
                        [
                            'let',
                            [[found, val, [call, "rt_w2p_sym_find_range", head0, 0, buf, n, h, 1]]],
                            ['if', ['!=', ['val->i64', found], 7], [ret, found]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [stot, i64, ['and', ['+', ['+', 16, n], 8], -8]],
                            [np, i64, [call, "rt_w2p_perm_alloc_sym", ['+', 32, stot]]]
                        ],
                        ['if', ['==', np, 0], [ret, [nil]]],
                        [
                            'let',
                            [[sp, i64, ['+', np, 32]]],
                            [store, i64, ['i64->ptr', sp], 0, ['or', [shl, stot, 8], 16]],
                            [store, i64, ['i64->ptr', sp], 8, n],
                            ['call-void', "rt_w2p_copy_lower", ['+', sp, 16], buf, n],
                            [store, i8, ['i64->ptr', ['+', sp, 16]], n, [trunc, i8, 0]],
                            [store, i64, ['i64->ptr', np], 0, 8216],
                            [store, val, ['i64->ptr', np], 8, ['i64->val', ['or', sp, 2]]],
                            [store, i64, ['i64->ptr', np], 16, h],
                            [
                                'let',
                                [[head, i64, head0], [checked, i64, head0]],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'if',
                                        ['!=', head, checked],
                                        [
                                            'let',
                                            [[f2, val, [call, "rt_w2p_sym_find_range", head, checked, buf, n, h, 1]]],
                                            ['if', ['!=', ['val->i64', f2], 7], [ret, f2]],
                                            ['set!', checked, head]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', np], 24, head],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', slot_a], 0, head, np],
                                        ['if', ok, [ret, ['i64->val', ['or', np, 3]]]],
                                        ['set!', head, old]
                                    ]
                                ]
                            ],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['>', ['tc-load', 'arena-depth'], 0],
                [
                    'let*',
                    [
                        [stot, i64, ['and', ['+', ['+', 16, n], 8], -8]],
                        [np, i64, [call, "rt_w2p_perm_alloc_sym", ['+', 32, stot]]]
                    ],
                    ['if', ['==', np, 0], [ret, [nil]]],
                    [
                        'let*',
                        [
                            [sp, i64, ['+', np, 32]],
                            [spp, ptr, ['i64->ptr', sp]],
                            [npp, ptr, ['i64->ptr', np]],
                            [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                            [slot_a, i64, ['+', bkts, [shl, bkt, 3]]],
                            [head, i64, [load, i64, ['i64->ptr', slot_a], 0]]
                        ],
                        [store, i64, spp, 0, ['or', [shl, stot, 8], 16]],
                        [store, i64, spp, 8, n],
                        ['call-void', "rt_w2p_copy_lower", ['+', sp, 16], buf, n],
                        [store, i8, ['i64->ptr', ['+', sp, 16]], n, [trunc, i8, 0]],
                        [store, i64, npp, 0, 8216],
                        [store, val, npp, 8, ['i64->val', ['or', sp, 2]]],
                        [store, i64, npp, 16, h],
                        [store, i64, npp, 24, head],
                        ['store-rel', i64, ['i64->ptr', slot_a], 0, np],
                        [ret, ['i64->val', ['or', np, 3]]]
                    ]
                ]
            ],
            [
                'let',
                [[nm, val, [data, "rt_d_empty"]]],
                [
                    'if',
                    ['>', n, 0],
                    [
                        'if',
                        ['<=', n, 512],
                        [
                            'let',
                            [[tmp_i, i64, ['ptr->i64', [alloca, 512]]]],
                            ['call-void', "rt_w2p_copy_lower", tmp_i, buf, n],
                            ['set!', nm, [call, "rt_str_alloc", n]],
                            [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', nm], 2], 16]], ['i64->ptr', tmp_i], n]
                        ],
                        [
                            progn,
                            [
                                'let',
                                [
                                    [ns, i64, ['tc-load', 'nursery-start']],
                                    [ne, i64, ['tc-load', 'nursery-end']],
                                    [os, i64, ['tc-load', 'old-start']],
                                    [oe, i64, ['tc-load', 'old-end']]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['and', ['!=', ns, 0], ['u>=', buf, ns], ['u<', buf, ne]],
                                        ['and', ['!=', os, 0], ['u>=', buf, os], ['u<', buf, oe]]
                                    ],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_intern_heap"]]
                                ]
                            ],
                            ['set!', nm, [call, "rt_str_alloc", n]],
                            ['call-void', "rt_w2p_copy_lower", ['+', ['-', ['val->i64', nm], 2], 16], buf, n]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [p, i64, [call, "rt_alloc", 32]],
                        [pp, ptr, ['i64->ptr', p]],
                        [slot_a, i64, ['+', [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0], [shl, bkt, 3]]],
                        [head, i64, [load, i64, ['i64->ptr', slot_a], 0]]
                    ],
                    [store, i64, pp, 0, 8216],
                    [store, val, pp, 8, nm],
                    [store, i64, pp, 16, h],
                    [store, i64, pp, 24, head],
                    ['call-void', "rt_rem_slot", ['+', p, 8], ['val->i64', nm]],
                    ['store-rel', i64, ['i64->ptr', slot_a], 0, p],
                    ['call-void', "rt_w2p_sym_young", bkt],
                    [ret, ['i64->val', ['or', p, 3]]]
                ]
            ]
        ]
    ].

%% Part 5 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enter_multicore (1 routine).
% local
xa_air_rt_w2p_lock_part_05() ->
    [
        [
            routine,
            "rt_w2p_enter_multicore",
            nil,
            '->',
            nil,
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0], [ret]],
            [
                'let',
                [[slk, i64, ['sym-addr', "rt_sym_lock"]], [sb_mc, i64, [call, "rt_w2s_freeze_enter"]]],
                ['call-void', "rt_spin_lock", slk],
                ['call-void', "rt_w2p_tc_lock_set", 2],
                [
                    'if',
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                    [
                        progn,
                        ['call-void', "rt_w2p_tc_lock_clr", 2],
                        ['call-void', "rt_spin_unlock", slk],
                        [tailcall, "rt_w2s_freeze_leave", sb_mc, 0]
                    ]
                ],
                [
                    'if',
                    ['and', ['==', ['tc-load', 'weak-sym-dirty'], 0], ['==', ['tc-load', 'weak-sym-head'], 0]],
                    [
                        progn,
                        [
                            'let',
                            [[bkts0, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]], [poff, i64, 0]],
                            [
                                while,
                                ['<', poff, 131072],
                                ['let', [[p, ptr, ['i64->ptr', ['+', bkts0, poff]]]], [store, i64, p, 0, [load, i64, p, 0]]],
                                ['set!', poff, ['+', poff, 4096]]
                            ]
                        ],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0, 1],
                        ['call-void', "rt_w2p_tc_lock_clr", 2],
                        ['call-void', "rt_spin_unlock", slk],
                        [tailcall, "rt_w2s_freeze_leave", sb_mc, [call, "rt_w2s_freeze_chain_gc"]]
                    ]
                ],
                [
                    'let',
                    [
                        [bkts, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]],
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ne, i64, ['tc-load', 'nursery-end']],
                        [os, i64, ['tc-load', 'old-start']],
                        [oe, i64, ['tc-load', 'old-end']],
                        [need_gc, i64, 0],
                        [bkt, i64, 0]
                    ],
                    [
                        while,
                        ['<', bkt, 16384],
                        [
                            'let*',
                            [[pa, i64, ['+', bkts, [shl, bkt, 3]]], [cur, i64, [load, i64, ['i64->ptr', pa], 0]]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let*',
                                    [
                                        [nxt, i64, [load, i64, ['i64->ptr', cur], 24]],
                                        [h, i64, [load, i64, ['i64->ptr', cur], 16]],
                                        [in_n, b1, ['and', ['!=', ns, 0], ['u>=', cur, ns], ['u<', cur, ne]]],
                                        [in_o, b1, ['and', ['!=', os, 0], ['u>=', cur, os], ['u<', cur, oe]]]
                                    ],
                                    [
                                        'if',
                                        ['or', in_n, in_o],
                                        [
                                            'let*',
                                            [
                                                [nv, i64, [load, i64, ['i64->ptr', cur], 8]],
                                                [fnv, i64, [call, "rt_w1s_freeze_val", nv]],
                                                [np, i64, [call, "rt_perm_alloc", 32]],
                                                [npp, ptr, ['i64->ptr', np]]
                                            ],
                                            [
                                                'if',
                                                ['!=', np, 0],
                                                [
                                                    progn,
                                                    [store, i64, npp, 0, 8216],
                                                    [store, i64, npp, 8, fnv],
                                                    [store, i64, npp, 16, h],
                                                    [store, i64, npp, 24, nxt],
                                                    [store, i64, ['i64->ptr', pa], 0, np],
                                                    [store, i64, ['i64->ptr', cur], 0, ['or', np, 1]],
                                                    ['set!', pa, ['+', np, 24]],
                                                    ['set!', need_gc, 1]
                                                ],
                                                ['set!', pa, ['+', cur, 24]]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [[nv, i64, [load, i64, ['i64->ptr', cur], 8]], [fnv, i64, [call, "rt_w1s_freeze_val", nv]]],
                                            ['if', ['!=', fnv, nv], [progn, [store, i64, ['i64->ptr', cur], 8, fnv], ['set!', need_gc, 1]]],
                                            ['set!', pa, ['+', cur, 24]]
                                        ]
                                    ],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ],
                        ['set!', bkt, ['+', bkt, 1]]
                    ],
                    [
                        'let',
                        [[wcur, i64, ['tc-load', 'weak-sym-head']]],
                        [
                            while,
                            ['!=', wcur, 0],
                            [
                                'let*',
                                [
                                    [nxt, i64, [load, i64, ['i64->ptr', wcur], 24]],
                                    [h, i64, [load, i64, ['i64->ptr', wcur], 16]],
                                    [wbkt, i64, ['and', h, 16383]],
                                    [in_n, b1, ['and', ['!=', ns, 0], ['u>=', wcur, ns], ['u<', wcur, ne]]],
                                    [in_o, b1, ['and', ['!=', os, 0], ['u>=', wcur, os], ['u<', wcur, oe]]]
                                ],
                                [
                                    'if',
                                    ['or', in_n, in_o],
                                    [
                                        'let*',
                                        [
                                            [nv, i64, [load, i64, ['i64->ptr', wcur], 8]],
                                            [fnv, i64, [call, "rt_w1s_freeze_val", nv]],
                                            [np, i64, [call, "rt_perm_alloc", 32]],
                                            [npp, ptr, ['i64->ptr', np]],
                                            [head, i64, [loadx, i64, ['i64->ptr', bkts], wbkt, 8, 0]]
                                        ],
                                        [
                                            'if',
                                            ['!=', np, 0],
                                            [
                                                progn,
                                                [store, i64, npp, 0, 8216],
                                                [store, i64, npp, 8, fnv],
                                                [store, i64, npp, 16, h],
                                                [store, i64, npp, 24, head],
                                                [storex, i64, ['i64->ptr', bkts], wbkt, 8, 0, np],
                                                [store, i64, ['i64->ptr', wcur], 0, ['or', np, 1]],
                                                ['set!', need_gc, 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [nv, i64, [load, i64, ['i64->ptr', wcur], 8]],
                                            [fnv, i64, [call, "rt_w1s_freeze_val", nv]],
                                            [head, i64, [loadx, i64, ['i64->ptr', bkts], wbkt, 8, 0]]
                                        ],
                                        ['if', ['!=', fnv, nv], ['set!', need_gc, 1]],
                                        [store, i64, ['i64->ptr', wcur], 8, fnv],
                                        [store, i64, ['i64->ptr', wcur], 24, head],
                                        [storex, i64, ['i64->ptr', bkts], wbkt, 8, 0, wcur]
                                    ]
                                ],
                                ['set!', wcur, nxt]
                            ]
                        ],
                        ['tc-store', 'weak-sym-head', 0],
                        ['call-void', "rt_w2p_sym_young_clear"]
                    ],
                    [
                        'let',
                        [[poff, i64, 0]],
                        [
                            while,
                            ['<', poff, 131072],
                            ['let', [[p, ptr, ['i64->ptr', ['+', bkts, poff]]]], [store, i64, p, 0, [load, i64, p, 0]]],
                            ['set!', poff, ['+', poff, 4096]]
                        ]
                    ],
                    [
                        'let',
                        [[tc_mc, i64, ['tc-load', base]]],
                        [store, i64, ['i64->ptr', ['+', tc_mc, 73712]], 0, -1],
                        [store, i64, ['i64->ptr', ['+', tc_mc, 73720]], 0, -1]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0, 1],
                    ['call-void', "rt_w2p_tc_lock_clr", 2],
                    ['call-void', "rt_spin_unlock", slk],
                    [
                        'let',
                        [[gc_mc, i64, ['or', [call, "rt_w2s_freeze_chain_roots"], need_gc]]],
                        ['if', ['!=', gc_mc, 0], [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_entry"]]],
                        [tailcall, "rt_w2s_freeze_leave", sb_mc, gc_mc]
                    ]
                ]
            ]
        ]
    ].

%% Part 6 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_thread_tc .. rt_w2p_dead_push (2 routines).
% local
xa_air_rt_w2p_lock_part_06() ->
    [
        [
            routine,
            "rt_w2p_alloc_thread_tc",
            [
                [local_id, i64],
                [kind, i64],
                [nursery_sz, i64],
                [stack_guard, i64],
                [cap_base, i64],
                [cap_bump, i64],
                [cap_end, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tc, i64, [sys, mmap, 0, 131072, 3, 34, -1, 0]]],
                ['if', ['or', ['<=', tc, 0], ['u>', tc, -4096]], [ret, 0]],
                [
                    'let',
                    [
                        [ns, i64, 0],
                        [ne, i64, 0],
                        [os, i64, cap_base],
                        [oe, i64, cap_end],
                        [ob, i64, cap_bump],
                        [rb, i64, 0],
                        [rcap, i64, 0]
                    ],
                    [
                        'if',
                        ['>', nursery_sz, 0],
                        [
                            progn,
                            ['set!', ns, [sys, mmap, 0, nursery_sz, 3, 34, -1, 0]],
                            [
                                'if',
                                ['or', ['<=', ns, 0], ['u>', ns, -4096]],
                                [progn, ['sys-void', munmap, tc, 131072], [ret, 0]]
                            ],
                            ['set!', ne, ['+', ns, nursery_sz]],
                            [
                                'let',
                                [[rbytes, i64, ['if', ['==', kind, 2], 16384, 4096]]],
                                ['set!', rcap, [shr, rbytes, 3]],
                                ['set!', rb, [sys, mmap, 0, rbytes, 3, 34, -1, 0]],
                                [
                                    'if',
                                    ['or', ['<=', rb, 0], ['u>', rb, -4096]],
                                    [progn, ['sys-void', munmap, ns, nursery_sz], ['sys-void', munmap, tc, 131072], [ret, 0]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [
                            [tp, ptr, ['i64->ptr', tc]],
                            [nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                        ],
                        [store, i64, tp, 0, tc],
                        [store, i64, tp, 8, ['or', [shl, nid, 32], ['and', local_id, 4294967295]]],
                        [store, i64, tp, 16, ns],
                        [store, i64, tp, 24, ne],
                        [store, i64, tp, 32, nursery_sz],
                        [store, i64, tp, 40, os],
                        [store, i64, tp, 48, oe],
                        [store, i64, tp, 56, ob],
                        [store, i64, tp, 64, 0],
                        [store, i64, tp, 72, 0],
                        [
                            'let',
                            [[fb_nsz, i64, nursery_sz]],
                            [
                                'if',
                                ['<=', fb_nsz, 0],
                                [
                                    'let',
                                    [[s, i64, [call, "rt_w2p_semi_sz"]]],
                                    ['set!', fb_nsz, ['if', ['u>', s, 2097152], 2097152, s]]
                                ]
                            ],
                            [store, i64, tp, 80, fb_nsz]
                        ],
                        [store, i64, tp, 120, rb],
                        [store, i64, tp, 136, rcap],
                        [store, val, tp, 232, [nil]],
                        [store, val, tp, 240, [nil]],
                        [store, val, tp, 248, [nil]],
                        [store, val, tp, 256, [nil]],
                        [store, i64, tp, 272, kind],
                        [store, i64, tp, 504, stack_guard],
                        [store, val, tp, 65480, [nil]],
                        [store, i64, tp, 69648, 0],
                        [ret, tc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_dead_push",
            [[sbase, i64], [ssz, i64], [tc, i64], [tid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[node, i64, [call, "rt_perm_alloc_try", 40]]],
                [
                    'if',
                    ['!=', node, 0],
                    [
                        'let',
                        [
                            [np, ptr, ['i64->ptr', node]],
                            [lk, i64, ['sym-addr', "rt_dead_thr_lock"]],
                            [hd_addr, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_head"]]]
                        ],
                        [store, i64, np, 0, sbase],
                        [store, i64, np, 8, ssz],
                        [store, i64, np, 16, tc],
                        [store, i64, np, 24, tid],
                        ['call-void', "rt_spin_lock", lk],
                        [store, i64, np, 32, [load, i64, hd_addr, 0]],
                        [store, i64, hd_addr, 0, node],
                        ['call-void', "rt_spin_unlock", lk]
                    ]
                ]
            ],
            [
                impl,
                [static, [ret]],
                [linux, [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1], [ret]],
                [
                    apple,
                    ['if', ['<', tid, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1]],
                    [ret]
                ],
                [
                    android,
                    ['if', ['<', tid, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0, -1]],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Part 7 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_tid_dead_p .. rt_w2p_reap_dead_threads (2 routines).
% local
xa_air_rt_w2p_lock_part_07() ->
    [
        [
            routine,
            "rt_w2p_tid_dead_p",
            [[tid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', tid, 0], [ret, 0]],
            [impl, [static, [progn]], [linux, [ret, [call, "rt_pal_thread_tryjoin", tid]]]],
            [
                'let',
                [[pbuf, ptr, [alloca, 64]], [pfx, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_w2p_proc_task"]]]]],
                [memcpy, pbuf, pfx, 16],
                [
                    'let',
                    [[tmp, ptr, [alloca, 32]], [u, i64, tid], [len_d, i64, 0]],
                    [
                        while,
                        ['>', u, 0],
                        [store, i8, tmp, len_d, [trunc, i8, ['+', [urem, u, 10], 48]]],
                        ['set!', u, [udiv, u, 10]],
                        ['set!', len_d, ['+', len_d, 1]]
                    ],
                    [
                        'let',
                        [[i, i64, 0]],
                        [
                            while,
                            ['<', i, len_d],
                            [store, i8, pbuf, ['+', 16, i], [load, i8, tmp, ['-', ['-', len_d, 1], i]]],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [store, i8, pbuf, ['+', 16, len_d], [trunc, i8, 0]],
                    [
                        'let',
                        [[fd, i64, [sys, openat, -100, ['ptr->i64', pbuf], 0, 0]]],
                        ['if', ['>=', fd, 0], [progn, ['sys-void', close, fd], [ret, 0]]],
                        [
                            'if',
                            ['==', fd, -2],
                            [
                                'let',
                                [[dfd, i64, [sys, openat, -100, ['val->i64', [data, "rt_d_w2p_proc_task"]], 0, 0]]],
                                ['if', ['>=', dfd, 0], [progn, ['sys-void', close, dfd], [ret, 1]]]
                            ]
                        ],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_reap_dead_threads",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [impl, [static, [progn]], [portable, ['call-void', "rt_lib_drain_orphans"]]],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "rt_dead_thr_lock"]],
                    [hd_addr, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_head"]]]
                ],
                ['if', ['==', ['load-acq', i64, hd_addr, 0], 0], [ret]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[list, i64, [load, i64, hd_addr, 0]]],
                    [store, i64, hd_addr, 0, 0],
                    ['call-void', "rt_spin_unlock", lk],
                    [
                        'let',
                        [[keep, i64, 0], [cur, i64, list]],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 32]], [tid, i64, [load, i64, ['i64->ptr', cur], 24]]],
                                [
                                    impl,
                                    [
                                        apple,
                                        [
                                            'if',
                                            ['!=', ['load-acq', i64, ['i64->ptr', ['+', [load, i64, ['i64->ptr', cur], 16], 192]], 0], 0],
                                            [
                                                'let',
                                                [
                                                    [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                                    [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                                    [tc, i64, [load, i64, ['i64->ptr', cur], 16]]
                                                ],
                                                ['call-void', "rt_pal_thread_join", tid],
                                                ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['sys-void', munmap, sb, ssz]],
                                                ['if', ['!=', tc, 0], ['sys-void', munmap, tc, 131072]]
                                            ],
                                            [progn, [store, i64, ['i64->ptr', cur], 32, keep], ['set!', keep, cur]]
                                        ]
                                    ],
                                    [
                                        android,
                                        [
                                            'if',
                                            ['!=', ['load-acq', i64, ['i64->ptr', ['+', [load, i64, ['i64->ptr', cur], 16], 192]], 0], 0],
                                            [
                                                'let',
                                                [
                                                    [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                                    [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                                    [tc, i64, [load, i64, ['i64->ptr', cur], 16]]
                                                ],
                                                ['if', ['<', tid, 0], ['call-void', "rt_pal_thread_join", tid]],
                                                ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['sys-void', munmap, sb, ssz]],
                                                ['if', ['!=', tc, 0], ['sys-void', munmap, tc, 131072]]
                                            ],
                                            [progn, [store, i64, ['i64->ptr', cur], 32, keep], ['set!', keep, cur]]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'if',
                                            ['!=', [call, "rt_w2p_tid_dead_p", tid], 0],
                                            [
                                                'let',
                                                [
                                                    [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                                    [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                                    [tc, i64, [load, i64, ['i64->ptr', cur], 16]]
                                                ],
                                                ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['sys-void', munmap, sb, ssz]],
                                                ['if', ['!=', tc, 0], ['sys-void', munmap, tc, 131072]]
                                            ],
                                            [progn, [store, i64, ['i64->ptr', cur], 32, keep], ['set!', keep, cur]]
                                        ]
                                    ]
                                ],
                                ['set!', cur, nxt]
                            ]
                        ],
                        [
                            'if',
                            ['!=', keep, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_lock", lk],
                                [
                                    'let',
                                    [[tail, i64, keep]],
                                    [
                                        while,
                                        ['!=', [load, i64, ['i64->ptr', tail], 32], 0],
                                        ['set!', tail, [load, i64, ['i64->ptr', tail], 32]]
                                    ],
                                    [store, i64, ['i64->ptr', tail], 32, [load, i64, hd_addr, 0]],
                                    [store, i64, hd_addr, 0, keep]
                                ],
                                ['call-void', "rt_spin_unlock", lk]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 8 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_alloc (1 routine).
% local
xa_air_rt_w2p_lock_part_08() ->
    [
        [
            routine,
            "rt_w2p_msg_alloc",
            [[cap_hint, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>', cap_hint, 67108864], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
            [
                'let',
                [
                    [need, i64, ['and', ['+', ['+', cap_hint, 24], 4095], -4096]],
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [nsh, i64, ['if', ['==', ['arch-id'], 1], 14, 12]],
                    [ncap, i64, ['if', ['==', ['arch-id'], 1], 64, 256]]
                ],
                [
                    'if',
                    ['<=', need, nsz],
                    [
                        'let*',
                        [
                            [lk, i64, ['sym-addr', "rt_msg_slab_lock"]],
                            [lkp, ptr, ['i64->ptr', lk]],
                            [hd_a, ptr, ['i64->ptr', ['sym-addr', "rt_msg_slab_head"]]],
                            [cnt_a, ptr, ['i64->ptr', ['sym-addr', "rt_msg_slab_cnt"]]]
                        ],
                        ['if', ['!=', [xchg, i64, lkp, 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                        [
                            'let',
                            [[n, i64, [load, i64, hd_a, 0]]],
                            [
                                'if',
                                ['!=', n, 0],
                                [
                                    progn,
                                    [store, i64, hd_a, 0, [load, i64, ['i64->ptr', n], 0]],
                                    [store, i64, cnt_a, 0, ['-', [load, i64, cnt_a, 0], 1]],
                                    ['store-rel', i64, lkp, 0, 0],
                                    [store, i64, ['i64->ptr', n], 0, 0],
                                    [store, i64, ['i64->ptr', n], 8, nsz],
                                    [store, i64, ['i64->ptr', n], 16, 0],
                                    [ret, n]
                                ]
                            ]
                        ],
                        ['store-rel', i64, lkp, 0, 0],
                        [
                            'let',
                            [[bm, i64, [sys, mmap, 0, 65536, 3, 34, -1, 0]], [nper, i64, [shr, 65536, nsh]]],
                            [
                                'if',
                                ['and', ['>', bm, 0], ['u<=', bm, -4096]],
                                [
                                    progn,
                                    [
                                        'let',
                                        [[k, i64, 1]],
                                        [
                                            while,
                                            ['<', k, ['-', nper, 1]],
                                            [store, i64, ['i64->ptr', ['+', bm, [shl, k, nsh]]], 0, ['+', bm, [shl, ['+', k, 1], nsh]]],
                                            ['set!', k, ['+', k, 1]]
                                        ]
                                    ],
                                    ['if', ['!=', [xchg, i64, lkp, 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                    [
                                        'let',
                                        [[cnt, i64, [load, i64, cnt_a, 0]]],
                                        [
                                            'if',
                                            ['<', ['+', cnt, ['-', nper, 1]], ncap],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', bm, ['-', 65536, nsz]]], 0, [load, i64, hd_a, 0]],
                                                [store, i64, hd_a, 0, ['+', bm, nsz]],
                                                [store, i64, cnt_a, 0, ['+', cnt, ['-', nper, 1]]],
                                                ['store-rel', i64, lkp, 0, 0]
                                            ],
                                            [progn, ['store-rel', i64, lkp, 0, 0], ['sys-void', munmap, ['+', bm, nsz], ['-', 65536, nsz]]]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', bm], 0, 0],
                                    [store, i64, ['i64->ptr', bm], 8, nsz],
                                    [store, i64, ['i64->ptr', bm], 16, 0],
                                    [ret, bm]
                                ]
                            ]
                        ],
                        ['set!', need, nsz]
                    ]
                ],
                [
                    'let',
                    [[m, i64, [sys, mmap, 0, need, 3, 34, -1, 0]]],
                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                    [store, i64, ['i64->ptr', m], 0, 0],
                    [store, i64, ['i64->ptr', m], 8, need],
                    [store, i64, ['i64->ptr', m], 16, 0],
                    [ret, m]
                ]
            ]
        ]
    ].

%% Part 9 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free_sbins (1 routine).
% local
xa_air_rt_w2p_lock_part_09() ->
    [
        [
            routine,
            "rt_w2p_msg_free_sbins",
            [[cur_in, i64], ['end', i64], [depth, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['>=', depth, 260], ['u>=', cur_in, 'end']], [ret, 0]],
            [
                'let',
                [[op, i64, [zext, i64, [load, i8, ['i64->ptr', cur_in], 0]]], [cur, i64, ['+', cur_in, 1]]],
                ['if', ['==', op, 0], [ret, cur]],
                [
                    'if',
                    ['or', ['==', op, 1], ['==', op, 8], ['==', op, 11]],
                    [ret, ['if', ['u>', ['+', cur, 8], 'end'], 0, ['+', cur, 8]]]
                ],
                [
                    'if',
                    ['==', op, 10],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 8], 'end'], [ret, 0]],
                        [
                            'let*',
                            [[sv, i64, [load, i64, ['i64->ptr', cur], 0]], [m, i64, ['-', ['-', sv, 2], 16]]],
                            [
                                'if',
                                ['==', [xadd, i64, ['i64->ptr', m], 8, -1], 1],
                                ['sys-void', munmap, m, [load, i64, ['i64->ptr', m], 0]]
                            ]
                        ],
                        [ret, ['+', cur, 8]]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 3], ['==', op, 4], ['==', op, 15]],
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
                    ['==', op, 2],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 12], 'end'], [ret, 0]],
                        [
                            'let*',
                            [
                                [nl, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 8]]],
                                [p0, i64, ['+', cur, 12]],
                                [lb, i64, [shl, nl, 2]]
                            ],
                            [ret, ['if', ['u>', lb, ['-', 'end', p0]], 0, ['+', p0, lb]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 5],
                    [
                        'let',
                        [[c, i64, cur]],
                        [
                            while,
                            ['==', 1, 1],
                            ['set!', c, [call, "rt_w2p_msg_free_sbins", c, 'end', ['+', depth, 1]]],
                            ['if', ['or', ['==', c, 0], ['u>=', c, 'end']], [ret, 0]],
                            [
                                'if',
                                ['==', [zext, i64, [load, i8, ['i64->ptr', c], 0]], 5],
                                ['set!', c, ['+', c, 1]],
                                [ret, [call, "rt_w2p_msg_free_sbins", c, 'end', ['+', depth, 1]]]
                            ]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 6], ['==', op, 7]],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let',
                            [[cnt, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [c, i64, ['+', cur, 4]], [i, i64, 0]],
                            ['if', ['==', op, 7], ['set!', cnt, [shl, cnt, 1]]],
                            [
                                while,
                                ['<', i, cnt],
                                ['set!', c, [call, "rt_w2p_msg_free_sbins", c, 'end', ['+', depth, 1]]],
                                ['if', ['==', c, 0], [ret, 0]],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [ret, c]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 12], ['==', op, 21], ['==', op, 16], ['==', op, 17], ['==', op, 18]],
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
                                [db, i64, ['*', cnt, eb]]
                            ],
                            [ret, ['if', ['u>', db, ['-', 'end', p0]], 0, ['+', p0, db]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', op, 13], ['==', op, 14]],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 4], 'end'], [ret, 0]],
                        [
                            'let*',
                            [
                                [nf, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                                [c, i64, [call, "rt_w2p_msg_free_sbins", ['+', cur, 4], 'end', ['+', depth, 1]]],
                                [db, i64, [shl, nf, 3]]
                            ],
                            [ret, ['if', ['or', ['==', c, 0], ['u>', db, ['-', 'end', c]]], 0, ['+', c, db]]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', op, 19],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 8], 'end'], [ret, 0]],
                        [
                            'let',
                            [[pend, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                ['call-void', "rt_w2p_fut_release_blk", pend]
                            ]
                        ],
                        [ret, [call, "rt_w2p_msg_free_sbins", ['+', cur, 8], 'end', ['+', depth, 1]]]
                    ]
                ],
                [
                    'if',
                    ['==', op, 20],
                    [
                        progn,
                        ['if', ['u>', ['+', cur, 20], 'end'], [ret, 0]],
                        [
                            'let',
                            [
                                [cnt, i64, ['+', [zext, i64, [load, i32, ['i64->ptr', cur], 16]], 1]],
                                [c, i64, ['+', cur, 20]],
                                [i, i64, 0]
                            ],
                            [
                                while,
                                ['<', i, cnt],
                                ['set!', c, [call, "rt_w2p_msg_free_sbins", c, 'end', ['+', depth, 1]]],
                                ['if', ['==', c, 0], [ret, 0]],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [ret, c]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 10 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free .. rt_w2p_sbin_register (4 routines).
% local
xa_air_rt_w2p_lock_part_10() ->
    [
        [
            routine,
            "rt_w2p_msg_free",
            [[msg, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', msg, 0], [ret]],
            [
                'let*',
                [[mp, ptr, ['i64->ptr', msg]], [fl, i64, [load, i64, mp, 16]], [ab, i64, [load, i64, mp, 8]]],
                [
                    'if',
                    ['!=', ['and', fl, 3746994889972252672], 0],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['and', [shr, fl, 58], 1], 0],
                            [
                                'call-void',
                                "rt_w2p_xf_release_refs",
                                ['+', ['+', msg, 48], [load, i64, mp, 32]],
                                [load, i64, mp, 40]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', ['and', [shr, fl, 62], 1], 0], ['!=', ['and', [shr, fl, 60], 1], 0]],
                            [
                                'let',
                                [[plen, i64, ['and', fl, 4294967295]]],
                                [
                                    'if',
                                    ['>', plen, 0],
                                    [call, "rt_w2p_msg_free_sbins", ['+', msg, 24], ['+', ['+', msg, 24], plen], 0]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['and', [shr, fl, 61], 1], 0],
                            [
                                'let',
                                [[tok, i64, ['and', [shr, fl, 32], 2097151]], [gen, i64, 0], [idx, i64, 0]],
                                [xadd, i64, ['i64->ptr', ['sym-addr', "rt_remote_pend"]], 0, ['-', 0, ab]],
                                ['set!', gen, [shr, tok, 8]],
                                ['set!', idx, ['and', tok, 255]],
                                [
                                    'let',
                                    [[slot_p, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_conn_pend"], [shl, idx, 3]]]]],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        [
                                            'let*',
                                            [
                                                [cur, i64, ['load-acq', i64, slot_p, 0]],
                                                [cgen, i64, ['and', [shr, cur, 48], 8191]],
                                                [cnt, i64, ['and', cur, 1099511627775]]
                                            ],
                                            ['if', ['or', ['!=', cgen, gen], ['u<', cnt, ab]], [break]],
                                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, slot_p, 0, cur, ['-', cur, ab]], ['if', ok, [break]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['==', ab, 1], [tailcall, "rt_w2p_poa_unref", [load, i64, mp, 0]]],
                [
                    'if',
                    ['==', ab, 256],
                    [
                        'let',
                        [[sc, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                        [
                            'if',
                            ['!=', sc, 0],
                            [
                                'let*',
                                [
                                    [slk, i64, ['+', sc, 2128]],
                                    [slkp, ptr, ['i64->ptr', slk]],
                                    [shd_a, ptr, ['i64->ptr', ['+', sc, 2136]]]
                                ],
                                ['if', ['!=', [xchg, i64, slkp, 0, 1], 0], ['call-void', "rt_spin_lock", slk]],
                                [store, i64, mp, 0, [load, i64, shd_a, 0]],
                                [store, i64, shd_a, 0, msg],
                                ['store-rel', i64, slkp, 0, 0],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', ab, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [
                        'let*',
                        [
                            [lk, i64, ['sym-addr', "rt_msg_slab_lock"]],
                            [lkp, ptr, ['i64->ptr', lk]],
                            [hd_a, ptr, ['i64->ptr', ['sym-addr', "rt_msg_slab_head"]]],
                            [cnt_a, ptr, ['i64->ptr', ['sym-addr', "rt_msg_slab_cnt"]]]
                        ],
                        ['if', ['!=', [xchg, i64, lkp, 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                        [
                            'let',
                            [[cnt, i64, [load, i64, cnt_a, 0]]],
                            [
                                'if',
                                ['<', cnt, ['if', ['==', ['arch-id'], 1], 64, 256]],
                                [
                                    progn,
                                    [store, i64, mp, 0, [load, i64, hd_a, 0]],
                                    [store, i64, hd_a, 0, msg],
                                    [store, i64, cnt_a, 0, ['+', cnt, 1]],
                                    ['store-rel', i64, lkp, 0, 0],
                                    [ret]
                                ]
                            ]
                        ],
                        ['store-rel', i64, lkp, 0, 0]
                    ]
                ],
                [tailcall, "rt_w2p_xf_blk_release", msg, ab]
            ]
        ],
        [
            routine,
            "rt_w2p_fut_drain_dead",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', tab], 16]]],
                    ['if', ['==', cur, 0], [ret]],
                    [store, i64, ['i64->ptr', tab], 16, 0],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let*',
                            [
                                [nxt, i64, [load, i64, ['i64->ptr', cur], 0]],
                                [enc, i64, ['load-acq', i64, ['i64->ptr', ['+', cur, 40]], 0]]
                            ],
                            [
                                'if',
                                ['and', ['!=', ['and', enc, 7], 0], ['!=', enc, 7]],
                                ['call-void', "rt_w2p_msg_free", ['and', enc, -8]]
                            ],
                            [store, i64, ['i64->ptr', cur], 8, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                            [store, i64, ['i64->ptr', cur], 16, 0],
                            ['call-void', "rt_w2p_msg_free", cur],
                            ['set!', cur, nxt]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_sbin_drop",
            [[m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_w1s_slab_drop_tc", ['tc-load', base], m]
        ]
    ].

%% Grow the shared slab table without mutating the original on mapping failure.
% local
xa_air_rt_w2p_sbin_register_routines() ->
    [
        [
            routine,
            "rt_w2p_sbin_grow",
            [[tc, i64], [tab, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [cap, i64, ['if', ['==', tab, 0], 0, [load, i64, ['i64->ptr', tab], 0]]],
                    [len, i64, ['if', ['==', tab, 0], 0, [load, i64, ['i64->ptr', tab], 8]]],
                    [ncap, i64, ['if', ['==', cap, 0], 128, [shl, cap, 1]]],
                    [sz, i64, [call, "rt_w1s_sbin_bytes", ncap]],
                    [ntab, i64, [sys, mmap, 0, sz, 3, 34, -1, 0]]
                ],
                ['if', ['or', ['<=', ntab, 0], ['u>', ntab, -4096]], [ret, 0]],
                [store, i64, ['i64->ptr', ntab], 0, ncap],
                [store, i64, ['i64->ptr', ntab], 8, len],
                [
                    'if',
                    ['!=', tab, 0],
                    [
                        progn,
                        [memcpy, ['i64->ptr', ['+', ntab, 16]], ['i64->ptr', ['+', tab, 16]], [shl, len, 3]],
                        ['call-void', "rt_w1s_sbin_reindex", ntab, len],
                        ['sys-void', munmap, tab, [call, "rt_w1s_sbin_bytes", cap]]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, ntab],
                [ret, ntab]
            ]
        ],
        [
            routine,
            "rt_w2p_sbin_register_tc",
            [[tc, i64], [m, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]], [slot, i64, 0], [len, i64, 0]],
                [
                    'if',
                    ['!=', tab, 0],
                    [
                        progn,
                        ['set!', slot, [call, "rt_w1s_sbin_slot", tab, m]],
                        ['if', ['!=', [load, i64, ['i64->ptr', slot], 0], 0], [ret, 1]],
                        ['set!', len, [load, i64, ['i64->ptr', tab], 8]]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', tab, 0], ['>=', len, [load, i64, ['i64->ptr', tab], 0]]],
                    [
                        progn,
                        ['set!', tab, [call, "rt_w2p_sbin_grow", tc, tab]],
                        ['if', ['==', tab, 0], [ret, 0]],
                        ['set!', slot, [call, "rt_w1s_sbin_slot", tab, m]]
                    ]
                ],
                [storex, i64, ['i64->ptr', ['+', tab, 16]], len, 8, 0, m],
                [store, i64, ['i64->ptr', slot], 0, ['+', len, 1]],
                [store, i64, ['i64->ptr', tab], 8, ['+', len, 1]],
                [xadd, i64, ['i64->ptr', m], 8, 1],
                [
                    store,
                    i64,
                    ['i64->ptr', ['+', tc, 69704]],
                    0,
                    ['+', [load, i64, ['i64->ptr', ['+', tc, 69704]], 0], [load, i64, ['i64->ptr', m], 0]]
                ],
                [
                    store,
                    i64,
                    ['i64->ptr', ['+', tc, 69712]],
                    0,
                    ['+', [load, i64, ['i64->ptr', ['+', tc, 69712]], 0], 1]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_w2p_sbin_register",
            [[m, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w2p_sbin_register_tc", ['tc-load', base], m]
        ]
    ].

%% Part 11 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_sbin_release_all_tc .. rt_w2p_enc_u64 (7 routines).
% local
xa_air_rt_w2p_lock_part_11() ->
    [
        [
            routine,
            "rt_w2p_sbin_release_all_tc",
            [[tc, i64], [unmap_tab, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, 0],
            [
                'let',
                [[tab, i64, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]]],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [
                        [len, i64, [load, i64, ['i64->ptr', tab], 8]],
                        [cap, i64, [load, i64, ['i64->ptr', tab], 0]],
                        [ep, i64, ['+', tab, 16]],
                        [
                            direct,
                            b1,
                            ['or', ['!=', unmap_tab, 0], ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]]
                        ],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, len],
                        [
                            'let',
                            [[m, i64, ['and', [loadx, i64, ['i64->ptr', ep], i, 8, 0], -2]]],
                            ['if', direct, ['call-void', "rt_w1s_los_drop", m], ['call-void', "rt_w1s_slab_drop_tc", tc, m]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', tab], 8, 0],
                    [
                        'if',
                        ['!=', unmap_tab, 0],
                        [
                            'let',
                            [[bytes, i64, [call, "rt_w1s_sbin_bytes", cap]]],
                            [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, 0],
                            [
                                impl,
                                [apple, ['call-void', "rt_pal_munmap_raw", tab, bytes]],
                                [portable, ['sys-void', munmap, tab, bytes]]
                            ]
                        ],
                        ['if', ['!=', len, 0], ['call-void', "rt_w1s_sbin_reindex", tab, 0]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_sbin_release_all",
            [[unmap_tab, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_w2p_sbin_release_all_tc", ['tc-load', base], unmap_tab]
        ],
        [
            routine,
            "rt_w2p_enc_abort",
            [[est, i64], [err_kind, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [ep, ptr, ['i64->ptr', est]],
                    [m, i64, [load, i64, ep, 0]],
                    [used, i64, [load, i64, ep, 8]],
                    [no_throw, i64, [load, i64, ep, 32]]
                ],
                [store, i64, ep, 40, err_kind],
                [
                    'if',
                    ['!=', m, 0],
                    [
                        'let',
                        [[old_fl, i64, [load, i64, ['i64->ptr', m], 16]]],
                        [store, i64, ['i64->ptr', m], 16, ['or', ['and', old_fl, [shl, 1, 60]], used]],
                        [store, i64, ep, 0, 0],
                        ['call-void', "rt_w2p_msg_free", m]
                    ]
                ],
                ['if', ['!=', no_throw, 0], [ret]],
                [
                    'if',
                    ['==', err_kind, 1],
                    ['call-void', "rt_prim_oob"],
                    [
                        'if',
                        ['==', err_kind, 2],
                        ['call-void', "rt_gc_oom"],
                        [
                            'if',
                            ['==', err_kind, 3],
                            ['call-void', "rt_sb_stack_err"],
                            [
                                'if',
                                ['==', err_kind, 4],
                                ['call-void', "rt_sandbox_fuel_err"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_unser"]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_enc_reserve",
            [[est, i64], [need, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[ep, ptr, ['i64->ptr', est]], [old_msg, i64, [load, i64, ep, 0]]],
                ['if', ['==', old_msg, 0], [ret]],
                [
                    'let*',
                    [[used, i64, [load, i64, ep, 8]], [cap, i64, [load, i64, ep, 16]], ['rem', i64, ['-', cap, used]]],
                    ['if', ['u>=', 'rem', need], [ret]],
                    [
                        'let*',
                        [
                            [is_rem, i64, [load, i64, ep, 24]],
                            [lim, i64, ['if', ['==', is_rem, 1], 16781312, 67108864]],
                            [old_ab, i64, [load, i64, ['i64->ptr', old_msg], 8]],
                            [req, i64, ['+', ['+', 24, used], need]],
                            [new_ab, i64, [shl, old_ab, 1]]
                        ],
                        [while, ['u<', new_ab, req], ['set!', new_ab, [shl, new_ab, 1]]],
                        ['set!', new_ab, ['and', ['+', new_ab, 4095], -4096]],
                        ['if', ['u>', new_ab, lim], [progn, ['call-void', "rt_w2p_enc_abort", est, 0], [ret]]],
                        [
                            'let',
                            [[nm, i64, [call, "rt_w2p_msg_alloc", ['-', new_ab, 24]]]],
                            ['if', ['==', nm, 0], [progn, ['call-void', "rt_w2p_enc_abort", est, 2], [ret]]],
                            [memcpy, ['i64->ptr', nm], ['i64->ptr', old_msg], ['+', 24, used]],
                            [store, i64, ['i64->ptr', nm], 8, new_ab],
                            [store, i64, ['i64->ptr', old_msg], 16, 0],
                            ['call-void', "rt_w2p_msg_free", old_msg],
                            [
                                'let',
                                [[ep2, ptr, ['i64->ptr', est]]],
                                [store, i64, ep2, 0, nm],
                                [store, i64, ep2, 16, ['-', new_ab, 24]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_enc_u8",
            [[est, i64], [b, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[m, i64, [load, i64, ['i64->ptr', est], 0]], [u, i64, [load, i64, ['i64->ptr', est], 8]]],
                [
                    'if',
                    ['or', ['==', m, 0], ['u>=', u, [load, i64, ['i64->ptr', est], 16]]],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_reserve", est, 1],
                        ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                        ['if', ['==', m, 0], [ret]]
                    ]
                ],
                [store, i8, ['i64->ptr', ['+', m, 24]], u, [trunc, i8, b]],
                [store, i64, ['i64->ptr', est], 8, ['+', u, 1]]
            ]
        ],
        [
            routine,
            "rt_w2p_enc_u32",
            [[est, i64], [v, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[m, i64, [load, i64, ['i64->ptr', est], 0]], [u, i64, [load, i64, ['i64->ptr', est], 8]]],
                [
                    'if',
                    ['or', ['==', m, 0], ['u>', ['+', u, 4], [load, i64, ['i64->ptr', est], 16]]],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_reserve", est, 4],
                        ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                        ['if', ['==', m, 0], [ret]]
                    ]
                ],
                [store, i32, ['i64->ptr', ['+', m, 24]], u, [trunc, i32, v]],
                [store, i64, ['i64->ptr', est], 8, ['+', u, 4]]
            ]
        ],
        [
            routine,
            "rt_w2p_enc_u64",
            [[est, i64], [v, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[m, i64, [load, i64, ['i64->ptr', est], 0]], [u, i64, [load, i64, ['i64->ptr', est], 8]]],
                [
                    'if',
                    ['or', ['==', m, 0], ['u>', ['+', u, 8], [load, i64, ['i64->ptr', est], 16]]],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_reserve", est, 8],
                        ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                        ['if', ['==', m, 0], [ret]]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', m, 24]], u, v],
                [store, i64, ['i64->ptr', est], 8, ['+', u, 8]]
            ]
        ]
    ].

%% Part 12 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_bytes .. rt_w2p_enc_str (2 routines).
% local
xa_air_rt_w2p_lock_part_12() ->
    [
        [
            routine,
            "rt_w2p_enc_bytes",
            [[est, i64], [src, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['<=', n, 0], [ret]],
            [
                'let*',
                [[ep, ptr, ['i64->ptr', est]], [m, i64, [load, i64, ep, 0]], [u, i64, [load, i64, ep, 8]]],
                [
                    'if',
                    ['or', ['==', m, 0], ['u>', ['+', u, n], [load, i64, ep, 16]]],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_reserve", est, n],
                        ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                        ['if', ['==', m, 0], [ret]]
                    ]
                ],
                [
                    'let',
                    [[dst, i64, ['+', ['+', m, 24], u]]],
                    [
                        'if',
                        ['<', n, 64],
                        [
                            'let',
                            [[dp, ptr, ['i64->ptr', dst]], [sp, ptr, ['i64->ptr', src]], [k, i64, 0]],
                            [while, ['<=', ['+', k, 8], n], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]],
                            [while, ['<', k, n], [store, i8, dp, k, [load, i8, sp, k]], ['set!', k, ['+', k, 1]]]
                        ],
                        [memcpy, ['i64->ptr', dst], ['i64->ptr', src], n]
                    ]
                ],
                [store, i64, ['i64->ptr', est], 8, ['+', u, n]]
            ]
        ],
        [
            routine,
            "rt_w2p_enc_str",
            [[est, i64], [s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, ['val->i64', s]],
                    [obj, i64, ['-', w, 2]],
                    [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                    [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [is_rem, i64, [load, i64, ['i64->ptr', est], 24]]
                ],
                [
                    'if',
                    ['and', ['==', is_rem, 0], ['u>=', slen, 4096]],
                    [
                        progn,
                        [
                            'if',
                            ['==', ['and', hdr, 248], 144],
                            [
                                progn,
                                ['call-void', "rt_w2p_enc_reserve", est, 9],
                                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                                [xadd, i64, ['i64->ptr', ['-', obj, 16]], 8, 1],
                                ['call-void', "rt_w2p_enc_u8", est, 10],
                                ['call-void', "rt_w2p_enc_u64", est, w],
                                [
                                    'let',
                                    [[m_cur, i64, [load, i64, ['i64->ptr', est], 0]]],
                                    [
                                        'if',
                                        ['!=', m_cur, 0],
                                        [store, i64, ['i64->ptr', m_cur], 16, ['or', [load, i64, ['i64->ptr', m_cur], 16], [shl, 1, 60]]]
                                    ]
                                ],
                                [ret]
                            ]
                        ],
                        ['if', ['u>', slen, 67108864], [progn, ['call-void', "rt_w2p_enc_abort", est, 1], [ret]]],
                        ['call-void', "rt_w2p_enc_reserve", est, 9],
                        ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                        [
                            'let*',
                            [[mbytes, i64, ['and', ['+', slen, 4128], -4096]], [m, i64, [sys, mmap, 0, mbytes, 3, 34, -1, 0]]],
                            [
                                'if',
                                ['or', ['<=', m, 0], ['u>', m, -4096]],
                                [progn, ['call-void', "rt_w2p_enc_abort", est, 2], [ret]]
                            ],
                            [
                                'let*',
                                [
                                    [mp, ptr, ['i64->ptr', m]],
                                    [atotb, i64, ['and', ['+', slen, 24], -8]],
                                    [shdr, i64, ['or', [shl, atotb, 8], 144]],
                                    [obj2, i64, ['-', ['val->i64', s], 2]]
                                ],
                                [store, i64, mp, 0, mbytes],
                                [store, i64, mp, 8, 1],
                                [store, i64, mp, 16, shdr],
                                [store, i64, mp, 24, slen],
                                [memcpy, ['i64->ptr', ['+', m, 32]], ['i64->ptr', ['+', obj2, 16]], slen],
                                [store, i8, ['i64->ptr', ['+', m, 32]], slen, [trunc, i8, 0]],
                                ['call-void', "rt_w2p_enc_u8", est, 10],
                                ['call-void', "rt_w2p_enc_u64", est, ['or', ['+', m, 16], 2]],
                                [
                                    'let',
                                    [[m_cur, i64, [load, i64, ['i64->ptr', est], 0]]],
                                    [
                                        'if',
                                        ['!=', m_cur, 0],
                                        [store, i64, ['i64->ptr', m_cur], 16, ['or', [load, i64, ['i64->ptr', m_cur], 16], [shl, 1, 60]]]
                                    ]
                                ],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [ep, ptr, ['i64->ptr', est]],
                        [m, i64, [load, i64, ep, 0]],
                        [u, i64, [load, i64, ep, 8]],
                        [need, i64, ['+', 5, slen]]
                    ],
                    [
                        'if',
                        ['or', ['==', m, 0], ['u>', ['+', u, need], [load, i64, ep, 16]]],
                        [
                            progn,
                            ['call-void', "rt_w2p_enc_reserve", est, need],
                            ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                            ['if', ['==', m, 0], [ret]]
                        ]
                    ],
                    [
                        'let*',
                        [[bp, i64, ['+', ['+', m, 24], u]], [src, i64, ['+', ['-', ['val->i64', s], 2], 16]]],
                        [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 3]],
                        [store, i32, ['i64->ptr', bp], 1, [trunc, i32, slen]],
                        [
                            'if',
                            ['<', slen, 64],
                            [
                                'let',
                                [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', src]], [k, i64, 0]],
                                [
                                    while,
                                    ['<=', ['+', k, 8], slen],
                                    [store, i64, dp, k, [load, i64, sp, k]],
                                    ['set!', k, ['+', k, 8]]
                                ],
                                [while, ['<', k, slen], [store, i8, dp, k, [load, i8, sp, k]], ['set!', k, ['+', k, 1]]]
                            ],
                            [memcpy, ['i64->ptr', ['+', bp, 5]], ['i64->ptr', src], slen]
                        ],
                        [store, i64, ['i64->ptr', est], 8, ['+', u, need]]
                    ]
                ]
            ]
        ]
    ].

%% Part 13 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_hnode (1 routine).
% local
xa_air_rt_w2p_lock_part_13() ->
    [
        [
            routine,
            "rt_w2p_enc_hnode",
            [[est, i64], [hn, val], [depth, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', hn]]],
                ['if', ['==', w, 7], [ret]],
                [
                    'let',
                    [
                        [tg, i64, ['and', w, 7]],
                        [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<=', depth, 256]]]
                    ],
                    [
                        'if',
                        ['==', tg, 1],
                        [
                            'let*',
                            [
                                [pp, ptr, ['i64->ptr', ['-', w, 1]]],
                                [pk, val, [load, val, pp, 8]],
                                [pv, val, [load, val, pp, 16]]
                            ],
                            ['call-void', "rt_w2p_enc_val", est, pk, depth],
                            ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                            ['call-void', "rt_w2p_enc_val", est, pv, depth],
                            [ret]
                        ]
                    ],
                    ['if', ['!=', tg, 5], [ret]],
                    [
                        'let*',
                        [[totb, i64, [shr, [load, i64, ['i64->ptr', ['-', w, 5]], 0], 8]], [off, i64, 16]],
                        [
                            while,
                            ['u<', off, totb],
                            [
                                'let*',
                                [[el, val, [load, val, ['i64->ptr', ['-', ['val->i64', hn], 5]], off]], [ew, i64, ['val->i64', el]]],
                                [
                                    'if',
                                    ['==', ['and', ew, 7], 1],
                                    [
                                        'let*',
                                        [
                                            [pp, ptr, ['i64->ptr', ['-', ew, 1]]],
                                            [pk, val, [load, val, pp, 8]],
                                            [pv, val, [load, val, pp, 16]],
                                            [pkw, i64, ['val->i64', pk]],
                                            [kdone, i64, 0]
                                        ],
                                        [
                                            'if',
                                            sb_fast,
                                            [
                                                'let*',
                                                [
                                                    [ep, ptr, ['i64->ptr', est]],
                                                    [m, i64, [load, i64, ep, 0]],
                                                    [u, i64, [load, i64, ep, 8]],
                                                    [cap, i64, [load, i64, ep, 16]]
                                                ],
                                                ['if', ['==', m, 0], [ret]],
                                                [
                                                    'if',
                                                    ['==', ['and', pkw, 7], 3],
                                                    [
                                                        'let*',
                                                        [
                                                            [ns, val, [load, val, ['i64->ptr', ['-', pkw, 3]], 8]],
                                                            [no, i64, ['-', ['val->i64', ns], 2]],
                                                            [nl, i64, [load, i64, ['i64->ptr', no], 8]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['and', ['u<=', nl, 56], ['u<=', ['+', ['+', u, 13], nl], cap]],
                                                            [
                                                                'let',
                                                                [[bp, i64, ['+', ['+', m, 24], u]]],
                                                                [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 4]],
                                                                [store, i32, ['i64->ptr', bp], 1, [trunc, i32, nl]],
                                                                [
                                                                    'let',
                                                                    [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', ['+', no, 16]]], [k, i64, 0]],
                                                                    [while, ['<', k, nl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                                ],
                                                                [store, i64, ep, 8, ['+', ['+', u, 5], nl]],
                                                                ['set!', kdone, 1]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', pkw, 7], 0], ['u<=', ['+', u, 9], cap]],
                                                        [
                                                            'let',
                                                            [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                                                            [store, i8, bp, 0, [trunc, i8, 1]],
                                                            [store, i64, bp, 1, [sar, pkw, 3]],
                                                            [store, i64, ep, 8, ['+', u, 9]],
                                                            ['set!', kdone, 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['if', ['==', kdone, 0], ['call-void', "rt_w2p_enc_val", est, pk, depth]],
                                        [
                                            'let*',
                                            [[ep, ptr, ['i64->ptr', est]], [m, i64, [load, i64, ep, 0]], [vdone, i64, 0]],
                                            ['if', ['==', m, 0], [ret]],
                                            [
                                                'if',
                                                sb_fast,
                                                [
                                                    'let',
                                                    [[pvw, i64, ['val->i64', pv]], [u, i64, [load, i64, ep, 8]], [cap, i64, [load, i64, ep, 16]]],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', pvw, 7], 0], ['u<=', ['+', u, 9], cap]],
                                                        [
                                                            'let',
                                                            [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                                                            [store, i8, bp, 0, [trunc, i8, 1]],
                                                            [store, i64, bp, 1, [sar, pvw, 3]],
                                                            [store, i64, ep, 8, ['+', u, 9]],
                                                            ['set!', vdone, 1]
                                                        ],
                                                        [
                                                            'if',
                                                            ['and', ['==', pvw, 7], ['u<', u, cap]],
                                                            [
                                                                progn,
                                                                [store, i8, ['i64->ptr', ['+', m, 24]], u, [trunc, i8, 0]],
                                                                [store, i64, ep, 8, ['+', u, 1]],
                                                                ['set!', vdone, 1]
                                                            ],
                                                            [
                                                                'if',
                                                                ['==', ['and', pvw, 7], 2],
                                                                [
                                                                    'let*',
                                                                    [[so, i64, ['-', pvw, 2]], [sl, i64, [load, i64, ['i64->ptr', so], 8]]],
                                                                    [
                                                                        'if',
                                                                        ['and', ['u<=', sl, 56], ['u<=', ['+', ['+', u, 13], sl], cap]],
                                                                        [
                                                                            'let',
                                                                            [[bp, i64, ['+', ['+', m, 24], u]]],
                                                                            [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 3]],
                                                                            [store, i32, ['i64->ptr', bp], 1, [trunc, i32, sl]],
                                                                            [
                                                                                'let',
                                                                                [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', ['+', so, 16]]], [k, i64, 0]],
                                                                                [while, ['<', k, sl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                                            ],
                                                                            [store, i64, ep, 8, ['+', ['+', u, 5], sl]],
                                                                            ['set!', vdone, 1]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    'if',
                                                                    ['==', ['and', pvw, 7], 3],
                                                                    [
                                                                        'let*',
                                                                        [
                                                                            [ns, val, [load, val, ['i64->ptr', ['-', pvw, 3]], 8]],
                                                                            [no, i64, ['-', ['val->i64', ns], 2]],
                                                                            [nl, i64, [load, i64, ['i64->ptr', no], 8]]
                                                                        ],
                                                                        [
                                                                            'if',
                                                                            ['and', ['u<=', nl, 56], ['u<=', ['+', ['+', u, 13], nl], cap]],
                                                                            [
                                                                                'let',
                                                                                [[bp, i64, ['+', ['+', m, 24], u]]],
                                                                                [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 4]],
                                                                                [store, i32, ['i64->ptr', bp], 1, [trunc, i32, nl]],
                                                                                [
                                                                                    'let',
                                                                                    [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', ['+', no, 16]]], [k, i64, 0]],
                                                                                    [while, ['<', k, nl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                                                ],
                                                                                [store, i64, ep, 8, ['+', ['+', u, 5], nl]],
                                                                                ['set!', vdone, 1]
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
                                                'if',
                                                ['==', vdone, 0],
                                                [
                                                    progn,
                                                    ['call-void', "rt_w2p_enc_val", est, pv, depth],
                                                    ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', ['and', ew, 7], 5],
                                        [
                                            progn,
                                            ['call-void', "rt_w2p_enc_hnode", est, el, depth],
                                            ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', off, ['+', off, 8]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Piece 1 of rt_w2p_enc_val: outer let* head, fixnum/nil/t/cons/sym/str branches.
% local
xa_air_rt_w2p_enc_val_piece_1() ->
    [
        'let*',
        [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
        [
            'if',
            ['==', tg, 0],
            [
                'let*',
                [[ep, ptr, ['i64->ptr', est]], [m, i64, [load, i64, ep, 0]], [u, i64, [load, i64, ep, 8]]],
                [
                    'if',
                    ['u<=', ['+', u, 9], [load, i64, ep, 16]],
                    [
                        'let',
                        [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                        [store, i8, bp, 0, [trunc, i8, 1]],
                        [store, i64, bp, 1, [sar, w, 3]],
                        [store, i64, ep, 8, ['+', u, 9]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_w2p_enc_u8", est, 1],
                ['call-void', "rt_w2p_enc_u64", est, [sar, w, 3]],
                [ret]
            ]
        ],
        [
            'if',
            ['==', w, 7],
            [
                'let*',
                [[ep, ptr, ['i64->ptr', est]], [m, i64, [load, i64, ep, 0]], [u, i64, [load, i64, ep, 8]]],
                [
                    'if',
                    ['u<', u, [load, i64, ep, 16]],
                    [
                        progn,
                        [store, i8, ['i64->ptr', ['+', m, 24]], u, [trunc, i8, 0]],
                        [store, i64, ep, 8, ['+', u, 1]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_w2p_enc_u8", est, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', tg, 1],
            [
                'let',
                [[cur, val, v], [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<', depth, 256]]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['-', ['val->i64', cur], 1]]],
                            [hd, val, [load, val, cp, 8]],
                            [tl, val, [load, val, cp, 16]],
                            [hw, i64, ['val->i64', hd]],
                            [htg, i64, ['and', hw, 7]],
                            [ep, ptr, ['i64->ptr', est]],
                            [m, i64, [load, i64, ep, 0]],
                            [u, i64, [load, i64, ep, 8]],
                            [cap, i64, [load, i64, ep, 16]],
                            [done, i64, 0]
                        ],
                        ['if', ['==', m, 0], [ret]],
                        [
                            'if',
                            sb_fast,
                            [
                                'if',
                                ['and', ['==', htg, 0], ['u<=', ['+', u, 10], cap]],
                                [
                                    'let',
                                    [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                                    [store, i8, bp, 0, [trunc, i8, 5]],
                                    [store, i8, bp, 1, [trunc, i8, 1]],
                                    [store, i64, bp, 2, [sar, hw, 3]],
                                    [store, i64, ep, 8, ['+', u, 10]],
                                    ['set!', done, 1]
                                ],
                                [
                                    'if',
                                    ['and', ['==', hw, 7], ['u<=', ['+', u, 2], cap]],
                                    [
                                        'let',
                                        [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                                        [store, i8, bp, 0, [trunc, i8, 5]],
                                        [store, i8, bp, 1, [trunc, i8, 0]],
                                        [store, i64, ep, 8, ['+', u, 2]],
                                        ['set!', done, 1]
                                    ],
                                    [
                                        'if',
                                        ['==', htg, 3],
                                        [
                                            'let*',
                                            [
                                                [ns, val, [load, val, ['i64->ptr', ['-', hw, 3]], 8]],
                                                [no, i64, ['-', ['val->i64', ns], 2]],
                                                [nl, i64, [load, i64, ['i64->ptr', no], 8]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u<=', nl, 56], ['u<=', ['+', ['+', u, 14], nl], cap]],
                                                [
                                                    'let',
                                                    [[bp, i64, ['+', ['+', m, 24], u]]],
                                                    [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 5]],
                                                    [store, i8, ['i64->ptr', bp], 1, [trunc, i8, 4]],
                                                    [store, i32, ['i64->ptr', bp], 2, [trunc, i32, nl]],
                                                    [
                                                        'let',
                                                        [[dp, ptr, ['i64->ptr', ['+', bp, 6]]], [sp, ptr, ['i64->ptr', ['+', no, 16]]], [k, i64, 0]],
                                                        [while, ['<', k, nl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                    ],
                                                    [store, i64, ep, 8, ['+', ['+', u, 6], nl]],
                                                    ['set!', done, 1]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', htg, 2],
                                            [
                                                'let*',
                                                [[so, i64, ['-', hw, 2]], [sl, i64, [load, i64, ['i64->ptr', so], 8]]],
                                                [
                                                    'if',
                                                    ['and', ['u<=', sl, 56], ['u<=', ['+', ['+', u, 14], sl], cap]],
                                                    [
                                                        'let',
                                                        [[bp, i64, ['+', ['+', m, 24], u]]],
                                                        [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 5]],
                                                        [store, i8, ['i64->ptr', bp], 1, [trunc, i8, 3]],
                                                        [store, i32, ['i64->ptr', bp], 2, [trunc, i32, sl]],
                                                        [
                                                            'let',
                                                            [[dp, ptr, ['i64->ptr', ['+', bp, 6]]], [sp, ptr, ['i64->ptr', ['+', so, 16]]], [k, i64, 0]],
                                                            [while, ['<', k, sl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                        ],
                                                        [store, i64, ep, 8, ['+', ['+', u, 6], sl]],
                                                        ['set!', done, 1]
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
                            ['==', done, 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['u<', u, cap],
                                    [
                                        progn,
                                        [store, i8, ['i64->ptr', ['+', m, 24]], u, [trunc, i8, 5]],
                                        [store, i64, ep, 8, ['+', u, 1]]
                                    ],
                                    [
                                        progn,
                                        ['call-void', "rt_w2p_enc_u8", est, 5],
                                        ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                                    ]
                                ],
                                ['call-void', "rt_w2p_enc_val", est, hd, ['+', depth, 1]],
                                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                            ]
                        ],
                        ['set!', cur, tl]
                    ]
                ],
                [
                    'let*',
                    [
                        [cw, i64, ['val->i64', cur]],
                        [ep, ptr, ['i64->ptr', est]],
                        [m, i64, [load, i64, ep, 0]],
                        [u, i64, [load, i64, ep, 8]]
                    ],
                    ['if', ['==', m, 0], [ret]],
                    [
                        'if',
                        ['and', sb_fast, ['==', cw, 7], ['u<', u, [load, i64, ep, 16]]],
                        [
                            progn,
                            [store, i8, ['i64->ptr', ['+', m, 24]], u, [trunc, i8, 0]],
                            [store, i64, ep, 8, ['+', u, 1]],
                            [ret]
                        ]
                    ]
                ],
                ['call-void', "rt_w2p_enc_val", est, cur, ['+', depth, 1]],
                [ret]
            ]
        ]
    ].

%% Piece 2 of rt_w2p_enc_val: f64 and keyword/special immediate branches.
% local
xa_air_rt_w2p_enc_val_piece_2() ->
    [
        [
            'if',
            ['==', tg, 3],
            [
                'let*',
                [
                    [ns, val, [load, val, ['i64->ptr', ['-', w, 3]], 8]],
                    [no, i64, ['-', ['val->i64', ns], 2]],
                    [nl, i64, [load, i64, ['i64->ptr', no], 8]],
                    [ep, ptr, ['i64->ptr', est]],
                    [m, i64, [load, i64, ep, 0]],
                    [u, i64, [load, i64, ep, 8]],
                    [need, i64, ['+', 5, nl]]
                ],
                [
                    'if',
                    ['or', ['==', m, 0], ['u>', ['+', u, need], [load, i64, ep, 16]]],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_reserve", est, need],
                        ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                        ['if', ['==', m, 0], [ret]]
                    ]
                ],
                [
                    'let',
                    [[bp, i64, ['+', ['+', m, 24], u]], [cap2, i64, [load, i64, ['i64->ptr', est], 16]]],
                    [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 4]],
                    [store, i32, ['i64->ptr', bp], 1, [trunc, i32, nl]],
                    [
                        'if',
                        ['and', ['<', nl, 64], ['u<=', ['+', ['+', u, need], 8], cap2]],
                        [
                            'let',
                            [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', ['+', no, 16]]], [k, i64, 0]],
                            [while, ['<', k, nl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                        ],
                        [memcpy, ['i64->ptr', ['+', bp, 5]], ['i64->ptr', ['+', no, 16]], nl]
                    ],
                    [store, i64, ['i64->ptr', est], 8, ['+', u, need]],
                    [ret]
                ]
            ]
        ],
        [
            'if',
            ['==', tg, 2],
            [
                'let*',
                [
                    [obj, i64, ['-', w, 2]],
                    [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [ep, ptr, ['i64->ptr', est]]
                ],
                [
                    'if',
                    ['and', ['==', [load, i64, ep, 24], 0], ['u>=', slen, 4096]],
                    [progn, ['call-void', "rt_w2p_enc_str", est, v], [ret]]
                ],
                [
                    'let',
                    [[m, i64, [load, i64, ep, 0]], [u, i64, [load, i64, ep, 8]], [need, i64, ['+', 5, slen]]],
                    [
                        'if',
                        ['or', ['==', m, 0], ['u>', ['+', u, need], [load, i64, ep, 16]]],
                        [
                            progn,
                            ['call-void', "rt_w2p_enc_reserve", est, need],
                            ['set!', m, [load, i64, ['i64->ptr', est], 0]],
                            ['if', ['==', m, 0], [ret]]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [bp, i64, ['+', ['+', m, 24], u]],
                            [src, i64, ['+', ['-', ['val->i64', v], 2], 16]],
                            [cap2, i64, [load, i64, ['i64->ptr', est], 16]]
                        ],
                        [store, i8, ['i64->ptr', bp], 0, [trunc, i8, 3]],
                        [store, i32, ['i64->ptr', bp], 1, [trunc, i32, slen]],
                        [
                            'if',
                            ['and', ['<', slen, 64], ['u<=', ['+', ['+', u, need], 8], cap2]],
                            [
                                'let',
                                [[dp, ptr, ['i64->ptr', ['+', bp, 5]]], [sp, ptr, ['i64->ptr', src]], [k, i64, 0]],
                                [while, ['<', k, slen], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                            ],
                            [memcpy, ['i64->ptr', ['+', bp, 5]], ['i64->ptr', src], slen]
                        ],
                        [store, i64, ['i64->ptr', est], 8, ['+', u, need]],
                        [ret]
                    ]
                ]
            ]
        ]
    ].

%% Piece 3 of rt_w2p_enc_val: heap tag-5 subtag dispatch (first half).
% local
xa_air_rt_w2p_enc_val_piece_3() ->
    [
        'let*',
        [[hdr, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 0]], [sub, i64, ['and', hdr, 248]]],
        [
            'if',
            ['==', sub, 104],
            [
                'let*',
                [
                    [n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]],
                    [ep, ptr, ['i64->ptr', est]],
                    [m, i64, [load, i64, ep, 0]],
                    [u, i64, [load, i64, ep, 8]],
                    [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<', depth, 256]]],
                    [i, i64, 0]
                ],
                [
                    'if',
                    ['u<=', ['+', u, 5], [load, i64, ep, 16]],
                    [
                        'let',
                        [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                        [store, i8, bp, 0, [trunc, i8, 6]],
                        [store, i32, bp, 1, [trunc, i32, n]],
                        [store, i64, ep, 8, ['+', u, 5]]
                    ],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_u8", est, 6],
                        ['call-void', "rt_w2p_enc_u32", est, n],
                        ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                    ]
                ],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]],
                            [ew, i64, ['val->i64', el]],
                            [etg, i64, ['and', ew, 7]],
                            [ep2, ptr, ['i64->ptr', est]],
                            [m2, i64, [load, i64, ep2, 0]],
                            [u2, i64, [load, i64, ep2, 8]],
                            [cap2, i64, [load, i64, ep2, 16]],
                            [done, i64, 0]
                        ],
                        ['if', ['==', m2, 0], [ret]],
                        [
                            'if',
                            sb_fast,
                            [
                                'if',
                                ['and', ['==', etg, 0], ['u<=', ['+', u2, 9], cap2]],
                                [
                                    'let',
                                    [[bp2, ptr, ['i64->ptr', ['+', ['+', m2, 24], u2]]]],
                                    [store, i8, bp2, 0, [trunc, i8, 1]],
                                    [store, i64, bp2, 1, [sar, ew, 3]],
                                    [store, i64, ep2, 8, ['+', u2, 9]],
                                    ['set!', done, 1]
                                ],
                                [
                                    'if',
                                    ['and', ['==', ew, 7], ['u<', u2, cap2]],
                                    [
                                        progn,
                                        [store, i8, ['i64->ptr', ['+', m2, 24]], u2, [trunc, i8, 0]],
                                        [store, i64, ep2, 8, ['+', u2, 1]],
                                        ['set!', done, 1]
                                    ],
                                    [
                                        'if',
                                        ['==', etg, 3],
                                        [
                                            'let*',
                                            [
                                                [ns, val, [load, val, ['i64->ptr', ['-', ew, 3]], 8]],
                                                [no, i64, ['-', ['val->i64', ns], 2]],
                                                [nl, i64, [load, i64, ['i64->ptr', no], 8]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u<=', nl, 56], ['u<=', ['+', ['+', u2, 13], nl], cap2]],
                                                [
                                                    'let',
                                                    [[bp2, i64, ['+', ['+', m2, 24], u2]]],
                                                    [store, i8, ['i64->ptr', bp2], 0, [trunc, i8, 4]],
                                                    [store, i32, ['i64->ptr', bp2], 1, [trunc, i32, nl]],
                                                    [
                                                        'let',
                                                        [[dp, ptr, ['i64->ptr', ['+', bp2, 5]]], [sp, ptr, ['i64->ptr', ['+', no, 16]]], [k, i64, 0]],
                                                        [while, ['<', k, nl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                    ],
                                                    [store, i64, ep2, 8, ['+', ['+', u2, 5], nl]],
                                                    ['set!', done, 1]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', etg, 2],
                                            [
                                                'let*',
                                                [[so, i64, ['-', ew, 2]], [sl, i64, [load, i64, ['i64->ptr', so], 8]]],
                                                [
                                                    'if',
                                                    ['and', ['u<=', sl, 56], ['u<=', ['+', ['+', u2, 13], sl], cap2]],
                                                    [
                                                        'let',
                                                        [[bp2, i64, ['+', ['+', m2, 24], u2]]],
                                                        [store, i8, ['i64->ptr', bp2], 0, [trunc, i8, 3]],
                                                        [store, i32, ['i64->ptr', bp2], 1, [trunc, i32, sl]],
                                                        [
                                                            'let',
                                                            [[dp, ptr, ['i64->ptr', ['+', bp2, 5]]], [sp, ptr, ['i64->ptr', ['+', so, 16]]], [k, i64, 0]],
                                                            [while, ['<', k, sl], [store, i64, dp, k, [load, i64, sp, k]], ['set!', k, ['+', k, 8]]]
                                                        ],
                                                        [store, i64, ep2, 8, ['+', ['+', u2, 5], sl]],
                                                        ['set!', done, 1]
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
                            ['==', done, 0],
                            [
                                progn,
                                ['call-void', "rt_w2p_enc_val", est, el, ['+', depth, 1]],
                                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret]
            ]
        ],
        [
            'if',
            ['==', sub, 168],
            [
                'let*',
                [
                    [cnt, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]],
                    [root, val, [load, val, ['i64->ptr', ['-', w, 5]], 16]],
                    [ep, ptr, ['i64->ptr', est]],
                    [m, i64, [load, i64, ep, 0]],
                    [u, i64, [load, i64, ep, 8]]
                ],
                [
                    'if',
                    ['u<=', ['+', u, 5], [load, i64, ep, 16]],
                    [
                        'let',
                        [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                        [store, i8, bp, 0, [trunc, i8, 7]],
                        [store, i32, bp, 1, [trunc, i32, cnt]],
                        [store, i64, ep, 8, ['+', u, 5]]
                    ],
                    [
                        progn,
                        ['call-void', "rt_w2p_enc_u8", est, 7],
                        ['call-void', "rt_w2p_enc_u32", est, cnt],
                        ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                    ]
                ],
                ['call-void', "rt_w2p_enc_hnode", est, root, ['+', depth, 1]],
                [ret]
            ]
        ]
    ].

%% Piece 4 of rt_w2p_enc_val: heap tag-5 subtag dispatch (second half).
% local
xa_air_rt_w2p_enc_val_piece_4() ->
    [
        [
            'if',
            ['or', ['==', sub, 72], ['==', sub, 216]],
            [
                'let*',
                [
                    [raw0, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]],
                    [op, i64, ['if', ['==', sub, 72], 8, 11]],
                    [ep, ptr, ['i64->ptr', est]],
                    [
                        raw_v,
                        i64,
                        [
                            'if',
                            ['and', ['==', sub, 72], ['==', [load, i64, ep, 24], 1], ['==', [shr, raw0, 32], 0]],
                            ['or', raw0, [shl, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0], 32]],
                            raw0
                        ]
                    ],
                    [m, i64, [load, i64, ep, 0]],
                    [u, i64, [load, i64, ep, 8]]
                ],
                [
                    'if',
                    ['u<=', ['+', u, 9], [load, i64, ep, 16]],
                    [
                        'let',
                        [[bp, ptr, ['i64->ptr', ['+', ['+', m, 24], u]]]],
                        [store, i8, bp, 0, [trunc, i8, op]],
                        [store, i64, bp, 1, raw_v],
                        [store, i64, ep, 8, ['+', u, 9]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_w2p_enc_u8", est, op],
                ['call-void', "rt_w2p_enc_u64", est, raw_v],
                [ret]
            ]
        ],
        [
            'if',
            ['or', ['==', sub, 136], ['==', sub, 56]],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                ['call-void', "rt_w2p_enc_u8", est, ['if', ['==', sub, 136], 12, 21]],
                ['call-void', "rt_w2p_enc_u32", est, n],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['-', ['val->i64', v], 5], 16], [shl, n, 3]],
                [ret]
            ]
        ],
        [
            'if',
            ['or', ['==', sub, 88], ['==', sub, 184]],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                ['call-void', "rt_w2p_enc_u8", est, ['if', ['==', sub, 88], 16, 17]],
                ['call-void', "rt_w2p_enc_u32", est, n],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['-', ['val->i64', v], 5], 16], [shl, n, 2]],
                [ret]
            ]
        ],
        [
            'if',
            ['==', sub, 248],
            [
                'let',
                [[n, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 8]]],
                ['call-void', "rt_w2p_enc_u8", est, 18],
                ['call-void', "rt_w2p_enc_u32", est, n],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['-', ['val->i64', v], 5], 16], n],
                [ret]
            ]
        ],
        [
            'if',
            ['or', ['==', sub, 120], ['==', sub, 152]],
            [
                'let',
                [
                    [nf, i64, [shr, ['-', [shr, hdr, 8], 16], 3]],
                    [tval, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]]
                ],
                ['call-void', "rt_w2p_enc_u8", est, ['if', ['==', sub, 120], 13, 14]],
                ['call-void', "rt_w2p_enc_u32", est, nf],
                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                ['call-void', "rt_w2p_enc_val", est, tval, ['+', depth, 1]],
                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['-', ['val->i64', v], 5], 16], [shl, nf, 3]],
                [ret]
            ]
        ],
        ['if', ['==', sub, 64], [progn, ['call-void', "rt_w2p_enc_abort", est, 0], [ret]]],
        [
            'if',
            ['==', sub, 200],
            [
                'let*',
                [
                    [op2, ptr, ['i64->ptr', ['-', w, 5]]],
                    [bstr, val, [load, val, op2, 8]],
                    [off, i64, [load, i64, op2, 16]],
                    [slen, i64, [load, i64, op2, 24]]
                ],
                ['call-void', "rt_w2p_enc_u8", est, 15],
                ['call-void', "rt_w2p_enc_u32", est, slen],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['+', ['-', ['val->i64', bstr], 2], 16], off], slen],
                [ret]
            ]
        ],
        [
            'if',
            ['==', sub, 176],
            [
                'let',
                [[is_rem, i64, [load, i64, ['i64->ptr', est], 24]]],
                ['if', ['==', is_rem, 1], [progn, ['call-void', "rt_w2p_enc_abort", est, 0], [ret]]],
                ['call-void', "rt_w2p_enc_reserve", est, 9],
                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                [
                    'let',
                    [[pend, i64, ['load-acq', i64, ['i64->ptr', ['-', w, 5]], 16]]],
                    [
                        'if',
                        ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                        [
                            progn,
                            ['store-rel', i64, ['i64->ptr', ['+', pend, 64]], 0, 1],
                            [xadd, i64, ['i64->ptr', ['+', pend, 56]], 0, 1],
                            [
                                'let',
                                [[m_cur, i64, [load, i64, ['i64->ptr', est], 0]]],
                                [
                                    'if',
                                    ['!=', m_cur, 0],
                                    [store, i64, ['i64->ptr', m_cur], 16, ['or', [load, i64, ['i64->ptr', m_cur], 16], [shl, 1, 60]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[fslot, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]]],
                        ['call-void', "rt_w2p_enc_u8", est, 19],
                        ['call-void', "rt_w2p_enc_u64", est, pend],
                        ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                        ['call-void', "rt_w2p_enc_val", est, fslot, ['+', depth, 1]],
                        [ret]
                    ]
                ]
            ]
        ]
    ].

%% Piece 5 of rt_w2p_enc_val: remaining immediate tags and unserializable fallback.
% local
xa_air_rt_w2p_enc_val_piece_5() ->
    [
        [
            'if',
            ['==', tg, 6],
            [
                'let*',
                [
                    [op, ptr, ['i64->ptr', ['-', w, 6]]],
                    [sign, i64, [load, i64, op, 8]],
                    [nl, i64, [load, i64, op, 16]]
                ],
                ['call-void', "rt_w2p_enc_u8", est, 2],
                ['call-void', "rt_w2p_enc_u64", est, sign],
                ['call-void', "rt_w2p_enc_u32", est, nl],
                ['call-void', "rt_w2p_enc_bytes", est, ['+', ['-', w, 6], 24], [shl, nl, 2]],
                [ret]
            ]
        ],
        [
            'if',
            ['==', tg, 4],
            [
                'let',
                [[is_rem, i64, [load, i64, ['i64->ptr', est], 24]]],
                [
                    'if',
                    ['or', ['==', is_rem, 1], ['!=', [load, i64, ['i64->ptr', est], 48], 0]],
                    [progn, ['call-void', "rt_w2p_enc_abort", est, 0], [ret]]
                ],
                [
                    'let*',
                    [
                        [cp, ptr, ['i64->ptr', ['-', w, 4]]],
                        [fn_p, i64, [load, i64, cp, 8]],
                        [ar, i64, [load, i64, cp, 16]],
                        [nenv, i64, [load, i64, cp, 24]],
                        [sv, val, [load, val, cp, 32]],
                        [i, i64, 0]
                    ],
                    ['call-void', "rt_w2p_enc_u8", est, 20],
                    ['call-void', "rt_w2p_enc_u64", est, fn_p],
                    ['call-void', "rt_w2p_enc_u64", est, ar],
                    ['call-void', "rt_w2p_enc_u32", est, nenv],
                    ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                    ['call-void', "rt_w2p_enc_val", est, sv, ['+', depth, 1]],
                    ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                    [
                        while,
                        ['<', i, nenv],
                        [
                            'let',
                            [[ev, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 4]], i, 8, 40]]],
                            ['call-void', "rt_w2p_enc_val", est, ev, ['+', depth, 1]],
                            ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret]
                ]
            ]
        ],
        ['call-void', "rt_w2p_enc_abort", est, 0]
    ].

%% Rebuilds rt_w2p_enc_val from quoted pieces so every helper stays under the size cap.
% local
xa_air_rt_w2p_enc_val_form() ->
    xa_air_rt_w2p_concat(
        [
            [
                routine,
                "rt_w2p_enc_val",
                [[est, i64], [v, val], [depth, i64]],
                '->',
                nil,
                [attrs, noguard],
                [
                    'let',
                    [[tc, i64, ['tc-load', base]], [slim, i64, ['tc-load', 'stack-limit']]],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                        [
                            'let',
                            [[f, i64, ['-', [load, i64, ['i64->ptr', ['+', tc, 328]], 0], 1]]],
                            [store, i64, ['i64->ptr', ['+', tc, 328]], 0, f],
                            ['if', ['<', f, 0], [progn, ['call-void', "rt_w2p_enc_abort", est, 4], [ret]]]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]],
                        [progn, ['call-void', "rt_w2p_enc_abort", est, 3], [ret]]
                    ]
                ],
                ['if', ['==', [load, i64, ['i64->ptr', est], 0], 0], [ret]],
                ['if', ['>', depth, 256], [progn, ['call-void', "rt_w2p_enc_abort", est, 0], [ret]]]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        xa_air_rt_w2p_enc_val_piece_1(),
                        xa_air_rt_w2p_enc_val_piece_2(),
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    ['if', ['==', tg, 5]],
                                    [xa_air_rt_w2p_concat([xa_air_rt_w2p_enc_val_piece_3(), xa_air_rt_w2p_enc_val_piece_4()])]
                                ]
                            )
                        ],
                        xa_air_rt_w2p_enc_val_piece_5()
                    ]
                )
            ]
        ]
    ).

%% Part 14 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_encode_impl .. rt_w2p_dec_fail (4 routines).
% local
xa_air_rt_w2p_lock_part_14() ->
    [
        [
            routine,
            "rt_w2p_encode_impl",
            [[v, val], [is_remote, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            ['if', ['!=', [call, "rt_ext_bytes_prescan_no_host_chk", ['val->i64', v]], 0], [ret, 0, 1]],
            [
                'let',
                [[msg, i64, [call, "rt_w2p_msg_alloc", 0]]],
                ['if', ['==', msg, 0], [ret, 0, 2]],
                [
                    'let*',
                    [[est, i64, ['ptr->i64', [alloca, 56]]], [ep, ptr, ['i64->ptr', est]]],
                    [store, i64, ep, 0, msg],
                    [store, i64, ep, 8, 0],
                    [store, i64, ep, 16, ['-', [load, i64, ['i64->ptr', msg], 8], 24]],
                    [store, i64, ep, 24, ['and', is_remote, 255]],
                    [store, i64, ep, 32, 1],
                    [store, i64, ep, 40, 0],
                    [store, i64, ep, 48, [shr, is_remote, 8]],
                    ['call-void', "rt_w2p_enc_val", est, v, 0],
                    [
                        'let*',
                        [
                            [ep2, ptr, ['i64->ptr', est]],
                            [fmsg, i64, [load, i64, ep2, 0]],
                            [used, i64, [load, i64, ep2, 8]],
                            [ek, i64, [load, i64, ep2, 40]]
                        ],
                        ['if', ['==', fmsg, 0], [ret, 0, ek]],
                        [
                            'let',
                            [[old_fl, i64, [load, i64, ['i64->ptr', fmsg], 16]]],
                            [store, i64, ['i64->ptr', fmsg], 16, ['or', ['and', old_fl, [shl, 1, 60]], used]],
                            [ret, fmsg, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_wire_encode_status",
            [[v, val], [is_remote, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let-mv',
                [[fmsg, i64], [ek, i64]],
                [call, "rt_w2p_encode_impl", v, is_remote],
                [ret, fmsg, ['if', ['!=', fmsg, 0], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_wire_encode",
            [[v, val], [is_remote, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[fmsg, i64], [ek, i64]],
                [call, "rt_w2p_encode_impl", v, is_remote],
                ['if', ['!=', fmsg, 0], [ret, fmsg]],
                [
                    'if',
                    ['==', ek, 1],
                    ['call-void', "rt_fatal_str", [data, "rt_d_w2p_eb_escape"]],
                    [
                        'if',
                        ['==', ek, 2],
                        ['call-void', "rt_gc_oom"],
                        [
                            'if',
                            ['==', ek, 3],
                            ['call-void', "rt_sb_stack_err"],
                            [
                                'if',
                                ['==', ek, 4],
                                ['call-void', "rt_sandbox_fuel_err"],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_unser"]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_dec_fail",
            [[cst, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[cp, ptr, ['i64->ptr', cst]]],
                [store, i64, cp, 16, 0],
                [
                    'if',
                    ['==', [load, i64, cp, 24], 0],
                    ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_msg_err"]]
                ],
                [ret, [nil]]
            ]
        ]
    ].

%% Piece 1 of rt_w2p_dec_val: wire tag fetch and primitive/string/symbol decoders.
% local
xa_air_rt_w2p_dec_val_piece_1() ->
    [
        'let',
        [[op, i64, [zext, i64, [load, i8, ['i64->ptr', cur], 0]]]],
        ['set!', cur, ['+', cur, 1]],
        [store, i64, cp, 0, cur],
        [
            'if',
            ['==', op, 1],
            [
                progn,
                ['if', ['u>', ['+', cur, 8], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[xv, i64, [load, i64, ['i64->ptr', cur], 0]]],
                    [store, i64, cp, 0, ['+', cur, 8]],
                    ['if', ['!=', [sar, [shl, xv, 3], 3], xv], [ret, [call, "rt_w2p_dec_fail", cst]]],
                    [ret, ['fix-word', [shl, xv, 3]]]
                ]
            ]
        ],
        ['if', ['==', op, 0], [ret, [nil]]],
        [
            'if',
            ['==', op, 5],
            [
                'let',
                [
                    [rlst, val, [nil]],
                    [cont, i64, 1],
                    [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<', depth, 256]]]
                ],
                [
                    while,
                    ['!=', cont, 0],
                    [
                        'let',
                        [
                            [el, val, [nil]],
                            [c0, i64, [load, i64, ['i64->ptr', cst], 0]],
                            [e0, i64, [load, i64, ['i64->ptr', cst], 8]],
                            [fast, i64, 0]
                        ],
                        [
                            'if',
                            ['and', sb_fast, ['u<', c0, e0]],
                            [
                                'let',
                                [[eop, i64, [zext, i64, [load, i8, ['i64->ptr', c0], 0]]]],
                                [
                                    'if',
                                    ['==', eop, 0],
                                    [progn, [store, i64, ['i64->ptr', cst], 0, ['+', c0, 1]], ['set!', fast, 1]],
                                    [
                                        'if',
                                        ['and', ['==', eop, 1], ['u<=', ['+', c0, 9], e0]],
                                        [
                                            'let',
                                            [[xv, i64, [load, i64, ['i64->ptr', c0], 1]]],
                                            [
                                                'if',
                                                ['==', [sar, [shl, xv, 3], 3], xv],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', cst], 0, ['+', c0, 9]],
                                                    ['set!', el, ['fix-word', [shl, xv, 3]]],
                                                    ['set!', fast, 1]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['and', ['==', eop, 4], ['u<=', ['+', c0, 5], e0]],
                                            [
                                                'let',
                                                [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c0], 1]]], [p0, i64, ['+', c0, 5]]],
                                                [
                                                    'if',
                                                    ['and', ['u<=', slen, 4096], ['u<=', ['+', p0, slen], e0]],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', cst], 0, ['+', p0, slen]],
                                                        ['set!', el, [call, "rt_intern_buf_ptr", p0, slen]],
                                                        ['set!', fast, 1]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['and', ['==', eop, 3], ['u<=', ['+', c0, 5], e0]],
                                                [
                                                    'let',
                                                    [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c0], 1]]], [p0, i64, ['+', c0, 5]]],
                                                    [
                                                        'if',
                                                        ['and', ['u<=', slen, 67108864], ['u<=', ['+', p0, slen], e0]],
                                                        [
                                                            progn,
                                                            [store, i64, ['i64->ptr', cst], 0, ['+', p0, slen]],
                                                            ['set!', el, [call, "rt_w1s_str_from_buf", p0, slen]],
                                                            ['set!', fast, 1]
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
                            'if',
                            ['==', fast, 0],
                            [
                                progn,
                                ['set!', el, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]],
                                ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]]
                            ]
                        ],
                        [
                            'let*',
                            [[hp0, i64, ['hp-get']], [nxt, i64, ['+', hp0, 24]]],
                            [
                                'if',
                                ['and', ['u>=', nxt, hp0], ['u<=', nxt, ['hl-get']]],
                                [
                                    'let',
                                    [[pp, ptr, ['i64->ptr', hp0]]],
                                    ['hp-set', nxt],
                                    [store, i64, pp, 0, 6152],
                                    [store, val, pp, 8, el],
                                    [store, val, pp, 16, rlst],
                                    ['set!', rlst, ['i64->val', ['or', hp0, 1]]]
                                ],
                                ['set!', rlst, [call, "rt_b_cons", el, rlst]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[nc, i64, [load, i64, ['i64->ptr', cst], 0]], [ne, i64, [load, i64, ['i64->ptr', cst], 8]]],
                        ['if', ['u>=', nc, ne], [ret, [call, "rt_w2p_dec_fail", cst]]],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', nc], 0]], 5],
                            [store, i64, ['i64->ptr', cst], 0, ['+', nc, 1]],
                            ['set!', cont, 0]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [tl, val, [nil]],
                        [c1, i64, [load, i64, ['i64->ptr', cst], 0]],
                        [e1, i64, [load, i64, ['i64->ptr', cst], 8]]
                    ],
                    [
                        'if',
                        ['and', sb_fast, ['u<', c1, e1], ['==', [zext, i64, [load, i8, ['i64->ptr', c1], 0]], 0]],
                        [store, i64, ['i64->ptr', cst], 0, ['+', c1, 1]],
                        [
                            progn,
                            ['set!', tl, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]],
                            ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [acc, val, tl],
                            [rc, val, rlst],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']]
                        ],
                        [
                            while,
                            ['==', ['and', ['val->i64', rc], 7], 1],
                            [
                                'let*',
                                [[obj, i64, ['-', ['val->i64', rc], 1]], [nx, val, [load, val, ['i64->ptr', obj], 16]]],
                                [
                                    'if',
                                    ['and', ['u>=', obj, ns], ['u<', obj, ne]],
                                    [store, val, ['i64->ptr', obj], 16, acc],
                                    ['call-void', "rt_rem_slot", ['+', obj, 16], ['val->i64', acc]]
                                ],
                                ['set!', acc, rc],
                                ['set!', rc, nx]
                            ]
                        ],
                        [ret, acc]
                    ]
                ]
            ]
        ]
    ].

%% Piece 2 of rt_w2p_dec_val: f64, pid, and cons/list decoders.
% local
xa_air_rt_w2p_dec_val_piece_2() ->
    [
        [
            'if',
            ['==', op, 3],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                    [
                        'if',
                        ['or', ['u>', slen, 67108864], ['u>', ['+', p0, slen], 'end']],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, ['+', p0, slen]],
                    [ret, [call, "rt_w1s_str_from_buf", p0, slen]]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 4],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                    [
                        'if',
                        ['or', ['u>', slen, 4096], ['u>', ['+', p0, slen], 'end']],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, ['+', p0, slen]],
                    [ret, [call, "rt_intern_buf_ptr", p0, slen]]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 6],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[cnt, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                    [
                        'if',
                        ['or', ['u>', cnt, 33554432], ['u>', cnt, ['-', 'end', p0]]],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, p0],
                    [
                        'let',
                        [
                            [out, val, [call, "rt_w2p_alloc_vec_nil", cnt]],
                            [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<', depth, 256]]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [
                                    [el, val, [nil]],
                                    [c0, i64, [load, i64, ['i64->ptr', cst], 0]],
                                    [e0, i64, [load, i64, ['i64->ptr', cst], 8]],
                                    [fast, i64, 0]
                                ],
                                [
                                    'if',
                                    ['and', sb_fast, ['u<', c0, e0]],
                                    [
                                        'let',
                                        [[eop, i64, [zext, i64, [load, i8, ['i64->ptr', c0], 0]]]],
                                        [
                                            'if',
                                            ['==', eop, 0],
                                            [progn, [store, i64, ['i64->ptr', cst], 0, ['+', c0, 1]], ['set!', fast, 1]],
                                            [
                                                'if',
                                                ['and', ['==', eop, 1], ['u<=', ['+', c0, 9], e0]],
                                                [
                                                    'let',
                                                    [[xv, i64, [load, i64, ['i64->ptr', c0], 1]]],
                                                    [
                                                        'if',
                                                        ['==', [sar, [shl, xv, 3], 3], xv],
                                                        [
                                                            progn,
                                                            [store, i64, ['i64->ptr', cst], 0, ['+', c0, 9]],
                                                            ['set!', el, ['fix-word', [shl, xv, 3]]],
                                                            ['set!', fast, 1]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['and', ['==', eop, 4], ['u<=', ['+', c0, 5], e0]],
                                                    [
                                                        'let',
                                                        [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c0], 1]]], [sp0, i64, ['+', c0, 5]]],
                                                        [
                                                            'if',
                                                            ['and', ['u<=', slen, 4096], ['u<=', ['+', sp0, slen], e0]],
                                                            [
                                                                progn,
                                                                [store, i64, ['i64->ptr', cst], 0, ['+', sp0, slen]],
                                                                ['set!', el, [call, "rt_intern_buf_ptr", sp0, slen]],
                                                                ['set!', fast, 2]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', eop, 3], ['u<=', ['+', c0, 5], e0]],
                                                        [
                                                            'let',
                                                            [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c0], 1]]], [sp0, i64, ['+', c0, 5]]],
                                                            [
                                                                'if',
                                                                ['and', ['u<=', slen, 67108864], ['u<=', ['+', sp0, slen], e0]],
                                                                [
                                                                    progn,
                                                                    [store, i64, ['i64->ptr', cst], 0, ['+', sp0, slen]],
                                                                    ['set!', el, [call, "rt_w1s_str_from_buf", sp0, slen]],
                                                                    ['set!', fast, 2]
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
                                    'if',
                                    ['==', fast, 1],
                                    [storex, val, ['i64->ptr', ['-', ['val->i64', out], 5]], i, 8, 16, el],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', fast, 0],
                                            [
                                                progn,
                                                ['set!', el, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]],
                                                ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [
                                                [vobj, i64, ['-', ['val->i64', out], 5]],
                                                [ns, i64, ['tc-load', 'nursery-start']],
                                                [ne, i64, ['tc-load', 'nursery-end']]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', vobj, ns], ['u<', vobj, ne]],
                                                [storex, val, ['i64->ptr', vobj], i, 8, 16, el],
                                                ['call-void', "rt_rem_slot", ['+', vobj, ['+', 16, [shl, i, 3]]], ['val->i64', el]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Piece 3 of rt_w2p_dec_val: map, vector, and packed-vector decoders.
% local
xa_air_rt_w2p_dec_val_piece_3() ->
    [
        [
            'if',
            ['==', op, 7],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[cnt, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                    [
                        'if',
                        ['or', ['u>', cnt, 16777216], ['u>', [shl, cnt, 1], ['-', 'end', p0]]],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, p0],
                    [
                        'let',
                        [
                            [m, val, [call, "rt_b_make_map"]],
                            [sb_fast, b1, ['and', ['!=', ['tc-load', sandbox], 2], ['<', depth, 256]]],
                            [i, i64, 0]
                        ],
                        [
                            while,
                            ['<', i, cnt],
                            [
                                'let',
                                [
                                    [mk, val, [nil]],
                                    [c0, i64, [load, i64, ['i64->ptr', cst], 0]],
                                    [e0, i64, [load, i64, ['i64->ptr', cst], 8]],
                                    [kfast, i64, 0]
                                ],
                                [
                                    'if',
                                    ['and', sb_fast, ['u<', c0, e0]],
                                    [
                                        'let',
                                        [[kop, i64, [zext, i64, [load, i8, ['i64->ptr', c0], 0]]]],
                                        [
                                            'if',
                                            ['and', ['==', kop, 4], ['u<=', ['+', c0, 5], e0]],
                                            [
                                                'let',
                                                [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c0], 1]]], [kp0, i64, ['+', c0, 5]]],
                                                [
                                                    'if',
                                                    ['and', ['u<=', slen, 4096], ['u<=', ['+', kp0, slen], e0]],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', cst], 0, ['+', kp0, slen]],
                                                        ['set!', mk, [call, "rt_intern_buf_ptr", kp0, slen]],
                                                        ['set!', kfast, 1]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['and', ['==', kop, 1], ['u<=', ['+', c0, 9], e0]],
                                                [
                                                    'let',
                                                    [[xv, i64, [load, i64, ['i64->ptr', c0], 1]]],
                                                    [
                                                        'if',
                                                        ['==', [sar, [shl, xv, 3], 3], xv],
                                                        [
                                                            progn,
                                                            [store, i64, ['i64->ptr', cst], 0, ['+', c0, 9]],
                                                            ['set!', mk, ['fix-word', [shl, xv, 3]]],
                                                            ['set!', kfast, 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', kfast, 0],
                                    [
                                        progn,
                                        ['set!', mk, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]],
                                        ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [mv, val, [nil]],
                                        [c1, i64, [load, i64, ['i64->ptr', cst], 0]],
                                        [e1, i64, [load, i64, ['i64->ptr', cst], 8]],
                                        [vfast, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['and', sb_fast, ['u<', c1, e1]],
                                        [
                                            'let',
                                            [[vop, i64, [zext, i64, [load, i8, ['i64->ptr', c1], 0]]]],
                                            [
                                                'if',
                                                ['==', vop, 0],
                                                [progn, [store, i64, ['i64->ptr', cst], 0, ['+', c1, 1]], ['set!', vfast, 1]],
                                                [
                                                    'if',
                                                    ['and', ['==', vop, 1], ['u<=', ['+', c1, 9], e1]],
                                                    [
                                                        'let',
                                                        [[xv, i64, [load, i64, ['i64->ptr', c1], 1]]],
                                                        [
                                                            'if',
                                                            ['==', [sar, [shl, xv, 3], 3], xv],
                                                            [
                                                                progn,
                                                                [store, i64, ['i64->ptr', cst], 0, ['+', c1, 9]],
                                                                ['set!', mv, ['fix-word', [shl, xv, 3]]],
                                                                ['set!', vfast, 1]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', vop, 3], ['u<=', ['+', c1, 5], e1]],
                                                        [
                                                            'let',
                                                            [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c1], 1]]], [vp0, i64, ['+', c1, 5]]],
                                                            [
                                                                'if',
                                                                ['and', ['u<=', slen, 67108864], ['u<=', ['+', vp0, slen], e1]],
                                                                [
                                                                    progn,
                                                                    [store, i64, ['i64->ptr', cst], 0, ['+', vp0, slen]],
                                                                    ['set!', mv, [call, "rt_w1s_str_from_buf", vp0, slen]],
                                                                    ['set!', vfast, 1]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            'if',
                                                            ['and', ['==', vop, 4], ['u<=', ['+', c1, 5], e1]],
                                                            [
                                                                'let',
                                                                [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', c1], 1]]], [vp0, i64, ['+', c1, 5]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['u<=', slen, 4096], ['u<=', ['+', vp0, slen], e1]],
                                                                    [
                                                                        progn,
                                                                        [store, i64, ['i64->ptr', cst], 0, ['+', vp0, slen]],
                                                                        ['set!', mv, [call, "rt_intern_buf_ptr", vp0, slen]],
                                                                        ['set!', vfast, 1]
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
                                        'if',
                                        ['==', vfast, 0],
                                        [
                                            progn,
                                            ['set!', mv, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]],
                                            ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]]
                                        ]
                                    ],
                                    ['set!', m, [call, "rt_fbip_map_put", m, mk, mv]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 10],
            [
                progn,
                [
                    'if',
                    ['or', ['!=', is_rem, 0], ['u>', ['+', cur, 8], 'end']],
                    [ret, [call, "rt_w2p_dec_fail", cst]]
                ],
                [
                    'let*',
                    [[sv, i64, [load, i64, ['i64->ptr', cur], 0]], [m, i64, ['-', ['-', sv, 2], 16]]],
                    [store, i64, cp, 0, ['+', cur, 8]],
                    ['if', ['==', [call, "rt_w2p_sbin_register", m], 0], [ret, [call, "rt_w2p_dec_fail", cst]]],
                    [ret, ['i64->val', ['or', ['+', m, 16], 2]]]
                ]
            ]
        ],
        [
            'if',
            ['or', ['==', op, 8], ['==', op, 11]],
            [
                progn,
                ['if', ['u>', ['+', cur, 8], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let*',
                    [
                        [raw0, i64, [load, i64, ['i64->ptr', cur], 0]],
                        [hdr, i64, ['if', ['==', op, 8], 4168, 4312]],
                        [
                            raw_v,
                            i64,
                            [
                                'if',
                                ['and', ['==', op, 8], ['!=', is_rem, 0], ['==', [shr, raw0, 32], 0]],
                                ['or', raw0, -4294967296],
                                raw0
                            ]
                        ]
                    ],
                    [store, i64, cp, 0, ['+', cur, 8]],
                    [
                        'let',
                        [[p, i64, [call, "rt_alloc", 16]]],
                        [store, i64, ['i64->ptr', p], 0, hdr],
                        [store, i64, ['i64->ptr', p], 8, raw_v],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ]
    ].

%% Piece 4 of rt_w2p_dec_val: remaining container, bigint, and fallback decoders.
% local
xa_air_rt_w2p_dec_val_piece_4() ->
    [
        [
            'if',
            ['==', op, 2],
            [
                progn,
                ['if', ['u>', ['+', cur, 12], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let*',
                    [
                        [sign, i64, [load, i64, ['i64->ptr', cur], 0]],
                        [nl, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 8]]],
                        [p0, i64, ['+', cur, 12]],
                        [lbytes, i64, [shl, nl, 2]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', sign, 1], ['!=', sign, -1]],
                            ['==', nl, 0],
                            ['u>', nl, 65536],
                            ['u>', ['+', p0, lbytes], 'end']
                        ],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [
                        'if',
                        ['==', [loadx, i32, ['i64->ptr', p0], ['-', nl, 1], 4, 0], 0],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, ['+', p0, lbytes]],
                    [
                        'let*',
                        [
                            [totb, i64, ['and', ['+', ['+', 24, lbytes], 7], -8]],
                            [p, i64, [call, "rt_alloc", totb]],
                            [pp, ptr, ['i64->ptr', p]]
                        ],
                        [store, i64, pp, 0, ['or', [shl, totb, 8], 48]],
                        [store, i64, pp, 8, sign],
                        [store, i64, pp, 16, nl],
                        ['if', ['>', totb, 24], [store, i64, ['i64->ptr', ['+', p, totb]], -8, 0]],
                        [memcpy, ['i64->ptr', ['+', p, 24]], ['i64->ptr', p0], lbytes],
                        [ret, [call, "rt_big_norm", ['i64->val', ['or', p, 6]]]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['or', ['==', op, 12], ['==', op, 21], ['==', op, 16], ['==', op, 17], ['==', op, 18]],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let*',
                    [
                        [cnt, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                        [p0, i64, ['+', cur, 4]],
                        [eb, i64, ['if', ['or', ['==', op, 12], ['==', op, 21]], 8, ['if', ['==', op, 18], 1, 4]]],
                        [
                            maxc,
                            i64,
                            [
                                'if',
                                ['or', ['==', op, 12], ['==', op, 21]],
                                33554430,
                                ['if', ['==', op, 18], 268435456, 134217724]
                            ]
                        ],
                        [
                            sub,
                            i64,
                            [
                                'if',
                                ['==', op, 12],
                                136,
                                ['if', ['==', op, 21], 56, ['if', ['==', op, 16], 88, ['if', ['==', op, 17], 184, 248]]]
                            ]
                        ],
                        [dbytes, i64, ['*', cnt, eb]]
                    ],
                    [
                        'if',
                        ['or', ['u>', cnt, maxc], ['u>', ['+', p0, dbytes], 'end']],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, ['+', p0, dbytes]],
                    [
                        'let*',
                        [[totb, i64, ['and', ['+', ['+', 16, dbytes], 7], -8]], [p, i64, [call, "rt_alloc", totb]]],
                        [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], sub]],
                        [store, i64, ['i64->ptr', p], 8, cnt],
                        ['if', ['>', totb, 16], [store, i64, ['i64->ptr', ['+', p, totb]], -8, 0]],
                        ['if', ['>', dbytes, 0], [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', p0], dbytes]],
                        [ret, ['i64->val', ['or', p, 5]]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['or', ['==', op, 13], ['==', op, 14]],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [
                        [nf, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]],
                        [sub, i64, ['if', ['==', op, 13], 120, 152]]
                    ],
                    ['if', ['u>', nf, 33554432], [ret, [call, "rt_w2p_dec_fail", cst]]],
                    [store, i64, cp, 0, ['+', cur, 4]],
                    [
                        'let',
                        [[tval, val, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]]],
                        ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]],
                        ['if', ['!=', ['and', ['val->i64', tval], 7], 3], [ret, [call, "rt_w2p_dec_fail", cst]]],
                        [
                            'let*',
                            [
                                [c2, i64, [load, i64, ['i64->ptr', cst], 0]],
                                [e2, i64, [load, i64, ['i64->ptr', cst], 8]],
                                [dbytes, i64, [shl, nf, 3]]
                            ],
                            ['if', ['u>', ['+', c2, dbytes], e2], [ret, [call, "rt_w2p_dec_fail", cst]]],
                            [store, i64, ['i64->ptr', cst], 0, ['+', c2, dbytes]],
                            [
                                'let*',
                                [[totb, i64, ['+', 16, dbytes]], [p, i64, [call, "rt_alloc", totb]]],
                                [store, i64, ['i64->ptr', p], 0, ['or', [shl, totb, 8], sub]],
                                [store, val, ['i64->ptr', p], 8, tval],
                                ['if', ['>', dbytes, 0], [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', c2], dbytes]],
                                [ret, ['i64->val', ['or', p, 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 15],
            [
                progn,
                ['if', ['u>', ['+', cur, 4], 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]],
                [
                    'let',
                    [[slen, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 0]]], [p0, i64, ['+', cur, 4]]],
                    [
                        'if',
                        ['or', ['u>', slen, 67108864], ['u>', ['+', p0, slen], 'end']],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, ['+', p0, slen]],
                    [
                        'let*',
                        [[bstr, val, [call, "rt_w1s_str_from_buf", p0, slen]], [sp, i64, [call, "rt_alloc", 32]]],
                        [store, i64, ['i64->ptr', sp], 0, 8392],
                        [store, val, ['i64->ptr', sp], 8, bstr],
                        [store, i64, ['i64->ptr', sp], 16, 0],
                        [store, i64, ['i64->ptr', sp], 24, slen],
                        [ret, ['i64->val', ['or', sp, 5]]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 19],
            [
                progn,
                [
                    'if',
                    ['or', ['!=', is_rem, 0], ['u>', ['+', cur, 8], 'end']],
                    [ret, [call, "rt_w2p_dec_fail", cst]]
                ],
                [
                    'let',
                    [[pend, i64, [load, i64, ['i64->ptr', cur], 0]]],
                    [store, i64, cp, 0, ['+', cur, 8]],
                    [
                        'let',
                        [[fslot, val, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]]],
                        ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]],
                        [
                            'let',
                            [[fp, i64, [call, "rt_alloc", 24]]],
                            [store, i64, ['i64->ptr', fp], 0, 6320],
                            [store, val, ['i64->ptr', fp], 8, fslot],
                            [store, i64, ['i64->ptr', fp], 16, pend],
                            [
                                'if',
                                ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                [
                                    'if',
                                    ['==', [call, "rt_w1s_fut_weak_reg", fp, pend, 0], 0],
                                    [ret, [call, "rt_w2p_dec_fail", cst]],
                                    [xadd, i64, ['i64->ptr', ['+', pend, 56]], 0, 1]
                                ]
                            ],
                            [ret, ['i64->val', ['or', fp, 5]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 20],
            [
                progn,
                [
                    'if',
                    ['or', ['!=', is_rem, 0], ['u>', ['+', cur, 20], 'end']],
                    [ret, [call, "rt_w2p_dec_fail", cst]]
                ],
                [
                    'let',
                    [
                        [fn_p, i64, [load, i64, ['i64->ptr', cur], 0]],
                        [ar, i64, [load, i64, ['i64->ptr', cur], 8]],
                        [nenv, i64, [zext, i64, [load, i32, ['i64->ptr', cur], 16]]],
                        [p0, i64, ['+', cur, 20]]
                    ],
                    [
                        'if',
                        ['or', ['u>', nenv, 65536], ['u>', nenv, ['-', 'end', p0]]],
                        [ret, [call, "rt_w2p_dec_fail", cst]]
                    ],
                    [store, i64, cp, 0, p0],
                    [
                        'let',
                        [[sv, val, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]]],
                        ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]],
                        [
                            'let',
                            [[clo, val, [call, "rt_alloc_clo", fn_p, ar, nenv, sv]], [i, i64, 0]],
                            [
                                while,
                                ['<', i, nenv],
                                [
                                    'let',
                                    [[ev, val, [call, "rt_w2p_dec_val", cst, ['+', depth, 1]]]],
                                    ['if', ['==', [load, i64, ['i64->ptr', cst], 16], 0], [ret, [nil]]],
                                    [
                                        'let',
                                        [
                                            [cobj, i64, ['-', ['val->i64', clo], 4]],
                                            [ns, i64, ['tc-load', 'nursery-start']],
                                            [ne, i64, ['tc-load', 'nursery-end']]
                                        ],
                                        [
                                            'if',
                                            ['and', ['u>=', cobj, ns], ['u<', cobj, ne]],
                                            [storex, val, ['i64->ptr', cobj], i, 8, 40, ev],
                                            ['call-void', "rt_rem_slot", ['+', cobj, ['+', 40, [shl, i, 3]]], ['val->i64', ev]]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [ret, clo]
                        ]
                    ]
                ]
            ]
        ],
        [ret, [call, "rt_w2p_dec_fail", cst]]
    ].

%% Rebuilds rt_w2p_dec_val from quoted pieces so every helper stays under the size cap.
% local
xa_air_rt_w2p_dec_val_form() ->
    xa_air_rt_w2p_concat(
        [
            [
                routine,
                "rt_w2p_dec_val",
                [[cst, i64], [depth, i64]],
                '->',
                [val],
                ['if', ['>', depth, 256], [ret, [call, "rt_w2p_dec_fail", cst]]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1s_sb_tick"]]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', cst]],
                                [cur, i64, [load, i64, cp, 0]],
                                ['end', i64, [load, i64, cp, 8]],
                                [is_rem, i64, [load, i64, cp, 24]]
                            ],
                            ['if', ['u>=', cur, 'end'], [ret, [call, "rt_w2p_dec_fail", cst]]]
                        ],
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    xa_air_rt_w2p_dec_val_piece_1(),
                                    xa_air_rt_w2p_dec_val_piece_2(),
                                    xa_air_rt_w2p_dec_val_piece_3(),
                                    xa_air_rt_w2p_dec_val_piece_4()
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    ).

%% Part 15 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_wire_decode .. rt_xheap_copy (2 routines).
% local
xa_air_rt_w2p_lock_part_15() ->
    [
        [
            routine,
            "rt_wire_decode",
            [[msg, i64]],
            '->',
            [val, i64],
            [
                'let*',
                [
                    [mp, ptr, ['i64->ptr', msg]],
                    [fl, i64, [load, i64, mp, 16]],
                    [is_rem, i64, ['and', [shr, fl, 62], 1]],
                    [plen, i64, ['and', fl, 4294967295]],
                    [beg, i64, ['+', msg, 24]],
                    ['end', i64, ['+', beg, plen]],
                    [cst, i64, ['ptr->i64', [alloca, 32]]]
                ],
                [
                    'if',
                    ['and', ['==', is_rem, 0], ['!=', ['and', fl, [shl, 1, 60]], 0]],
                    ['call-void', "rt_w2p_hold_gc_pressure"]
                ],
                [
                    'let',
                    [[cp, ptr, ['i64->ptr', cst]]],
                    [store, i64, cp, 0, beg],
                    [store, i64, cp, 8, 'end'],
                    [store, i64, cp, 16, 1],
                    [store, i64, cp, 24, is_rem]
                ],
                [
                    'let*',
                    [
                        [v, val, [call, "rt_w2p_dec_val", cst, 0]],
                        [cp2, ptr, ['i64->ptr', cst]],
                        [ok, i64, [load, i64, cp2, 16]]
                    ],
                    [
                        'if',
                        ['and', ['!=', ok, 0], ['!=', is_rem, 0], ['!=', [load, i64, cp2, 0], [load, i64, cp2, 8]]],
                        ['set!', ok, 0]
                    ],
                    [ret, ['if', ['!=', ok, 0], v, [nil]], ok]
                ]
            ]
        ],
        [
            routine,
            "rt_xheap_copy",
            [[v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [msg, i64, [call, "rt_wire_encode", v, 0]],
                    [one, i64, ['ptr->i64', [alloca, 8]]],
                    [tcr, i64, ['tc-load', base]]
                ],
                [store, i64, ['i64->ptr', one], 0, ['or', msg, 1]],
                [store, i64, ['i64->ptr', ['+', tcr, 69656]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tcr, 69664]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tcr, 69672]], 0, one],
                [store, i64, ['i64->ptr', ['+', tcr, 69680]], 0, 1],
                [store, i64, ['i64->ptr', ['+', tcr, 69688]], 0, 0],
                [
                    'let-mv',
                    [[out, val], [ok, i64]],
                    [call, "rt_wire_decode", msg],
                    [call, "rt_w2p_pool_rec_clear"],
                    ['call-void', "rt_w2p_msg_free", msg],
                    ['if', ['==', ok, 0], ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_msg_err"]]],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Returns Wave 2 Parallel spinlocks, perm allocator, thread TC, msg/sbin, and wire codec routines.
xa_air_rt_w2p_lock_codec_routines() ->
    xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_lock_part_01(),
            xa_air_rt_w2p_lock_part_02(),
            xa_air_rt_w2p_lock_part_03(),
            xa_air_rt_w2p_lock_part_04(),
            xa_air_rt_w2p_lock_part_05(),
            xa_air_rt_w2p_lock_part_06(),
            xa_air_rt_w2p_lock_part_07(),
            xa_air_rt_w2p_lock_part_08(),
            xa_air_rt_w2p_lock_part_09(),
            xa_air_rt_w2p_lock_part_10(),
            xa_air_rt_w2p_sbin_register_routines(),
            xa_air_rt_w2p_lock_part_11(),
            xa_air_rt_w2p_lock_part_12(),
            xa_air_rt_w2p_lock_part_13(),
            [xa_air_rt_w2p_enc_val_form()],
            xa_air_rt_w2p_lock_part_14(),
            [xa_air_rt_w2p_dec_val_form()],
            xa_air_rt_w2p_lock_part_15()
        ]
    ).

