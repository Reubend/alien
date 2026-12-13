% [Alien pure view (erlang) | 29 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_rt_core_routines/0]).

%% Emit configuration parsing, simulator RNG, and TC cleanup routines.
% local
xa_acr_rt_core_env_and_tc_cleanup() ->
    [
        [
            routine,
            "rt_acr_parse_env_u64",
            [[key_ptr, i64], [key_len, i64], [def_val, i64], [min_val, i64], [max_val, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[vp, i64], [vl, i64]],
                [call, "rt_w2p_env_get", key_ptr, key_len],
                ['if', ['or', ['==', vp, 0], ['<=', vl, 0]], [ret, def_val]],
                [
                    'let',
                    [[acc, i64, 0], [i, i64, 0]],
                    [
                        while,
                        ['<', i, vl],
                        [
                            'let',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', vp], i]]]],
                            ['if', ['or', ['<', c, 48], ['>', c, 57]], [ret, def_val]],
                            [
                                'if',
                                ['>', acc, 900000000000000000],
                                ['set!', acc, max_val],
                                [
                                    progn,
                                    ['set!', acc, ['+', ['*', acc, 10], ['-', c, 48]]],
                                    ['if', ['>', acc, max_val], ['set!', acc, max_val]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['<', acc, min_val], [ret, min_val]],
                    ['if', ['>', acc, max_val], [ret, max_val]],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_parse_sim_seed",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[vp, i64], [vl, i64]],
                [call, "rt_w2p_env_get", ['val->i64', [data, "acr_d_env_sim_seed"]], 19],
                ['if', ['or', ['==', vp, 0], ['<=', vl, 0]], [ret, 0]],
                [
                    'let',
                    [[acc, i64, 0], [i, i64, 0]],
                    [
                        while,
                        ['<', i, vl],
                        [
                            'let*',
                            [[c, i64, [zext, i64, [load, i8, ['i64->ptr', vp], i]]], [digit, i64, ['-', c, 48]]],
                            ['if', ['or', ['<', c, 48], ['>', c, 57]], [ret, 0]],
                            ['if', ['u>', acc, [udiv, ['-', -1, digit], 10]], [ret, 0]],
                            ['set!', acc, ['+', ['*', acc, 10], digit]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sim_rand",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [rp, i64, ['sym-addr', "acr_sim_rng"]],
                    [x0, i64, [load, i64, ['i64->ptr', rp], 0]],
                    [x1, i64, ['xor', x0, [shr, x0, 12]]],
                    [x2, i64, ['xor', x1, [shl, x1, 25]]],
                    [x3, i64, ['xor', x2, [shr, x2, 27]]]
                ],
                [store, i64, ['i64->ptr', rp], 0, x3],
                [ret, ['*', x3, 2685821657736338717]]
            ]
        ],
        [
            routine,
            "rt_acr_scrub_qwords",
            [[p, i64], [n, i64]],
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
                        'if',
                        ['!=', [loadx, i64, ['i64->ptr', p], i, 8, 0], 0],
                        [storex, i64, ['i64->ptr', p], i, 8, 0, 0]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_scrub_tc",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_acr_scrub_qwords", tc, 64],
            ['call-void', "rt_acr_scrub_qwords", ['+', tc, 63392], 4],
            ['call-void', "rt_acr_scrub_qwords", ['+', tc, 65472], 8],
            ['call-void', "rt_acr_scrub_qwords", ['+', tc, 69632], 21],
            ['call-void', "rt_acr_scrub_qwords", ['+', tc, 72704], 126],
            ['call-void', "rt_acr_scrub_qwords", ['+', tc, 122880], 16]
        ],
        [
            routine,
            "rt_acr_tc_ffi_release",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', ['+', tc, 70064]], 0]]],
                [
                    'if',
                    ['!=', cur, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 70064]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 74224]], 0, 0],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [sz, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                [
                                    'if',
                                    ['==', sz, 1],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', cur], 16, 0],
                                        [store, i64, ['i64->ptr', cur], 24, 0],
                                        [store, i64, ['i64->ptr', cur], 32, 0]
                                    ],
                                    ['if', ['u>=', sz, 4096], ['sys-void', munmap, cur, sz]]
                                ],
                                ['set!', cur, nxt]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70080]], 0], 0],
                [store, i64, ['i64->ptr', ['+', tc, 70080]], 0, 0]
            ]
        ]
    ].

%% Emit the cold-slot ledger and actor-region allocator.
% local
xa_acr_rt_core_slab_alloc() ->
    [
        [
            routine,
            "rt_acr_slab_cold_push_locked",
            [[stk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[cp, i64, ['sym-addr', "acr_slab_cold_pages"]], [pg, i64, [load, i64, ['i64->ptr', cp], 0]]],
                [
                    'if',
                    ['or', ['==', pg, 0], ['>=', [load, i64, ['i64->ptr', pg], 8], 510]],
                    [
                        'let',
                        [[np, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]],
                        ['if', ['or', ['<=', np, 0], ['u>', np, -4096]], [ret]],
                        [store, i64, ['i64->ptr', np], 0, pg],
                        [store, i64, ['i64->ptr', np], 8, 0],
                        [store, i64, ['i64->ptr', cp], 0, np],
                        ['set!', pg, np]
                    ]
                ],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', pg], 8]]],
                    [storex, i64, ['i64->ptr', pg], cnt, 8, 16, stk],
                    [store, i64, ['i64->ptr', pg], 8, ['+', cnt, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_slab_cold_pop_locked",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, i64, ['sym-addr', "acr_slab_cold_pages"]], [pg, i64, [load, i64, ['i64->ptr', cp], 0]]],
                ['if', ['==', pg, 0], [ret, 0]],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', pg], 8]]],
                    [
                        'if',
                        ['<=', cnt, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', cp], 0, [load, i64, ['i64->ptr', pg], 0]],
                            ['sys-void', munmap, pg, 4096],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let*',
                        [[ni, i64, ['-', cnt, 1]], [stk, i64, [loadx, i64, ['i64->ptr', pg], ni, 8, 16]]],
                        [
                            'if',
                            ['==', ni, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', cp], 0, [load, i64, ['i64->ptr', pg], 0]],
                                ['sys-void', munmap, pg, 4096]
                            ],
                            [store, i64, ['i64->ptr', pg], 8, ni]
                        ],
                        [ret, stk]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_alloc_actor_region",
            nil,
            '->',
            [i64, i64, i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ssz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_stack_bytes"]], 0]],
                    [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                    [slab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0]]
                ],
                [
                    'if',
                    ['==', slab, 0],
                    [
                        'let*',
                        [
                            [slot_sz, i64, ['+', ['+', ssz, ['if', ['==', ['arch-id'], 1], 147456, 135168]], nsz]],
                            [m, i64, [sys, mmap, 0, slot_sz, 3, 34, -1, 0]]
                        ],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0, 0, 0, 0]],
                        [
                            'if',
                            ['<', [sys, mprotect, m, ['if', ['==', ['arch-id'], 1], 16384, 4096], 0], 0],
                            [progn, ['sys-void', munmap, m, slot_sz], [ret, 0, 0, 0, 0]]
                        ],
                        ['let*', [[tc, i64, ['+', m, ssz]], [ns, i64, ['+', tc, 123008]]], [ret, m, tc, ns, ['+', ns, nsz]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [slot_sz, i64, ['+', ['+', ssz, nsz], ['if', ['==', ['arch-id'], 1], 16384, 12288]]],
                        [lk, i64, ['sym-addr', "acr_slab_lock"]],
                        [fp, i64, ['sym-addr', "acr_slab_free"]],
                        [stk, i64, 0]
                    ],
                    [
                        'let*',
                        [
                            [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                            [mslot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124064], 0]]
                        ],
                        [
                            'if',
                            ['!=', mslot, 0],
                            [
                                'let',
                                [[b, i64, [call, "rt_acr_mag_pop", mslot, 112, 120, lk, ['sym-addr', "acr_slab_batches"]]]],
                                [
                                    'if',
                                    ['!=', b, 0],
                                    ['let', [[ns, i64, ['+', b, 896]]], [ret, ['-', ['-', b, ssz], 2560], 0, ns, ['+', ns, nsz]]]
                                ]
                            ]
                        ]
                    ],
                    ['call-void', "rt_acr_pool_lock", lk],
                    [
                        'let',
                        [[b, i64, [call, "rt_acr_glob_pop", fp, ['sym-addr', "acr_slab_batches"], 112, 120]]],
                        [
                            'if',
                            ['!=', b, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_slab_warm_add_locked", -1],
                                ['call-void', "rt_spin_unlock", lk],
                                ['let', [[ns, i64, ['+', b, 896]]], [ret, ['-', ['-', b, ssz], 2560], 0, ns, ['+', ns, nsz]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[cstk, i64, [call, "rt_acr_slab_cold_pop_locked"]]],
                        [
                            'if',
                            ['!=', cstk, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['let', [[ns, i64, ['+', ['+', cstk, ssz], 3456]]], [ret, cstk, 0, ns, ['+', ns, nsz]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[chunk_sz, i64, ['*', slot_sz, 256]]],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [
                                    [cur, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_slab_cur"]], 0]],
                                    ['end', i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_slab_end"]], 0]]
                                ],
                                [
                                    'if',
                                    ['and', ['!=', cur, 0], ['u<=', ['+', cur, slot_sz], 'end']],
                                    [
                                        progn,
                                        ['set!', stk, cur],
                                        [store, i64, ['i64->ptr', ['sym-addr', "acr_slab_cur"]], 0, ['+', cur, slot_sz]],
                                        ['call-void', "rt_spin_unlock", lk],
                                        [break]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "acr_slab_growing"]], 0], 0],
                                    [
                                        progn,
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_growing"]], 0, 1],
                                        ['call-void', "rt_spin_unlock", lk],
                                        [
                                            'let',
                                            [[m, i64, [sys, mmap, 0, chunk_sz, 3, 34, -1, 0]]],
                                            ['call-void', "rt_acr_pool_lock", lk],
                                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_growing"]], 0, 0],
                                            [
                                                'if',
                                                ['or', ['<=', m, 0], ['u>', m, -4096]],
                                                [progn, ['call-void', "rt_spin_unlock", lk], [ret, 0, 0, 0, 0]]
                                            ],
                                            [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, chunk_sz]]],
                                            [store, i64, ['i64->ptr', ['sym-addr', "acr_slab_end"]], 0, ['+', m, chunk_sz]],
                                            [store, i64, ['i64->ptr', ['sym-addr', "acr_slab_cur"]], 0, ['+', m, slot_sz]],
                                            ['set!', stk, m],
                                            ['call-void', "rt_spin_unlock", lk],
                                            [break]
                                        ]
                                    ]
                                ],
                                ['call-void', "rt_spin_unlock", lk],
                                [
                                    'let',
                                    [[spn, i64, 0]],
                                    [
                                        while,
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_growing"]], 0], 0],
                                        [
                                            'if',
                                            ['<', spn, 64],
                                            [progn, ['spin-hint'], ['set!', spn, ['+', spn, 1]]],
                                            [progn, ['sys-void', sched_yield], ['set!', spn, 0]]
                                        ]
                                    ]
                                ],
                                ['call-void', "rt_acr_pool_lock", lk]
                            ]
                        ]
                    ],
                    ['let', [[ns, i64, ['+', ['+', stk, ssz], 3456]]], [ret, stk, 0, ns, ['+', ns, nsz]]]
                ]
            ]
        ]
    ].

%% Emit slot release and bounded slab reclamation on yield.
% local
xa_acr_rt_core_slab_release() ->
    [
        [
            routine,
            "rt_acr_free_actor_region",
            [[stk, i64], [tc, i64], [ns, i64], [rb, i64], [ssz, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', stk, 0], ['<=', ssz, 0]], [ret]],
            [
                'let*',
                [
                    [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                    [slab, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0]],
                    [b, i64, ['+', ['+', stk, ssz], 2560]],
                    [cns, i64, ['if', ['==', slab, 0], ['+', tc, 123008], ['+', b, 896]]]
                ],
                ['if', ['and', ['!=', ns, 0], ['!=', ns, cns]], ['call-void', "rt_acr_nur_free", ns, nsz]],
                ['if', ['and', ['!=', rb, 0], ['!=', rb, ['+', cns, nsz]]], ['sys-void', munmap, rb, 4096]],
                [
                    'if',
                    ['!=', slab, 0],
                    [
                        'let*',
                        [
                            [lk, i64, ['sym-addr', "acr_slab_lock"]],
                            [fp, i64, ['sym-addr', "acr_slab_free"]],
                            [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                            [mslot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124064], 0]]
                        ],
                        [
                            'if',
                            ['!=', mslot, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_mag_push", mslot, b, 112, 120, lk, ['sym-addr', "acr_slab_batches"]],
                                [ret]
                            ]
                        ],
                        ['call-void', "rt_spin_lock", lk],
                        [store, i64, ['i64->ptr', b], 112, [load, i64, ['i64->ptr', fp], 0]],
                        [store, i64, ['i64->ptr', fp], 0, b],
                        ['call-void', "rt_acr_slab_warm_add_locked", 1],
                        ['call-void', "rt_spin_unlock", lk],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', tc, ['+', stk, ssz]],
                    ['sys-void', munmap, stk, ['+', ['+', ssz, ['if', ['==', ['arch-id'], 1], 147456, 135168]], nsz]],
                    [progn, ['sys-void', munmap, tc, 131072], ['sys-void', munmap, stk, ssz]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_slab_warm_add_locked",
            [[delta, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['sym-addr', "acr_slab_warm_count"]]]],
                ['store-rel', i64, p, 0, ['+', [load, i64, p, 0], delta]],
                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_slab_act"]], 0, 1]
            ]
        ],
        [
            routine,
            "rt_acr_slab_detach_excess",
            [[gb, i64], [fp, i64], [keep, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bp, i64, gb], [sp, i64, fp], [room, i64, keep]],
                [
                    while,
                    ['>=', room, 32],
                    [
                        'let',
                        [[b, i64, [load, i64, ['i64->ptr', bp], 0]]],
                        ['if', ['==', b, 0], [break]],
                        ['set!', bp, ['+', b, 120]],
                        ['set!', room, ['-', room, 32]]
                    ]
                ],
                [
                    'let',
                    [[b, i64, [load, i64, ['i64->ptr', bp], 0]]],
                    [
                        'if',
                        ['!=', b, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', bp], 0, [load, i64, ['i64->ptr', b], 120]],
                            ['call-void', "rt_acr_slab_warm_add_locked", -32],
                            [ret, b]
                        ]
                    ]
                ],
                [
                    while,
                    ['>', room, 0],
                    [
                        'let',
                        [[s, i64, [load, i64, ['i64->ptr', sp], 0]]],
                        ['if', ['==', s, 0], [ret, 0]],
                        ['set!', sp, ['+', s, 112]],
                        ['set!', room, ['-', room, 1]]
                    ]
                ],
                [
                    'let',
                    [[s, i64, [load, i64, ['i64->ptr', sp], 0]]],
                    [
                        'if',
                        ['!=', s, 0],
                        [
                            'let',
                            [[last, i64, s], [k, i64, 1]],
                            [
                                while,
                                ['and', ['<', k, 32], ['!=', [load, i64, ['i64->ptr', last], 112], 0]],
                                ['set!', last, [load, i64, ['i64->ptr', last], 112]],
                                ['set!', k, ['+', k, 1]]
                            ],
                            [store, i64, ['i64->ptr', sp], 0, [load, i64, ['i64->ptr', last], 112]],
                            [store, i64, ['i64->ptr', last], 112, 0],
                            ['call-void', "rt_acr_slab_warm_add_locked", ['-', 0, k]]
                        ]
                    ],
                    [ret, s]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_slab_reclaim_yield",
            [[w, i64], [wseq_s, i64], [dl, i64], [epfd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s], [ret, 1]],
            [
                'if',
                ['>', dl, 0],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]]],
                    ['if', ['or', ['<', now, 0], ['>=', now, dl]], [ret, 1]]
                ]
            ],
            [
                impl,
                ['acr-no-reactor', [progn]],
                [
                    portable,
                    ['if', ['>=', epfd, 0], ['if', ['>', [call, "rt_w1s_ppoll_fd", epfd, 1, 0], 0], [ret, 1]]]
                ]
            ],
            [ret, 0]
        ]
    ].

%% Set the idle reclaimer's optional epoll fd; no shard state exists in the actor-only variant.
% local
xa_acr_rt_core_idle_epfd() ->
    [
        impl,
        ['acr-no-reactor', [progn]],
        [
            portable,
            [
                'let*',
                [
                    [shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [wid, i64, [load, i64, ['i64->ptr', w], 72]],
                    [
                        sh,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['!=', shs, 0],
                                ['>=', wid, 0],
                                ['<', wid, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                            ],
                            ['+', shs, [shl, wid, 7]],
                            0
                        ]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', sh, 0], ['>', ['load-acq', i64, ['i64->ptr', sh], 32], 0]],
                    ['set!', epfd, [load, i64, ['i64->ptr', sh], 8]]
                ]
            ]
        ]
    ].

%% Emit the idle slab reclamation path.
% local
xa_acr_rt_core_slab_idle() ->
    [[routine, "rt_acr_slab_reclaim_idle", [[w, i64], [wseq_s, i64], [dl, i64]], '->', nil, [attrs, noguard], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_enabled"]], 0], 0], [progn, ['call-void', "rt_acr_msg_pool_trim_idle", w, wseq_s, dl, -1], ['call-void', "rt_acr_old_pool_trim_idle", w, wseq_s, dl, -1], [ret]]], ['let*', [[ssz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_stack_bytes"]], 0]], [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]], [slot_sz, i64, ['+', ['+', ssz, nsz], ['if', ['==', ['arch-id'], 1], 16384, 12288]]], [pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]], [nw_r, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]], [keep, i64, ['if', ['<=', pcap, 16], 0, ['if', ['>', nw_r, 16], [shl, nw_r, 2], 64]]], [warm, i64, ['sym-addr', "acr_slab_warm_count"]], [lk, i64, ['sym-addr', "acr_slab_lock"]], [gb, i64, ['sym-addr', "acr_slab_batches"]], [fp, i64, ['sym-addr', "acr_slab_free"]], [sp_buf, i64, ['ptr->i64', [alloca, 256]]], [epfd, i64, -1], [trim_ok, i64, 0]], xa_acr_rt_core_idle_epfd(), ['if', ['<=', pcap, 16], ['let', [[mslot, i64, ['+', [load, i64, ['i64->ptr', w], 48], 124064]]], [while, ['and', ['>', [load, i64, ['i64->ptr', mslot], 8], pcap], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['let*', [[b, i64, [load, i64, ['i64->ptr', mslot], 0]], [nxt, i64, [load, i64, ['i64->ptr', b], 112]], [s0, i64, ['-', ['-', b, ssz], 2560]]], [store, i64, ['i64->ptr', mslot], 0, nxt], [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]], ['call-void', "rt_acr_madvise_inward", s0, ['+', s0, slot_sz]], ['call-void', "rt_spin_lock", lk], ['call-void', "rt_acr_slab_cold_push_locked", s0], ['call-void', "rt_spin_unlock", lk]]]]], ['if', ['or', ['>', ['load-acq', i64, ['i64->ptr', warm], 0], keep], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_batches"]], 0], 0]], ['set!', trim_ok, [call, "rt_acr_slab_trim_ready"]]], [while, ['and', ['!=', trim_ok, 0], ['>', ['load-acq', i64, ['i64->ptr', warm], 0], keep], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['let', [[batch, i64, 0], [cnt, i64, 0]], ['call-void', "rt_spin_lock", lk], ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s], ['>', [load, i64, ['i64->ptr', warm], 0], keep]], ['set!', batch, [call, "rt_acr_slab_detach_excess", gb, fp, keep]]], ['call-void', "rt_spin_unlock", lk], ['if', ['==', batch, 0], [break]], ['let', [[cur, i64, batch]], [while, ['!=', cur, 0], ['let', [[nxt, i64, [load, i64, ['i64->ptr', cur], 112]], [s0, i64, ['-', ['-', cur, ssz], 2560]]], ['call-void', "rt_acr_madvise_inward", s0, ['+', s0, slot_sz]], ['if', ['<', cnt, 32], [progn, [storex, i64, ['i64->ptr', sp_buf], cnt, 8, 0, s0], ['set!', cnt, ['+', cnt, 1]]], [progn, ['call-void', "rt_spin_lock", lk], ['call-void', "rt_acr_slab_cold_push_locked", s0], ['call-void', "rt_spin_unlock", lk]]], ['set!', cur, nxt]]]], ['if', ['>', cnt, 0], [progn, ['call-void', "rt_spin_lock", lk], ['let', [[j, i64, 0]], [while, ['<', j, cnt], ['call-void', "rt_acr_slab_cold_push_locked", [loadx, i64, ['i64->ptr', sp_buf], j, 8, 0]], ['set!', j, ['+', j, 1]]]], ['call-void', "rt_spin_unlock", lk]]]]], ['let', [[tlk, i64, ['sym-addr', "acr_tcp_lock"]], [tgb, i64, ['sym-addr', "acr_tcp_batches"]], [keep_b, i64, ['if', ['<=', pcap, 16], 0, ['if', ['>', nw_r, 16], [shr, ['+', nw_r, 15], 4], 2]]]], [while, ['and', ['!=', trim_ok, 0], ['!=', ['load-acq', i64, ['i64->ptr', tgb], 0], 0], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['let', [[tb, i64, 0]], ['call-void', "rt_spin_lock", tlk], ['if', ['==', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s], ['let', [[prev, i64, 0], [cur, i64, [load, i64, ['i64->ptr', tgb], 0]], [seen, i64, 0]], [while, ['and', ['!=', cur, 0], ['<', seen, keep_b]], ['set!', prev, cur], ['set!', cur, [load, i64, ['i64->ptr', ['+', cur, 122952]], 0]], ['set!', seen, ['+', seen, 1]]], ['if', ['and', ['!=', cur, 0], ['==', [load, i64, ['i64->ptr', ['+', cur, 122992]], 0], 0]], ['let', [[nxt, i64, [load, i64, ['i64->ptr', ['+', cur, 122952]], 0]]], ['if', ['==', prev, 0], [store, i64, ['i64->ptr', tgb], 0, nxt], [store, i64, ['i64->ptr', ['+', prev, 122952]], 0, nxt]], [store, i64, ['i64->ptr', ['+', cur, 122952]], 0, 0], ['set!', tb, cur]]]]], ['call-void', "rt_spin_unlock", tlk], ['if', ['==', tb, 0], [break]], ['let', [[c, i64, tb]], [while, ['!=', c, 0], ['let', [[nx, i64, [load, i64, ['i64->ptr', ['+', c, 122944]], 0]]], ['call-void', "rt_acr_tc_drop_cold_pages", c], ['set!', c, nx]]]], [store, i64, ['i64->ptr', ['+', tb, 122992]], 0, 1], ['call-void', "rt_spin_lock", tlk], ['let', [[tail, i64, [load, i64, ['i64->ptr', tgb], 0]]], ['if', ['==', tail, 0], [store, i64, ['i64->ptr', tgb], 0, tb], [progn, [while, ['!=', [load, i64, ['i64->ptr', ['+', tail, 122952]], 0], 0], ['set!', tail, [load, i64, ['i64->ptr', ['+', tail, 122952]], 0]]], [store, i64, ['i64->ptr', ['+', tail, 122952]], 0, tb]]]], ['call-void', "rt_spin_unlock", tlk]]]], ['if', ['!=', trim_ok, 0], ['if', ['and', ['<=', ['load-acq', i64, ['i64->ptr', warm], 0], keep], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_ns"]], 0, 0]]], ['call-void', "rt_acr_msg_pool_trim_idle", w, wseq_s, dl, epfd], ['call-void', "rt_acr_old_pool_trim_idle", w, wseq_s, dl, epfd], ['call-void', "rt_acr_nur_pool_trim_idle", w, wseq_s, dl, epfd]]]].

%% Emit batch and TC acquisition plus cold-page advice.
% local
xa_acr_rt_core_tc_pool_get() ->
    [
        [
            routine,
            "rt_acr_glob_pop",
            [[fp, i64], [gbatch, i64], [link, i64], [blink, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, [load, i64, ['i64->ptr', fp], 0]]],
                [
                    'if',
                    ['!=', h, 0],
                    [progn, [store, i64, ['i64->ptr', fp], 0, [load, i64, ['i64->ptr', ['+', h, link]], 0]], [ret, h]]
                ]
            ],
            [
                'let',
                [[b, i64, [load, i64, ['i64->ptr', gbatch], 0]]],
                ['if', ['==', b, 0], [ret, 0]],
                [store, i64, ['i64->ptr', gbatch], 0, [load, i64, ['i64->ptr', ['+', b, blink]], 0]],
                [store, i64, ['i64->ptr', fp], 0, [load, i64, ['i64->ptr', ['+', b, link]], 0]],
                [ret, b]
            ]
        ],
        [
            routine,
            "rt_acr_tc_bump",
            [[cp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                while,
                ['==', 0, 0],
                [
                    'let*',
                    [[cur, i64, ['load-acq', i64, ['i64->ptr', cp], 0]], [slot, i64, ['and', cur, 63]]],
                    ['if', ['or', ['==', cur, 0], ['==', slot, 32]], [ret, 0]],
                    [
                        'let-mv',
                        [['_old', i64], [ok, b1]],
                        [cas, i64, ['i64->ptr', cp], 0, cur, ['+', cur, 1]],
                        ['if', ok, [ret, ['+', ['-', cur, slot], ['*', slot, 135168]]]]
                    ]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_acr_tc_get_ex",
            nil,
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [lk, i64, ['sym-addr', "acr_tcp_lock"]],
                    [fp, i64, ['sym-addr', "acr_tcp_free"]],
                    [batches, i64, ['sym-addr', "acr_tcp_batches"]],
                    [cp, i64, ['sym-addr', "acr_tcp_cur"]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [mslot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124088], 0]]
                ],
                [
                    'if',
                    ['!=', mslot, 0],
                    [
                        'let',
                        [[tc, i64, [call, "rt_acr_mag_pop", mslot, 122944, 122952, lk, batches]]],
                        ['if', ['!=', tc, 0], [ret, tc, 0]]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['load-acq', i64, ['i64->ptr', fp], 0], 0],
                        ['==', ['load-acq', i64, ['i64->ptr', batches], 0], 0]
                    ],
                    ['let', [[tc, i64, [call, "rt_acr_tc_bump", cp]]], ['if', ['!=', tc, 0], [ret, tc, 1]]]
                ],
                ['call-void', "rt_acr_pool_lock", lk],
                [
                    'let',
                    [[tc, i64, [call, "rt_acr_glob_pop", fp, batches, 122944, 122952]]],
                    ['if', ['!=', tc, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, tc, 0]]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[tc, i64, [call, "rt_acr_tc_bump", cp]]],
                        ['if', ['!=', tc, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, tc, 1]]]
                    ],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "acr_tcp_growing"]], 0], 0],
                        [
                            progn,
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_growing"]], 0, 1],
                            ['call-void', "rt_spin_unlock", lk],
                            [
                                'let',
                                [[m, i64, [sys, mmap, 0, 4325376, 3, 34, -1, 0]]],
                                ['call-void', "rt_acr_pool_lock", lk],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_growing"]], 0, 0],
                                [
                                    'if',
                                    ['or', ['<=', m, 0], ['u>', m, -4096]],
                                    [progn, ['call-void', "rt_spin_unlock", lk], [ret, 0, 0]]
                                ],
                                [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, ['or', 4325376, [shl, 1, 62]]]]],
                                ['store-rel', i64, ['i64->ptr', cp], 0, ['+', m, 1]],
                                ['call-void', "rt_spin_unlock", lk],
                                [ret, m, 1]
                            ]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", lk],
                    [
                        'let',
                        [[spn, i64, 0]],
                        [
                            while,
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_growing"]], 0], 0],
                            [
                                'if',
                                ['<', spn, 64],
                                [progn, ['spin-hint'], ['set!', spn, ['+', spn, 1]]],
                                [progn, ['sys-void', sched_yield], ['set!', spn, 0]]
                            ]
                        ]
                    ],
                    ['call-void', "rt_acr_pool_lock", lk]
                ],
                [ret, 0, 0]
            ]
        ],
        [
            routine,
            "rt_acr_tc_get",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['let-mv', [[tc, i64], ['_fresh', i64]], [call, "rt_acr_tc_get_ex"], [ret, tc]]
        ],
        [
            routine,
            "rt_acr_madvise_pages",
            [[lo, i64], [hi, i64], [pg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[a, i64, ['and', ['+', lo, ['-', pg, 1]], ['-', 0, pg]]], [b, i64, ['and', hi, ['-', 0, pg]]]],
                ['if', ['u>=', a, b], [ret, 0]],
                [ret, [call, "rt_acr_madvise", a, ['-', b, a], 4]]
            ]
        ],
        [
            routine,
            "rt_acr_pagesz",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pg, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tc_pgsz"]], 0]]],
                [
                    'if',
                    ['==', pg, 0],
                    [
                        progn,
                        ['set!', pg, [call, "rt_acr_probe_pagesz"]],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tc_pgsz"]], 0, ['if', ['==', pg, 0], -1, pg]]
                    ]
                ],
                [ret, ['if', ['<', pg, 0], 0, pg]]
            ]
        ],
        [
            routine,
            "rt_acr_madvise_inward",
            [[lo, i64], [hi, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pg, i64, 0]],
                [impl, [apple, ['set!', pg, 16384]], [portable, ['set!', pg, [call, "rt_acr_pagesz"]]]],
                [ret, [call, "rt_acr_madvise_pages", lo, hi, pg]]
            ]
        ],
        [
            routine,
            "rt_acr_tc_drop_cold_pages",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [pg, i64, 0],
                    [
                        room,
                        i64,
                        [
                            'if',
                            [
                                'u<',
                                [load, i64, ['i64->ptr', ['+', tc, 69936]], 0],
                                [load, i64, ['i64->ptr', ['+', tc, 69944]], 0]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [impl, [apple, ['set!', pg, 16384]], [portable, ['set!', pg, [call, "rt_acr_pagesz"]]]],
                ['if', ['==', pg, 0], [ret]],
                [
                    'if',
                    ['!=', room, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_madvise_pages", tc, ['+', tc, 69632], pg],
                        ['call-void', "rt_acr_madvise_pages", ['+', tc, 73760], ['+', tc, 122880], pg]
                    ],
                    ['call-void', "rt_acr_madvise_pages", tc, ['+', tc, 122880], pg]
                ],
                [ret]
            ]
        ]
    ].

%% Emit TC pooling, acquisition policy, and state snapshots.
% local
xa_acr_rt_core_tc_pool_state() ->
    [
        [
            routine,
            "rt_acr_tc_put",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [lk, i64, ['sym-addr', "acr_tcp_lock"]],
                    [fp, i64, ['sym-addr', "acr_tcp_free"]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [mslot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124088], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', mslot, 0], ['>=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0], 64]],
                    [
                        'let*',
                        [[dp, ptr, ['i64->ptr', ['+', mslot, 24]]], [d, i64, ['-', [load, i64, dp, 0], 1]]],
                        [
                            'if',
                            ['<=', d, -16],
                            [progn, [store, i64, dp, 0, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, d]],
                            [store, i64, dp, 0, d]
                        ]
                    ],
                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, -1]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, 0],
                [
                    'if',
                    ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 16],
                    ['call-void', "rt_acr_tc_drop_cold_pages", tc]
                ],
                [
                    'if',
                    ['!=', mslot, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_mag_push", mslot, tc, 122944, 122952, lk, ['sym-addr', "acr_tcp_batches"]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_acr_pool_lock", lk],
                [store, i64, ['i64->ptr', ['+', tc, 122944]], 0, [load, i64, ['i64->ptr', fp], 0]],
                [store, i64, ['i64->ptr', fp], 0, tc],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ],
        [
            routine,
            "rt_acr_tc_fresh",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[tc, i64], [fresh, i64]],
                [call, "rt_acr_tc_alloc_ex"],
                ['if', ['==', tc, 0], [ret, 0]],
                ['if', ['==', fresh, 0], ['call-void', "rt_acr_clear_tc", tc]],
                [store, i64, ['i64->ptr', tc], 0, tc],
                [ret, tc]
            ]
        ],
        [
            routine,
            "rt_acr_tc_alloc_ex",
            nil,
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let-mv',
                [[tc, i64], [fresh, i64]],
                [call, "rt_acr_tc_get_ex"],
                [
                    'if',
                    ['!=', tc, 0],
                    [
                        progn,
                        ['if', ['==', fresh, 0], [store, i64, ['i64->ptr', ['+', tc, 122992]], 0, 0]],
                        [
                            'let',
                            [[mslot, i64, [call, "rt_acr_mag_slot", 124088]]],
                            [
                                'if',
                                ['and', ['!=', mslot, 0], ['>=', [load, i64, ['i64->ptr', ['sym-addr', "acr_tc_cache"]], 0], 64]],
                                [
                                    'let*',
                                    [[dp, ptr, ['i64->ptr', ['+', mslot, 24]]], [d, i64, ['+', [load, i64, dp, 0], 1]]],
                                    [
                                        'if',
                                        ['>=', d, 16],
                                        [progn, [store, i64, dp, 0, 0], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, d]],
                                        [store, i64, dp, 0, d]
                                    ]
                                ],
                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_tc_attached"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                [ret, tc, fresh]
            ]
        ],
        [
            routine,
            "rt_acr_tc_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['let-mv', [[tc, i64], ['_fresh', i64]], [call, "rt_acr_tc_alloc_ex"], [ret, tc]]
        ],
        [
            routine,
            "rt_acr_fn_needs_tc",
            [[fn, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', fn], 4]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [hp, i64, ['hp-get']],
                    [os, i64, ['tc-load', 'old-start']],
                    [ob, i64, ['tc-load', 'old-bump']]
                ],
                [
                    ret,
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', ns, 0], ['u>=', obj, ns], ['u<', obj, hp]],
                            ['and', ['!=', os, 0], ['u>=', obj, os], ['u<', obj, ob]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tc_clean",
            [[tc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tp, ptr, ['i64->ptr', tc]]],
                [
                    ret,
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, tp, 208], 0],
                            ['!=', [load, i64, tp, 200], 0],
                            ['!=', [load, i64, tp, 320], 0],
                            ['!=', [load, i64, tp, 400], 0],
                            ['!=', [load, i64, tp, 65472], 0],
                            ['!=', [load, i64, tp, 65496], 0],
                            ['!=', [load, i64, tp, 69632], 0],
                            ['!=', [load, i64, tp, 70040], 0],
                            ['!=', [load, i64, tp, 70056], 0],
                            ['!=', [load, i64, tp, 70064], 0],
                            ['!=', [load, i64, tp, 73696], 0],
                            ['!=', [load, i64, tp, 73704], 0],
                            ['!=', [load, i64, tp, 122904], 0],
                            ['!=', [load, i64, tp, 122984], 0]
                        ],
                        0,
                        1
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tc_snapshot",
            [[tc, i64], [b, i64], [restore, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', restore, 0],
                [
                    progn,
                    [memcpy, ['i64->ptr', b], ['i64->ptr', ['+', tc, 122880]], 112],
                    [memcpy, ['i64->ptr', ['+', b, 112]], ['i64->ptr', ['+', tc, 8]], 504],
                    [memcpy, ['i64->ptr', ['+', b, 616]], ['i64->ptr', ['+', tc, 63392]], 32],
                    [memcpy, ['i64->ptr', ['+', b, 648]], ['i64->ptr', ['+', tc, 65472]], 64],
                    [memcpy, ['i64->ptr', ['+', b, 712]], ['i64->ptr', ['+', tc, 69632]], 168]
                ],
                [
                    progn,
                    [memcpy, ['i64->ptr', ['+', tc, 122880]], ['i64->ptr', b], 112],
                    [memcpy, ['i64->ptr', ['+', tc, 8]], ['i64->ptr', ['+', b, 112]], 504],
                    [memcpy, ['i64->ptr', ['+', tc, 63392]], ['i64->ptr', ['+', b, 616]], 32],
                    [memcpy, ['i64->ptr', ['+', tc, 65472]], ['i64->ptr', ['+', b, 648]], 64],
                    [memcpy, ['i64->ptr', ['+', tc, 69632]], ['i64->ptr', ['+', b, 712]], 168],
                    [store, i64, ['i64->ptr', tc], 0, tc]
                ]
            ]
        ]
    ].

%% Emit allocation and recycling for compact parked-actor blocks.
% local
xa_acr_rt_core_compact_blocks() ->
    [
        [
            routine,
            "rt_acr_cblk_alloc",
            [[cls, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [lk, i64, ['sym-addr', "acr_cblk_lock"]],
                    [fp, i64, ['+', ['sym-addr', "acr_cblk_free"], [shl, cls, 3]]],
                    [gb, i64, ['+', ['sym-addr', "acr_cblk_batches"], [shl, cls, 3]]],
                    [bsz, i64, [shl, ['+', cls, 1], 6]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [stc, i64, ['if', ['!=', mw, 0], [load, i64, ['i64->ptr', mw], 48], 0]],
                    [mslot, i64, ['if', ['!=', stc, 0], ['+', stc, ['+', 124128, [shl, cls, 4]]], 0]]
                ],
                [
                    'if',
                    ['!=', mslot, 0],
                    [
                        'let',
                        [[mb, i64, [call, "rt_acr_mag_pop", mslot, 0, 8, lk, gb]]],
                        ['if', ['!=', mb, 0], [ret, mb]],
                        [
                            'if',
                            ['<', cls, 31],
                            [
                                'let',
                                [[ub, i64, [call, "rt_acr_mag_pop", ['+', mslot, 16], 0, 8, lk, ['+', gb, 8]]]],
                                ['if', ['!=', ub, 0], [ret, ub]]
                            ]
                        ],
                        [
                            'let*',
                            [[bp, i64, ['+', stc, 124640]], [p, i64, [load, i64, ['i64->ptr', bp], 0]]],
                            [
                                'if',
                                ['or', ['==', p, 0], ['u>', ['+', p, bsz], [load, i64, ['i64->ptr', bp], 8]]],
                                [
                                    'let',
                                    [[m, i64, [sys, mmap, 0, 262144, 3, 32802, -1, 0]]],
                                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                                    ['set!', p, m],
                                    [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, 262144]]],
                                    [store, i64, ['i64->ptr', bp], 8, ['+', m, 262144]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', bp], 0, ['+', p, bsz]],
                            [ret, p]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_pool_lock", lk],
                [
                    'let',
                    [[gbk, i64, [call, "rt_acr_glob_pop", fp, gb, 0, 8]]],
                    ['if', ['!=', gbk, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, gbk]]]
                ],
                [
                    'let',
                    [
                        [p, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_cblk_ptr"]], 0]],
                        [e, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_cblk_end"]], 0]],
                        [drop_m, i64, 0]
                    ],
                    [
                        'if',
                        ['or', ['==', p, 0], ['u>', ['+', p, bsz], e]],
                        [
                            progn,
                            ['call-void', "rt_spin_unlock", lk],
                            [
                                'let',
                                [[m, i64, [sys, mmap, 0, 1048576, 3, 34, -1, 0]]],
                                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                                ['call-void', "rt_acr_pool_lock", lk],
                                ['set!', p, [load, i64, ['i64->ptr', ['sym-addr', "acr_cblk_ptr"]], 0]],
                                ['set!', e, [load, i64, ['i64->ptr', ['sym-addr', "acr_cblk_end"]], 0]],
                                [
                                    'if',
                                    ['and', ['!=', p, 0], ['u<=', ['+', p, bsz], e]],
                                    ['set!', drop_m, m],
                                    [
                                        progn,
                                        ['set!', p, m],
                                        [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, 1048576]]],
                                        [store, i64, ['i64->ptr', ['sym-addr', "acr_cblk_end"]], 0, ['+', m, 1048576]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['sym-addr', "acr_cblk_ptr"]], 0, ['+', p, bsz]],
                    ['call-void', "rt_spin_unlock", lk],
                    ['if', ['!=', drop_m, 0], ['sys-void', munmap, drop_m, 1048576]],
                    [ret, p]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_cblk_pop_free",
            [[cls, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_cblk_lock"]],
                    [fp, i64, ['+', ['sym-addr', "acr_cblk_free"], [shl, cls, 3]]],
                    [gb, i64, ['+', ['sym-addr', "acr_cblk_batches"], [shl, cls, 3]]],
                    [mslot, i64, [call, "rt_acr_mag_slot", ['+', 124128, [shl, cls, 4]]]]
                ],
                [
                    'if',
                    ['!=', mslot, 0],
                    [
                        'let',
                        [[mb, i64, [call, "rt_acr_mag_pop", mslot, 0, 8, lk, gb]]],
                        ['if', ['!=', mb, 0], [ret, mb]]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['load-acq', i64, ['i64->ptr', fp], 0], 0],
                        ['==', ['load-acq', i64, ['i64->ptr', gb], 0], 0]
                    ],
                    [ret, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[gbk, i64, [call, "rt_acr_glob_pop", fp, gb, 0, 8]]],
                    ['call-void', "rt_spin_unlock", lk],
                    [ret, gbk]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_cblk_shrink",
            [[act, i64], [b, i64], [ncls, i64], [used_bytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cls, i64, [load, i64, ['i64->ptr', b], 0]], [bp, i64, [call, "rt_acr_mag_slot", 124640]]],
                ['if', ['or', ['==', bp, 0], ['<', ncls, 0], ['>=', ncls, cls]], [ret]],
                [
                    'let*',
                    [
                        [
                            newest,
                            i64,
                            ['if', ['==', [load, i64, ['i64->ptr', bp], 0], ['+', b, [shl, ['+', cls, 1], 6]]], 1, 0]
                        ],
                        [mslot, i64, [call, "rt_acr_mag_slot", ['+', 124128, [shl, ncls, 4]]]],
                        [
                            has_free,
                            i64,
                            [
                                'if',
                                [
                                    'or',
                                    ['and', ['!=', mslot, 0], ['!=', [load, i64, ['i64->ptr', mslot], 0], 0]],
                                    [
                                        '!=',
                                        ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_cblk_batches"], [shl, ncls, 3]]], 0],
                                        0
                                    ],
                                    ['!=', ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_cblk_free"], [shl, ncls, 3]]], 0], 0]
                                ],
                                1,
                                0
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['!=', has_free, 0], ['==', [load, i64, ['i64->ptr', b], 16], 0]],
                        [
                            'let',
                            [[nb, i64, [call, "rt_acr_cblk_pop_free", ncls]]],
                            [
                                'if',
                                ['!=', nb, 0],
                                [
                                    progn,
                                    [memcpy, ['i64->ptr', nb], ['i64->ptr', b], used_bytes],
                                    [store, i64, ['i64->ptr', nb], 0, ncls],
                                    [store, i64, ['i64->ptr', act], 248, nb],
                                    [
                                        'if',
                                        ['!=', newest, 0],
                                        [store, i64, ['i64->ptr', bp], 0, b],
                                        ['call-void', "rt_acr_cblk_free", b]
                                    ],
                                    [ret]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', newest, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', bp], 0, ['+', b, [shl, ['+', ncls, 1], 6]]],
                            [store, i64, ['i64->ptr', b], 0, ncls]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_cblk_free",
            [[b, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [cls, i64, [load, i64, ['i64->ptr', b], 0]],
                    [lk, i64, ['sym-addr', "acr_cblk_lock"]],
                    [fp, i64, ['+', ['sym-addr', "acr_cblk_free"], [shl, cls, 3]]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [
                        mslot,
                        i64,
                        ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], ['+', 124128, [shl, cls, 4]]], 0]
                    ]
                ],
                [
                    'if',
                    ['!=', mslot, 0],
                    [
                        progn,
                        [
                            'call-void',
                            "rt_acr_mag_push",
                            mslot,
                            b,
                            0,
                            8,
                            lk,
                            ['+', ['sym-addr', "acr_cblk_batches"], [shl, cls, 3]]
                        ],
                        [ret]
                    ]
                ],
                ['call-void', "rt_spin_lock", lk],
                [store, i64, ['i64->ptr', b], 0, [load, i64, ['i64->ptr', fp], 0]],
                [store, i64, ['i64->ptr', fp], 0, b],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ]
    ].

%% Emit the per-worker message-node magazine: a lock-free [head, count] list at sched TC+127600 that refills from
%% and spills to acr_msg_batches in B-node batches (B = 32 x 4 KiB on x86-64, 8 x 16 KiB on AArch64), so steady fanout
%% takes acr_msg_lock once per B nodes. A magazine keeps at most 2B nodes (256 KiB) warm per worker and is never trimmed;
%% the global pool counts only nodes on acr_msg_head and acr_msg_batches (acr_msg_cnt = |head| + B * |batches|).
% local
xa_acr_rt_core_msg_mag() ->
    [
        [
            routine,
            "rt_acr_msg_mag",
            [[cap, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', cap, 512], [ret, 0]],
            [tailcall, "rt_acr_mag_slot", 127600]
        ],
        [
            routine,
            "rt_acr_msg_node_init",
            [[n, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [store, i64, ['i64->ptr', n], 0, 0],
            [store, i64, ['i64->ptr', n], 8, nsz],
            [store, i64, ['i64->ptr', n], 16, 0],
            [ret, n]
        ],
        [
            routine,
            "rt_acr_msg_refill",
            [[ms, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_msg_lock"]],
                    [hd, i64, ['sym-addr', "acr_msg_head"]],
                    [gb, i64, ['sym-addr', "acr_msg_batches"]],
                    [ca, i64, ['sym-addr', "acr_msg_cnt"]],
                    [ga, i64, ['sym-addr', "acr_msg_gact"]],
                    [bsz, i64, ['if', ['==', ['arch-id'], 1], 8, 32]],
                    [fst, i64, 0],
                    [n, i64, 0]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', ['load-acq', i64, ['i64->ptr', gb], 0], 0],
                        ['==', ['load-acq', i64, ['i64->ptr', hd], 0], 0]
                    ],
                    [ret, 0]
                ],
                ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                ['set!', fst, [load, i64, ['i64->ptr', gb], 0]],
                [
                    'if',
                    ['!=', fst, 0],
                    [progn, [store, i64, ['i64->ptr', gb], 0, [load, i64, ['i64->ptr', fst], 8]], ['set!', n, bsz]],
                    [
                        'let',
                        [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [lst, i64, 0]],
                        ['set!', fst, cur],
                        [
                            while,
                            ['and', ['!=', cur, 0], ['<', n, bsz]],
                            ['set!', lst, cur],
                            ['set!', cur, [load, i64, ['i64->ptr', cur], 0]],
                            ['set!', n, ['+', n, 1]]
                        ],
                        ['if', ['!=', lst, 0], [store, i64, ['i64->ptr', lst], 0, 0]],
                        [store, i64, ['i64->ptr', hd], 0, cur]
                    ]
                ],
                [
                    'if',
                    ['!=', n, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ca], 0, ['-', [load, i64, ['i64->ptr', ca], 0], n]],
                        [store, i64, ['i64->ptr', ga], 0, ['+', [load, i64, ['i64->ptr', ga], 0], 1]]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                ['if', ['==', n, 0], [ret, 0]],
                [store, i64, ['i64->ptr', ms], 0, [load, i64, ['i64->ptr', fst], 0]],
                [store, i64, ['i64->ptr', ms], 8, ['-', n, 1]],
                [tailcall, "rt_acr_msg_node_init", fst, nsz]
            ]
        ],
        [
            routine,
            "rt_acr_msg_spill",
            [[ms, i64], [cap, i64], [nsz, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [b, i64, [load, i64, ['i64->ptr', ms], 0]],
                    [lst, i64, [load, i64, ['i64->ptr', ms], 0]],
                    [bsz, i64, ['if', ['==', ['arch-id'], 1], 8, 32]],
                    [i, i64, 1],
                    [lk, i64, ['sym-addr', "acr_msg_lock"]],
                    [ca, i64, ['sym-addr', "acr_msg_cnt"]]
                ],
                [while, ['<', i, bsz], ['set!', lst, [load, i64, ['i64->ptr', lst], 0]], ['set!', i, ['+', i, 1]]],
                [store, i64, ['i64->ptr', ms], 0, [load, i64, ['i64->ptr', lst], 0]],
                [store, i64, ['i64->ptr', ms], 8, ['-', [load, i64, ['i64->ptr', ms], 8], bsz]],
                [store, i64, ['i64->ptr', lst], 0, 0],
                ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', ca], 0]]],
                    [
                        'if',
                        ['<=', ['+', cnt, bsz], cap],
                        [
                            'let',
                            [[gb, i64, ['sym-addr', "acr_msg_batches"]], [ga, i64, ['sym-addr', "acr_msg_gact"]]],
                            [store, i64, ['i64->ptr', b], 8, [load, i64, ['i64->ptr', gb], 0]],
                            [store, i64, ['i64->ptr', gb], 0, b],
                            [store, i64, ['i64->ptr', ca], 0, ['+', cnt, bsz]],
                            [store, i64, ['i64->ptr', ga], 0, ['+', [load, i64, ['i64->ptr', ga], 0], 1]],
                            ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                            [ret]
                        ]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                [
                    while,
                    ['!=', b, 0],
                    ['let', [[nx, i64, [load, i64, ['i64->ptr', b], 0]]], ['sys-void', munmap, b, nsz], ['set!', b, nx]]
                ]
            ]
        ]
    ].

%% Emit ACR-dedicated message-node pool (page-size-aware 16 MiB default cap, overridable via
%% ALIEN_ACR_MSG_POOL_CAP) and wire encoder so high-fanout non-immediate bursts reuse nodes without
%% 256-node munmap TLB shootdowns or touching stock w2_par.
% local
xa_acr_rt_core_msg_pool() ->
    [
        [
            routine,
            "rt_acr_msg_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [raw_cap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_cap"]], 0]],
                    [cap, i64, ['if', ['>', raw_cap, 0], ['-', raw_cap, 1], ['if', ['==', ['arch-id'], 1], 1024, 4096]]],
                    [ms, i64, [call, "rt_acr_msg_mag", cap]]
                ],
                [
                    'if',
                    ['!=', ms, 0],
                    [
                        'let',
                        [[h, i64, [load, i64, ['i64->ptr', ms], 0]]],
                        [
                            'if',
                            ['!=', h, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ms], 0, [load, i64, ['i64->ptr', h], 0]],
                                [store, i64, ['i64->ptr', ms], 8, ['-', [load, i64, ['i64->ptr', ms], 8], 1]],
                                [tailcall, "rt_acr_msg_node_init", h, nsz]
                            ]
                        ],
                        ['let', [[r, i64, [call, "rt_acr_msg_refill", ms, nsz]]], ['if', ['!=', r, 0], [ret, r]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_head"]], 0], 0],
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_batches"]], 0], 0]
                        ],
                        [
                            'let',
                            [[lk, i64, ['sym-addr', "acr_msg_lock"]], [n, i64, 0]],
                            ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                            [
                                'set!',
                                n,
                                [call, "rt_acr_glob_pop", ['sym-addr', "acr_msg_head"], ['sym-addr', "acr_msg_batches"], 0, 8]
                            ],
                            [
                                'if',
                                ['!=', n, 0],
                                [
                                    'let',
                                    [[ca, i64, ['sym-addr', "acr_msg_cnt"]], [ga, i64, ['sym-addr', "acr_msg_gact"]]],
                                    [store, i64, ['i64->ptr', ca], 0, ['-', [load, i64, ['i64->ptr', ca], 0], 1]],
                                    [store, i64, ['i64->ptr', ga], 0, ['+', [load, i64, ['i64->ptr', ga], 0], 1]]
                                ]
                            ],
                            ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                            ['if', ['!=', n, 0], [tailcall, "rt_acr_msg_node_init", n, nsz]]
                        ]
                    ]
                ],
                [tailcall, "rt_acr_msg_alloc_fresh", ms, cap, nsz]
            ]
        ],
        [
            routine,
            "rt_acr_msg_alloc_fresh",
            [[ms, i64], [cap, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nsh, i64, ['if', ['==', nsz, 16384], 14, 12]],
                    [nper, i64, [shr, 65536, nsh]],
                    [bm, i64, [sys, mmap, 0, 65536, 3, 34, -1, 0]]
                ],
                ['if', ['or', ['<=', bm, 0], ['u>', bm, -4096]], [tailcall, "rt_w2p_msg_alloc", 0]],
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
                [
                    'if',
                    ['!=', ms, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ms], 0, ['+', bm, nsz]],
                        [store, i64, ['i64->ptr', ms], 8, ['-', nper, 1]],
                        [tailcall, "rt_acr_msg_node_init", bm, nsz]
                    ]
                ],
                [
                    'let',
                    [
                        [lk, i64, ['sym-addr', "acr_msg_lock"]],
                        [hd, i64, ['sym-addr', "acr_msg_head"]],
                        [ca, i64, ['sym-addr', "acr_msg_cnt"]]
                    ],
                    ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                    [
                        'let',
                        [[cnt, i64, [load, i64, ['i64->ptr', ca], 0]]],
                        [
                            'if',
                            ['<', ['+', cnt, ['-', nper, 1]], cap],
                            [
                                'let',
                                [[ga, i64, ['sym-addr', "acr_msg_gact"]]],
                                [store, i64, ['i64->ptr', ['+', bm, ['-', 65536, nsz]]], 0, [load, i64, ['i64->ptr', hd], 0]],
                                [store, i64, ['i64->ptr', hd], 0, ['+', bm, nsz]],
                                [store, i64, ['i64->ptr', ca], 0, ['+', cnt, ['-', nper, 1]]],
                                [store, i64, ['i64->ptr', ga], 0, ['+', [load, i64, ['i64->ptr', ga], 0], 1]],
                                ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                            ],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                ['sys-void', munmap, ['+', bm, nsz], ['-', 65536, nsz]]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_acr_msg_node_init", bm, nsz]
            ]
        ],
        [
            routine,
            "rt_acr_msg_free",
            [[msg, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', msg, 0], [ret]],
            [
                'let*',
                [
                    [fl, i64, [load, i64, ['i64->ptr', msg], 16]],
                    [ab, i64, [load, i64, ['i64->ptr', msg], 8]],
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [raw_cap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_cap"]], 0]],
                    [cap, i64, ['if', ['>', raw_cap, 0], ['-', raw_cap, 1], ['if', ['==', ['arch-id'], 1], 1024, 4096]]]
                ],
                [
                    'if',
                    ['and', ['==', ['and', fl, 3746994889972252672], 0], ['==', ab, nsz]],
                    [
                        'let',
                        [[ms, i64, [call, "rt_acr_msg_mag", cap]]],
                        [
                            'if',
                            ['!=', ms, 0],
                            [
                                'let',
                                [[c, i64, ['+', [load, i64, ['i64->ptr', ms], 8], 1]]],
                                [store, i64, ['i64->ptr', msg], 0, [load, i64, ['i64->ptr', ms], 0]],
                                [store, i64, ['i64->ptr', ms], 0, msg],
                                [store, i64, ['i64->ptr', ms], 8, c],
                                ['if', ['<', c, ['if', ['==', ['arch-id'], 1], 16, 64]], [ret]],
                                [tailcall, "rt_acr_msg_spill", ms, cap, nsz]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [lk, i64, ['sym-addr', "acr_msg_lock"]],
                                [hd, i64, ['sym-addr', "acr_msg_head"]],
                                [ca, i64, ['sym-addr', "acr_msg_cnt"]]
                            ],
                            ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                            [
                                'let',
                                [[cnt, i64, [load, i64, ['i64->ptr', ca], 0]]],
                                [
                                    'if',
                                    ['<', cnt, cap],
                                    [
                                        'let',
                                        [[ga, i64, ['sym-addr', "acr_msg_gact"]]],
                                        [store, i64, ['i64->ptr', msg], 0, [load, i64, ['i64->ptr', hd], 0]],
                                        [store, i64, ['i64->ptr', hd], 0, msg],
                                        [store, i64, ['i64->ptr', ca], 0, ['+', cnt, 1]],
                                        [store, i64, ['i64->ptr', ga], 0, ['+', [load, i64, ['i64->ptr', ga], 0], 1]],
                                        ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                        [ret]
                                    ]
                                ]
                            ],
                            ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                        ]
                    ]
                ],
                [tailcall, "rt_w2p_msg_free", msg]
            ]
        ],
        [
            routine,
            "rt_acr_wire_encode",
            [[v, val], [is_remote, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', v]],
            [
                'let',
                [[msg, i64, [call, "rt_acr_msg_alloc"]]],
                ['if', ['==', msg, 0], [progn, ['call-void', "rt_gc_oom"], [ret, 0]]],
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
                        [
                            'if',
                            ['!=', fmsg, 0],
                            [
                                'let',
                                [[old_fl, i64, [load, i64, ['i64->ptr', fmsg], 16]]],
                                [store, i64, ['i64->ptr', fmsg], 16, ['or', ['and', old_fl, [shl, 1, 60]], used]],
                                [ret, fmsg]
                            ]
                        ],
                        [
                            'if',
                            ['==', ek, 1],
                            ['call-void', "rt_prim_oob"],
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
                                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_unser"]]
                                    ]
                                ]
                            ]
                        ],
                        [ret, 0]
                    ]
                ]
            ]
        ]
    ].

%% Emit ACR message-node pool shutdown drain (no-TC, for --acr --lib) and the hysteresis-gated idle trimmer.
% local
xa_acr_rt_core_msg_pool_maint() ->
    [
        [
            routine,
            "rt_acr_msg_pool_drain",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [lp, ptr, ['i64->ptr', ['sym-addr', "acr_msg_lock"]]],
                    [hd, i64, ['sym-addr', "acr_msg_head"]],
                    [gb, i64, ['sym-addr', "acr_msg_batches"]],
                    [cur, i64, 0],
                    [bat, i64, 0]
                ],
                [
                    while,
                    ['!=', [xchg, i64, lp, 0, 1], 0],
                    [while, ['!=', ['load-acq', i64, lp, 0], 0], ['spin-hint']]
                ],
                ['set!', cur, [load, i64, ['i64->ptr', hd], 0]],
                ['set!', bat, [load, i64, ['i64->ptr', gb], 0]],
                [store, i64, ['i64->ptr', hd], 0, 0],
                [store, i64, ['i64->ptr', gb], 0, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "acr_msg_cnt"]], 0, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "acr_msg_gact"]], 0, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_act"]], 0, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_ns"]], 0, 0],
                ['store-rel', i64, lp, 0, 0],
                [
                    while,
                    ['!=', bat, 0],
                    [
                        'let',
                        [[nb, i64, [load, i64, ['i64->ptr', bat], 8]]],
                        [
                            while,
                            ['!=', bat, 0],
                            [
                                'let',
                                [[nx, i64, [load, i64, ['i64->ptr', bat], 0]]],
                                ['call-void', "rt_pal_munmap_raw", bat, nsz],
                                ['set!', bat, nx]
                            ]
                        ],
                        ['set!', bat, nb]
                    ]
                ],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                        ['call-void', "rt_pal_munmap_raw", cur, nsz],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_msg_trim_ready",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [act, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_gact"]], 0]],
                    [now, i64, [call, "rt_acr_now_ns"]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_ns"]], 0]]
                ],
                ['if', ['<=', now, 0], [ret, 1]],
                [
                    'if',
                    [
                        'or',
                        ['==', ts, 0],
                        ['!=', act, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_act"]], 0]]
                    ],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_act"]], 0, act],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_ns"]], 0, now],
                        [ret, 0]
                    ]
                ],
                [ret, ['if', ['>=', ['-', now, ts], 250000000], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_msg_trim_due",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [keep, i64, ['if', ['==', ['arch-id'], 1], 64, 256]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_trim_ns"]], 0]]
                ],
                [
                    'if',
                    ['or', ['==', ts, 0], ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_cnt"]], 0], keep]],
                    [ret, 0]
                ],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]], [due, i64, ['+', ts, 251000000]]],
                    ['if', ['<=', now, 0], [ret, 0]],
                    [ret, ['if', ['>', due, now], due, ['+', now, 10000000]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_msg_trim_detach",
            [[keep, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_msg_lock"]],
                    [hd, i64, ['sym-addr', "acr_msg_head"]],
                    [gb, i64, ['sym-addr', "acr_msg_batches"]],
                    [ca, i64, ['sym-addr', "acr_msg_cnt"]],
                    [batch, i64, 0]
                ],
                ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                [
                    'let',
                    [[cnt, i64, [load, i64, ['i64->ptr', ca], 0]], [b, i64, [load, i64, ['i64->ptr', gb], 0]]],
                    [
                        'if',
                        ['and', ['>', cnt, keep], ['!=', b, 0], ['==', [load, i64, ['i64->ptr', hd], 0], 0]],
                        [
                            progn,
                            [store, i64, ['i64->ptr', gb], 0, [load, i64, ['i64->ptr', b], 8]],
                            [store, i64, ['i64->ptr', ca], 0, ['-', cnt, ['if', ['==', ['arch-id'], 1], 8, 32]]],
                            ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                            [ret, b]
                        ]
                    ],
                    [
                        'let',
                        [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [n, i64, 0]],
                        [
                            while,
                            ['and', ['>', cnt, keep], ['!=', cur, 0], ['<', n, 64]],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                [store, i64, ['i64->ptr', cur], 0, batch],
                                ['set!', batch, cur],
                                ['set!', cur, nxt],
                                ['set!', cnt, ['-', cnt, 1]],
                                ['set!', n, ['+', n, 1]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', hd], 0, cur],
                        [store, i64, ['i64->ptr', ca], 0, cnt]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                [ret, batch]
            ]
        ],
        [
            routine,
            "rt_acr_msg_pool_trim_idle",
            [[w, i64], [wseq_s, i64], [dl, i64], [epfd, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [keep, i64, ['if', ['==', ['arch-id'], 1], 64, 256]],
                    [ca, i64, ['sym-addr', "acr_msg_cnt"]],
                    [done, i64, 0]
                ],
                ['if', ['<=', ['load-acq', i64, ['i64->ptr', ca], 0], keep], [ret]],
                ['if', ['==', [call, "rt_acr_msg_trim_ready"], 0], [ret]],
                [
                    while,
                    ['>', ['load-acq', i64, ['i64->ptr', ca], 0], keep],
                    ['if', ['and', ['==', w, 0], ['>=', done, 256]], [ret]],
                    [
                        'if',
                        ['and', ['!=', w, 0], ['!=', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]],
                        [ret]
                    ],
                    [
                        'let',
                        [[batch, i64, [call, "rt_acr_msg_trim_detach", keep]]],
                        ['if', ['==', batch, 0], [ret]],
                        [
                            while,
                            ['!=', batch, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', batch], 0]]],
                                ['sys-void', munmap, batch, nsz],
                                ['set!', batch, nxt],
                                ['set!', done, ['+', done, 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the sparse TC encoding used for parked actors.
% local
xa_acr_rt_core_sparse_snapshot() ->
    [
        [
            routine,
            "rt_acr_nz_range",
            [[p, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [c, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    ['if', ['!=', [loadx, i64, ['i64->ptr', p], i, 8, 0], 0], ['set!', c, ['+', c, 1]]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, c]
            ]
        ],
        [
            routine,
            "rt_acr_snap_nnz",
            [[tc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    '+',
                    [
                        '+',
                        ['+', [call, "rt_acr_nz_range", ['+', tc, 122880], 14], [call, "rt_acr_nz_range", ['+', tc, 8], 63]],
                        [
                            '+',
                            [call, "rt_acr_nz_range", ['+', tc, 63392], 4],
                            [call, "rt_acr_nz_range", ['+', tc, 65472], 8]
                        ]
                    ],
                    [call, "rt_acr_nz_range", ['+', tc, 69632], 21]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_spk_pack",
            [[p, i64], [n, i64], [bm, i64], [bit0, i64], [d, i64], [lim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', d, 0], [ret, 0]],
            [
                'let',
                [[i, i64, 0], [q, i64, d]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [[v, i64, [loadx, i64, ['i64->ptr', p], i, 8, 0]]],
                        [
                            'if',
                            ['!=', v, 0],
                            [
                                'let*',
                                [[bit, i64, ['+', bit0, i]], [wp, i64, ['+', bm, [shl, [shr, bit, 6], 3]]]],
                                ['if', ['u>', ['+', q, 8], lim], [ret, 0]],
                                [
                                    store,
                                    i64,
                                    ['i64->ptr', wp],
                                    0,
                                    ['or', [load, i64, ['i64->ptr', wp], 0], [shl, 1, ['and', bit, 63]]]
                                ],
                                [store, i64, ['i64->ptr', q], 0, v],
                                ['set!', q, ['+', q, 8]]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, q]
            ]
        ],
        [
            routine,
            "rt_acr_spk_unpack",
            [[p, i64], [n, i64], [bm, i64], [bit0, i64], [q0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [q, i64, q0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [bit, i64, ['+', bit0, i]],
                            [sh, i64, ['and', bit, 63]],
                            [room, i64, ['-', 64, sh]],
                            [take, i64, ['if', ['<', ['-', n, i], room], ['-', n, i], room]],
                            [wv0, i64, [shr, [load, i64, ['i64->ptr', ['+', bm, [shl, [shr, bit, 6], 3]]], 0], sh]],
                            [wv, i64, ['if', ['<', take, 64], ['and', wv0, ['-', [shl, 1, take], 1]], wv0]]
                        ],
                        [
                            while,
                            ['!=', wv, 0],
                            [storex, i64, ['i64->ptr', p], ['+', i, [ctz, wv]], 8, 0, [load, i64, ['i64->ptr', q], 0]],
                            ['set!', q, ['+', q, 8]],
                            ['set!', wv, ['and', wv, ['-', wv, 1]]]
                        ],
                        ['set!', i, ['+', i, take]]
                    ]
                ],
                [ret, q]
            ]
        ],
        [
            routine,
            "rt_acr_snap_sparse",
            [[tc, i64], [s, i64], [restore, i64], [lim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', restore, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', s], 0, 0],
                    [store, i64, ['i64->ptr', s], 8, 0],
                    [
                        'let*',
                        [
                            [d0, i64, [call, "rt_acr_spk_pack", ['+', tc, 122880], 14, s, 0, ['+', s, 16], lim]],
                            [d1, i64, [call, "rt_acr_spk_pack", ['+', tc, 8], 63, s, 14, d0, lim]],
                            [d2, i64, [call, "rt_acr_spk_pack", ['+', tc, 63392], 4, s, 77, d1, lim]],
                            [d3, i64, [call, "rt_acr_spk_pack", ['+', tc, 65472], 8, s, 81, d2, lim]]
                        ],
                        [ret, [call, "rt_acr_spk_pack", ['+', tc, 69632], 21, s, 89, d3, lim]]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [q0, i64, [call, "rt_acr_spk_unpack", ['+', tc, 122880], 14, s, 0, ['+', s, 16]]],
                    [q1, i64, [call, "rt_acr_spk_unpack", ['+', tc, 8], 63, s, 14, q0]],
                    [q2, i64, [call, "rt_acr_spk_unpack", ['+', tc, 63392], 4, s, 77, q1]],
                    [q3, i64, [call, "rt_acr_spk_unpack", ['+', tc, 65472], 8, s, 81, q2]],
                    [q4, i64, [call, "rt_acr_spk_unpack", ['+', tc, 69632], 21, s, 89, q3]]
                ],
                [store, i64, ['i64->ptr', tc], 0, tc],
                [ret, q4]
            ]
        ]
    ].

%% Emit stack detachment and restoration routines.
% local
xa_acr_rt_core_stack_image() ->
    [
        [
            routine,
            "rt_acr_stk_detach",
            [[act, i64], [atc, i64], [blk, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stk, i64, [load, i64, ['i64->ptr', act], 40]],
                    [top, i64, ['+', ['+', stk, [load, i64, ['i64->ptr', act], 48]], 2560]],
                    [srsp, i64, [load, i64, ['i64->ptr', act], 24]],
                    [used, i64, ['-', top, srsp]],
                    [prev, i64, srsp],
                    [fp, i64, [load, i64, ['i64->ptr', ['+', srsp, ['if', ['==', ['arch-id'], 0], 40, 0]]], 0]],
                    [sv, i64, [load, i64, ['i64->ptr', ['+', atc, 122920]], 0]],
                    [cap, i64, [shl, ['+', [load, i64, ['i64->ptr', blk], 0], 1], 6]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', blk], 24], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 128], 0]
                    ],
                    [ret, 0]
                ],
                ['if', ['or', ['<=', used, 0], ['>', used, 4096], ['!=', ['and', used, 7], 0]], [ret, 0]],
                ['if', ['or', ['u<', sv, srsp], ['u>', ['+', sv, 48], top]], [ret, 0]],
                [
                    while,
                    ['!=', fp, 0],
                    ['if', ['or', ['!=', ['and', fp, 7], 0], ['u<=', fp, prev], ['u>', ['+', fp, 16], top]], [ret, 0]],
                    ['set!', prev, fp],
                    ['set!', fp, [load, i64, ['i64->ptr', fp], 0]]
                ],
                [
                    'let*',
                    [
                        [soff, i64, ['+', 64, ['and', ['+', [load, i64, ['i64->ptr', blk], 16], 15], -16]]],
                        [hkey, i64, ['and', [load, i64, ['i64->ptr', blk], 56], 1099511627775]],
                        [hinted, i64, [shr, [load, i64, ['i64->ptr', blk], 56], 40]],
                        [dend, i64, [call, "rt_acr_dimg_store", act, atc, blk, soff, srsp, used, top, ['+', blk, cap]]],
                        [
                            send,
                            i64,
                            [
                                'if',
                                ['or', ['!=', dend, 0], ['u>', ['+', ['+', 96, [load, i64, ['i64->ptr', blk], 16]], used], cap]],
                                0,
                                [call, "rt_acr_snap_sparse", atc, ['+', blk, soff], 0, ['+', blk, ['and', ['-', cap, used], -16]]]
                            ]
                        ]
                    ],
                    ['if', ['==', dend, 0], ['call-void', "rt_acr_dimg_learn", hkey, -1]],
                    [
                        'if',
                        ['!=', dend, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', blk], 32, used],
                            [store, i64, ['i64->ptr', blk], 40, top],
                            [store, i64, ['i64->ptr', blk], 48, soff],
                            [store, i64, ['i64->ptr', blk], 56, 0],
                            [store, i64, ['i64->ptr', blk], 24, 1],
                            [
                                'if',
                                ['==', hinted, 0],
                                [
                                    'call-void',
                                    "rt_acr_cblk_shrink",
                                    act,
                                    blk,
                                    [shr, ['+', ['-', dend, blk], 31], 6],
                                    ['-', dend, blk]
                                ]
                            ],
                            [ret, 1]
                        ]
                    ],
                    ['if', ['==', send, 0], [ret, 0]],
                    [
                        'let',
                        [[stoff, i64, ['and', ['+', ['-', send, blk], 15], -16]]],
                        [memcpy, ['i64->ptr', ['+', blk, stoff]], ['i64->ptr', srsp], used],
                        [store, i64, ['i64->ptr', blk], 32, used],
                        [store, i64, ['i64->ptr', blk], 40, top],
                        [store, i64, ['i64->ptr', blk], 48, soff],
                        [store, i64, ['i64->ptr', blk], 56, stoff],
                        [store, i64, ['i64->ptr', blk], 24, 1],
                        [
                            'call-void',
                            "rt_acr_cblk_shrink",
                            act,
                            blk,
                            [shr, ['-', ['+', stoff, used], 1], 6],
                            ['+', stoff, used]
                        ],
                        [ret, 1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_snap_word",
            [[s, i64], [idx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [q, i64, ['+', s, 16]]],
                [
                    while,
                    ['<', i, idx],
                    [
                        'if',
                        [
                            '!=',
                            ['and', [load, i64, ['i64->ptr', ['+', s, [shl, [shr, i, 6], 3]]], 0], [shl, 1, ['and', i, 63]]],
                            0
                        ],
                        ['set!', q, ['+', q, 8]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    [
                        '==',
                        ['and', [load, i64, ['i64->ptr', ['+', s, [shl, [shr, idx, 6], 3]]], 0], [shl, 1, ['and', idx, 63]]],
                        0
                    ],
                    [ret, 0]
                ],
                [ret, [load, i64, ['i64->ptr', q], 0]]
            ]
        ]
    ].

%% Emit the release and the re-attach of a stack-detached parked image.
% local
xa_acr_rt_core_stack_attach() ->
    [
        [
            routine,
            "rt_acr_stk_drop",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [blk, i64, [load, i64, ['i64->ptr', act], 248]],
                    [os, i64, [call, "rt_acr_dimg_word", act, blk, 18]],
                    [oe, i64, [call, "rt_acr_dimg_word", act, blk, 19]],
                    [ob, i64, [call, "rt_acr_dimg_word", act, blk, 20]],
                    [os_split, i64, [call, "rt_acr_dimg_word", act, blk, 36]]
                ],
                [
                    'if',
                    ['and', ['!=', os, 0], ['u>', oe, os]],
                    [
                        'if',
                        ['!=', os_split, 0],
                        ['sys-void', munmap, os, ['-', oe, os]],
                        [
                            'call-void',
                            "rt_acr_old_free",
                            os,
                            ['-', oe, os],
                            ['if', ['u>=', ob, os], ['-', ob, os], ['-', oe, os]]
                        ]
                    ]
                ],
                [store, i64, ['i64->ptr', act], 248, 0],
                ['call-void', "rt_acr_cblk_free", blk]
            ]
        ],
        [
            routine,
            "rt_acr_stk_attach",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [blk, i64, [load, i64, ['i64->ptr', act], 248]],
                    [bend, i64, ['+', blk, [shl, ['+', [load, i64, ['i64->ptr', blk], 0], 1], 6]]],
                    [tp, i64, ['+', blk, 64]],
                    [tch, i64, 0],
                    [ntc, i64, 0],
                    [nfresh, i64, 0]
                ],
                [
                    while,
                    ['u<', tp, bend],
                    ['set!', tch, ['xor', tch, [load, i64, ['i64->ptr', tp], 0]]],
                    ['set!', tp, ['+', tp, 64]]
                ],
                ['if', ['==', tch, 1], ['spin-hint']],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "acr_sim_tc_oom"]], 0], 0],
                    [
                        'let-mv',
                        [[tc0, i64], [fr0, i64]],
                        [call, "rt_acr_tc_alloc_ex"],
                        ['set!', ntc, tc0],
                        ['set!', nfresh, fr0]
                    ]
                ],
                ['if', ['==', ntc, 0], [progn, ['call-void', "rt_acr_stk_drop", act], [ret, 0]]],
                [
                    'let-mv',
                    [[stk, i64], ['_tc0', i64], [ns, i64], [rb, i64]],
                    [call, "rt_acr_alloc_actor_region"],
                    [
                        'if',
                        ['==', stk, 0],
                        [progn, ['call-void', "rt_acr_tc_put", ntc], ['call-void', "rt_acr_stk_drop", act], [ret, 0]]
                    ],
                    [
                        'let*',
                        [
                            [ssz, i64, [load, i64, ['i64->ptr', act], 48]],
                            [top, i64, ['+', ['+', stk, ssz], 2560]],
                            [used, i64, [load, i64, ['i64->ptr', blk], 32]],
                            [otop, i64, [load, i64, ['i64->ptr', blk], 40]],
                            [ostk, i64, ['-', ['-', otop, 2560], ssz]],
                            [delta, i64, ['-', top, otop]],
                            [srsp, i64, ['+', [load, i64, ['i64->ptr', act], 24], delta]],
                            [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                            [x64, i64, ['if', ['==', ['arch-id'], 0], 1, 0]],
                            [slot, i64, ['+', srsp, ['if', ['!=', x64, 0], 40, 0]]]
                        ],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', blk], 8], 0],
                            ['call-void', "rt_acr_dimg_restore", act, blk, ntc, top, nfresh],
                            [
                                progn,
                                ['if', ['==', nfresh, 0], ['call-void', "rt_acr_clear_tc", ntc]],
                                [call, "rt_acr_snap_sparse", ntc, ['+', blk, [load, i64, ['i64->ptr', blk], 48]], 1, 0],
                                [
                                    memcpy,
                                    ['i64->ptr', ['-', top, used]],
                                    ['i64->ptr', ['+', blk, [load, i64, ['i64->ptr', blk], 56]]],
                                    used
                                ]
                            ]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[ofp, i64, [load, i64, ['i64->ptr', slot], 0]]],
                                ['if', ['==', ofp, 0], [break]],
                                [store, i64, ['i64->ptr', slot], 0, ['+', ofp, delta]],
                                ['set!', slot, ['+', ofp, delta]]
                            ]
                        ],
                        [
                            'let',
                            [
                                [sv, i64, [load, i64, ['i64->ptr', ['+', ntc, 122920]], 0]],
                                [mvm, i64, [load, i64, ['i64->ptr', ['+', ntc, 224]], 0]]
                            ],
                            [store, i64, ['i64->ptr', ['+', ntc, 122920]], 0, ['+', sv, delta]],
                            [
                                'if',
                                ['and', ['u>=', mvm, ostk], ['u<', mvm, otop]],
                                [store, i64, ['i64->ptr', ['+', ntc, 224]], 0, ['+', mvm, delta]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', ntc, 16]], 0, ns],
                        [store, i64, ['i64->ptr', ['+', ntc, 24]], 0, ['+', ns, nsz]],
                        [store, i64, ['i64->ptr', ['+', ntc, 120]], 0, rb],
                        [
                            store,
                            i64,
                            ['i64->ptr', ['+', ntc, 504]],
                            0,
                            ['+', stk, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_guard_bytes"]], 0]]
                        ],
                        [
                            'let',
                            [[hd, i64, [call, "rt_acr_park_heap_direct", ntc, blk, srsp, ns]]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', srsp, ['if', ['!=', x64, 0], 24, 80]]],
                                0,
                                ['+', ns, ['if', ['!=', hd, 0], [load, i64, ['i64->ptr', blk], 16], 0]]
                            ],
                            [store, i64, ['i64->ptr', ['+', srsp, ['if', ['!=', x64, 0], 16, 72]]], 0, ['+', ns, nsz]],
                            [store, i64, ['i64->ptr', blk], 24, 0],
                            [
                                'if',
                                ['!=', hd, 0],
                                [progn, [store, i64, ['i64->ptr', act], 248, 0], ['call-void', "rt_acr_cblk_free", blk]]
                            ]
                        ],
                        [
                            'let',
                            [[pol, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_max"]], 0]]],
                            [store, i64, ['i64->ptr', ['+', ntc, 122992]], 0, ['if', ['<', pol, 0], ['-', 0, pol], pol]]
                        ],
                        [store, i64, ['i64->ptr', ['+', ntc, 123000]], 0, 0],
                        [store, i64, ['i64->ptr', act], 24, srsp],
                        [store, i64, ['i64->ptr', act], 40, stk],
                        ['store-rel', i64, ['i64->ptr', act], 32, ntc],
                        [ret, 1]
                    ]
                ]
            ]
        ]
    ].

%% Emit inline and compact spawn-argument handling.
% local
xa_acr_rt_core_spawn_args() ->
    [
        [
            routine,
            "rt_acr_sarg_try_inline",
            [[args, val]],
            '->',
            [i64, i64, i64],
            [attrs, noguard],
            [
                'let',
                [[aw, i64, ['val->i64', args]]],
                ['if', ['==', aw, 7], [ret, 0, 0, 0]],
                ['if', ['!=', ['and', aw, 7], 1], [ret, -1, 0, 0]],
                [
                    'let*',
                    [
                        [true_w, i64, ['val->i64', ['$alien:sym:true']]],
                        [a0, i64, [load, i64, ['i64->ptr', ['-', aw, 1]], 8]],
                        [tl1, i64, [load, i64, ['i64->ptr', ['-', aw, 1]], 16]],
                        [w0, i64, 0],
                        [p0, i64, 0]
                    ],
                    [
                        'if',
                        ['or', ['==', ['and', a0, 7], 0], ['==', ['and', a0, 7], 3], ['==', a0, 7], ['==', a0, true_w]],
                        ['set!', w0, ['if', ['==', a0, true_w], 6, a0]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['and', a0, 7], 5],
                                ['==', ['and', [load, i64, ['i64->ptr', ['-', a0, 5]], 0], 248], 72]
                            ],
                            [progn, ['set!', w0, [load, i64, ['i64->ptr', ['-', a0, 5]], 8]], ['set!', p0, 4]],
                            [ret, -1, 0, 0]
                        ]
                    ],
                    ['if', ['==', tl1, 7], [ret, ['or', 1, p0], w0, 0]],
                    ['if', ['!=', ['and', tl1, 7], 1], [ret, -1, 0, 0]],
                    [
                        'let',
                        [[tl2, i64, [load, i64, ['i64->ptr', ['-', tl1, 1]], 16]]],
                        ['if', ['!=', tl2, 7], [ret, -1, 0, 0]],
                        [
                            'let',
                            [[a1, i64, [load, i64, ['i64->ptr', ['-', tl1, 1]], 8]], [w1, i64, 0], [p1, i64, 0]],
                            [
                                'if',
                                ['or', ['==', ['and', a1, 7], 0], ['==', ['and', a1, 7], 3], ['==', a1, 7], ['==', a1, true_w]],
                                ['set!', w1, ['if', ['==', a1, true_w], 6, a1]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', ['and', a1, 7], 5],
                                        ['==', ['and', [load, i64, ['i64->ptr', ['-', a1, 5]], 0], 248], 72]
                                    ],
                                    [progn, ['set!', w1, [load, i64, ['i64->ptr', ['-', a1, 5]], 8]], ['set!', p1, 8]],
                                    [ret, -1, 0, 0]
                                ]
                            ],
                            [ret, ['or', ['or', 2, p0], p1], w0, w1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sarg_compact",
            [[m, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u<=', m, 15], [ret, m]],
            [
                'let*',
                [[fl, i64, [load, i64, ['i64->ptr', m], 16]], [plen, i64, ['and', fl, 4294967295]]],
                ['if', ['or', ['!=', [shr, fl, 32], 0], ['u>', plen, 232]], [ret, m]],
                [
                    'let',
                    [
                        [lk, i64, ['sym-addr', "acr_sarg_lock"]],
                        [fp, i64, ['sym-addr', "acr_sarg_free"]],
                        [slot, i64, [call, "rt_acr_mag_slot", 124048]],
                        [c, i64, 0]
                    ],
                    [
                        'if',
                        ['!=', slot, 0],
                        ['set!', c, [call, "rt_acr_mag_pop", slot, 0, 16, lk, ['sym-addr', "acr_sarg_batches"]]]
                    ],
                    [
                        'if',
                        ['==', c, 0],
                        [
                            progn,
                            ['call-void', "rt_acr_pool_lock", lk],
                            ['set!', c, [call, "rt_acr_glob_pop", fp, ['sym-addr', "acr_sarg_batches"], 0, 16]],
                            [
                                'let',
                                [[drop_m, i64, 0]],
                                [
                                    'if',
                                    ['==', c, 0],
                                    [
                                        'let',
                                        [
                                            [p, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_sarg_ptr"]], 0]],
                                            [e, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_sarg_end"]], 0]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['==', p, 0], ['u>', ['+', p, 256], e]],
                                            [
                                                progn,
                                                ['call-void', "rt_spin_unlock", lk],
                                                [
                                                    'let',
                                                    [[nm, i64, [sys, mmap, 0, 1048576, 3, 34, -1, 0]]],
                                                    ['if', ['or', ['<=', nm, 0], ['u>', nm, -4096]], [ret, m]],
                                                    ['call-void', "rt_acr_pool_lock", lk],
                                                    ['set!', p, [load, i64, ['i64->ptr', ['sym-addr', "acr_sarg_ptr"]], 0]],
                                                    ['set!', e, [load, i64, ['i64->ptr', ['sym-addr', "acr_sarg_end"]], 0]],
                                                    [
                                                        'if',
                                                        ['and', ['!=', p, 0], ['u<=', ['+', p, 256], e]],
                                                        ['set!', drop_m, nm],
                                                        [
                                                            progn,
                                                            ['set!', p, nm],
                                                            [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", nm, 1048576]]],
                                                            [store, i64, ['i64->ptr', ['sym-addr', "acr_sarg_end"]], 0, ['+', nm, 1048576]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [store, i64, ['i64->ptr', ['sym-addr', "acr_sarg_ptr"]], 0, ['+', p, 256]],
                                        ['set!', c, p]
                                    ]
                                ],
                                ['call-void', "rt_spin_unlock", lk],
                                ['if', ['!=', drop_m, 0], ['sys-void', munmap, drop_m, 1048576]]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', c], 0, 0],
                    [store, i64, ['i64->ptr', c], 8, 256],
                    [store, i64, ['i64->ptr', c], 16, fl],
                    [memcpy, ['i64->ptr', ['+', c, 24]], ['i64->ptr', ['+', m, 24]], plen],
                    ['call-void', "rt_acr_msg_free", m],
                    [ret, c]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_sarg_free",
            [[m, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['u<=', m, 15], [ret]],
            ['if', ['!=', [load, i64, ['i64->ptr', m], 8], 256], [tailcall, "rt_acr_msg_free", m]],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_sarg_lock"]],
                    [fp, i64, ['sym-addr', "acr_sarg_free"]],
                    [slot, i64, [call, "rt_acr_mag_slot", 124048]]
                ],
                [
                    'if',
                    ['!=', slot, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_mag_push", slot, m, 0, 16, lk, ['sym-addr', "acr_sarg_batches"]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_spin_lock", lk],
                [store, i64, ['i64->ptr', m], 0, [load, i64, ['i64->ptr', fp], 0]],
                [store, i64, ['i64->ptr', fp], 0, m],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ]
    ].

%% Emit slab magazines and descriptor allocation and recycling.
% local
xa_acr_rt_core_descriptors() ->
    [
        [
            routine,
            "rt_acr_mag_slot",
            [[off, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                ['if', ['==', w, 0], [ret, 0]],
                [ret, ['+', [load, i64, ['i64->ptr', w], 48], off]]
            ]
        ],
        [
            routine,
            "rt_acr_mag_pop",
            [[slot, i64], [link, i64], [blink, i64], [glock, i64], [gbatch, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, [load, i64, ['i64->ptr', slot], 0]]],
                [
                    'if',
                    ['!=', h, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', ['+', h, link]], 0]],
                        [store, i64, ['i64->ptr', slot], 8, ['-', [load, i64, ['i64->ptr', slot], 8], 1]],
                        [ret, h]
                    ]
                ]
            ],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', gbatch], 0], 0], [ret, 0]],
            ['call-void', "rt_acr_pool_lock", glock],
            [
                'let',
                [[b, i64, [load, i64, ['i64->ptr', gbatch], 0]]],
                [
                    'if',
                    ['!=', b, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', gbatch], 0, [load, i64, ['i64->ptr', ['+', b, blink]], 0]],
                        [
                            'if',
                            ['==', gbatch, ['sym-addr', "acr_slab_batches"]],
                            ['call-void', "rt_acr_slab_warm_add_locked", -32],
                            [
                                'if',
                                ['==', gbatch, ['sym-addr', "acr_tcp_batches"]],
                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_slab_act"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", glock],
                ['if', ['==', b, 0], [ret, 0]],
                [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', ['+', b, link]], 0]],
                [store, i64, ['i64->ptr', slot], 8, 31],
                [ret, b]
            ]
        ],
        [
            routine,
            "rt_acr_mag_push",
            [[slot, i64], [node, i64], [link, i64], [blink, i64], [glock, i64], [gbatch, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', ['+', node, link]], 0, [load, i64, ['i64->ptr', slot], 0]],
            [store, i64, ['i64->ptr', slot], 0, node],
            [
                'let',
                [[c, i64, ['+', [load, i64, ['i64->ptr', slot], 8], 1]]],
                ['if', ['<', c, 64], [progn, [store, i64, ['i64->ptr', slot], 8, c], [ret]]],
                [
                    'let',
                    [[last, i64, node], [i, i64, 1]],
                    [
                        while,
                        ['<', i, 32],
                        ['set!', last, [load, i64, ['i64->ptr', ['+', last, link]], 0]],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', ['+', last, link]], 0]],
                    [store, i64, ['i64->ptr', slot], 8, 32],
                    [store, i64, ['i64->ptr', ['+', last, link]], 0, 0],
                    ['call-void', "rt_acr_pool_lock", glock],
                    [store, i64, ['i64->ptr', ['+', node, blink]], 0, [load, i64, ['i64->ptr', gbatch], 0]],
                    [store, i64, ['i64->ptr', gbatch], 0, node],
                    [
                        'if',
                        ['==', gbatch, ['sym-addr', "acr_slab_batches"]],
                        ['call-void', "rt_acr_slab_warm_add_locked", 32],
                        [
                            'if',
                            ['==', gbatch, ['sym-addr', "acr_tcp_batches"]],
                            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_slab_act"]], 0, 1]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", glock]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_desc_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [lk, i64, ['sym-addr', "acr_desc_lock"]],
                    [pp, i64, ['sym-addr', "acr_desc_ptr"]],
                    [pe, i64, ['sym-addr', "acr_desc_end"]],
                    [fp, i64, ['sym-addr', "acr_desc_free"]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124032], 0]]
                ],
                [
                    'if',
                    ['!=', slot, 0],
                    [
                        'let',
                        [[mp, i64, [call, "rt_acr_mag_pop", slot, 160, 168, lk, ['sym-addr', "acr_desc_batches"]]]],
                        [
                            'if',
                            ['!=', mp, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_clear_desc", mp],
                                ['store-rel', i64, ['i64->ptr', mp], 208, 1],
                                [ret, mp]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_pool_lock", lk],
                [
                    'let',
                    [[free, i64, [call, "rt_acr_glob_pop", fp, ['sym-addr', "acr_desc_batches"], 160, 168]]],
                    [
                        'if',
                        ['!=', free, 0],
                        [
                            progn,
                            ['call-void', "rt_spin_unlock", lk],
                            ['call-void', "rt_acr_clear_desc", free],
                            ['store-rel', i64, ['i64->ptr', free], 208, 1],
                            [ret, free]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [p, i64, [load, i64, ['i64->ptr', pp], 0]],
                        [e, i64, [load, i64, ['i64->ptr', pe], 0]],
                        [want, i64, ['if', ['!=', slot, 0], 8192, 256]],
                        [drop_m, i64, 0]
                    ],
                    [
                        'if',
                        ['or', ['==', p, 0], ['u>', ['+', p, want], e]],
                        [
                            progn,
                            ['call-void', "rt_spin_unlock", lk],
                            [
                                'let',
                                [[m, i64, [sys, mmap, 0, 1048576, 3, 34, -1, 0]]],
                                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                                ['call-void', "rt_acr_pool_lock", lk],
                                ['set!', p, [load, i64, ['i64->ptr', pp], 0]],
                                ['set!', e, [load, i64, ['i64->ptr', pe], 0]],
                                [
                                    'if',
                                    ['and', ['!=', p, 0], ['u<=', ['+', p, want], e]],
                                    ['set!', drop_m, m],
                                    [
                                        progn,
                                        ['set!', p, m],
                                        ['set!', e, ['+', m, 1048576]],
                                        [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, 1048576]]],
                                        [store, i64, ['i64->ptr', pe], 0, e]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', pp], 0, ['+', p, want]],
                    ['call-void', "rt_spin_unlock", lk],
                    ['if', ['!=', drop_m, 0], ['sys-void', munmap, drop_m, 1048576]],
                    [
                        'if',
                        ['!=', slot, 0],
                        [
                            'let',
                            [[i, i64, 1]],
                            [
                                while,
                                ['<', i, 32],
                                [
                                    'let',
                                    [[d, i64, ['+', p, ['*', i, 256]]]],
                                    [store, i64, ['i64->ptr', d], 160, ['if', ['<', i, 31], ['+', d, 256], 0]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [store, i64, ['i64->ptr', slot], 0, ['+', p, 256]],
                            [store, i64, ['i64->ptr', slot], 8, 31]
                        ]
                    ],
                    ['store-rel', i64, ['i64->ptr', p], 208, 1],
                    [ret, p]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_desc_recycle",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [lk, i64, ['sym-addr', "acr_desc_lock"]],
                    [fp, i64, ['sym-addr', "acr_desc_free"]],
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 124032], 0]]
                ],
                [
                    'if',
                    ['!=', slot, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_mag_push", slot, act, 160, 168, lk, ['sym-addr', "acr_desc_batches"]],
                        [ret]
                    ]
                ],
                ['call-void', "rt_spin_lock", lk],
                [store, i64, ['i64->ptr', act], 160, [load, i64, ['i64->ptr', fp], 0]],
                [store, i64, ['i64->ptr', fp], 0, act],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ]
    ].

%% Emit sharded actor-table operations and reference acquisition.
% local
xa_acr_rt_core_actor_table() ->
    [
        [
            routine,
            "rt_acr_tbl_ensure",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tp, i64, ['sym-addr', "acr_tbl_ptr"]], [tbl, i64, ['load-acq', i64, ['i64->ptr', tp], 0]]],
                ['if', ['!=', tbl, 0], [ret, tbl]],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_tbl_lock"]]],
                    ['call-void', "rt_spin_lock", lk],
                    ['set!', tbl, ['load-acq', i64, ['i64->ptr', tp], 0]],
                    ['if', ['!=', tbl, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, tbl]]],
                    [
                        'let',
                        [[m, i64, [sys, mmap, 0, 2113536, 3, 34, -1, 0]]],
                        [
                            'if',
                            ['or', ['<=', m, 0], ['u>', m, -4096]],
                            [progn, ['call-void', "rt_spin_unlock", lk], ['call-void', "rt_gc_oom"], [ret, 0]]
                        ],
                        ['store-rel', i64, ['i64->ptr', tp], 0, m],
                        ['call-void', "rt_spin_unlock", lk],
                        [ret, m]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tbl_insert",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tbl, i64, [call, "rt_acr_tbl_ensure"]]],
                ['if', ['==', tbl, 0], [ret]],
                [
                    'let*',
                    [
                        [lid, i64, ['and', [load, i64, ['i64->ptr', act], 0], 4294967295]],
                        [bkt, i64, ['and', lid, 262143]],
                        [lk, i64, ['+', ['+', tbl, 2097152], [shl, ['and', bkt, 255], 6]]]
                    ],
                    ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                    [store, i64, ['i64->ptr', act], 160, [loadx, i64, ['i64->ptr', tbl], bkt, 8, 0]],
                    ['store-rel', i64, ['i64->ptr', ['+', tbl, [shl, bkt, 3]]], 0, act],
                    ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tbl_lookup",
            [[local_id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', local_id, 1],
                [
                    'let',
                    [[main, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_main_act"]], 0]]],
                    ['if', ['!=', main, 0], [xadd, i64, ['i64->ptr', main], 208, 1]],
                    [ret, main]
                ]
            ],
            [
                'let',
                [
                    [tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tbl_ptr"]], 0]],
                    [lid, i64, ['and', local_id, 4294967295]]
                ],
                ['if', ['or', ['==', tbl, 0], ['==', lid, 0]], [ret, 0]],
                [
                    'let*',
                    [
                        [bkt, i64, ['and', lid, 262143]],
                        [lk, i64, ['+', ['+', tbl, 2097152], [shl, ['and', bkt, 255], 6]]],
                        [sqp, i64, ['+', lk, 8]],
                        [hdp, i64, ['+', tbl, [shl, bkt, 3]]],
                        [tries, i64, 0]
                    ],
                    [
                        while,
                        ['<', tries, 4],
                        [
                            'let',
                            [[s1, i64, ['load-acq', i64, ['i64->ptr', sqp], 0]], [cur, i64, 0], [steps, i64, 0]],
                            [
                                'if',
                                ['==', ['and', s1, 1], 0],
                                [
                                    progn,
                                    ['set!', cur, ['load-acq', i64, ['i64->ptr', hdp], 0]],
                                    [
                                        while,
                                        ['and', ['!=', cur, 0], ['<', steps, 64]],
                                        [
                                            'if',
                                            ['==', ['load-acq', i64, ['i64->ptr', cur], 0], lid],
                                            [
                                                'let',
                                                [[r, i64, ['load-acq', i64, ['i64->ptr', cur], 208]]],
                                                [
                                                    while,
                                                    ['>', r, 0],
                                                    [
                                                        'let-mv',
                                                        [[old, i64], [ok, b1]],
                                                        [cas, i64, ['i64->ptr', cur], 208, r, ['+', r, 1]],
                                                        [
                                                            'if',
                                                            ok,
                                                            [
                                                                progn,
                                                                ['if', ['==', ['load-acq', i64, ['i64->ptr', cur], 0], lid], [ret, cur]],
                                                                ['call-void', "rt_acr_desc_release", cur],
                                                                ['set!', r, 0]
                                                            ],
                                                            ['set!', r, old]
                                                        ]
                                                    ]
                                                ],
                                                [ret, 0]
                                            ]
                                        ],
                                        ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 160]],
                                        ['set!', steps, ['+', steps, 1]]
                                    ],
                                    ['if', ['and', ['==', cur, 0], ['==', ['load-acq', i64, ['i64->ptr', sqp], 0], s1]], [ret, 0]]
                                ],
                                ['spin-hint']
                            ],
                            ['set!', tries, ['+', tries, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_lock", lk],
                    [
                        'let',
                        [[cur, i64, [loadx, i64, ['i64->ptr', tbl], bkt, 8, 0]]],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', cur], 0], lid],
                                [
                                    progn,
                                    ['if', ['==', [load, i64, ['i64->ptr', cur], 88], 2], ['spin-hint']],
                                    [xadd, i64, ['i64->ptr', cur], 208, 1],
                                    ['call-void', "rt_spin_unlock", lk],
                                    [ret, cur]
                                ]
                            ],
                            ['set!', cur, [load, i64, ['i64->ptr', cur], 160]]
                        ],
                        ['call-void', "rt_spin_unlock", lk],
                        [ret, 0]
                    ]
                ]
            ]
        ]
    ].

%% Emit lock-free actor liveness and stripe-unlinked removal routines.
% local
xa_acr_rt_core_actor_table_unlink() ->
    [
        [
            routine,
            "rt_acr_tbl_alive_lf",
            [[local_id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lid, i64, ['and', local_id, 4294967295]]],
                ['if', ['==', lid, 0], [ret, 0]],
                [
                    'if',
                    ['==', lid, 1],
                    [
                        'let',
                        [[main, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_main_act"]], 0]]],
                        ['if', ['==', main, 0], [ret, 0]],
                        [ret, ['if', ['!=', ['load-acq', i64, ['i64->ptr', main], 88], 0], 1, 0]]
                    ]
                ],
                [
                    'let',
                    [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tbl_ptr"]], 0]]],
                    ['if', ['==', tbl, 0], [ret, 0]],
                    [
                        'let*',
                        [
                            [bkt, i64, ['and', lid, 262143]],
                            [sqp, i64, ['+', ['+', ['+', tbl, 2097152], [shl, ['and', bkt, 255], 6]], 8]],
                            [hdp, i64, ['+', tbl, [shl, bkt, 3]]],
                            [tries, i64, 0]
                        ],
                        [
                            while,
                            ['<', tries, 4],
                            [
                                'let',
                                [[s1, i64, ['load-acq', i64, ['i64->ptr', sqp], 0]], [cur, i64, 0], [steps, i64, 0]],
                                [
                                    'if',
                                    ['==', ['and', s1, 1], 0],
                                    [
                                        progn,
                                        ['set!', cur, ['load-acq', i64, ['i64->ptr', hdp], 0]],
                                        [
                                            while,
                                            ['and', ['!=', cur, 0], ['<', steps, 64]],
                                            [
                                                'if',
                                                ['==', ['load-acq', i64, ['i64->ptr', cur], 0], lid],
                                                [
                                                    'let',
                                                    [[live, i64, ['load-acq', i64, ['i64->ptr', cur], 88]]],
                                                    [ret, ['if', ['and', ['!=', live, 0], ['==', ['load-acq', i64, ['i64->ptr', cur], 0], lid]], 1, 0]]
                                                ]
                                            ],
                                            ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 160]],
                                            ['set!', steps, ['+', steps, 1]]
                                        ],
                                        ['if', ['and', ['==', cur, 0], ['==', ['load-acq', i64, ['i64->ptr', sqp], 0], s1]], [ret, 0]]
                                    ],
                                    ['spin-hint']
                                ],
                                ['set!', tries, ['+', tries, 1]]
                            ]
                        ],
                        [ret, -1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tbl_unlink",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tbl_ptr"]], 0]]],
                ['if', ['==', tbl, 0], [ret]],
                [
                    'let*',
                    [
                        [lid, i64, ['and', [load, i64, ['i64->ptr', act], 0], 4294967295]],
                        [bkt, i64, ['and', lid, 262143]],
                        [lk, i64, ['+', ['+', tbl, 2097152], [shl, ['and', bkt, 255], 6]]]
                    ],
                    ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                    [
                        'let',
                        [[cur, i64, [loadx, i64, ['i64->ptr', tbl], bkt, 8, 0]], [prev, i64, 0]],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 160]]],
                                [
                                    'if',
                                    ['==', cur, act],
                                    [
                                        'let',
                                        [[sq, i64, [load, i64, ['i64->ptr', lk], 8]]],
                                        ['store-rel', i64, ['i64->ptr', lk], 8, ['+', sq, 1]],
                                        [
                                            'if',
                                            ['==', prev, 0],
                                            ['store-rel', i64, ['i64->ptr', ['+', tbl, [shl, bkt, 3]]], 0, nxt],
                                            ['store-rel', i64, ['i64->ptr', prev], 160, nxt]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', act], 160, 0],
                                        ['store-rel', i64, ['i64->ptr', lk], 8, ['+', sq, 2]],
                                        [break]
                                    ]
                                ],
                                ['set!', prev, cur],
                                ['set!', cur, nxt]
                            ]
                        ]
                    ],
                    ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                ]
            ]
        ]
    ].

%% Emit runqueue push and timer-heap bookkeeping.
% local
xa_acr_rt_core_timer_heap() ->
    [
        [
            routine,
            "rt_acr_runq_push_locked",
            [[w, i64], [act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[wp, ptr, ['i64->ptr', w]], [ap, ptr, ['i64->ptr', act]]],
                [store, i64, ap, 56, 0],
                [store, i64, wp, 152, ['+', [load, i64, wp, 152], 1]],
                [
                    'let',
                    [[tl, i64, [load, i64, wp, 16]]],
                    [
                        'if',
                        ['==', tl, 0],
                        [progn, [store, i64, wp, 8, act], [store, i64, wp, 16, act]],
                        [progn, [store, i64, ['i64->ptr', tl], 56, act], [store, i64, wp, 16, act]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_theap_up",
            [[h, i64], [i, i64], [dl, i64], [act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[hp, ptr, ['i64->ptr', h]], [j, i64, i]],
                [
                    while,
                    ['>', j, 0],
                    [
                        'let*',
                        [[p, i64, [shr, ['-', j, 1], 1]], [pdl, i64, [loadx, i64, hp, [shl, p, 1], 8, 16]]],
                        ['if', ['<=', pdl, dl], [break]],
                        [
                            'let',
                            [[pact, i64, [loadx, i64, hp, [shl, p, 1], 8, 24]]],
                            [storex, i64, hp, [shl, j, 1], 8, 16, pdl],
                            [storex, i64, hp, [shl, j, 1], 8, 24, pact],
                            [store, i64, ['i64->ptr', pact], 136, j]
                        ],
                        ['set!', j, p]
                    ]
                ],
                [storex, i64, hp, [shl, j, 1], 8, 16, dl],
                [storex, i64, hp, [shl, j, 1], 8, 24, act],
                [store, i64, ['i64->ptr', act], 136, j]
            ]
        ],
        [
            routine,
            "rt_acr_theap_down",
            [[h, i64], [i, i64], [dl, i64], [act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[hp, ptr, ['i64->ptr', h]], [n, i64, [load, i64, ['i64->ptr', h], 0]], [j, i64, i]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[c, i64, ['+', [shl, j, 1], 1]]],
                        ['if', ['>=', c, n], [break]],
                        [
                            'let',
                            [[cdl, i64, [loadx, i64, hp, [shl, c, 1], 8, 16]]],
                            [
                                'if',
                                ['<', ['+', c, 1], n],
                                [
                                    'let',
                                    [[c2dl, i64, [loadx, i64, hp, [shl, ['+', c, 1], 1], 8, 16]]],
                                    ['if', ['<', c2dl, cdl], [progn, ['set!', c, ['+', c, 1]], ['set!', cdl, c2dl]]]
                                ]
                            ],
                            ['if', ['>=', cdl, dl], [break]],
                            [
                                'let',
                                [[cact, i64, [loadx, i64, hp, [shl, c, 1], 8, 24]]],
                                [storex, i64, hp, [shl, j, 1], 8, 16, cdl],
                                [storex, i64, hp, [shl, j, 1], 8, 24, cact],
                                [store, i64, ['i64->ptr', cact], 136, j]
                            ],
                            ['set!', j, c]
                        ]
                    ]
                ],
                [storex, i64, hp, [shl, j, 1], 8, 16, dl],
                [storex, i64, hp, [shl, j, 1], 8, 24, act],
                [store, i64, ['i64->ptr', act], 136, j]
            ]
        ],
        [
            routine,
            "rt_acr_theap_delete",
            [[h, i64], [i, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[hp, ptr, ['i64->ptr', h]], [last, i64, ['-', [load, i64, hp, 0], 1]]],
                [store, i64, hp, 0, last],
                [
                    'if',
                    ['!=', i, last],
                    [
                        'let',
                        [
                            [ldl, i64, [loadx, i64, hp, [shl, last, 1], 8, 16]],
                            [lact, i64, [loadx, i64, hp, [shl, last, 1], 8, 24]]
                        ],
                        [
                            'if',
                            ['and', ['>', i, 0], ['<', ldl, [loadx, i64, hp, [shl, [shr, ['-', i, 1], 1], 1], 8, 16]]],
                            ['call-void', "rt_acr_theap_up", h, i, ldl, lact],
                            ['call-void', "rt_acr_theap_down", h, i, ldl, lact]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_timer_insert_locked",
            [[w, i64], [act, i64], [dl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[h, i64, [load, i64, ['i64->ptr', w], 24]]],
                [
                    'if',
                    ['or', ['==', h, 0], ['>=', [load, i64, ['i64->ptr', h], 0], [load, i64, ['i64->ptr', h], 8]]],
                    [
                        'let*',
                        [
                            [ocap, i64, ['if', ['==', h, 0], 0, [load, i64, ['i64->ptr', h], 8]]],
                            [obytes, i64, ['+', [shl, ocap, 4], 16]],
                            [nbytes, i64, ['if', ['==', h, 0], 4096, [shl, obytes, 1]]],
                            [m, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]
                        ],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                        [
                            'if',
                            ['!=', h, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', m], ['i64->ptr', h], ['+', [shl, [load, i64, ['i64->ptr', h], 0], 4], 16]],
                                ['sys-void', munmap, h, obytes]
                            ]
                        ],
                        [store, i64, ['i64->ptr', m], 8, ['-', [shr, nbytes, 4], 1]],
                        [store, i64, ['i64->ptr', w], 24, m],
                        ['set!', h, m]
                    ]
                ],
                [xadd, i64, ['i64->ptr', act], 208, 1],
                [store, i64, ['i64->ptr', act], 144, 1],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', h], 0]]],
                    [store, i64, ['i64->ptr', h], 0, ['+', n, 1]],
                    ['call-void', "rt_acr_theap_up", h, n, dl, act]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_timer_update_locked",
            [[w, i64], [act, i64], [dl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [h, i64, [load, i64, ['i64->ptr', w], 24]],
                    [i, i64, [load, i64, ['i64->ptr', act], 136]],
                    [old, i64, [loadx, i64, ['i64->ptr', h], [shl, i, 1], 8, 16]]
                ],
                [
                    'if',
                    ['<', dl, old],
                    ['call-void', "rt_acr_theap_up", h, i, dl, act],
                    ['call-void', "rt_acr_theap_down", h, i, dl, act]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_timer_remove_locked",
            [[w, i64], [act, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', [load, i64, ['i64->ptr', act], 144], 0], [ret]],
            [
                'let*',
                [[h, i64, [load, i64, ['i64->ptr', w], 24]], [i, i64, [load, i64, ['i64->ptr', act], 136]]],
                [
                    'if',
                    [
                        'or',
                        ['==', h, 0],
                        ['u>=', i, [load, i64, ['i64->ptr', h], 0]],
                        ['!=', [loadx, i64, ['i64->ptr', h], [shl, i, 1], 8, 24], act]
                    ],
                    [progn, ['sys-void', exit_group, 125], [ret]]
                ],
                ['call-void', "rt_acr_theap_delete", h, i],
                [store, i64, ['i64->ptr', act], 144, 0],
                [store, i64, ['i64->ptr', act], 136, 0],
                ['call-void', "rt_acr_desc_release", act]
            ]
        ]
    ].

%% Emit runqueue accounting and ready-actor selection.
% local
xa_acr_rt_core_runqueue_pop() ->
    [
        [
            routine,
            "rt_acr_runq_dec_locked",
            [[w, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[l, i64, ['-', [load, i64, ['i64->ptr', w], 152], n]]],
                [store, i64, ['i64->ptr', w], 152, l],
                [
                    'if',
                    ['==', l, 0],
                    [
                        'let',
                        [[stc, i64, ['load-acq', i64, ['i64->ptr', w], 48]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', stc, 0],
                                [
                                    'and',
                                    [
                                        '<=',
                                        ['load-acq', i64, ['i64->ptr', ['+', stc, 128064]], 0],
                                        ['load-acq', i64, ['i64->ptr', ['+', stc, 127936]], 0]
                                    ],
                                    ['==', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0]
                                ]
                            ],
                            [xadd, i64, ['i64->ptr', w], 160, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_pop_ready",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wp, ptr, ['i64->ptr', w]], [sim, i64, [load, i64, ['i64->ptr', w], 184]]],
                [
                    'if',
                    ['==', sim, 0],
                    [
                        'let',
                        [[act, i64, [load, i64, wp, 80]]],
                        [
                            'if',
                            ['!=', act, 0],
                            [store, i64, wp, 80, 0],
                            [
                                progn,
                                ['set!', act, [load, i64, wp, 8]],
                                [
                                    'if',
                                    ['!=', act, 0],
                                    [
                                        'let',
                                        [[nxt, i64, [load, i64, ['i64->ptr', act], 56]]],
                                        [store, i64, wp, 8, nxt],
                                        [store, i64, wp, 152, ['-', [load, i64, wp, 152], 1]],
                                        ['if', ['==', [load, i64, wp, 152], 0], ['store-rel', i64, wp, 160, ['+', [load, i64, wp, 160], 1]]],
                                        ['if', ['==', nxt, 0], [store, i64, wp, 16, 0]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', act, 0],
                            [progn, [store, i64, ['i64->ptr', act], 56, 0], [store, i64, ['i64->ptr', act], 16, 1]]
                        ],
                        [ret, act]
                    ]
                ],
                [
                    'let',
                    [[rn, i64, [load, i64, wp, 80]]],
                    [
                        'if',
                        ['!=', rn, 0],
                        [progn, [store, i64, wp, 80, 0], ['call-void', "rt_acr_runq_push_locked", w, rn]]
                    ]
                ],
                [
                    'let',
                    [[head, i64, [load, i64, wp, 8]]],
                    ['if', ['==', head, 0], [ret, 0]],
                    [
                        'let',
                        [[qlen, i64, 0], [cur, i64, head]],
                        [
                            while,
                            ['!=', cur, 0],
                            ['set!', qlen, ['+', qlen, 1]],
                            ['set!', cur, [load, i64, ['i64->ptr', cur], 56]]
                        ],
                        [
                            'let',
                            [[pick, i64, [urem, [call, "rt_acr_sim_rand"], qlen]], [prev, i64, 0]],
                            ['set!', cur, head],
                            [
                                while,
                                ['>', pick, 0],
                                ['set!', prev, cur],
                                ['set!', cur, [load, i64, ['i64->ptr', cur], 56]],
                                ['set!', pick, ['-', pick, 1]]
                            ],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 56]]],
                                ['if', ['==', prev, 0], [store, i64, wp, 8, nxt], [store, i64, ['i64->ptr', prev], 56, nxt]],
                                [store, i64, wp, 152, ['-', [load, i64, wp, 152], 1]],
                                ['if', ['==', [load, i64, wp, 152], 0], ['store-rel', i64, wp, 160, ['+', [load, i64, wp, 160], 1]]],
                                ['if', ['==', [load, i64, wp, 16], cur], [store, i64, wp, 16, prev]],
                                [store, i64, ['i64->ptr', cur], 56, 0],
                                [store, i64, ['i64->ptr', cur], 16, 1],
                                [ret, cur]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit idle peer wakeups and runnext probes.
% local
xa_acr_rt_core_peer_wake() ->
    [[routine, "rt_acr_wake_sleeping_peer", [[skip_w, i64]], '->', nil, [attrs, noguard], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_steal_enabled"]], 0], 0], [ret]], ['let', [[cl_q, i64, 0], [stc_q, i64, ['load-acq', i64, ['i64->ptr', skip_w], 48]]], xa_acr_cl_len_set_form(skip_w, cl_q), ['let', [[ql, i64, ['+', ['+', ['load-acq', i64, ['i64->ptr', skip_w], 152], cl_q], ['if', ['and', ['!=', stc_q, 0], ['!=', ['load-acq', i64, ['i64->ptr', ['+', stc_q, 130304]], 0], 0]], 1, 0]]]], ['if', ['<=', ql, 0], [ret]], ['if', ['and', ['!=', ql, 2], ['or', ['<', ql, 256], ['!=', ['and', ql, 255], 0]]], [progn, [fence], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], [ret]]]]]], [tailcall, "rt_acr_signal_sleeping_peer", skip_w]], [routine, "rt_acr_wake_sleeping_peer_io", [[w, i64]], '->', nil, [attrs, noguard], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_steal_enabled"]], 0], 0], [ret]], ['let', [[cl_q, i64, 0]], xa_acr_cl_len_set_form(w, cl_q), ['let', [[ql, i64, ['+', ['load-acq', i64, ['i64->ptr', w], 152], cl_q]]], ['if', ['<=', ql, 0], [ret]], [fence], ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0]], [tailcall, "rt_acr_signal_sleeping_peer", w]], ['if', ['<=', ql, 1], [ret]], ['let', [[ep, i64, ['load-acq', i64, ['i64->ptr', w], 160]], [slot, i64, ['+', [load, i64, ['i64->ptr', w], 48], 124120]]], ['if', ['!=', ep, [load, i64, ['i64->ptr', slot], 0]], [progn, [store, i64, ['i64->ptr', slot], 0, ep], [ret]]]], ['if', ['or', ['==', ql, 2], ['and', ['>=', ql, 256], ['==', ['and', ql, 255], 0]]], [tailcall, "rt_acr_signal_sleeping_peer", w]]]]], [routine, "rt_acr_peer_runnext_locked", [[w, i64]], '->', [i64], [attrs, noguard], ['let', [[nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]], [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]], [k, i64, 0]], ['if', ['or', ['<=', nw, 1], ['==', warr, 0]], [ret, 0]], [fence], [while, ['<', k, nw], ['let*', [[peer, i64, ['+', warr, ['*', k, 192]]], [stc, i64, ['load-acq', i64, ['i64->ptr', peer], 48]]], ['if', ['and', ['!=', peer, w], ['or', ['!=', ['load-acq', i64, ['i64->ptr', peer], 80], 0], ['!=', ['load-acq', i64, ['i64->ptr', peer], 152], 0], ['and', ['!=', stc, 0], ['or', ['<', ['load-acq', i64, ['i64->ptr', ['+', stc, 127936]], 0], ['load-acq', i64, ['i64->ptr', ['+', stc, 128000]], 0]], ['!=', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0]]]]], [ret, 1]]], ['set!', k, ['+', k, 1]]], [ret, 0]]], [routine, "rt_acr_rn_tag", [[w, i64]], '->', [i64], [attrs, noguard], [ret, ['or', [shl, ['+', [shl, ['load-acq', i64, ['i64->ptr', w], 144], 7], ['load-acq', i64, ['i64->ptr', w], 120]], 1], 1]]]].

%% Emit the cross-worker stealing path (lock-free Chase-Lev steal first, then overflow FIFO & runnext rescue).
% local
xa_acr_rt_core_steal() ->
    [[routine, "rt_acr_try_steal", [[w, i64], [full, i64]], '->', [i64], [attrs, noguard], ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_steal_enabled"]], 0], 0], [ret, 0]], ['let', [[nw_s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]]], ['if', ['<=', nw_s, 1], [ret, 0]], ['let*', [[wid, i64, [load, i64, ['i64->ptr', w], 72]], [warr_s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]], [stc, i64, [load, i64, ['i64->ptr', w], 48]], [bounded, i64, ['if', ['and', ['==', full, 0], ['>', nw_s, 17]], 1, 0]], [max_k, i64, ['if', ['!=', bounded, 0], 16, ['-', nw_s, 1]]], [cur_c, i64, ['if', ['!=', bounded, 0], [load, i64, ['i64->ptr', ['+', stc, 123008]], 0], 0]], [vid, i64, ['if', ['and', ['!=', bounded, 0], ['>', cur_c, 0], ['<=', cur_c, nw_s]], ['-', cur_c, 1], ['+', wid, 1]]], [seen, i64, 0], [k, i64, 0]], ['if', ['==', warr_s, 0], [ret, 0]], ['if', ['>=', vid, nw_s], ['set!', vid, 0]], ['if', ['!=', bounded, 0], ['let', [[nc, i64, ['+', vid, 16]]], [store, i64, ['i64->ptr', ['+', stc, 123008]], 0, ['+', ['if', ['>=', nc, nw_s], ['-', nc, nw_s], nc], 1]]]], [while, ['<', k, max_k], ['if', ['>=', vid, nw_s], ['set!', vid, 0]], ['if', ['==', vid, wid], [progn, ['set!', vid, ['+', vid, 1]], ['if', ['>=', vid, nw_s], ['set!', vid, 0]]]], ['let*', [[victim, i64, ['+', warr_s, ['*', vid, 192]]], [v_stc, i64, ['load-acq', i64, ['i64->ptr', victim], 48]], [v_cl0, i64, ['if', ['!=', v_stc, 0], ['-', ['load-acq', i64, ['i64->ptr', ['+', v_stc, 128000]], 0], ['load-acq', i64, ['i64->ptr', ['+', v_stc, 127936]], 0]], 0]], [v_cl, i64, ['if', ['>', v_cl0, 0], v_cl0, 0]], [v_inb, i64, ['if', ['and', ['!=', v_stc, 0], ['!=', ['load-acq', i64, ['i64->ptr', ['+', v_stc, 130304]], 0], 0]], 1, 0]], [vlen, i64, ['+', ['+', v_cl, v_inb], ['load-acq', i64, ['i64->ptr', victim], 152]]], [vrn_h, i64, ['if', ['>', vlen, 0], 0, ['load-acq', i64, ['i64->ptr', victim], 80]]], [snap, i64, ['+', ['+', stc, 114688], [shl, ['and', vid, 255], 4]]], [go, i64, ['if', ['>=', vlen, 256], 1, 0]]], ['if', ['>', vlen, 0], ['set!', seen, ['or', seen, 1]]], ['if', ['==', ['load-acq', i64, ['i64->ptr', victim], 176], 0], ['set!', seen, ['or', seen, 2]]], ['if', ['and', ['or', ['>', vlen, 0], ['!=', vrn_h, 0]], ['==', go, 0]], ['let', [[tag, i64, ['if', ['>', vlen, 0], [shl, ['load-acq', i64, ['i64->ptr', victim], 160], 1], [call, "rt_acr_rn_tag", victim]]]], ['if', ['!=', tag, [load, i64, ['i64->ptr', snap], 0]], [progn, [store, i64, ['i64->ptr', snap], 0, tag], [store, i64, ['i64->ptr', snap], 8, 0], ['if', ['!=', vrn_h, 0], ['set!', seen, ['or', seen, 2]]]], ['let', [[now, i64, [call, "rt_acr_clock_now", stc]], [t0, i64, [load, i64, ['i64->ptr', snap], 8]]], ['set!', seen, ['or', seen, 1]], ['if', ['==', t0, 0], [store, i64, ['i64->ptr', snap], 8, ['if', ['==', now, 0], 1, now]], ['if', ['or', ['<', now, t0], ['>=', ['-', now, t0], 200000]], ['set!', go, 1]]]]]]], ['if', ['and', ['!=', go, 0], ['>', v_cl, 0], ['!=', v_stc, 0]], xa_acr_cl_steal_victim_form(w, wid, victim, v_stc, v_cl, snap)], ['if', ['and', ['!=', go, 0], ['!=', v_inb, 0], ['!=', v_stc, 0]], ['let', [[isa, i64, [call, "rt_acr_inbox_steal", w, wid, victim, v_stc, snap]]], ['if', ['!=', isa, 0], [ret, isa]]]], ['if', ['and', ['!=', go, 0], ['or', ['!=', ['load-acq', i64, ['i64->ptr', victim], 8], 0], ['!=', ['load-acq', i64, ['i64->ptr', victim], 80], 0]], ['==', ['load-acq', i64, ['i64->ptr', victim], 0], 0]], ['let-mv', [[old_lk, i64], [got_lk, b1]], [cas, i64, ['i64->ptr', victim], 0, 0, 1], ['if', got_lk, ['let*', [[cur, i64, 0], [prev, i64, 0], [want, i64, [shr, [load, i64, ['i64->ptr', victim], 152], 1]], [lim, i64, ['if', ['<', want, 1], 1, ['if', ['>', want, 32], 32, want]]], [got, i64, 0], [scanned, i64, 0], [first, i64, 0], [last, i64, 0]], ['set!', cur, [load, i64, ['i64->ptr', victim], 8]], [while, ['and', ['!=', cur, 0], ['<', got, lim], ['<', scanned, 64]], ['let', [[vnxt, i64, [load, i64, ['i64->ptr', cur], 56]]], ['set!', scanned, ['+', scanned, 1]], ['if', ['and', ['==', [load, i64, ['i64->ptr', cur], 16], 0], ['==', [load, i64, ['i64->ptr', cur], 144], 0]], [progn, ['if', ['==', prev, 0], [store, i64, ['i64->ptr', victim], 8, vnxt], [store, i64, ['i64->ptr', prev], 56, vnxt]], ['if', ['==', vnxt, 0], [store, i64, ['i64->ptr', victim], 16, prev]], ['store-rel', i64, ['i64->ptr', cur], 8, wid], ['if', ['==', first, 0], ['set!', first, cur], [store, i64, ['i64->ptr', last], 56, cur]], ['set!', last, cur], ['set!', got, ['+', got, 1]]], ['set!', prev, cur]], ['set!', cur, vnxt]]], ['if', ['>', got, 0], [progn, ['call-void', "rt_acr_runq_dec_locked", victim, got], [store, i64, ['i64->ptr', victim], 56, ['-', [load, i64, ['i64->ptr', victim], 56], got]], [store, i64, ['i64->ptr', last], 56, 0], ['call-void', "rt_spin_unlock", victim], [store, i64, ['i64->ptr', snap], 8, 0], [store, i64, ['i64->ptr', first], 16, 1], ['let', [[rest, i64, [load, i64, ['i64->ptr', first], 56]], [ldp, i64, ['+', [load, i64, ['i64->ptr', w], 48], 127576]]], [store, i64, ['i64->ptr', first], 56, 0], [store, i64, ['i64->ptr', ldp], 0, ['+', [load, i64, ['i64->ptr', ldp], 0], got]], ['if', ['!=', rest, 0], [progn, [while, ['!=', rest, 0], ['let', [[rn, i64, [load, i64, ['i64->ptr', rest], 56]]], [store, i64, ['i64->ptr', rest], 56, 0], xa_acr_cl_push_pub_form(w, rest, nil), ['set!', rest, rn]]], ['call-void', "rt_acr_wake_sleeping_peer", w]]]], [ret, first]], ['let', [[vrn, i64, ['load-acq', i64, ['i64->ptr', victim], 80]]], ['if', ['and', ['!=', vrn, 0], ['==', [load, i64, ['i64->ptr', vrn], 16], 0], ['==', [load, i64, ['i64->ptr', vrn], 144], 0], ['==', [call, "rt_acr_rn_tag", victim], [load, i64, ['i64->ptr', snap], 0]]], ['let-mv', [['_old_rn', i64], [rn_ok, b1]], [cas, i64, ['i64->ptr', victim], 80, vrn, 0], ['if', rn_ok, [progn, ['store-rel', i64, ['i64->ptr', vrn], 8, wid], [store, i64, ['i64->ptr', vrn], 56, 0], [store, i64, ['i64->ptr', vrn], 16, 1], [store, i64, ['i64->ptr', victim], 56, ['-', [load, i64, ['i64->ptr', victim], 56], 1]], ['call-void', "rt_spin_unlock", victim], ['let', [[ldp, i64, ['+', [load, i64, ['i64->ptr', w], 48], 127576]]], [store, i64, ['i64->ptr', ldp], 0, ['+', [load, i64, ['i64->ptr', ldp], 0], 1]]], [store, i64, ['i64->ptr', snap], 8, 0], [ret, vrn]], ['call-void', "rt_spin_unlock", victim]]], ['call-void', "rt_spin_unlock", victim]]]]]]]]], ['set!', vid, ['+', vid, 1]], ['set!', k, ['+', k, 1]]], [store, i64, ['i64->ptr', w], 168, seen], [ret, 0]]]]].

%% Emit worker wake claims and local I/O notification.
% local
xa_acr_rt_core_io_wake() ->
    [
        [
            routine,
            "rt_acr_claim_worker_wake_ex",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[wp, ptr, ['i64->ptr', w]], [sf, i64, ['load-acq', i64, wp, 176]]],
                ['if', ['==', sf, 0], [ret, 0]],
                [
                    'if',
                    ['==', sf, 1],
                    [
                        'let-mv',
                        [['_old', i64], [claimed, b1]],
                        [cas, i64, wp, 176, 1, 0],
                        ['if', claimed, [progn, [xadd, i64, wp, 32, 1], [ret, 1]]]
                    ]
                ],
                [
                    impl,
                    ['acr-no-reactor', [progn]],
                    [
                        portable,
                        [
                            'if',
                            ['==', sf, 2],
                            [
                                'let-mv',
                                [['_old2', i64], [claimed2, b1]],
                                [cas, i64, wp, 176, 2, 0],
                                ['if', claimed2, [progn, [xadd, i64, wp, 32, 1], [ret, 2]]]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_acr_claim_worker_wake",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['let', [[k, i64, [call, "rt_acr_claim_worker_wake_ex", w]]], [ret, ['if', ['!=', k, 0], 1, 0]]]
        ],
        [
            routine,
            "rt_acr_reactor_shard_has_waiters",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]],
                ['if', ['==', shs, 0], [ret, 0]],
                [
                    'let',
                    [
                        [wid, i64, [load, i64, ['i64->ptr', w], 72]],
                        [nsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                    ],
                    ['if', ['or', ['<', wid, 0], ['>=', wid, nsh]], [ret, 0]],
                    [
                        'let',
                        [[sh, i64, ['+', shs, [shl, wid, 7]]]],
                        ['if', ['>', ['load-acq', i64, ['i64->ptr', sh], 32], 0], [ret, 1]],
                        ['if', ['==', ['load-acq', i64, ['i64->ptr', sh], 48], 0], [ret, 0]],
                        ['if', ['!=', [xchg, i64, ['i64->ptr', sh], 0, 1], 0], ['call-void', "rt_spin_lock", sh]],
                        [
                            'let*',
                            [
                                [r, i64, [load, i64, ['i64->ptr', sh], 48]],
                                [
                                    act,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', r, 0],
                                            [
                                                'or',
                                                ['!=', ['load-acq', i64, ['i64->ptr', r], 232], 0],
                                                ['!=', ['load-acq', i64, ['i64->ptr', r], 392], 0],
                                                ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            ['store-rel', i64, ['i64->ptr', sh], 0, 0],
                            [ret, act]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_kick_worker",
            [[w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]],
                ['if', ['==', shs, 0], [ret]],
                [
                    'let',
                    [
                        [wid, i64, [load, i64, ['i64->ptr', w], 72]],
                        [nsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                    ],
                    ['if', ['or', ['<', wid, 0], ['>=', wid, nsh]], [ret]],
                    [
                        'let',
                        [
                            [evfd, i64, [load, i64, ['i64->ptr', ['+', shs, [shl, wid, 7]]], 16]],
                            [one, i64, ['ptr->i64', [alloca, 8]]]
                        ],
                        [
                            'if',
                            ['>=', evfd, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', one], 0, 1],
                                [
                                    'let',
                                    [[rc, i64, [sys, write, evfd, one, 8]]],
                                    [while, ['==', rc, -4], ['set!', rc, [sys, write, evfd, one, 8]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_signal_worker",
            [[w, i64], [kind, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', kind, 1],
                ['sys-void', futex, ['+', w, 32], 129, 1, 0, 0, 0],
                [
                    impl,
                    ['acr-no-reactor', [progn]],
                    [portable, ['if', ['==', kind, 2], ['call-void', "rt_acr_reactor_kick_worker", w]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_wake_local_io",
            [[w, i64], [wid, i64], [act, i64], [waiter, i64], [take, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_spin_lock", w],
            [
                'if',
                [
                    'or',
                    ['!=', ['load-acq', i64, ['i64->ptr', act], 8], wid],
                    ['!=', [load, i64, ['i64->ptr', act], 16], 5]
                ],
                [progn, ['call-void', "rt_spin_unlock", w], [ret, 0]]
            ],
            ['store-rel', i64, ['i64->ptr', waiter], 56, 1],
            [store, i64, ['i64->ptr', act], 128, 1],
            [store, i64, ['i64->ptr', act], 16, ['if', ['!=', take, 0], 1, 0]],
            ['if', ['==', take, 0], ['call-void', "rt_acr_runq_push_locked", w, act]],
            ['call-void', "rt_spin_unlock", w],
            [ret, ['if', ['!=', take, 0], 2, 1]]
        ]
    ].

%% Emit batched I/O wakeup and handoff bookkeeping.
% local
xa_acr_rt_core_io_wake_batch() ->
    [
        [
            routine,
            "rt_acr_wake_batch_on_worker",
            [[w, i64], [wlist, i64], [take_first, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [wid, i64, [load, i64, ['i64->ptr', w], 72]],
                    [self_act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]],
                    [first_act, i64, 0],
                    [pushed_w, i64, 0],
                    [cur, i64, wlist],
                    [rest_head, i64, 0],
                    [rest_tail, i64, 0]
                ],
                ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]],
                [
                    'let',
                    [[bh, i64, 0], [bt, i64, 0], [bc, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let*',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [act, i64, [load, i64, ['i64->ptr', cur], 40]]],
                            [
                                'if',
                                ['and', ['!=', act, 0], ['==', act, self_act]],
                                [progn, ['store-rel', i64, ['i64->ptr', act], 216, 1], ['store-rel', i64, ['i64->ptr', cur], 56, 1]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', act, 0],
                                        ['==', ['load-acq', i64, ['i64->ptr', act], 8], wid],
                                        ['==', [load, i64, ['i64->ptr', act], 16], 5]
                                    ],
                                    [
                                        'let',
                                        [[take, i64, ['if', ['and', ['==', first_act, 0], ['!=', take_first, 0]], 1, 0]]],
                                        ['store-rel', i64, ['i64->ptr', cur], 56, 1],
                                        [store, i64, ['i64->ptr', act], 128, 1],
                                        [store, i64, ['i64->ptr', act], 16, take],
                                        [
                                            'if',
                                            ['!=', take, 0],
                                            ['set!', first_act, act],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', act], 56, 0],
                                                ['if', ['==', bt, 0], ['set!', bh, act], [store, i64, ['i64->ptr', bt], 56, act]],
                                                ['set!', bt, act],
                                                ['set!', bc, ['+', bc, 1]]
                                            ]
                                        ]
                                    ],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', cur], 0, 0],
                                        [
                                            'if',
                                            ['==', rest_tail, 0],
                                            ['set!', rest_head, cur],
                                            [store, i64, ['i64->ptr', rest_tail], 0, cur]
                                        ],
                                        ['set!', rest_tail, cur]
                                    ]
                                ]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ],
                    [
                        'if',
                        ['>', bc, 0],
                        [
                            'let',
                            [[wp, ptr, ['i64->ptr', w]], [tl, i64, [load, i64, ['i64->ptr', w], 16]]],
                            [store, i64, wp, 152, ['+', [load, i64, wp, 152], bc]],
                            ['if', ['==', tl, 0], [store, i64, wp, 8, bh], [store, i64, ['i64->ptr', tl], 56, bh]],
                            [store, i64, wp, 16, bt],
                            ['set!', pushed_w, 1]
                        ]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', w], 0, 0],
                ['set!', cur, rest_head],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let*',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [act, i64, [load, i64, ['i64->ptr', cur], 40]]],
                        [
                            'if',
                            ['and', ['!=', act, 0], ['==', ['load-acq', i64, ['i64->ptr', act], 8], wid]],
                            [
                                'let',
                                [
                                    [
                                        local,
                                        i64,
                                        [call, "rt_acr_wake_local_io", w, wid, act, cur, ['if', ['==', first_act, 0], take_first, 0]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', local, 0],
                                    [
                                        progn,
                                        ['if', ['==', local, 2], ['set!', first_act, act], ['set!', pushed_w, 1]],
                                        ['set!', cur, nxt],
                                        [continue]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['!=', act, 0], [xadd, i64, ['i64->ptr', act], 208, 1]],
                        [store, i64, ['i64->ptr', cur], 0, 0],
                        ['store-rel', i64, ['i64->ptr', cur], 56, 1],
                        [
                            'if',
                            ['!=', act, 0],
                            [
                                'let',
                                [[mlk, i64, ['+', act, 64]]],
                                ['call-void', "rt_spin_lock", mlk],
                                ['store-rel', i64, ['i64->ptr', act], 216, 1],
                                [
                                    'let',
                                    [[widx, i64, ['load-acq', i64, ['i64->ptr', act], 8]]],
                                    [
                                        'if',
                                        ['<', widx, 0],
                                        [progn, ['call-void', "rt_spin_unlock", mlk], ['sys-void', futex, ['+', act, 216], 129, 1, 0, 0, 0]],
                                        [
                                            'let',
                                            [[ow, i64, 0], [taken, i64, 0], [need_wake, i64, 0], [wake_peer, i64, 0]],
                                            [
                                                while,
                                                ['==', 1, 1],
                                                ['set!', ow, ['+', warr, ['*', widx, 192]]],
                                                ['call-void', "rt_spin_lock", ow],
                                                [
                                                    'let',
                                                    [[widx2, i64, ['load-acq', i64, ['i64->ptr', act], 8]]],
                                                    [
                                                        'if',
                                                        ['==', widx2, widx],
                                                        [
                                                            progn,
                                                            [
                                                                'if',
                                                                ['==', [load, i64, ['i64->ptr', act], 16], 5],
                                                                [
                                                                    progn,
                                                                    [store, i64, ['i64->ptr', act], 128, 0],
                                                                    [
                                                                        'if',
                                                                        ['and', ['!=', ow, w], ['==', [load, i64, ['i64->ptr', act], 144], 0]],
                                                                        [
                                                                            progn,
                                                                            ['store-rel', i64, ['i64->ptr', act], 8, wid],
                                                                            [store, i64, ['i64->ptr', ow], 56, ['-', [load, i64, ['i64->ptr', ow], 56], 1]],
                                                                            ['call-void', "rt_spin_unlock", ow],
                                                                            ['set!', ow, w],
                                                                            ['call-void', "rt_spin_lock", ow],
                                                                            [store, i64, ['i64->ptr', w], 56, ['+', [load, i64, ['i64->ptr', w], 56], 1]]
                                                                        ]
                                                                    ],
                                                                    [
                                                                        'if',
                                                                        ['and', ['==', ow, w], ['!=', take_first, 0], ['==', first_act, 0]],
                                                                        [progn, [store, i64, ['i64->ptr', act], 16, 1], ['set!', first_act, act], ['set!', taken, 1]],
                                                                        [
                                                                            progn,
                                                                            [store, i64, ['i64->ptr', act], 16, 0],
                                                                            ['call-void', "rt_acr_runq_push_locked", ow, act],
                                                                            [
                                                                                'if',
                                                                                ['==', ow, w],
                                                                                ['set!', pushed_w, 1],
                                                                                [
                                                                                    progn,
                                                                                    ['set!', wake_peer, 1],
                                                                                    ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", ow]],
                                                                                    [
                                                                                        'if',
                                                                                        [
                                                                                            'and',
                                                                                            ['!=', need_wake, 0],
                                                                                            ['==', [load, i64, ['i64->ptr', ow], 8], [load, i64, ['i64->ptr', ow], 16]]
                                                                                        ],
                                                                                        ['set!', wake_peer, 0]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['call-void', "rt_spin_unlock", ow],
                                                            [break]
                                                        ],
                                                        [progn, ['call-void', "rt_spin_unlock", ow], ['set!', widx, widx2], ['if', ['<', widx, 0], [break]]]
                                                    ]
                                                ]
                                            ],
                                            ['call-void', "rt_spin_unlock", mlk],
                                            ['if', ['!=', need_wake, 0], ['call-void', "rt_acr_signal_worker", ow, need_wake]],
                                            ['if', ['!=', wake_peer, 0], ['call-void', "rt_acr_wake_sleeping_peer", ow]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['!=', act, 0], ['call-void', "rt_acr_desc_release", act]],
                        ['set!', cur, nxt]
                    ]
                ],
                ['if', ['!=', pushed_w, 0], ['call-void', "rt_acr_wake_sleeping_peer_io", w]],
                [ret, first_act]
            ]
        ]
    ].

%% Emit pooled 4 KiB (16 KiB AArch64) closure-capture block allocation and bounded release.
% local
xa_acr_rt_core_cap_pool() ->
    [[routine, "rt_acr_cap_pgz", nil, '->', [i64], [attrs, noguard], [ret, ['if', ['==', ['arch-id'], 1], 16384, 4096]]], [routine, "rt_acr_cap_alloc", nil, '->', [i64], [attrs, noguard], ['let', [[mslot, i64, [call, "rt_acr_mag_slot", 127520]]], ['if', ['!=', mslot, 0], ['let', [[hd, i64, [load, i64, ['i64->ptr', mslot], 0]]], ['if', ['!=', hd, 0], [progn, [store, i64, ['i64->ptr', mslot], 0, [load, i64, ['i64->ptr', hd], 0]], [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]], [ret, hd]]]]]], ['let', [[lk, i64, ['sym-addr', "acr_cap_lock"]], [fp, i64, ['sym-addr', "acr_cap_free"]], [cp, i64, ['sym-addr', "acr_cap_cnt"]]], ['call-void', "rt_spin_lock", lk], ['let', [[hd, i64, [load, i64, ['i64->ptr', fp], 0]]], ['if', ['!=', hd, 0], [progn, [store, i64, ['i64->ptr', fp], 0, [load, i64, ['i64->ptr', hd], 0]], [store, i64, ['i64->ptr', cp], 0, ['-', [load, i64, ['i64->ptr', cp], 0], 1]], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_cap_act"]], 0, 1], ['call-void', "rt_spin_unlock", lk], [ret, hd]]]], ['call-void', "rt_spin_unlock", lk]], ['let*', [[pgz, i64, [call, "rt_acr_cap_pgz"]], [m, i64, [sys, mmap, 0, pgz, 3, 34, -1, 0]]], ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]], [ret, m]]], [routine, "rt_acr_cap_release", [[base, i64], [sz, i64]], '->', nil, [attrs, noguard], ['if', ['or', ['==', base, 0], ['<=', sz, 0]], [ret]], ['let', [[pgz, i64, [call, "rt_acr_cap_pgz"]], [pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]]], ['if', ['and', ['==', sz, pgz], ['>', pcap, 0]], [progn, ['let', [[mslot, i64, [call, "rt_acr_mag_slot", 127520]], [wcap, i64, ['if', ['<', pcap, 16], pcap, 16]]], ['if', ['!=', mslot, 0], ['let', [[cnt, i64, [load, i64, ['i64->ptr', mslot], 8]]], ['if', ['<', cnt, wcap], [progn, [store, i64, ['i64->ptr', base], 0, [load, i64, ['i64->ptr', mslot], 0]], [store, i64, ['i64->ptr', mslot], 0, base], [store, i64, ['i64->ptr', mslot], 8, ['+', cnt, 1]], ['if', ['==', cnt, 4], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_cap_act"]], 0, 1]], [ret]]]]]], ['let*', [[lk, i64, ['sym-addr', "acr_cap_lock"]], [fp, i64, ['sym-addr', "acr_cap_free"]], [cp, i64, ['sym-addr', "acr_cap_cnt"]], [nw_c, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]], [gmax, i64, ['if', ['>', nw_c, 16], [shl, nw_c, 4], 256]], [gcap, i64, ['if', ['<', pcap, 16], pcap, gmax]]], ['call-void', "rt_spin_lock", lk], ['let', [[gcnt, i64, [load, i64, ['i64->ptr', cp], 0]]], ['if', ['<', gcnt, gcap], [progn, [store, i64, ['i64->ptr', base], 0, [load, i64, ['i64->ptr', fp], 0]], [store, i64, ['i64->ptr', fp], 0, base], [store, i64, ['i64->ptr', cp], 0, ['+', gcnt, 1]], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_cap_act"]], 0, 1], ['call-void', "rt_spin_unlock", lk], [ret]]]], ['call-void', "rt_spin_unlock", lk]]]]], ['sys-void', munmap, base, sz], [ret]], [routine, "rt_acr_cap_reclaim_idle", [[w, i64], [wseq_s, i64], [dl, i64]], '->', nil, [attrs, noguard], ['let*', [[pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]], [keep, i64, ['if', ['<=', pcap, 16], 0, 4]], [pgz, i64, [call, "rt_acr_cap_pgz"]], [epfd, i64, -1], [mslot, i64, ['+', [load, i64, ['i64->ptr', w], 48], 127520]]], xa_acr_rt_core_idle_epfd(), ['if', ['and', ['>', keep, 0], ['<=', [load, i64, ['i64->ptr', mslot], 8], keep], ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_cnt"]], 0], keep]], [ret]], ['if', ['and', ['>', keep, 0], ['==', [call, "rt_acr_cap_trim_ready"], 0]], [ret]], [while, ['and', ['>', [load, i64, ['i64->ptr', mslot], 8], keep], ['!=', [load, i64, ['i64->ptr', mslot], 0], 0], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['let*', [[hd, i64, [load, i64, ['i64->ptr', mslot], 0]], [nx, i64, [load, i64, ['i64->ptr', hd], 0]]], [store, i64, ['i64->ptr', mslot], 0, nx], [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]], ['sys-void', munmap, hd, pgz]]], ['let', [[cp, i64, ['sym-addr', "acr_cap_cnt"]], [fp, i64, ['sym-addr', "acr_cap_free"]], [lk, i64, ['sym-addr', "acr_cap_lock"]]], [while, ['and', ['>', ['load-acq', i64, ['i64->ptr', cp], 0], keep], ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]], ['let', [[batch, i64, 0]], ['call-void', "rt_spin_lock", lk], ['let', [[gcnt, i64, [load, i64, ['i64->ptr', cp], 0]]], ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s], ['>', gcnt, keep]], ['let', [[want, i64, ['-', gcnt, keep]], [n, i64, 0]], ['if', ['>', want, 16], ['set!', want, 16]], [while, ['<', n, want], ['let', [[hd, i64, [load, i64, ['i64->ptr', fp], 0]]], ['if', ['==', hd, 0], [break]], [store, i64, ['i64->ptr', fp], 0, [load, i64, ['i64->ptr', hd], 0]], [store, i64, ['i64->ptr', hd], 0, batch], ['set!', batch, hd], ['set!', n, ['+', n, 1]]]], [store, i64, ['i64->ptr', cp], 0, ['-', gcnt, n]]]]], ['call-void', "rt_spin_unlock", lk], ['if', ['==', batch, 0], [break]], [while, ['!=', batch, 0], ['let', [[nx, i64, [load, i64, ['i64->ptr', batch], 0]]], ['sys-void', munmap, batch, pgz], ['set!', batch, nx]]]]]], [ret]]]].

%% Emit zero-mmap small closure-capture copying with fallback to rt_w2p_copy_capture.
% local
xa_acr_rt_core_cap_copy() ->
    [
        [
            routine,
            "rt_acr_cap_copy_one_small",
            [
                [vw, i64],
                [ns, i64],
                [hp, i64],
                [os, i64],
                [ob, i64],
                [tab, i64],
                [cnt_slot, i64],
                [bump_slot, i64],
                [end_lim, i64],
                [dst_tc, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tg, i64, ['and', vw, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', vw, 7]], [ret, vw]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', vw, tg]],
                        [
                            in_src,
                            b1,
                            [
                                'or',
                                ['and', ['!=', ns, 0], ['u>=', obj, ns], ['u<', obj, hp]],
                                ['and', ['!=', os, 0], ['u>=', obj, os], ['u<', obj, ob]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['not', in_src],
                        [
                            progn,
                            [
                                'if',
                                ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', obj], 0], 248], 40]],
                                [ret, -1]
                            ],
                            [
                                'if',
                                ['or', ['==', tg, 2], ['==', tg, 5]],
                                [
                                    'let',
                                    [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]]],
                                    [
                                        'if',
                                        ['or', ['!=', ['and', hdr, 4], 0], ['==', ['and', hdr, 248], 144]],
                                        ['if', ['==', [call, "rt_w2p_sbin_register_tc", dst_tc, ['-', obj, 16]], 0], [ret, -3]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', obj], 0], 248], 176]],
                                [
                                    'let',
                                    [[pend, i64, ['load-acq', i64, ['i64->ptr', obj], 16]]],
                                    [
                                        'if',
                                        ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                        ['store-rel', i64, ['i64->ptr', ['+', pend, 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [ret, vw]
                        ]
                    ],
                    [
                        'let',
                        [[idx, i64, ['and', ['xor', [shr, obj, 3], [shr, obj, 10]], 63]]],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let',
                                [[k, i64, [load, i64, ['i64->ptr', ['+', tab, [shl, idx, 4]]], 0]]],
                                ['if', ['==', k, 0], [break]],
                                ['if', ['==', k, obj], [ret, [load, i64, ['i64->ptr', ['+', tab, [shl, idx, 4]]], 8]]],
                                ['set!', idx, ['and', ['+', idx, 1], 63]]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [cnt, i64, [load, i64, ['i64->ptr', cnt_slot], 0]],
                                [hdr, i64, [load, i64, ['i64->ptr', obj], 0]],
                                [sub, i64, ['and', hdr, 248]],
                                [totb, i64, [shr, hdr, 8]],
                                [dst, i64, [load, i64, ['i64->ptr', bump_slot], 0]]
                            ],
                            ['if', ['and', ['==', tg, 5], ['==', sub, 40]], [ret, -1]],
                            ['if', ['or', ['>=', cnt, 48], ['u>', ['+', dst, totb], end_lim]], [ret, -2]],
                            [
                                'if',
                                ['and', ['==', tg, 5], ['==', sub, 176]],
                                [
                                    'let',
                                    [[pend, i64, ['load-acq', i64, ['i64->ptr', obj], 16]]],
                                    [
                                        'if',
                                        ['and', ['!=', pend, 0], ['!=', pend, 1], ['!=', pend, 2]],
                                        ['store-rel', i64, ['i64->ptr', ['+', pend, 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[nv, i64, ['or', dst, tg]]],
                                [store, i64, ['i64->ptr', bump_slot], 0, ['+', dst, totb]],
                                [store, i64, ['i64->ptr', ['+', tab, [shl, idx, 4]]], 0, obj],
                                [store, i64, ['i64->ptr', ['+', tab, [shl, idx, 4]]], 8, nv],
                                [store, i64, ['i64->ptr', cnt_slot], 0, ['+', cnt, 1]],
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', obj], totb],
                                [
                                    'if',
                                    ['and', ['==', tg, 5], ['==', sub, 176]],
                                    [
                                        'let',
                                        [[pend2, i64, ['load-acq', i64, ['i64->ptr', dst], 16]]],
                                        [
                                            'if',
                                            ['and', ['!=', pend2, 0], ['!=', pend2, 1], ['!=', pend2, 2]],
                                            [
                                                'if',
                                                ['==', [call, "rt_w1s_fut_weak_reg_tc", dst_tc, dst, pend2, 0], 0],
                                                [ret, -3],
                                                [xadd, i64, ['i64->ptr', ['+', pend2, 56]], 0, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [ret, nv]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_copy_capture",
            [[clo, val], [dst_tc, i64]],
            '->',
            [val, i64, i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [cw, i64, ['val->i64', clo]],
                    [cobj, i64, ['-', cw, 4]],
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [hp, i64, ['hp-get']],
                    [os, i64, ['tc-load', 'old-start']],
                    [ob, i64, ['tc-load', 'old-bump']],
                    [in_n, b1, ['and', ['!=', ns, 0], ['u>=', cobj, ns], ['u<', cobj, hp]]],
                    [in_o, b1, ['and', ['!=', os, 0], ['u>=', cobj, os], ['u<', cobj, ob]]]
                ],
                ['if', ['not', ['or', in_n, in_o]], [ret, clo, 0, 0, 0]],
                [
                    'let*',
                    [[pgz, i64, [call, "rt_acr_cap_pgz"]], [blk, i64, [call, "rt_acr_cap_alloc"]]],
                    ['if', ['==', blk, 0], [tailcall, "rt_w2p_copy_capture", clo, dst_tc]],
                    [
                        'let*',
                        [
                            [tab, i64, ['ptr->i64', [alloca, 1024]]],
                            [cnt_slot, i64, ['ptr->i64', [alloca, 8]]],
                            [bump_slot, i64, ['ptr->i64', [alloca, 8]]],
                            [end_lim, i64, ['+', blk, pgz]],
                            [zi, i64, 0]
                        ],
                        [
                            while,
                            ['<', zi, 1024],
                            [store, i64, ['i64->ptr', ['+', tab, zi]], 0, 0],
                            ['set!', zi, ['+', zi, 16]]
                        ],
                        [store, i64, ['i64->ptr', cnt_slot], 0, 0],
                        [store, i64, ['i64->ptr', bump_slot], 0, blk],
                        [
                            'let',
                            [
                                [
                                    ncw,
                                    i64,
                                    [call, "rt_acr_cap_copy_one_small", cw, ns, hp, os, ob, tab, cnt_slot, bump_slot, end_lim, dst_tc]
                                ],
                                [ovf, i64, 0]
                            ],
                            [
                                'if',
                                ['or', ['==', ncw, -1], ['==', ncw, -3]],
                                [progn, ['call-void', "rt_acr_cap_release", blk, pgz], [ret, [nil], ncw, 0, 0]]
                            ],
                            ['if', ['==', ncw, -2], ['set!', ovf, 1]],
                            [
                                'let',
                                [[scan, i64, blk]],
                                [
                                    while,
                                    ['and', ['==', ovf, 0], ['u<', scan, [load, i64, ['i64->ptr', bump_slot], 0]]],
                                    [
                                        'let*',
                                        [
                                            [hdr, i64, [load, i64, ['i64->ptr', scan], 0]],
                                            [sub, i64, ['and', hdr, 248]],
                                            [totb, i64, [shr, hdr, 8]],
                                            [sbeg, i64, 0],
                                            [send, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['==', sub, 8],
                                            [progn, ['set!', sbeg, ['+', scan, 8]], ['set!', send, ['+', scan, 24]]],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['==', sub, 24],
                                                    ['==', sub, 64],
                                                    ['==', sub, 120],
                                                    ['==', sub, 152],
                                                    ['==', sub, 176],
                                                    ['==', sub, 200]
                                                ],
                                                [progn, ['set!', sbeg, ['+', scan, 8]], ['set!', send, ['+', scan, 16]]],
                                                [
                                                    'if',
                                                    ['==', sub, 168],
                                                    [progn, ['set!', sbeg, ['+', scan, 16]], ['set!', send, ['+', scan, 24]]],
                                                    [
                                                        'if',
                                                        ['==', sub, 32],
                                                        [progn, ['set!', sbeg, ['+', scan, 32]], ['set!', send, ['+', scan, totb]]],
                                                        [
                                                            'if',
                                                            ['or', ['==', sub, 104], ['==', sub, 232]],
                                                            [progn, ['set!', sbeg, ['+', scan, 16]], ['set!', send, ['+', scan, totb]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[p, i64, sbeg]],
                                            [
                                                while,
                                                ['u<', p, send],
                                                [
                                                    'let*',
                                                    [
                                                        [ov, i64, [load, i64, ['i64->ptr', p], 0]],
                                                        [
                                                            nv,
                                                            i64,
                                                            [call, "rt_acr_cap_copy_one_small", ov, ns, hp, os, ob, tab, cnt_slot, bump_slot, end_lim, dst_tc]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['or', ['==', nv, -1], ['==', nv, -3]],
                                                        [progn, ['call-void', "rt_acr_cap_release", blk, pgz], [ret, [nil], nv, 0, 0]]
                                                    ],
                                                    ['if', ['==', nv, -2], [progn, ['set!', ovf, 1], [break]]],
                                                    [store, i64, ['i64->ptr', p], 0, nv]
                                                ],
                                                ['set!', p, ['+', p, 8]]
                                            ]
                                        ],
                                        ['set!', scan, ['+', scan, totb]]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', ovf, 0],
                                [
                                    progn,
                                    ['call-void', "rt_w2p_sbin_release_all_tc", dst_tc, 1],
                                    ['call-void', "rt_w1s_fut_weak_release_all", dst_tc, 0],
                                    ['call-void', "rt_w2p_fut_drain_dead", dst_tc],
                                    ['call-void', "rt_w1s_fut_weak_unmap_tab", dst_tc],
                                    ['call-void', "rt_acr_cap_release", blk, pgz],
                                    [tailcall, "rt_w2p_copy_capture", clo, dst_tc]
                                ]
                            ],
                            [ret, ['i64->val', ncw], blk, [load, i64, ['i64->ptr', bump_slot], 0], end_lim]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the ACR old-gen slab pool's size classes (buckets: 64K, 128K, 256K, 512K, 1M, 2M), the promotion limit of a
%% pooled slab, and the byte cap with its CAS reservation.
% local
xa_acr_rt_core_old_pool_sizing() ->
    [
        [
            routine,
            "rt_acr_old_bucket",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', sz, 65536], [ret, 0]],
            ['if', ['==', sz, 131072], [ret, 1]],
            ['if', ['==', sz, 262144], [ret, 2]],
            ['if', ['==', sz, 524288], [ret, 3]],
            ['if', ['==', sz, 1048576], [ret, 4]],
            ['if', ['==', sz, 2097152], [ret, 5]],
            [ret, -1]
        ],
        [
            routine,
            "rt_acr_old_soft_end",
            [[tc, i64], [os, i64], [oe, i64], [nsz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[osz, i64, ['-', oe, os]]],
                [
                    'if',
                    [
                        'or',
                        ['u<', osz, 65536],
                        ['u>', osz, 2097152],
                        ['!=', ['and', osz, ['-', osz, 1]], 0],
                        ['!=', [load, i64, ['i64->ptr', tc], 122904], 0]
                    ],
                    [ret, oe]
                ],
                [
                    'let*',
                    [
                        [semi, i64, [load, i64, ['i64->ptr', tc], 80]],
                        [lim, i64, ['+', ['+', os, ['+', ['if', ['u<', semi, 65536], 65536, semi], nsz]], 4096]]
                    ],
                    [ret, ['if', ['u<', lim, oe], lim, oe]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_pool_reserve",
            [[sz, i64], [cap, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bp, ptr, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[cur, i64, ['load-acq', i64, bp, 0]]],
                        ['if', ['or', ['<', cur, 0], ['u>', ['+', cur, sz], cap]], [ret, 0]],
                        ['let-mv', [['_old', i64], [ok, b1]], [cas, i64, bp, 0, cur, ['+', cur, sz]], ['if', ok, [ret, 1]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_pool_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[cp, i64, ['sym-addr', "acr_old_pool_cap"]], [raw, i64, ['load-acq', i64, ['i64->ptr', cp], 0]]],
                [
                    'if',
                    ['==', raw, 0],
                    [
                        'let',
                        [
                            [
                                ocap,
                                i64,
                                [
                                    call,
                                    "rt_acr_parse_env_u64",
                                    ['val->i64', [data, "acr_d_env_old_pool_cap"]],
                                    23,
                                    67108864,
                                    0,
                                    1073741824
                                ]
                            ]
                        ],
                        [
                            'let-mv',
                            [[old, i64], [ok, b1]],
                            [cas, i64, ['i64->ptr', cp], 0, 0, ['+', ocap, 1]],
                            ['set!', raw, ['if', ok, ['+', ocap, 1], old]]
                        ]
                    ]
                ],
                [ret, ['if', ['>', raw, 0], ['-', raw, 1], 0]]
            ]
        ]
    ].

%% Emit byte-capped power-of-2 ACR old-gen slab pool allocation and release (zero-filled reuse, warm or page-dropped).
% local
xa_acr_rt_core_old_pool() ->
    [
        [
            routine,
            "rt_acr_old_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [b, i64, [call, "rt_acr_old_bucket", sz]],
                    [cap, i64, ['if', ['>=', b, 0], [call, "rt_acr_old_pool_cap"], 0]]
                ],
                [
                    'if',
                    ['and', ['>=', b, 0], ['>', cap, 0]],
                    [
                        progn,
                        [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_old_bkt_act"], [shl, b, 3]]], 0, 1],
                        [
                            'let',
                            [[mslot, i64, [call, "rt_acr_mag_slot", ['+', 127792, [shl, b, 4]]]]],
                            [
                                'if',
                                ['!=', mslot, 0],
                                [
                                    'let',
                                    [[hd, i64, [load, i64, ['i64->ptr', mslot], 0]]],
                                    [
                                        'if',
                                        ['!=', hd, 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', mslot], 0, [load, i64, ['i64->ptr', hd], 0]],
                                            [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]],
                                            [store, i64, ['i64->ptr', hd], 0, 0],
                                            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0, ['-', 0, sz]],
                                            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_old_pool_hits"]], 0, 1],
                                            [ret, hd]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [lk, i64, ['sym-addr', "acr_old_pool_lock"]],
                                [fp, i64, ['+', ['sym-addr', "acr_old_pool_free"], [shl, b, 3]]],
                                [cp, i64, ['+', ['sym-addr', "acr_old_pool_cnt"], [shl, b, 3]]]
                            ],
                            [
                                'if',
                                ['!=', ['load-acq', i64, ['i64->ptr', fp], 0], 0],
                                [
                                    progn,
                                    ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                    [
                                        'let',
                                        [[hd, i64, [load, i64, ['i64->ptr', fp], 0]]],
                                        [
                                            'if',
                                            ['!=', hd, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', fp], 0, [load, i64, ['i64->ptr', hd], 0]],
                                                [store, i64, ['i64->ptr', cp], 0, ['-', [load, i64, ['i64->ptr', cp], 0], 1]],
                                                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                                [store, i64, ['i64->ptr', hd], 0, 0],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0, ['-', 0, sz]],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_old_pool_hits"]], 0, 1],
                                                [ret, hd]
                                            ]
                                        ]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                                ]
                            ]
                        ],
                        [xadd, i64, ['i64->ptr', ['sym-addr', "acr_old_pool_misses"]], 0, 1]
                    ]
                ],
                [ret, [sys, mmap, 0, sz, 3, 34, -1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_old_dn_zero",
            [[p, i64], [pg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 0]],
                [
                    portable,
                    [
                        'let*',
                        [[st, i64, ['sym-addr', "acr_old_pool_dnz"]], [v, i64, ['load-acq', i64, ['i64->ptr', st], 0]]],
                        ['if', ['!=', v, 0], [ret, ['if', ['==', v, 1], 1, 0]]],
                        [store, i64, ['i64->ptr', p], 0, -1],
                        [
                            'let*',
                            [
                                [rc, i64, [call, "rt_acr_madvise_inward", p, ['+', p, pg]]],
                                [ok, i64, ['if', ['and', ['==', rc, 0], ['==', [load, i64, ['i64->ptr', p], 0], 0]], 1, 0]]
                            ],
                            ['if', ['==', ok, 0], [store, i64, ['i64->ptr', p], 0, 0]],
                            ['store-rel', i64, ['i64->ptr', st], 0, ['if', ['==', ok, 0], 2, 1]],
                            [ret, ok]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_old_zero",
            [[p, i64], [sz, i64], [zlen, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pg, i64, [call, "rt_acr_pagesz"]]],
                [
                    'if',
                    [
                        'and',
                        [
                            'u>',
                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0],
                            [call, "rt_acr_old_warm_cap"]
                        ],
                        ['>=', pg, 4096],
                        ['u<', pg, zlen],
                        ['==', ['and', p, ['-', pg, 1]], 0],
                        ['==', ['and', sz, ['-', pg, 1]], 0],
                        ['!=', [call, "rt_acr_old_dn_zero", ['+', p, pg], pg], 0]
                    ],
                    [
                        progn,
                        [memset, ['i64->ptr', p], [trunc, i8, 0], pg],
                        [
                            'if',
                            [
                                '!=',
                                [
                                    call,
                                    "rt_acr_madvise_inward",
                                    ['+', p, pg],
                                    ['+', p, ['and', ['+', zlen, ['-', pg, 1]], ['-', 0, pg]]]
                                ],
                                0
                            ],
                            [memset, ['i64->ptr', ['+', p, pg]], [trunc, i8, 0], ['-', zlen, pg]]
                        ]
                    ],
                    [memset, ['i64->ptr', p], [trunc, i8, 0], zlen]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_acr_old_free",
            [[p, i64], [sz, i64], [used, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', p, 0], ['<=', sz, 0]], [ret]],
            ['if', ['==', sz, [call, "rt_acr_cap_pgz"]], [tailcall, "rt_acr_cap_release", p, sz]],
            [
                'let*',
                [
                    [b, i64, [call, "rt_acr_old_bucket", sz]],
                    [cap, i64, ['if', ['>=', b, 0], [call, "rt_acr_old_pool_cap"], 0]]
                ],
                [
                    'if',
                    ['and', ['>=', b, 0], ['>', cap, 0]],
                    [
                        'if',
                        ['!=', [call, "rt_acr_old_pool_reserve", sz, cap], 0],
                        [
                            'let*',
                            [
                                [zlen0, i64, ['if', ['or', ['<', used, 0], ['u>', used, sz]], sz, ['and', ['+', used, 7], -8]]],
                                [zlen, i64, ['if', ['u>', zlen0, sz], sz, zlen0]],
                                [mslot, i64, [call, "rt_acr_mag_slot", ['+', 127792, [shl, b, 4]]]],
                                [wcap, i64, ['if', ['>', b, 3], 1, [shr, 8, b]]]
                            ],
                            [
                                'if',
                                ['!=', mslot, 0],
                                [
                                    'let',
                                    [[cnt, i64, [load, i64, ['i64->ptr', mslot], 8]]],
                                    [
                                        'if',
                                        ['<', cnt, wcap],
                                        [
                                            progn,
                                            ['if', ['>', zlen, 0], [memset, ['i64->ptr', p], [trunc, i8, 0], zlen]],
                                            [store, i64, ['i64->ptr', p], 0, [load, i64, ['i64->ptr', mslot], 0]],
                                            [store, i64, ['i64->ptr', mslot], 0, p],
                                            [store, i64, ['i64->ptr', mslot], 8, ['+', cnt, 1]],
                                            [ret]
                                        ]
                                    ]
                                ]
                            ],
                            ['if', ['>', zlen, 0], ['call-void', "rt_acr_old_zero", p, sz, zlen]],
                            [
                                'let*',
                                [
                                    [lk, i64, ['sym-addr', "acr_old_pool_lock"]],
                                    [fp, i64, ['+', ['sym-addr', "acr_old_pool_free"], [shl, b, 3]]],
                                    [cp, i64, ['+', ['sym-addr', "acr_old_pool_cnt"], [shl, b, 3]]]
                                ],
                                ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                [store, i64, ['i64->ptr', p], 0, [load, i64, ['i64->ptr', fp], 0]],
                                [store, i64, ['i64->ptr', fp], 0, p],
                                [store, i64, ['i64->ptr', cp], 0, ['+', [load, i64, ['i64->ptr', cp], 0], 1]],
                                ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                            ],
                            [
                                'if',
                                [
                                    'u>',
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_bytes"]], 0],
                                    [call, "rt_acr_old_warm_cap"]
                                ],
                                ['call-void', "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                            ],
                            [ret]
                        ]
                    ]
                ]
            ],
            ['sys-void', munmap, p, sz],
            [ret]
        ]
    ].

%% Return Alien-S v2 routines for env config parsing, the refcounted descriptor pool,
%% 65536-bucket actor hash table, runqueue helpers, and lazy main actor setup.
xa_acr_rt_core_routines() ->
    (xa_acr_rt_core_env_and_tc_cleanup() ++ xa_acr_rt_core_slab_alloc() ++ xa_acr_rt_core_slab_release() ++ xa_acr_rt_core_slab_idle() ++ xa_acr_rt_core_tc_pool_get() ++ xa_acr_rt_core_tc_pool_state() ++ xa_acr_rt_core_cap_pool() ++ xa_acr_rt_core_cap_copy() ++ xa_acr_rt_core_old_pool_sizing() ++ xa_acr_rt_core_old_pool() ++ xa_acr_rt_old_pool_maint() ++ xa_acr_rt_old_pool_drain() ++ xa_acr_rt_core_compact_blocks() ++ xa_acr_rt_core_msg_mag() ++ xa_acr_rt_core_msg_pool() ++ xa_acr_rt_core_msg_pool_maint() ++ xa_acr_rt_core_sparse_snapshot() ++ xa_acr_rt_core_stack_image() ++ xa_acr_rt_core_stack_attach() ++ xa_acr_rt_core_spawn_args() ++ xa_acr_rt_core_descriptors() ++ xa_acr_rt_core_actor_table() ++ xa_acr_rt_core_actor_table_unlink() ++ xa_acr_rt_core_timer_heap() ++ xa_acr_rt_core_runqueue_pop() ++ xa_acr_rt_core_peer_wake() ++ xa_acr_rt_core_steal() ++ xa_acr_rt_core_io_wake() ++ xa_acr_rt_core_io_wake_batch() ++ xa_acr_rt_core_main_actor()).

