% [Alien pure view (erlang) | 29 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_pal_lib_routines/0, xa_air_rt_pal_fs_routines/0]).

%% Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup.
% local
xa_air_rt_pal_lib_lifecycle_state() ->
    [
        [routine, "rt_lib_abi_version", nil, '->', [i64], [attrs, noguard, 'no-tc'], [ret, 1]],
        [
            routine,
            "rt_lib_lock_acquire",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[lp, ptr, ['i64->ptr', ['sym-addr', "rt_lib_lifecycle_lock"]]]],
                        [
                            while,
                            ['==', 1, 1],
                            ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                            ['spin-hint']
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_lock_release",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [portable, ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_lifecycle_lock"]], 0, 0]]
            ]
        ],
        [
            routine,
            "rt_lib_set_init_err",
            [[src_i, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[dst, i64, ['sym-addr', "rt_lib_init_errbuf"]], [i, i64, 0]],
                        [
                            'if',
                            ['!=', src_i, 0],
                            [
                                while,
                                ['<', i, 255],
                                [
                                    'let',
                                    [[b, i8, [load, i8, ['i64->ptr', ['+', src_i, i]], 0]]],
                                    ['if', ['==', [zext, i64, b], 0], [break]],
                                    [store, i8, ['i64->ptr', ['+', dst, i]], 0, b],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ],
                        [store, i8, ['i64->ptr', ['+', dst, i]], 0, [trunc, i8, 0]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_free_perm_slabs",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[cur, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]], 0]]],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [sz, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                ['call-void', "rt_pal_munmap_raw", cur, sz],
                                ['set!', cur, nxt]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_chunk_head"]], 0, 0],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_ptr"]], 0, 0],
                        [store, i64, ['i64->ptr', ['sym-addr', "rt_perm_end"]], 0, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_free_scratch",
            [[sc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['==', sc, 0], [ret]],
            [
                'let',
                [
                    [ns, i64, [load, i64, ['i64->ptr', sc], 0]],
                    [nsz, i64, [load, i64, ['i64->ptr', sc], 16]],
                    [os, i64, [load, i64, ['i64->ptr', sc], 24]],
                    [oe, i64, [load, i64, ['i64->ptr', sc], 32]],
                    [rb, i64, [load, i64, ['i64->ptr', sc], 48]],
                    [rcap, i64, [load, i64, ['i64->ptr', sc], 56]],
                    [nc, i64, [load, i64, ['i64->ptr', ['+', sc, 2152]], 0]]
                ],
                ['if', ['and', ['!=', ns, 0], ['>', nsz, 0]], ['call-void', "rt_pal_munmap_raw", ns, nsz]],
                [
                    'if',
                    ['and', ['!=', os, 0], ['u>', oe, os]],
                    ['call-void', "rt_pal_munmap_raw", os, ['-', oe, os]]
                ],
                [
                    'if',
                    ['and', ['!=', rb, 0], ['>', rcap, 0]],
                    ['call-void', "rt_pal_munmap_raw", rb, [shl, rcap, 3]]
                ],
                ['call-void', "rt_w2p_poa_drop", ['+', sc, 2672]],
                ['if', ['u>', nc, 64], ['set!', nc, 64]],
                [
                    'let',
                    [[ci, i64, 0]],
                    [
                        while,
                        ['<', ci, nc],
                        [
                            'let*',
                            [[slot, i64, ['+', ['+', sc, 2160], [shl, ci, 3]]], [ch, i64, [load, i64, ['i64->ptr', slot], 0]]],
                            [
                                'if',
                                ['!=', ch, 0],
                                [progn, [store, i64, ['i64->ptr', slot], 0, 0], ['call-void', "rt_pal_munmap_raw", ch, 16384]]
                            ]
                        ],
                        ['set!', ci, ['+', ci, 1]]
                    ]
                ],
                [store, i64, ['i64->ptr', sc], 0, 0],
                [store, i64, ['i64->ptr', sc], 8, 0],
                [store, i64, ['i64->ptr', sc], 24, 0],
                [store, i64, ['i64->ptr', sc], 32, 0],
                [store, i64, ['i64->ptr', sc], 48, 0],
                [store, i64, ['i64->ptr', sc], 56, 0],
                [store, i64, ['i64->ptr', ['+', sc, 2136]], 0, 0],
                [store, i64, ['i64->ptr', ['+', sc, 2144]], 0, 0],
                [store, i64, ['i64->ptr', ['+', sc, 2152]], 0, 0]
            ]
        ]
    ].

%% Release orphan messages and detach actors during lifecycle transitions.
% local
xa_air_rt_pal_lib_messages_and_actors() ->
    [
        [
            routine,
            "rt_lib_release_msgs",
            [[head, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[cur, i64, head], [oh, ptr, ['i64->ptr', ['sym-addr', "rt_lib_orphan_msgs"]]]],
                        [
                            while,
                            ['and', ['!=', cur, 0], ['!=', cur, 1]],
                            [
                                'let',
                                [
                                    [nxt, i64, [load, i64, ['i64->ptr', cur], 0]],
                                    [fl, i64, [load, i64, ['i64->ptr', cur], 16]],
                                    [ab, i64, [load, i64, ['i64->ptr', cur], 8]]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', fl, 3746994889972252672], 0],
                                    [
                                        'let',
                                        [[done, i64, 0]],
                                        [
                                            while,
                                            ['==', done, 0],
                                            [
                                                'let',
                                                [[old, i64, ['load-acq', i64, oh, 0]]],
                                                [store, i64, ['i64->ptr', cur], 0, old],
                                                ['let-mv', [[o2, i64], [ok, b1]], [cas, i64, oh, 0, old, cur], ['if', ok, ['set!', done, 1]]]
                                            ]
                                        ]
                                    ],
                                    ['if', ['>', ab, 0], ['call-void', "rt_pal_munmap_raw", cur, ab]]
                                ],
                                ['set!', cur, nxt]
                            ]
                        ]
                    ],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_drain_orphans",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[oh, ptr, ['i64->ptr', ['sym-addr', "rt_lib_orphan_msgs"]]]],
                        ['if', ['==', ['load-acq', i64, oh, 0], 0], [ret]],
                        [
                            'let',
                            [[cur, i64, [xchg, i64, oh, 0, 0]]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                    ['call-void', "rt_w2p_msg_free", cur],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_free_orphans_raw",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [
                            [cur, i64, [xchg, i64, ['i64->ptr', ['sym-addr', "rt_lib_orphan_msgs"]], 0, 0]],
                            [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]]
                        ],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [ab, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                ['if', ['>=', ab, nsz], ['call-void', "rt_pal_munmap_raw", cur, ab]],
                                ['set!', cur, nxt]
                            ]
                        ]
                    ],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_actor_detach",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    ['if', ['==', act, 0], [ret]],
                    [
                        'let*',
                        [
                            [ap, ptr, ['i64->ptr', act]],
                            [lid, i64, ['and', [load, i64, ap, 0], 4294967295]],
                            [alp, ptr, ['i64->ptr', ['sym-addr', "rt_actor_lock"]]],
                            [slot, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_actor_buckets"], [shl, ['and', lid, 1023], 3]]]],
                            [mlp, ptr, ['i64->ptr', ['+', act, 48]]]
                        ],
                        [while, ['!=', [xchg, i64, alp, 0, 1], 0], ['spin-hint']],
                        [
                            'let',
                            [[cur, i64, [load, i64, slot, 0]], [prev, i64, 0]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [[nxt, i64, [load, i64, ['i64->ptr', cur], 8]]],
                                    [
                                        'if',
                                        ['==', cur, act],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['==', prev, 0],
                                                ['store-rel', i64, slot, 0, nxt],
                                                ['store-rel', i64, ['i64->ptr', prev], 8, nxt]
                                            ],
                                            [break]
                                        ]
                                    ],
                                    ['set!', prev, cur],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ],
                        ['store-rel', i64, alp, 0, 0],
                        [while, ['!=', [xchg, i64, mlp, 0, 1], 0], ['spin-hint']],
                        ['store-rel', i64, ap, 40, 0],
                        ['store-rel', i64, mlp, 0, 0],
                        [
                            'let',
                            [[stash, i64, [load, i64, ap, 24]]],
                            [store, i64, ap, 24, 0],
                            ['call-void', "rt_lib_release_msgs", stash]
                        ],
                        ['call-void', "rt_lib_release_msgs", [xchg, i64, ap, 16, 1]]
                    ],
                    [ret]
                ]
            ]
        ],
        [routine, "rt_lib_actor_detach_nopar", [[act, i64]], '->', nil, [attrs, noguard, 'no-tc'], [ret]]
    ].

%% Allocate, initialize, and destroy library thread contexts.
% local
xa_air_rt_pal_lib_thread_contexts() ->
    [
        [
            routine,
            "rt_lib_tc_free",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['==', tc, 0], [ret]],
            [
                'let',
                [
                    [eb_tab, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                    [eb_cap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', eb_tab, 0], ['>', eb_cap, 0]],
                    [
                        'let',
                        [[ei, i64, 0]],
                        [
                            while,
                            ['<', ei, eb_cap],
                            [
                                'let',
                                [[est, i64, ['and', [load, i64, ['i64->ptr', ['+', eb_tab, [shl, ei, 6]]], 0], 255]]],
                                [
                                    'if',
                                    ['or', ['==', est, 1], ['==', est, 3]],
                                    ['let', [['_rc', i64, [call, "rt_lib_eb_revoke_slot", tc, ei, 1, 1]]], [progn]]
                                ]
                            ],
                            ['set!', ei, ['+', ei, 1]]
                        ],
                        ['let', [['_mu', i64, [call, "rt_pal_munmap_raw", eb_tab, [shl, eb_cap, 6]]]], [progn]]
                    ]
                ],
                [
                    'if',
                    ['or', ['!=', eb_tab, 0], ['!=', [load, i64, ['i64->ptr', ['+', tc, 73728]], 0], 0]],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 73728]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 73736]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 73744]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 73752]], 0, 0]
                    ]
                ]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 73696]], 0], 0],
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 73704]], 0], 0]
                ],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['+', tc, 73696]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 73704]], 0, 0],
                    [
                        'let',
                        [[hi, i64, 0]],
                        [
                            while,
                            ['<', hi, 62],
                            [
                                'let',
                                [[sb, i64, ['+', ['+', tc, 72704], [shl, hi, 4]]]],
                                [store, i64, ['i64->ptr', sb], 0, 7],
                                [store, i64, ['i64->ptr', sb], 8, 0]
                            ],
                            ['set!', hi, ['+', hi, 1]]
                        ]
                    ]
                ]
            ],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70048]], 0], 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['+', tc, 70048]], 0, 0],
                    ['call-void', "rt_lib_err_active_add", -1]
                ]
            ],
            [
                'let',
                [[act, i64, [load, i64, ['i64->ptr', ['+', tc, 264]], 0]]],
                [
                    'if',
                    ['and', ['!=', act, 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 40], 0]],
                    ['call-void', "rt_lib_actor_detach", act]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 264]], 0, 0]
            ],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', ['+', tc, 70064]], 0]]],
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
                            ['if', ['u>=', sz, 4096], ['call-void', "rt_pal_munmap_raw", cur, sz]]
                        ],
                        ['set!', cur, nxt]
                    ]
                ]
            ],
            ['call-void', "rt_w2p_sbin_release_all_tc", tc, 1],
            ['call-void', "rt_w1s_fut_weak_release_all", tc, 1],
            ['call-void', "rt_lib_free_scratch", [load, i64, ['i64->ptr', ['+', tc, 69640]], 0]],
            [
                'let',
                [
                    [rb, i64, [load, i64, ['i64->ptr', ['+', tc, 120]], 0]],
                    [rcap, i64, [load, i64, ['i64->ptr', ['+', tc, 136]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', rb, 0], ['>', rcap, 0]],
                    ['call-void', "rt_pal_munmap_raw", rb, [shl, rcap, 3]]
                ]
            ],
            [
                'let',
                [
                    [os, i64, [load, i64, ['i64->ptr', ['+', tc, 40]], 0]],
                    [oe, i64, [load, i64, ['i64->ptr', ['+', tc, 48]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', os, 0], ['u>', oe, os]],
                    ['call-void', "rt_pal_munmap_raw", os, ['-', oe, os]]
                ]
            ],
            [
                'let',
                [
                    [as, i64, [load, i64, ['i64->ptr', ['+', tc, 64]], 0]],
                    [ae, i64, [load, i64, ['i64->ptr', ['+', tc, 72]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', as, 0], ['u>', ae, as]],
                    ['call-void', "rt_pal_munmap_raw", as, ['-', ae, as]]
                ]
            ],
            [
                'let',
                [
                    [ns, i64, [load, i64, ['i64->ptr', ['+', tc, 16]], 0]],
                    [ne, i64, [load, i64, ['i64->ptr', ['+', tc, 24]], 0]]
                ],
                [
                    'if',
                    ['and', ['!=', ns, 0], ['u>', ne, ns]],
                    ['call-void', "rt_pal_munmap_raw", ns, ['-', ne, ns]]
                ]
            ],
            ['call-void', "rt_pal_munmap_raw", tc, 131072]
        ],
        [
            routine,
            "rt_lib_tc_destroy",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    ['if', ['==', tc, 0], [ret]],
                    ['call-void', "rt_lib_tc_free", tc],
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'let*',
                        [[cp, ptr, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]]], [c, i64, [load, i64, cp, 0]]],
                        ['if', ['>', c, 0], [store, i64, cp, 0, ['-', c, 1]]]
                    ],
                    ['call-void', "rt_lib_lock_release"]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_alloc_tc_raw",
            [[non_main, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[slim, i64, [call, "rt_pal_stack_limit_raw"]]],
                ['if', ['==', slim, -1], [ret, 0]],
                [
                    'let',
                    [[tc, i64, [call, "rt_pal_mmap_anon_raw", 131072]]],
                    ['if', ['or', ['<=', tc, 0], ['u>', tc, -4096]], [ret, 0]],
                    [
                        'let',
                        [[nur, i64, [call, "rt_pal_mmap_anon_raw", 4194304]]],
                        [
                            'if',
                            ['or', ['<=', nur, 0], ['u>', nur, -4096]],
                            [progn, ['call-void', "rt_pal_munmap_raw", tc, 131072], [ret, 0]]
                        ],
                        [store, i64, ['i64->ptr', tc], 0, tc],
                        [store, i64, ['i64->ptr', ['+', tc, 16]], 0, nur],
                        [store, i64, ['i64->ptr', ['+', tc, 24]], 0, ['+', nur, 4194304]],
                        [store, i64, ['i64->ptr', ['+', tc, 32]], 0, 4194304],
                        [store, i64, ['i64->ptr', ['+', tc, 80]], 0, 4194304],
                        [store, i64, ['i64->ptr', ['+', tc, 272]], 0, non_main],
                        [store, i64, ['i64->ptr', ['+', tc, 320]], 0, 3],
                        [store, i64, ['i64->ptr', ['+', tc, 504]], 0, slim],
                        [store, i64, ['i64->ptr', ['+', tc, 70016]], 0, nur],
                        [store, i64, ['i64->ptr', ['+', tc, 70024]], 0, ['+', nur, 4194304]],
                        [ret, tc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_init_main_tc",
            [[argc, i64], [argv, i64], [nursery_bytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[nur, i64, [call, "rt_pal_mmap_anon_raw", nursery_bytes]]],
                ['if', ['or', ['<=', nur, 0], ['u>', nur, -4096]], ['call-void', "rt_pal_exit", 1]],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_semi_size"]], 0, nursery_bytes],
                [
                    'let',
                    [['end', i64, ['+', nur, nursery_bytes]]],
                    ['tc-store', 'nursery-start', nur],
                    ['tc-store', 'nursery-end', 'end'],
                    ['tc-store', 'nursery-size', nursery_bytes],
                    ['tc-store', 'semi-size', nursery_bytes],
                    ['tc-store', 'ffi-saved-hp', nur],
                    ['tc-store', 'ffi-saved-hl', 'end'],
                    ['hp-set', nur],
                    ['hl-set', 'end']
                ],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_cli_argc"]], 0, argc],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_cli_argv"]], 0, argv],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0, -7046029254386353131],
                [
                    'let',
                    [[tab, i64, [call, "rt_pal_mmap_anon_raw", 135168]]],
                    ['if', ['or', ['<=', tab, 0], ['u>', tab, -4096]], ['call-void', "rt_pal_exit", 1]],
                    [store, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0, tab]
                ],
                [
                    store,
                    i64,
                    ['i64->ptr', ['sym-addr', "rt_val_empty_str"]],
                    0,
                    ['+', ['sym-addr', "rt_str_empty"], 2]
                ],
                [
                    'let',
                    [[tv, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_sym_t"]], 2], 16], 1]]],
                    [store, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0, tv]
                ],
                ['tc-store', 'ffi-saved-hp', ['hp-get']],
                ['tc-store', 'ffi-saved-hl', ['hl-get']],
                ['tc-store', 'ffi-tramp-prev', 1]
            ]
        ]
    ].

%% Initialize shared globals and roll back partial library initialization.
% local
xa_air_rt_pal_lib_init_and_rollback() ->
    [
        [
            routine,
            "rt_lib_init_globals_on_tc",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', ['sym-addr', "rt_hash_seed"]], 0, -7046029254386353131],
            [
                'let',
                [[tab, i64, [call, "rt_pal_mmap_anon_raw", 135168]]],
                ['if', ['or', ['<=', tab, 0], ['u>', tab, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0, tab]
            ],
            [
                store,
                i64,
                ['i64->ptr', ['sym-addr', "rt_val_empty_str"]],
                0,
                ['+', ['sym-addr', "rt_str_empty"], 2]
            ],
            [
                'let',
                [[tv, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_sym_t"]], 2], 16], 1]]],
                [store, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0, tv]
            ],
            ['call-void', "xa_init_program"],
            ['call-void', "rt_freeze_const_globals"]
        ],
        [
            routine,
            "rt_lib_release_globals",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    portable,
                    [
                        'let',
                        [[sb, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0]]],
                        [
                            'if',
                            ['!=', sb, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ['sym-addr', "rt_sym_buckets"]], 0, 0],
                                ['call-void', "rt_pal_munmap_raw", sb, 135168]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['sym-addr', "rt_ffi_state_root"]], 0, 7],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 0],
                    ['call-void', "rt_lib_free_orphans_raw"],
                    ['call-void', "rt_lib_free_perm_slabs"],
                    [
                        'let',
                        [['_dr', i64, [call, "rt_w1s_slab_pool_op", 2, 0, 0]]],
                        ['call-void', "rt_pal_futex_table_destroy"]
                    ],
                    [ret]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_init_rollback",
            [[itc, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, -1]],
                ['acr-lib', [tailcall, "rt_acr_lib_init_rollback", itc]],
                [
                    portable,
                    [
                        'let',
                        [[src, i64, [call, "rt_lib_stop_threads"]]],
                        ['if', ['!=', itc, 0], ['call-void', "rt_lib_tc_free", itc]],
                        ['if', ['!=', src, 0], [ret, -3]],
                        ['call-void', "rt_lib_release_globals"],
                        [ret, -1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_do_init",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, -1]],
                [
                    portable,
                    ['call-void', "rt_pal_init_fsgsbase"],
                    [
                        'let',
                        [[frc, i64, [call, "rt_pal_futex_table_init"]]],
                        [
                            'if',
                            ['!=', frc, 0],
                            [
                                progn,
                                [
                                    'call-void',
                                    "rt_lib_set_init_err",
                                    ['+', ['-', ['val->i64', [data, "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [ret, -1]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[itc, i64, [call, "rt_lib_alloc_tc_raw", 1]]],
                        [
                            'if',
                            ['==', itc, 0],
                            [
                                progn,
                                ['call-void', "rt_pal_futex_table_destroy"],
                                [
                                    'call-void',
                                    "rt_lib_set_init_err",
                                    ['+', ['-', ['val->i64', [data, "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [ret, -4]
                            ]
                        ],
                        [
                            'let',
                            [[irc, i64, [call, "rt_lib_run_init_on_tc", itc]]],
                            [
                                'if',
                                ['!=', irc, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['!=', [zext, i64, [load, i8, ['i64->ptr', ['+', itc, 65536]], 0]], 0],
                                        ['call-void', "rt_lib_set_init_err", ['+', itc, 65536]],
                                        [
                                            'call-void',
                                            "rt_lib_set_init_err",
                                            ['+', ['-', ['val->i64', [data, "rt_d_lib_init_fail"]], 2], 16]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [[rb, i64, [call, "rt_lib_init_rollback", itc]], [eb, i64, ['sym-addr', "rt_lib_init_errbuf"]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', rb, -1],
                                                ['==', [load, i64, ['i64->ptr', eb], 0], 8534075464491299923],
                                                ['==', [zext, i64, [load, i32, ['i64->ptr', eb], 8]], 1818653285]
                                            ],
                                            [ret, -4]
                                        ],
                                        [ret, rb]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_lib_tc_free", itc]
                    ],
                    [
                        'let',
                        [
                            [
                                krc,
                                i64,
                                [
                                    sext,
                                    i64,
                                    [
                                        trunc,
                                        i32,
                                        [
                                            'call-ext-raw',
                                            "pthread_key_create",
                                            0,
                                            ['sym-addr', "rt_lib_tc_key"],
                                            ['sym-addr', "rt_lib_tc_destroy"]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', krc, 0],
                            [
                                progn,
                                [
                                    'call-void',
                                    "rt_lib_set_init_err",
                                    ['+', ['-', ['val->i64', [data, "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [ret, [call, "rt_lib_init_rollback", 0]]
                            ]
                        ]
                    ],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Serialize initialization and attach caller threads to the library runtime.
% local
xa_air_rt_pal_lib_init_and_attach() ->
    [
        [
            routine,
            "rt_lib_ensure_init",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, -1]],
                [
                    portable,
                    [
                        'let',
                        [[spins, i64, 0]],
                        [
                            while,
                            ['==', 1, 1],
                            ['call-void', "rt_lib_lock_acquire"],
                            [
                                'let',
                                [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                                ['if', ['==', st, 1], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]],
                                [
                                    'if',
                                    ['==', st, 0],
                                    [
                                        progn,
                                        [
                                            store,
                                            i64,
                                            ['i64->ptr', ['sym-addr', "rt_lib_init_owner"]],
                                            0,
                                            ['call-ext-raw', "pthread_self", 0]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 2],
                                        ['call-void', "rt_lib_lock_release"],
                                        [
                                            'let',
                                            [[rc, i64, [call, "rt_lib_do_init"]]],
                                            ['call-void', "rt_lib_lock_acquire"],
                                            [store, i64, ['i64->ptr', ['sym-addr', "rt_lib_init_owner"]], 0, 0],
                                            [
                                                'if',
                                                ['==', rc, 0],
                                                [
                                                    progn,
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 1],
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0, 1],
                                                    [store, i8, ['i64->ptr', ['sym-addr', "rt_lib_init_errbuf"]], 0, [trunc, i8, 0]],
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 1]
                                                ],
                                                [
                                                    'store-rel',
                                                    i64,
                                                    ['i64->ptr', ['sym-addr', "rt_lib_init_state"]],
                                                    0,
                                                    ['if', ['==', rc, -4], 0, rc]
                                                ]
                                            ],
                                            ['call-void', "rt_lib_lock_release"],
                                            [ret, ['if', ['==', rc, 0], 0, -1]]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', st, 2],
                                    [
                                        progn,
                                        [
                                            'if',
                                            [
                                                '==',
                                                [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_init_owner"]], 0],
                                                ['call-ext-raw', "pthread_self", 0]
                                            ],
                                            [
                                                progn,
                                                [
                                                    'call-void',
                                                    "rt_lib_set_init_err",
                                                    ['+', ['-', ['val->i64', [data, "rt_d_lib_init_reent"]], 2], 16]
                                                ],
                                                ['call-void', "rt_lib_lock_release"],
                                                [ret, -1]
                                            ]
                                        ],
                                        ['call-void', "rt_lib_lock_release"],
                                        ['if', ['<', spins, 64], ['spin-hint'], ['call-void', "rt_pal_sched_yield_raw"]],
                                        ['set!', spins, ['+', spins, 1]],
                                        [continue]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['==', st, -2], ['==', st, 3]],
                                    [
                                        'call-void',
                                        "rt_lib_set_init_err",
                                        ['+', ['-', ['val->i64', [data, "rt_d_lib_shutdown_msg"]], 2], 16]
                                    ]
                                ],
                                ['call-void', "rt_lib_lock_release"],
                                [ret, -1]
                            ]
                        ],
                        [ret, -1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_init",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [tailcall, "rt_lib_ensure_init"]
        ],
        [
            routine,
            "rt_lib_attach_tc_slow",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    ['if', ['!=', [call, "rt_lib_ensure_init"], 0], [ret, 0]],
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                        [
                            progn,
                            [
                                'call-void',
                                "rt_lib_set_init_err",
                                ['+', ['-', ['val->i64', [data, "rt_d_lib_stopping_msg"]], 2], 16]
                            ],
                            ['call-void', "rt_lib_lock_release"],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                            [tc0, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                        ],
                        ['if', ['!=', tc0, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, tc0]]],
                        [
                            'let',
                            [[tc, i64, [call, "rt_lib_alloc_tc_raw", 1]]],
                            [
                                'if',
                                ['==', tc, 0],
                                [
                                    progn,
                                    [
                                        'call-void',
                                        "rt_lib_set_init_err",
                                        ['+', ['-', ['val->i64', [data, "rt_d_lib_attach_fail"]], 2], 16]
                                    ],
                                    ['call-void', "rt_lib_lock_release"],
                                    [ret, 0]
                                ]
                            ],
                            [
                                'let',
                                [[src, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_setspecific", 0, key, tc]]]]],
                                [
                                    'if',
                                    ['!=', src, 0],
                                    [
                                        progn,
                                        ['call-void', "rt_lib_tc_free", tc],
                                        [
                                            'call-void',
                                            "rt_lib_set_init_err",
                                            ['+', ['-', ['val->i64', [data, "rt_d_lib_attach_fail"]], 2], 16]
                                        ],
                                        ['call-void', "rt_lib_lock_release"],
                                        [ret, 0]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[cp, ptr, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]]]],
                                [store, i64, cp, 0, ['+', [load, i64, cp, 0], 1]]
                            ],
                            ['call-void', "rt_lib_lock_release"],
                            [ret, tc]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_attach_tc",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                        [
                            'let*',
                            [
                                [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                                [tc, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                            ],
                            ['if', ['!=', tc, 0], [ret, tc]]
                        ]
                    ],
                    [tailcall, "rt_lib_attach_tc_slow"]
                ]
            ]
        ]
    ].

%% Detach thread contexts and maintain thread stop bookkeeping.
% local
xa_air_rt_pal_lib_detach_and_stop_check() ->
    [
        [
            routine,
            "rt_lib_thread_detach",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                        [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]
                    ],
                    [
                        'let*',
                        [
                            [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                            [tc, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                        ],
                        ['if', ['==', tc, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 73696]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 73704]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 73752]], 0], 0]
                            ],
                            [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                        ],
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pthread_setspecific", 0, key, 0]]]]],
                            ['if', ['!=', rc, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]]
                        ],
                        ['call-void', "rt_lib_lock_release"],
                        ['call-void', "rt_lib_tc_free", tc],
                        ['call-void', "rt_lib_lock_acquire"],
                        [
                            'let*',
                            [[cp, ptr, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]]], [c, i64, [load, i64, cp, 0]]],
                            ['if', ['>', c, 0], [store, i64, cp, 0, ['-', c, 1]]]
                        ],
                        ['call-void', "rt_lib_lock_release"],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_sched_yield_raw",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [impl, [apple, ['call-ext-raw-void', "sched_yield", 0]], [portable, ['sys-void', sched_yield]]]
        ],
        [
            routine,
            "rt_lib_thr_key_set",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [store, i64, ['i64->ptr', ['+', tc, 70072]], 0, 1],
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                        [
                            'call-ext-raw-void',
                            "pthread_setspecific",
                            0,
                            [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0],
                            tc
                        ]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_lib_thr_key_clear",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'let',
                        [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                        [
                            'if',
                            ['or', ['==', st, 1], ['==', st, 3]],
                            [
                                'let',
                                [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                                [
                                    'if',
                                    ['==', ['call-ext-raw', "pthread_getspecific", 0, key], tc],
                                    ['call-ext-raw-void', "pthread_setspecific", 0, key, 0]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_lib_stop_check",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0],
                        ['call-void', "rt_fatal_str", [data, "rt_d_lib_stopping_msg"]]
                    ],
                    [ret]
                ],
                [
                    apple,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0],
                        ['call-void', "rt_fatal_str", [data, "rt_d_lib_stopping_msg"]]
                    ],
                    [ret]
                ],
                [
                    android,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0], 0],
                        ['call-void', "rt_fatal_str", [data, "rt_d_lib_stopping_msg"]]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Wake actors and evict pending handshakes during shutdown.
% local
xa_air_rt_pal_lib_wake_and_evict() ->
    [
        [
            routine,
            "rt_lib_wake_actors",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'let',
                        [
                            [alp, i64, ['sym-addr', "rt_actor_lock"]],
                            [bkts, i64, ['sym-addr', "rt_actor_buckets"]],
                            [b, i64, 0]
                        ],
                        [while, ['!=', [xchg, i64, ['i64->ptr', alp], 0, 1], 0], ['spin-hint']],
                        [
                            while,
                            ['<', b, 1024],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, ['i64->ptr', ['+', bkts, [shl, b, 3]]], 0]]],
                                [
                                    while,
                                    ['!=', cur, 0],
                                    [xadd, i64, ['i64->ptr', cur], 32, 2],
                                    ['sys-void', futex, ['+', cur, 32], 129, 2147483647, 0, 0, 0],
                                    ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 8]]
                                ]
                            ],
                            ['set!', b, ['+', b, 1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', alp], 0, 0]
                    ],
                    [ret]
                ],
                [
                    android,
                    [
                        'let',
                        [
                            [alp, i64, ['sym-addr', "rt_actor_lock"]],
                            [bkts, i64, ['sym-addr', "rt_actor_buckets"]],
                            [b, i64, 0]
                        ],
                        [while, ['!=', [xchg, i64, ['i64->ptr', alp], 0, 1], 0], ['spin-hint']],
                        [
                            while,
                            ['<', b, 1024],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, ['i64->ptr', ['+', bkts, [shl, b, 3]]], 0]]],
                                [
                                    while,
                                    ['!=', cur, 0],
                                    [xadd, i64, ['i64->ptr', cur], 32, 2],
                                    ['sys-void', futex, ['+', cur, 32], 129, 2147483647, 0, 0, 0],
                                    ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 8]]
                                ]
                            ],
                            ['set!', b, ['+', b, 1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', alp], 0, 0]
                    ],
                    [ret]
                ],
                [
                    apple,
                    [
                        'let',
                        [
                            [alp, i64, ['sym-addr', "rt_actor_lock"]],
                            [bkts, i64, ['sym-addr', "rt_actor_buckets"]],
                            [b, i64, 0]
                        ],
                        [while, ['!=', [xchg, i64, ['i64->ptr', alp], 0, 1], 0], ['spin-hint']],
                        [
                            while,
                            ['<', b, 1024],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, ['i64->ptr', ['+', bkts, [shl, b, 3]]], 0]]],
                                [
                                    while,
                                    ['!=', cur, 0],
                                    [xadd, i64, ['i64->ptr', cur], 32, 2],
                                    ['call-void', "rt_pal_futex_wake", ['+', cur, 32], 2147483647],
                                    ['set!', cur, ['load-acq', i64, ['i64->ptr', cur], 8]]
                                ]
                            ],
                            ['set!', b, ['+', b, 1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', alp], 0, 0]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_lib_evict_handshakes",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'let',
                        [[slots, i64, ['sym-addr', "rt_hs_slots"]], [e_bit, i64, [shl, 1, 40]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let*',
                                [[sp, i64, ['+', slots, [shl, i, 3]]], [cur, i64, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                                [
                                    'if',
                                    ['and', ['!=', cur, 0], ['u<', cur, e_bit]],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', sp], 0, cur, ['or', cur, e_bit]],
                                        [
                                            'if',
                                            ok,
                                            [
                                                progn,
                                                ['sys-void', shutdown, ['-', cur, 1], 2],
                                                ['store-rel', i64, ['i64->ptr', sp], 0, ['or', cur, [shl, 1, 41]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret]
                ],
                [
                    android,
                    [
                        'let',
                        [[slots, i64, ['sym-addr', "rt_hs_slots"]], [e_bit, i64, [shl, 1, 40]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let*',
                                [[sp, i64, ['+', slots, [shl, i, 3]]], [cur, i64, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                                [
                                    'if',
                                    ['and', ['!=', cur, 0], ['u<', cur, e_bit]],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', sp], 0, cur, ['or', cur, e_bit]],
                                        [
                                            'if',
                                            ok,
                                            [
                                                progn,
                                                ['sys-void', shutdown, ['-', cur, 1], 2],
                                                ['store-rel', i64, ['i64->ptr', sp], 0, ['or', cur, [shl, 1, 41]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret]
                ],
                [
                    apple,
                    [
                        'let',
                        [[slots, i64, ['sym-addr', "rt_hs_slots"]], [e_bit, i64, [shl, 1, 40]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, 32],
                            [
                                'let*',
                                [[sp, i64, ['+', slots, [shl, i, 3]]], [cur, i64, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                                [
                                    'if',
                                    ['and', ['!=', cur, 0], ['u<', cur, e_bit]],
                                    [
                                        'let-mv',
                                        [[old, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', sp], 0, cur, ['or', cur, e_bit]],
                                        [
                                            'if',
                                            ok,
                                            [
                                                progn,
                                                ['sys-void', shutdown, ['-', cur, 1], 2],
                                                ['store-rel', i64, ['i64->ptr', sp], 0, ['or', cur, [shl, 1, 41]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Reap actors and release message slab and transfer block storage.
% local
xa_air_rt_pal_lib_reap_and_free() ->
    [
        [
            routine,
            "rt_lib_reap_all",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'let',
                        [
                            [lk, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_lock"]]],
                            [hd, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_head"]]]
                        ],
                        [while, ['!=', [xchg, i64, lk, 0, 1], 0], ['spin-hint']],
                        [
                            'let',
                            [[cur, i64, [load, i64, hd, 0]]],
                            [store, i64, hd, 0, 0],
                            ['store-rel', i64, lk, 0, 0],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [
                                        [nxt, i64, [load, i64, ['i64->ptr', cur], 32]],
                                        [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                        [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                        [tc, i64, [load, i64, ['i64->ptr', cur], 16]],
                                        [h, i64, [load, i64, ['i64->ptr', cur], 24]]
                                    ],
                                    ['call-void', "rt_pal_thread_join", h],
                                    ['if', ['!=', tc, 0], ['call-void', "rt_lib_tc_free", tc]],
                                    ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['call-void', "rt_pal_munmap_raw", sb, ssz]],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ],
                [
                    apple,
                    [
                        'let',
                        [
                            [lk, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_lock"]]],
                            [hd, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_head"]]]
                        ],
                        [while, ['!=', [xchg, i64, lk, 0, 1], 0], ['spin-hint']],
                        [
                            'let',
                            [[cur, i64, [load, i64, hd, 0]]],
                            [store, i64, hd, 0, 0],
                            ['store-rel', i64, lk, 0, 0],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [
                                        [nxt, i64, [load, i64, ['i64->ptr', cur], 32]],
                                        [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                        [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                        [tc, i64, [load, i64, ['i64->ptr', cur], 16]],
                                        [h, i64, [load, i64, ['i64->ptr', cur], 24]]
                                    ],
                                    ['call-void', "rt_pal_thread_join", h],
                                    [
                                        'if',
                                        ['and', ['>=', h, 0], ['!=', tc, 0]],
                                        [
                                            while,
                                            ['==', ['load-acq', i64, ['i64->ptr', ['+', tc, 192]], 0], 0],
                                            ['call-void', "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    ['if', ['!=', tc, 0], ['call-void', "rt_lib_tc_free", tc]],
                                    ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['call-void', "rt_pal_munmap_raw", sb, ssz]],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ],
                [
                    android,
                    [
                        'let',
                        [
                            [lk, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_lock"]]],
                            [hd, ptr, ['i64->ptr', ['sym-addr', "rt_dead_thr_head"]]]
                        ],
                        [while, ['!=', [xchg, i64, lk, 0, 1], 0], ['spin-hint']],
                        [
                            'let',
                            [[cur, i64, [load, i64, hd, 0]]],
                            [store, i64, hd, 0, 0],
                            ['store-rel', i64, lk, 0, 0],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [
                                        [nxt, i64, [load, i64, ['i64->ptr', cur], 32]],
                                        [sb, i64, [load, i64, ['i64->ptr', cur], 0]],
                                        [ssz, i64, [load, i64, ['i64->ptr', cur], 8]],
                                        [tc, i64, [load, i64, ['i64->ptr', cur], 16]],
                                        [h, i64, [load, i64, ['i64->ptr', cur], 24]]
                                    ],
                                    ['call-void', "rt_pal_thread_join", h],
                                    [
                                        'if',
                                        ['and', ['>=', h, 0], ['!=', tc, 0]],
                                        [
                                            while,
                                            ['==', ['load-acq', i64, ['i64->ptr', ['+', tc, 192]], 0], 0],
                                            ['call-void', "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    ['if', ['!=', tc, 0], ['call-void', "rt_lib_tc_free", tc]],
                                    ['if', ['and', ['!=', sb, 0], ['>', ssz, 0]], ['call-void', "rt_pal_munmap_raw", sb, ssz]],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ]
                    ],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_lib_free_msg_slabs",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [
                    [hd, i64, ['sym-addr', "rt_msg_slab_head"]],
                    [nsz, i64, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                    [cur, i64, 0]
                ],
                ['set!', cur, [load, i64, ['i64->ptr', hd], 0]],
                [store, i64, ['i64->ptr', hd], 0, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_msg_slab_cnt"]], 0, 0],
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
            "rt_lib_free_xf_blks",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[cls, i64, 0]],
                [
                    while,
                    ['<', cls, 5],
                    [
                        'let*',
                        [
                            [hd, i64, ['+', ['sym-addr', "rt_xf_blk_head"], [shl, cls, 3]]],
                            [bytes, i64, [shl, 65536, [shl, cls, 1]]],
                            [cur, i64, [load, i64, ['i64->ptr', hd], 0]]
                        ],
                        [store, i64, ['i64->ptr', hd], 0, 0],
                        [store, i64, ['i64->ptr', ['+', ['sym-addr', "rt_xf_blk_cnt"], [shl, cls, 3]]], 0, 0],
                        [
                            while,
                            ['!=', cur, 0],
                            [
                                'let',
                                [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                ['call-void', "rt_pal_munmap_raw", cur, bytes],
                                ['set!', cur, nxt]
                            ]
                        ]
                    ],
                    ['set!', cls, ['+', cls, 1]]
                ],
                [ret]
            ]
        ]
    ].

%% Stop and drain library pool workers before teardown.
% local
xa_air_rt_pal_lib_stop_pool() ->
    [
        [
            routine,
            "rt_lib_stop_pool",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret]],
                [
                    linux,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0],
                        [
                            'let',
                            [
                                [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                [tab, i64, ['sym-addr', "rt_lib_pool_thr"]],
                                [i, i64, 0]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 1],
                            [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                            ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 129, 2147483647, 0, 0, 0],
                            ['if', ['>', nw, 8], ['set!', nw, 8]],
                            [
                                while,
                                ['<', i, nw],
                                [
                                    'let*',
                                    [
                                        [ep, i64, ['+', tab, [shl, i, 4]]],
                                        [h, i64, [load, i64, ['i64->ptr', ep], 0]],
                                        [tc, i64, [load, i64, ['i64->ptr', ep], 8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', h, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_pal_thread_join", h],
                                            ['call-void', "rt_lib_tc_free", tc],
                                            ['call-void', "rt_pal_munmap_raw", ['-', tc, 2097152], 2097152]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', ep], 0, 0],
                                    [store, i64, ['i64->ptr', ep], 8, 0]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        'let',
                        [[sc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                        ['call-void', "rt_lib_free_scratch", sc],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    ['call-void', "rt_lib_free_msg_slabs"],
                    ['call-void', "rt_lib_free_xf_blks"],
                    [ret]
                ],
                [
                    apple,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0],
                        [
                            'let',
                            [
                                [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                [tab, i64, ['sym-addr', "rt_lib_pool_thr"]],
                                [i, i64, 0]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 1],
                            [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                            ['call-void', "rt_pal_futex_wake", ['sym-addr', "rt_pool_wake_seq"], 2147483647],
                            ['if', ['>', nw, 8], ['set!', nw, 8]],
                            [
                                while,
                                ['<', i, nw],
                                [
                                    'let*',
                                    [
                                        [ep, i64, ['+', tab, [shl, i, 4]]],
                                        [h, i64, [load, i64, ['i64->ptr', ep], 0]],
                                        [tc, i64, [load, i64, ['i64->ptr', ep], 8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', h, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_pal_thread_join", h],
                                            ['call-void', "rt_lib_tc_free", tc],
                                            ['call-void', "rt_pal_munmap_raw", ['-', tc, 2097152], 2097152]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', ep], 0, 0],
                                    [store, i64, ['i64->ptr', ep], 8, 0]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        'let',
                        [[sc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                        ['call-void', "rt_lib_free_scratch", sc],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    ['call-void', "rt_lib_free_msg_slabs"],
                    ['call-void', "rt_lib_free_xf_blks"],
                    [ret]
                ],
                [
                    android,
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0],
                        [
                            'let',
                            [
                                [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                [tab, i64, ['sym-addr', "rt_lib_pool_thr"]],
                                [i, i64, 0]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 1],
                            [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                            ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 129, 2147483647, 0, 0, 0],
                            ['if', ['>', nw, 8], ['set!', nw, 8]],
                            [
                                while,
                                ['<', i, nw],
                                [
                                    'let*',
                                    [
                                        [ep, i64, ['+', tab, [shl, i, 4]]],
                                        [h, i64, [load, i64, ['i64->ptr', ep], 0]],
                                        [tc, i64, [load, i64, ['i64->ptr', ep], 8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', h, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_pal_thread_join", h],
                                            ['call-void', "rt_lib_tc_free", tc],
                                            ['call-void', "rt_pal_munmap_raw", ['-', tc, 2097152], 2097152]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', ep], 0, 0],
                                    [store, i64, ['i64->ptr', ep], 8, 0]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        'let',
                        [[sc, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                        ['call-void', "rt_lib_free_scratch", sc],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    ['call-void', "rt_lib_free_msg_slabs"],
                    ['call-void', "rt_lib_free_xf_blks"],
                    [ret]
                ],
                [portable, [ret]]
            ]
        ]
    ].

%% Stop and join library actor threads before teardown.
% local
xa_air_rt_pal_lib_stop_threads() ->
    [
        [
            routine,
            "rt_lib_stop_threads",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    linux,
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 1],
                    ['call-void', "rt_lib_wake_actors"],
                    [
                        'let',
                        [[lfd, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        ['if', ['>=', lfd, 0], ['sys-void', shutdown, lfd, 2]]
                    ],
                    ['call-void', "rt_lib_evict_handshakes"],
                    [
                        'let',
                        [[waited, i64, 0], [ts, i64, ['ptr->i64', [alloca, 16]]]],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 1000000],
                        [
                            while,
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0], 0],
                            [
                                'if',
                                ['>=', waited, 5000],
                                [progn, ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0], [ret, -1]]
                            ],
                            [
                                'if',
                                ['==', ['and', waited, 63], 0],
                                [progn, ['call-void', "rt_lib_wake_actors"], ['call-void', "rt_lib_evict_handshakes"]]
                            ],
                            ['sys-void', nanosleep, ts, 0],
                            ['set!', waited, ['+', waited, 1]]
                        ]
                    ],
                    ['call-void', "rt_lib_reap_all"],
                    [
                        'let',
                        [[lfd2, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        [
                            'if',
                            ['>=', lfd2, 0],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0, -1],
                                ['sys-void', close, lfd2]
                            ]
                        ]
                    ],
                    ['call-void', "rt_lib_stop_pool"],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0],
                    [ret, 0]
                ],
                [
                    apple,
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 1],
                    ['call-void', "rt_lib_wake_actors"],
                    [
                        'let',
                        [[lfd, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        ['if', ['>=', lfd, 0], ['sys-void', shutdown, lfd, 2]]
                    ],
                    ['call-void', "rt_lib_evict_handshakes"],
                    [
                        'let',
                        [[waited, i64, 0], [ts, i64, ['ptr->i64', [alloca, 16]]]],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 1000000],
                        [
                            while,
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0], 0],
                            [
                                'if',
                                ['>=', waited, 5000],
                                [progn, ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0], [ret, -1]]
                            ],
                            [
                                'if',
                                ['==', ['and', waited, 63], 0],
                                [progn, ['call-void', "rt_lib_wake_actors"], ['call-void', "rt_lib_evict_handshakes"]]
                            ],
                            ['sys-void', nanosleep, ts, 0],
                            ['set!', waited, ['+', waited, 1]]
                        ]
                    ],
                    ['call-void', "rt_lib_reap_all"],
                    [
                        'let',
                        [[lfd2, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        [
                            'if',
                            ['>=', lfd2, 0],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0, -1],
                                ['sys-void', close, lfd2]
                            ]
                        ]
                    ],
                    ['call-void', "rt_lib_stop_pool"],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0],
                    [ret, 0]
                ],
                [
                    android,
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 1],
                    ['call-void', "rt_lib_wake_actors"],
                    [
                        'let',
                        [[lfd, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        ['if', ['>=', lfd, 0], ['sys-void', shutdown, lfd, 2]]
                    ],
                    ['call-void', "rt_lib_evict_handshakes"],
                    [
                        'let',
                        [[waited, i64, 0], [ts, i64, ['ptr->i64', [alloca, 16]]]],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 1000000],
                        [
                            while,
                            ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0], 0],
                            [
                                'if',
                                ['>=', waited, 5000],
                                [progn, ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0], [ret, -1]]
                            ],
                            [
                                'if',
                                ['==', ['and', waited, 63], 0],
                                [progn, ['call-void', "rt_lib_wake_actors"], ['call-void', "rt_lib_evict_handshakes"]]
                            ],
                            ['sys-void', nanosleep, ts, 0],
                            ['set!', waited, ['+', waited, 1]]
                        ]
                    ],
                    ['call-void', "rt_lib_reap_all"],
                    [
                        'let',
                        [[lfd2, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0]]],
                        [
                            'if',
                            ['>=', lfd2, 0],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_listen_fd"]], 0, -1],
                                ['sys-void', close, lfd2]
                            ]
                        ]
                    ],
                    ['call-void', "rt_lib_stop_pool"],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_stopping"]], 0, 0],
                    [ret, 0]
                ],
                [portable, [ret, 0]]
            ]
        ],
        [routine, "rt_lib_stop_threads_nopar", nil, '->', [i64], [attrs, noguard, 'no-tc'], [ret, 0]]
    ].

%% Finish library shutdown and retrieve the current error string.
% local
xa_air_rt_pal_lib_shutdown_and_error() ->
    [
        [
            routine,
            "rt_lib_shutdown",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'let',
                        [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                        ['if', ['==', st, -2], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]],
                        [
                            'if',
                            ['==', st, 0],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                                ['call-void', "rt_lib_lock_release"],
                                [ret, 0]
                            ]
                        ],
                        [
                            'if',
                            ['==', st, -1],
                            [
                                progn,
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_thr_live"]], 0], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0]
                                    ],
                                    [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                                ],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                                ['call-void', "rt_lib_lock_release"],
                                [ret, 0]
                            ]
                        ],
                        [
                            'if',
                            ['==', st, -3],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 4],
                                ['call-void', "rt_lib_lock_release"],
                                [
                                    'let',
                                    [[frc, i64, [call, "rt_lib_stop_threads"]]],
                                    ['call-void', "rt_lib_lock_acquire"],
                                    [
                                        'if',
                                        ['!=', frc, 0],
                                        [
                                            progn,
                                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -3],
                                            ['call-void', "rt_lib_lock_release"],
                                            [ret, -1]
                                        ]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                                    ['call-void', "rt_lib_release_globals"],
                                    ['call-void', "rt_lib_lock_release"],
                                    [ret, 0]
                                ]
                            ]
                        ],
                        ['if', ['!=', st, 1], [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]], 0], 0],
                            [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                        ],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 3],
                        ['call-void', "rt_lib_lock_release"]
                    ],
                    [
                        'let',
                        [[src, i64, [call, "rt_lib_stop_threads"]]],
                        ['call-void', "rt_lib_lock_acquire"],
                        [
                            'if',
                            ['or', ['!=', src, 0], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]], 0], 0]],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 1],
                                ['call-void', "rt_lib_lock_release"],
                                [ret, -1]
                            ]
                        ]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                    [
                        'let',
                        [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                        ['call-ext-raw-void', "pthread_key_delete", 0, key]
                    ],
                    ['call-void', "rt_lib_eb_reclaim_private"],
                    ['call-void', "rt_lib_release_globals"],
                    ['call-void', "rt_lib_lock_release"],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_last_error",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    ['call-void', "rt_lib_lock_acquire"],
                    [
                        'let',
                        [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]], [res, i64, 0]],
                        [
                            'if',
                            ['==', st, 0],
                            [
                                'let',
                                [[eb0, i64, ['sym-addr', "rt_lib_init_errbuf"]]],
                                ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', eb0], 0]], 0], ['set!', res, eb0]]
                            ],
                            [
                                'if',
                                ['!=', st, 1],
                                [
                                    'let',
                                    [[eb, i64, ['sym-addr', "rt_lib_init_errbuf"]]],
                                    ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', eb], 0]], 0], ['set!', res, eb]]
                                ],
                                [
                                    'let*',
                                    [
                                        [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                                        [tc, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                                    ],
                                    [
                                        'if',
                                        ['==', tc, 0],
                                        [
                                            'let',
                                            [[eb, i64, ['sym-addr', "rt_lib_init_errbuf"]]],
                                            ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', eb], 0]], 0], ['set!', res, eb]]
                                        ],
                                        ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 70048]], 0], 0], ['set!', res, ['+', tc, 65536]]]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_lib_lock_release"],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
%% 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
%% Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
% local
xa_air_rt_pal_ffi_handles_rw() ->
    [
        [
            routine,
            "rt_ffi_handle_bad_thread",
            nil,
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_ffi_trap_msg", [data, "rt_d_ffi_handle_thread"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_ffi_handle_poison_busy",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [bm, i64, [load, i64, ['i64->ptr', ['+', tc, 73704]], 0]]],
                ['if', ['==', bm, 0], [ret]],
                [store, i64, ['i64->ptr', ['+', tc, 73704]], 0, 0],
                [
                    'let',
                    [[lm, i64, [load, i64, ['i64->ptr', ['+', tc, 73696]], 0]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, 62],
                        [
                            'if',
                            ['!=', ['and', bm, [shl, 1, i]], 0],
                            [
                                'let*',
                                [[sb, i64, ['+', ['+', tc, 72704], [shl, i, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                                [store, val, ['i64->ptr', sb], 0, [nil]],
                                [store, i64, ['i64->ptr', sb], 8, ['or', ['and', meta, -5], 2]],
                                ['set!', lm, ['and', lm, ['xor', [shl, 1, i], -1]]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 73696]], 0, lm]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_new",
            [[v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[base, i64, ['+', tc, 72704]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, 62],
                        [
                            'let*',
                            [[sb, i64, ['+', base, [shl, i, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['==', ['and', meta, 1], 0],
                                [
                                    'let*',
                                    [
                                        [raw_g, i64, ['+', [xadd, i64, ['i64->ptr', ['sym-addr', "rt_ffi_handle_next_gen"]], 0, 1], 1]],
                                        [ng0, i64, ['and', raw_g, 281474976710655]],
                                        [ng, i64, ['if', ['==', ng0, 0], 1, ng0]],
                                        [depth, i64, ['tc-load', 'arena-depth']]
                                    ],
                                    [
                                        'if',
                                        ['>', depth, 0],
                                        [
                                            'let',
                                            [[arr, i64, ['+', tc, 63424]], [ai, i64, 0]],
                                            [
                                                while,
                                                ['<', ai, depth],
                                                [
                                                    'let',
                                                    [[ent, i64, ['+', arr, [shl, ai, 5]]]],
                                                    [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]]
                                                ],
                                                ['set!', ai, ['+', ai, 1]]
                                            ]
                                        ]
                                    ],
                                    [store, val, ['i64->ptr', sb], 0, v],
                                    [store, i64, ['i64->ptr', sb], 8, ['or', [shl, ng, 8], 1]],
                                    [
                                        store,
                                        i64,
                                        ['i64->ptr', ['+', tc, 73696]],
                                        0,
                                        ['or', [load, i64, ['i64->ptr', ['+', tc, 73696]], 0], [shl, 1, i]]
                                    ],
                                    [ret, ['fix-word', [shl, ['or', [shl, ng, 8], ['+', i, 1]], 3]]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, ['fix-word', 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_get",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, [nil]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        ['if', ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]], [ret, [nil]]],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['!=', ['and', meta, 7], 1], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, [nil]]
                            ],
                            [ret, [load, val, ['i64->ptr', sb], 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_set",
            [[h, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, ['fix-word', 0]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        [
                            'if',
                            ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]],
                            [ret, ['fix-word', 0]]
                        ],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['!=', ['and', meta, 7], 1], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, ['fix-word', 0]]
                            ],
                            [
                                'let',
                                [[depth, i64, ['tc-load', 'arena-depth']]],
                                [
                                    'if',
                                    ['>', depth, 0],
                                    [
                                        'let',
                                        [[arr, i64, ['+', tc, 63424]], [ai, i64, 0]],
                                        [
                                            while,
                                            ['<', ai, depth],
                                            [
                                                'let',
                                                [[ent, i64, ['+', arr, [shl, ai, 5]]]],
                                                [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]]
                                            ],
                                            ['set!', ai, ['+', ai, 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [store, val, ['i64->ptr', sb], 0, v],
                            [ret, ['fix-word', 8]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Per-thread R1 library handle busy-transition, poison, free, and status-query primitives.
% local
xa_air_rt_pal_ffi_handles_ctl() ->
    [
        [
            routine,
            "rt_ffi_handle_take",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, [nil]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        ['if', ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]], [ret, [nil]]],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['!=', ['and', meta, 7], 1], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, [nil]]
                            ],
                            [store, i64, ['i64->ptr', sb], 8, ['or', meta, 4]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73704]],
                                0,
                                ['or', [load, i64, ['i64->ptr', ['+', tc, 73704]], 0], [shl, 1, slot]]
                            ],
                            [ret, [load, val, ['i64->ptr', sb], 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_put",
            [[h, val], [v, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, ['fix-word', 0]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        [
                            'if',
                            ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]],
                            [ret, ['fix-word', 0]]
                        ],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['!=', ['and', meta, 7], 5], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, ['fix-word', 0]]
                            ],
                            [
                                'let',
                                [[depth, i64, ['tc-load', 'arena-depth']]],
                                [
                                    'if',
                                    ['>', depth, 0],
                                    [
                                        'let',
                                        [[arr, i64, ['+', tc, 63424]], [ai, i64, 0]],
                                        [
                                            while,
                                            ['<', ai, depth],
                                            [
                                                'let',
                                                [[ent, i64, ['+', arr, [shl, ai, 5]]]],
                                                [store, i64, ['i64->ptr', ent], 16, ['or', [load, i64, ['i64->ptr', ent], 16], 1]]
                                            ],
                                            ['set!', ai, ['+', ai, 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [store, val, ['i64->ptr', sb], 0, v],
                            [store, i64, ['i64->ptr', sb], 8, ['and', meta, -5]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73704]],
                                0,
                                ['and', [load, i64, ['i64->ptr', ['+', tc, 73704]], 0], ['xor', [shl, 1, slot], -1]]
                            ],
                            [ret, ['fix-word', 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_poison",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, ['fix-word', 0]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        [
                            'if',
                            ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]],
                            [ret, ['fix-word', 0]]
                        ],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['==', ['and', meta, 1], 0], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, ['fix-word', 0]]
                            ],
                            [store, val, ['i64->ptr', sb], 0, [nil]],
                            [store, i64, ['i64->ptr', sb], 8, ['or', ['and', meta, -5], 2]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73696]],
                                0,
                                ['and', [load, i64, ['i64->ptr', ['+', tc, 73696]], 0], ['xor', [shl, 1, slot], -1]]
                            ],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73704]],
                                0,
                                ['and', [load, i64, ['i64->ptr', ['+', tc, 73704]], 0], ['xor', [shl, 1, slot], -1]]
                            ],
                            [ret, ['fix-word', 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_free",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, ['fix-word', 0]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        [
                            'if',
                            ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]],
                            [ret, ['fix-word', 0]]
                        ],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', ['and', meta, 1], 0],
                                    ['!=', ['and', meta, 4], 0],
                                    ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]
                                ],
                                [ret, ['fix-word', 0]]
                            ],
                            [store, val, ['i64->ptr', sb], 0, [nil]],
                            [store, i64, ['i64->ptr', sb], 8, ['and', meta, -8]],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73696]],
                                0,
                                ['and', [load, i64, ['i64->ptr', ['+', tc, 73696]], 0], ['xor', [shl, 1, slot], -1]]
                            ],
                            [ret, ['fix-word', 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_ffi_handle_valid_p",
            [[h, val]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_ffi_sb_cap_val"]],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    [
                        'or',
                        ['==', ['tc-load', 'non-main'], 2],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                    ],
                    [tailcall, "rt_ffi_handle_bad_thread"]
                ],
                [
                    'let',
                    [[hw, i64, ['val->i64', h]]],
                    ['if', ['!=', ['and', hw, 7], 0], [ret, ['fix-word', 0]]],
                    [
                        'let*',
                        [[tok, i64, [sar, hw, 3]], [slot, i64, ['-', ['and', tok, 255], 1]], [wgen, i64, [shr, tok, 8]]],
                        [
                            'if',
                            ['or', ['<=', tok, 0], ['<', slot, 0], ['>=', slot, 62], ['==', wgen, 0]],
                            [ret, ['fix-word', 0]]
                        ],
                        [
                            'let*',
                            [[sb, i64, ['+', ['+', tc, 72704], [shl, slot, 4]]], [meta, i64, [load, i64, ['i64->ptr', sb], 8]]],
                            [
                                'if',
                                ['or', ['==', ['and', meta, 1], 0], ['!=', ['and', [shr, meta, 8], 281474976710655], wgen]],
                                [ret, ['fix-word', 0]]
                            ],
                            ['if', ['!=', ['and', meta, 2], 0], [ret, ['fix-word', -8]]],
                            ['if', ['!=', ['and', meta, 4], 0], [ret, ['fix-word', 16]]],
                            [ret, ['fix-word', 8]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth.
% local
xa_air_rt_pal_ext_bytes_core() ->
    [
        [
            routine,
            "rt_lib_eb_reg",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[p, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_reg_ptr"]], 0]]],
                ['if', ['!=', p, 0], [ret, p]],
                [ret, ['sym-addr', "rt_ext_bytes_default_reg"]]
            ]
        ],
        [
            routine,
            "rt_lib_eb_lock",
            [[reg, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                while,
                ['==', 1, 1],
                [
                    'let-mv',
                    [[old, i64], [ok, b1]],
                    [cas, i64, ['i64->ptr', ['+', reg, 16]], 0, 0, 1],
                    ['if', ok, [break]]
                ],
                ['call-void', "rt_pal_sched_yield_raw"]
            ],
            [ret]
        ],
        [
            routine,
            "rt_lib_eb_unlock",
            [[reg, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['store-rel', i64, ['i64->ptr', ['+', reg, 16]], 0, 0],
            [ret]
        ],
        [
            routine,
            "rt_lib_eb_pagesz",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 4096]],
                [
                    apple,
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lib_pagesz"]]]],
                            [c, i64, ['load-acq', i64, cp, 0]]
                        ],
                        ['if', ['!=', c, 0], [ret, c]],
                        [
                            'let*',
                            [
                                [pg0, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getpagesize", 0]]]],
                                [pg, i64, ['if', ['and', ['>=', pg0, 4096], ['==', ['and', pg0, ['-', pg0, 1]], 0]], pg0, 4096]]
                            ],
                            ['store-rel', i64, cp, 0, pg],
                            [ret, pg]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let*',
                        [
                            [cp, ptr, ['i64->ptr', ['val->i64', [data, "rt_d_lib_pagesz"]]]],
                            [c, i64, ['load-acq', i64, cp, 0]]
                        ],
                        ['if', ['!=', c, 0], [ret, c]],
                        [
                            'let*',
                            [
                                [pg0, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getpagesize", 0]]]],
                                [pg, i64, ['if', ['and', ['>=', pg0, 4096], ['==', ['and', pg0, ['-', pg0, 1]], 0]], pg0, 4096]]
                            ],
                            ['store-rel', i64, cp, 0, pg],
                            [ret, pg]
                        ]
                    ]
                ],
                [windows, [ret, 4096]],
                ['x86-64', [ret, 4096]],
                [portable, [tailcall, "rt_pal_auxv_query", 0, 0]]
            ]
        ],
        [
            routine,
            "rt_lib_eb_peek_tc",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, -1]],
                [
                    portable,
                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1], [ret, -1]],
                    [
                        'let*',
                        [
                            [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                            [tc, i64, ['call-ext-raw', "pthread_getspecific", 0, key]]
                        ],
                        ['if', ['==', tc, 0], [ret, 0]],
                        [
                            'if',
                            [
                                'or',
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 272]], 0], 2],
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0]
                            ],
                            [ret, -1]
                        ],
                        [ret, tc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_eb_get_tc",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                impl,
                [static, [ret, 0]],
                [
                    portable,
                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1], [ret, 0]],
                    [
                        'let*',
                        [
                            [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                            [tc0, i64, ['call-ext-raw', "pthread_getspecific", 0, key]],
                            [tc, i64, ['if', ['!=', tc0, 0], tc0, [call, "rt_lib_attach_tc"]]]
                        ],
                        ['if', ['==', tc, 0], [ret, 0]],
                        [
                            'if',
                            [
                                'or',
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 272]], 0], 2],
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 320]], 0], 2],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0]
                            ],
                            [ret, 0]
                        ],
                        [ret, tc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_eb_ensure_f_cap",
            [[reg, i64], [need, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[fcap, i64, [load, i64, ['i64->ptr', reg], 104]]],
                ['if', ['u>=', fcap, need], [ret, 0]],
                [
                    'let',
                    [[ncap, i64, ['if', ['==', fcap, 0], 64, fcap]]],
                    [while, ['u<', ncap, need], ['set!', ncap, [shl, ncap, 1]]],
                    [
                        'let*',
                        [[nbytes, i64, ['*', ncap, 48]], [nbuf, i64, [call, "rt_pal_mmap_anon_raw", nbytes]]],
                        ['if', ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]], [ret, -3]],
                        [
                            'let',
                            [[fptr, i64, [load, i64, ['i64->ptr', reg], 88]], [flen, i64, [load, i64, ['i64->ptr', reg], 96]]],
                            [
                                'if',
                                ['and', ['!=', fptr, 0], ['>', flen, 0]],
                                [memcpy, ['i64->ptr', nbuf], ['i64->ptr', fptr], ['*', flen, 48]]
                            ],
                            [
                                'if',
                                ['!=', fptr, 0],
                                ['let', [['_u', i64, [call, "rt_pal_munmap_raw", fptr, ['*', fcap, 48]]]], [progn]]
                            ],
                            [store, i64, ['i64->ptr', reg], 88, nbuf],
                            [store, i64, ['i64->ptr', reg], 104, ncap],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_eb_ensure_r_cap",
            [[reg, i64], [need, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[rcap, i64, [load, i64, ['i64->ptr', reg], 72]]],
                ['if', ['u>=', rcap, need], [ret, 0]],
                [
                    'let',
                    [[ncap, i64, ['if', ['==', rcap, 0], 64, rcap]]],
                    [while, ['u<', ncap, need], ['set!', ncap, [shl, ncap, 1]]],
                    [
                        'let*',
                        [[nbytes, i64, [shl, ncap, 4]], [nbuf, i64, [call, "rt_pal_mmap_anon_raw", nbytes]]],
                        ['if', ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]], [ret, -3]],
                        [
                            'let',
                            [[rptr, i64, [load, i64, ['i64->ptr', reg], 56]], [rlen, i64, [load, i64, ['i64->ptr', reg], 64]]],
                            [
                                'if',
                                ['and', ['!=', rptr, 0], ['>', rlen, 0]],
                                [memcpy, ['i64->ptr', nbuf], ['i64->ptr', rptr], [shl, rlen, 4]]
                            ],
                            [
                                'if',
                                ['!=', rptr, 0],
                                ['let', [['_u', i64, [call, "rt_pal_munmap_raw", rptr, [shl, rcap, 4]]]], [progn]]
                            ],
                            [store, i64, ['i64->ptr', reg], 56, nbuf],
                            [store, i64, ['i64->ptr', reg], 72, ncap],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines.
% local
xa_air_rt_pal_ext_bytes_va() ->
    [
        [
            routine,
            "rt_lib_ext_bytes_registry_init",
            [[reg, i64], [reg_size, i64], [abi_ver, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[av, i64, ['and', abi_ver, 4294967295]]],
                ['if', ['or', ['==', reg, 0], ['!=', reg_size, 128], ['!=', av, 1]], [ret, -1]],
                [
                    'let',
                    [[rp, ptr, ['i64->ptr', reg]], [magic, i64, ['or', [shl, 1379026264, 32], 1413634388]]],
                    ['if', ['==', ['load-acq', i64, rp, 0], magic], [ret, -2]],
                    [memset, rp, [trunc, i8, 0], 128],
                    [store, i64, rp, 8, 549755813889],
                    [store, i64, rp, 24, 1],
                    [store, i64, rp, 32, 1],
                    [store, i64, rp, 40, 536870912],
                    [store, i64, rp, 80, 1],
                    ['store-rel', i64, rp, 0, magic],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_bind_registry",
            [[reg, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', reg, 0], [ret, -1]],
            [
                'let',
                [[rp, ptr, ['i64->ptr', reg]], [magic, i64, ['or', [shl, 1379026264, 32], 1413634388]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['load-acq', i64, rp, 0], magic],
                        ['!=', [load, i64, rp, 8], 549755813889],
                        ['==', ['load-acq', i64, rp, 24], 0],
                        ['==', ['load-acq', i64, rp, 32], 0],
                        ['!=', [load, i64, rp, 120], 0]
                    ],
                    [ret, -1]
                ]
            ],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0]]],
                    [
                        'if',
                        ['!=', ['and', st, 8], 0],
                        ['call-void', "rt_pal_sched_yield_raw"],
                        [
                            'if',
                            ['!=', st, 0],
                            [ret, -2],
                            [
                                'let-mv',
                                [[old, i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0, 0, 8],
                                [
                                    'if',
                                    ok,
                                    [
                                        progn,
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_reg_ptr"]], 0, reg],
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0, 1],
                                        [ret, 0]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, -2]
        ],
        [
            routine,
            "rt_lib_ext_bytes_disable_host_reg",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0]]],
                    [
                        'if',
                        ['!=', ['and', st, 8], 0],
                        ['call-void', "rt_pal_sched_yield_raw"],
                        [
                            'if',
                            ['!=', ['and', st, 6], 0],
                            [ret, -2],
                            [
                                'let-mv',
                                [[old, i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0, st, ['or', st, 4]],
                                ['if', ok, [ret, 0]]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, -2]
        ],
        [
            routine,
            "rt_lib_ext_bytes_set_va_cap",
            [[cap_bytes, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[reg, i64, [call, "rt_lib_eb_reg"]]],
                ['call-void', "rt_lib_eb_lock", reg],
                [store, i64, ['i64->ptr', reg], 40, cap_bytes],
                ['call-void', "rt_lib_eb_unlock", reg],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_va_reserve",
            [[byte_len, i64], [out_res_id, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['==', out_res_id, 0], ['<=', byte_len, 0], ['u>', byte_len, 1073741824]], [ret, -1]],
            ['if', ['!=', [call, "rt_lib_eb_mark_used"], 0], [ret, -1]],
            [
                'let*',
                [[pg, i64, [call, "rt_lib_eb_pagesz"]], [pm, i64, ['-', pg, 1]]],
                ['if', ['u>', byte_len, ['-', -1, pm]], [ret, -5]],
                [
                    'let*',
                    [[rounded, i64, ['and', ['+', byte_len, pm], ['xor', pm, -1]]], [reg, i64, [call, "rt_lib_eb_reg"]]],
                    ['call-void', "rt_lib_eb_lock", reg],
                    [
                        'let',
                        [[vcap, i64, [load, i64, ['i64->ptr', reg], 40]], [vres, i64, [load, i64, ['i64->ptr', reg], 48]]],
                        [
                            'if',
                            ['or', ['==', vcap, 0], ['u>', rounded, vcap], ['u>', vres, ['-', vcap, rounded]]],
                            [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -4]]
                        ],
                        [
                            'let',
                            [[flen, i64, [load, i64, ['i64->ptr', reg], 96]], [rlen, i64, [load, i64, ['i64->ptr', reg], 64]]],
                            [
                                'if',
                                ['!=', [call, "rt_lib_eb_ensure_f_cap", reg, ['+', ['+', flen, rlen], 1]], 0],
                                [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -3]]
                            ],
                            [
                                'if',
                                ['!=', [call, "rt_lib_eb_ensure_r_cap", reg, ['+', rlen, 1]], 0],
                                [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -3]]
                            ],
                            [
                                'let',
                                [[rid, i64, [load, i64, ['i64->ptr', reg], 80]]],
                                [
                                    'if',
                                    ['or', ['==', rid, 0], ['==', rid, -1]],
                                    [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -5]]
                                ],
                                [store, i64, ['i64->ptr', reg], 80, ['+', rid, 1]],
                                [
                                    'let',
                                    [[re, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', reg], 56], [shl, rlen, 4]]]]],
                                    [store, i64, re, 0, rid],
                                    [store, i64, re, 8, rounded]
                                ],
                                [store, i64, ['i64->ptr', reg], 64, ['+', rlen, 1]],
                                [store, i64, ['i64->ptr', reg], 48, ['+', vres, rounded]],
                                ['call-void', "rt_lib_eb_unlock", reg],
                                [store, i64, ['i64->ptr', out_res_id], 0, rid],
                                [ret, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines.
% local
xa_air_rt_pal_ext_bytes_va_rel() ->
    [
        [
            routine,
            "rt_lib_eb_reclaim_private",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_reg_ptr"]], 0], 0], [ret]],
            [
                'let',
                [[reg, i64, ['sym-addr', "rt_ext_bytes_default_reg"]]],
                ['call-void', "rt_lib_eb_lock", reg],
                [
                    'if',
                    [
                        'and',
                        ['==', [load, i64, ['i64->ptr', reg], 64], 0],
                        ['==', [load, i64, ['i64->ptr', reg], 96], 0]
                    ],
                    [
                        'let',
                        [
                            [rptr, i64, [load, i64, ['i64->ptr', reg], 56]],
                            [rcap, i64, [load, i64, ['i64->ptr', reg], 72]],
                            [fptr, i64, [load, i64, ['i64->ptr', reg], 88]],
                            [fcap, i64, [load, i64, ['i64->ptr', reg], 104]]
                        ],
                        [
                            'if',
                            ['and', ['!=', rptr, 0], ['>', rcap, 0]],
                            [
                                'let',
                                [['_ur', i64, [call, "rt_pal_munmap_raw", rptr, [shl, rcap, 4]]]],
                                [store, i64, ['i64->ptr', reg], 56, 0],
                                [store, i64, ['i64->ptr', reg], 72, 0]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['!=', fptr, 0], ['>', fcap, 0]],
                            [
                                'let',
                                [['_uf', i64, [call, "rt_pal_munmap_raw", fptr, ['*', fcap, 48]]]],
                                [store, i64, ['i64->ptr', reg], 88, 0],
                                [store, i64, ['i64->ptr', reg], 104, 0]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_lib_eb_unlock", reg],
                [ret]
            ]
        ],
        [
            routine,
            "rt_lib_eb_mark_used",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0]]],
                    [
                        'if',
                        ['!=', ['and', st, 8], 0],
                        ['call-void', "rt_pal_sched_yield_raw"],
                        [
                            'if',
                            ['!=', ['and', st, 4], 0],
                            [ret, -1],
                            [
                                'if',
                                ['!=', ['and', st, 2], 0],
                                [ret, 0],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, ['i64->ptr', ['sym-addr', "rt_ext_bytes_state"]], 0, st, ['or', st, 2]],
                                    ['if', ok, [ret, 0]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [ret, -1]
        ],
        [
            routine,
            "rt_lib_ext_bytes_va_release",
            [[res_id, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', res_id, 0], [ret, -1]],
            [
                'let',
                [[reg, i64, [call, "rt_lib_eb_reg"]]],
                ['call-void', "rt_lib_eb_lock", reg],
                [
                    'let*',
                    [
                        [rp, ptr, ['i64->ptr', reg]],
                        [rptr, i64, [load, i64, rp, 56]],
                        [rlen, i64, [load, i64, rp, 64]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, rlen],
                        [
                            'let',
                            [[re, ptr, ['i64->ptr', ['+', rptr, [shl, i, 4]]]]],
                            [
                                'if',
                                ['==', [load, i64, re, 0], res_id],
                                [
                                    'let',
                                    [[rounded, i64, [load, i64, re, 8]], [last, i64, ['-', rlen, 1]]],
                                    [
                                        'if',
                                        ['<', i, last],
                                        [
                                            'let',
                                            [[le, ptr, ['i64->ptr', ['+', rptr, [shl, last, 4]]]]],
                                            [store, i64, re, 0, [load, i64, le, 0]],
                                            [store, i64, re, 8, [load, i64, le, 8]]
                                        ]
                                    ],
                                    [store, i64, rp, 64, last],
                                    [store, i64, rp, 48, ['-', [load, i64, rp, 48], rounded]],
                                    ['call-void', "rt_lib_eb_unlock", reg],
                                    [ret, 0]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_lib_eb_unlock", reg],
                [ret, -1]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_va_quarantine_raw",
            [[res_id, i64], [foot_lo, i64], [foot_hi, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['==', res_id, 0], ['u>=', foot_lo, foot_hi]], [ret, -1]],
            [
                'let',
                [[reg, i64, [call, "rt_lib_eb_reg"]]],
                ['call-void', "rt_lib_eb_lock", reg],
                [
                    'let*',
                    [
                        [rp, ptr, ['i64->ptr', reg]],
                        [rptr, i64, [load, i64, rp, 56]],
                        [rlen, i64, [load, i64, rp, 64]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, rlen],
                        [
                            'let',
                            [[re, ptr, ['i64->ptr', ['+', rptr, [shl, i, 4]]]]],
                            [
                                'if',
                                ['==', [load, i64, re, 0], res_id],
                                [
                                    'let',
                                    [[rounded, i64, [load, i64, re, 8]], [last, i64, ['-', rlen, 1]]],
                                    [
                                        'if',
                                        ['!=', ['-', foot_hi, foot_lo], rounded],
                                        [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -1]]
                                    ],
                                    [
                                        'if',
                                        ['<', i, last],
                                        [
                                            'let',
                                            [[le, ptr, ['i64->ptr', ['+', rptr, [shl, last, 4]]]]],
                                            [store, i64, re, 0, [load, i64, le, 0]],
                                            [store, i64, re, 8, [load, i64, le, 8]]
                                        ]
                                    ],
                                    [store, i64, rp, 64, last],
                                    [
                                        'let*',
                                        [
                                            [flen, i64, [load, i64, rp, 96]],
                                            [fe, ptr, ['i64->ptr', ['+', [load, i64, rp, 88], ['*', flen, 48]]]]
                                        ],
                                        [store, i64, fe, 0, 0],
                                        [store, i64, fe, 8, 0],
                                        [store, i64, fe, 16, foot_lo],
                                        [store, i64, fe, 24, foot_hi],
                                        [store, i64, fe, 32, rounded],
                                        [store, i64, fe, 40, 13],
                                        [store, i64, rp, 96, ['+', flen, 1]]
                                    ],
                                    ['call-void', "rt_lib_eb_unlock", reg],
                                    [ret, 0]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_lib_eb_unlock", reg],
                [ret, -1]
            ]
        ]
    ].

%% R2 ext-bytes per-TC slot preparation and C-ABI register routine.
% local
xa_air_rt_pal_ext_bytes_reg() ->
    [
        [
            routine,
            "rt_lib_eb_prep_slot",
            [[tc, i64], [reg, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[oid, i64, [load, i64, ['i64->ptr', ['+', tc, 73728]], 0]]],
                [
                    'if',
                    ['==', oid, 0],
                    [
                        'let',
                        [[got, i64, 0]],
                        [
                            while,
                            ['==', got, 0],
                            [
                                'let',
                                [[cur, i64, ['load-acq', i64, ['i64->ptr', ['+', reg, 24]], 0]]],
                                ['if', ['or', ['==', cur, 0], ['==', cur, -1]], [ret, -8]],
                                [
                                    'let-mv',
                                    [[old, i64], [ok, b1]],
                                    [cas, i64, ['i64->ptr', ['+', reg, 24]], 0, cur, ['+', cur, 1]],
                                    ['if', ok, ['set!', got, cur]]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 73728]], 0, got]
                    ]
                ]
            ],
            [
                'let',
                [
                    [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                    [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]]
                ],
                [
                    'if',
                    ['==', tptr, 0],
                    [
                        'let',
                        [[nb, i64, [call, "rt_pal_mmap_anon_raw", 4096]]],
                        ['if', ['or', ['<=', nb, 0], ['u>', nb, -4096]], [ret, -3]],
                        [store, i64, ['i64->ptr', ['+', tc, 73736]], 0, nb],
                        [store, i64, ['i64->ptr', ['+', tc, 73744]], 0, 64],
                        [ret, 0]
                    ]
                ],
                [
                    'let',
                    [[i, i64, 0]],
                    [
                        while,
                        ['<', i, tcap],
                        ['if', ['==', ['and', [load, i64, ['i64->ptr', ['+', tptr, [shl, i, 6]]], 0], 255], 0], [ret, i]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['if', ['>=', tcap, 4096], [ret, -14]],
                [
                    'let*',
                    [[ncap, i64, [shl, tcap, 1]], [nb, i64, [call, "rt_pal_mmap_anon_raw", [shl, ncap, 6]]]],
                    ['if', ['or', ['<=', nb, 0], ['u>', nb, -4096]], [ret, -3]],
                    [memcpy, ['i64->ptr', nb], ['i64->ptr', tptr], [shl, tcap, 6]],
                    ['let', [['_u', i64, [call, "rt_pal_munmap_raw", tptr, [shl, tcap, 6]]]], [progn]],
                    [store, i64, ['i64->ptr', ['+', tc, 73736]], 0, nb],
                    [store, i64, ['i64->ptr', ['+', tc, 73744]], 0, ncap],
                    [ret, tcap]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_eb_check_overlap",
            [[reg, i64], [tc_oid, i64], [foot_lo, i64], [foot_hi, i64], [umode, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [rp, ptr, ['i64->ptr', reg]],
                    [fptr, i64, [load, i64, rp, 88]],
                    [flen, i64, [load, i64, rp, 96]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, flen],
                    [
                        'let*',
                        [
                            [fe, ptr, ['i64->ptr', ['+', fptr, ['*', i, 48]]]],
                            [elo, i64, [load, i64, fe, 16]],
                            [ehi, i64, [load, i64, fe, 24]]
                        ],
                        [
                            'if',
                            ['and', ['u<', foot_lo, ehi], ['u<', elo, foot_hi]],
                            [
                                'if',
                                ['==', umode, 1],
                                [ret, -7],
                                [
                                    'let*',
                                    [[ms, i64, [load, i64, fe, 40]], [em, i64, ['and', ms, 3]], [es, i64, ['and', [shr, ms, 2], 3]]],
                                    ['if', ['or', ['==', em, 1], ['==', es, 3], ['==', [load, i64, fe, 0], tc_oid]], [ret, -7]]
                                ]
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
            "rt_lib_ext_bytes_register",
            [[base, i64], [blen, i64], [owner_tag, i64], [umode_raw, i64], [res_id, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[umode, i64, ['and', umode_raw, 4294967295]]],
                [
                    'if',
                    [
                        'or',
                        ['==', base, 0],
                        ['<=', blen, 0],
                        ['u>', blen, 1073741824],
                        ['and', ['!=', umode, 0], ['!=', umode, 1]]
                    ],
                    [ret, -1]
                ],
                ['if', ['!=', [call, "rt_lib_eb_mark_used"], 0], [ret, -1]],
                [
                    'let',
                    [[tc, i64, [call, "rt_lib_eb_get_tc"]]],
                    ['if', ['==', tc, 0], [ret, -1]],
                    [
                        'let*',
                        [
                            [pg, i64, [call, "rt_lib_eb_pagesz"]],
                            [pm, i64, ['-', pg, 1]],
                            [va_chg, i64, 0],
                            [foot_hi, i64, 0]
                        ],
                        [
                            'if',
                            ['==', umode, 1],
                            [
                                progn,
                                ['if', ['==', res_id, 0], [ret, -1]],
                                ['if', ['!=', ['and', base, pm], 0], [ret, -6]],
                                ['if', ['u>', blen, ['-', -1, pm]], [ret, -5]],
                                ['set!', va_chg, ['and', ['+', blen, pm], ['xor', pm, -1]]],
                                ['if', ['u>', va_chg, ['-', -1, base]], [ret, -5]],
                                ['set!', foot_hi, ['+', base, va_chg]]
                            ],
                            [
                                progn,
                                ['if', ['!=', res_id, 0], [ret, -1]],
                                ['if', ['u>', blen, ['-', -1, base]], [ret, -5]],
                                ['set!', foot_hi, ['+', base, blen]]
                            ]
                        ],
                        [
                            'let*',
                            [[reg, i64, [call, "rt_lib_eb_reg"]], [sidx, i64, [call, "rt_lib_eb_prep_slot", tc, reg]]],
                            ['if', ['<', sidx, 0], [ret, sidx]],
                            [
                                'let',
                                [[tc_oid, i64, [load, i64, ['i64->ptr', ['+', tc, 73728]], 0]], [ridx, i64, -1]],
                                ['call-void', "rt_lib_eb_lock", reg],
                                [
                                    'if',
                                    ['==', umode, 1],
                                    [
                                        'let',
                                        [
                                            [rptr, i64, [load, i64, ['i64->ptr', reg], 56]],
                                            [rlen, i64, [load, i64, ['i64->ptr', reg], 64]],
                                            [ri, i64, 0]
                                        ],
                                        [
                                            while,
                                            ['<', ri, rlen],
                                            [
                                                'let',
                                                [[re, ptr, ['i64->ptr', ['+', rptr, [shl, ri, 4]]]]],
                                                [
                                                    'if',
                                                    ['==', [load, i64, re, 0], res_id],
                                                    [progn, ['if', ['==', [load, i64, re, 8], va_chg], ['set!', ridx, ri]], [break]]
                                                ]
                                            ],
                                            ['set!', ri, ['+', ri, 1]]
                                        ],
                                        ['if', ['<', ridx, 0], [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -1]]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_lib_eb_check_overlap", reg, tc_oid, base, foot_hi, umode], 0],
                                    [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -7]]
                                ],
                                [
                                    'if',
                                    ['==', umode, 0],
                                    [
                                        'if',
                                        [
                                            '!=',
                                            [
                                                call,
                                                "rt_lib_eb_ensure_f_cap",
                                                reg,
                                                ['+', ['+', [load, i64, ['i64->ptr', reg], 96], [load, i64, ['i64->ptr', reg], 64]], 1]
                                            ],
                                            0
                                        ],
                                        [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -3]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[gen, i64, [load, i64, ['i64->ptr', reg], 32]]],
                                    [
                                        'if',
                                        ['or', ['==', gen, 0], ['u>=', gen, 281474976710655]],
                                        [progn, ['call-void', "rt_lib_eb_unlock", reg], [ret, -9]]
                                    ],
                                    [store, i64, ['i64->ptr', reg], 32, ['+', gen, 1]],
                                    [
                                        'if',
                                        ['==', umode, 1],
                                        [
                                            'let*',
                                            [
                                                [rptr, i64, [load, i64, ['i64->ptr', reg], 56]],
                                                [last, i64, ['-', [load, i64, ['i64->ptr', reg], 64], 1]]
                                            ],
                                            [
                                                'if',
                                                ['<', ridx, last],
                                                [
                                                    'let',
                                                    [
                                                        [re, ptr, ['i64->ptr', ['+', rptr, [shl, ridx, 4]]]],
                                                        [le, ptr, ['i64->ptr', ['+', rptr, [shl, last, 4]]]]
                                                    ],
                                                    [store, i64, re, 0, [load, i64, le, 0]],
                                                    [store, i64, re, 8, [load, i64, le, 8]]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', reg], 64, last]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [flen, i64, [load, i64, ['i64->ptr', reg], 96]],
                                            [fe, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', reg], 88], ['*', flen, 48]]]]
                                        ],
                                        [store, i64, fe, 0, tc_oid],
                                        [store, i64, fe, 8, sidx],
                                        [store, i64, fe, 16, base],
                                        [store, i64, fe, 24, foot_hi],
                                        [store, i64, fe, 32, va_chg],
                                        [store, i64, fe, 40, umode],
                                        [store, i64, ['i64->ptr', reg], 96, ['+', flen, 1]]
                                    ],
                                    ['call-void', "rt_lib_eb_unlock", reg],
                                    [
                                        'let',
                                        [[sl, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', ['+', tc, 73736]], 0], [shl, sidx, 6]]]]],
                                        [store, i64, sl, 8, base],
                                        [store, i64, sl, 16, blen],
                                        [store, i64, sl, 24, 1],
                                        [store, i64, sl, 32, owner_tag],
                                        [store, i64, sl, 40, umode],
                                        [store, i64, sl, 48, va_chg],
                                        [store, i64, sl, 56, 0],
                                        [store, i64, sl, 0, ['or', [shl, gen, 8], 1]]
                                    ],
                                    [
                                        store,
                                        i64,
                                        ['i64->ptr', ['+', tc, 73752]],
                                        0,
                                        ['+', [load, i64, ['i64->ptr', ['+', tc, 73752]], 0], 1]
                                    ],
                                    [ret, ['or', [shl, gen, 12], sidx]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines.
% local
xa_air_rt_pal_ext_bytes_revoke() ->
    [
        [
            routine,
            "rt_lib_eb_f_update",
            [[reg, i64], [tc_oid, i64], [sidx, i64], [op, i64], [new_st, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_lib_eb_lock", reg],
            [
                'let*',
                [
                    [rp, ptr, ['i64->ptr', reg]],
                    [fptr, i64, [load, i64, rp, 88]],
                    [flen, i64, [load, i64, rp, 96]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, flen],
                    [
                        'let',
                        [[fe, ptr, ['i64->ptr', ['+', fptr, ['*', i, 48]]]]],
                        [
                            'if',
                            ['and', ['==', [load, i64, fe, 0], tc_oid], ['==', [load, i64, fe, 8], sidx]],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', op, 0],
                                    [store, i64, fe, 40, ['or', ['and', [load, i64, fe, 40], 3], [shl, new_st, 2]]],
                                    [
                                        'if',
                                        ['==', op, 1],
                                        [
                                            'let',
                                            [[vc, i64, [load, i64, fe, 32]], [last, i64, ['-', flen, 1]]],
                                            [store, i64, rp, 48, ['-', [load, i64, rp, 48], vc]],
                                            ['if', ['<', i, last], [memcpy, fe, ['i64->ptr', ['+', fptr, ['*', last, 48]]], 48]],
                                            [store, i64, rp, 96, last]
                                        ],
                                        [
                                            progn,
                                            [store, i64, fe, 0, 0],
                                            [store, i64, fe, 8, 0],
                                            [store, i64, fe, 40, ['or', ['and', [load, i64, fe, 40], 3], 12]]
                                        ]
                                    ]
                                ],
                                [break]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            ['call-void', "rt_lib_eb_unlock", reg],
            [ret]
        ],
        [
            routine,
            "rt_lib_eb_revoke_slot",
            [[tc, i64], [sidx, i64], [force_p, i64], [quar_p, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                    [sl_a, i64, ['+', tptr, [shl, sidx, 6]]],
                    [sg, i64, [load, i64, ['i64->ptr', sl_a], 0]],
                    [st, i64, ['and', sg, 255]],
                    [gen, i64, [shr, sg, 8]],
                    [tc_oid, i64, [load, i64, ['i64->ptr', ['+', tc, 73728]], 0]],
                    [reg, i64, [call, "rt_lib_eb_reg"]]
                ],
                [
                    'if',
                    ['==', st, 1],
                    [
                        progn,
                        ['if', ['and', ['==', force_p, 0], ['!=', [load, i64, ['i64->ptr', sl_a], 24], 0]], [ret, -11]],
                        [store, i64, ['i64->ptr', sl_a], 0, ['or', [shl, gen, 8], 2]],
                        ['call-void', "rt_lib_eb_f_update", reg, tc_oid, sidx, 0, 1]
                    ],
                    ['if', ['!=', st, 3], [ret, -12]]
                ],
                [
                    'let*',
                    [
                        [bptr, i64, [load, i64, ['i64->ptr', sl_a], 8]],
                        [mlen, i64, [load, i64, ['i64->ptr', sl_a], 16]],
                        [umode, i64, [load, i64, ['i64->ptr', sl_a], 40]],
                        [rc, i64, ['if', ['==', umode, 1], [call, "rt_pal_munmap_raw", bptr, mlen], 0]]
                    ],
                    [
                        'if',
                        ['==', rc, 0],
                        [
                            progn,
                            ['call-void', "rt_lib_eb_f_update", reg, tc_oid, sidx, 1, 0],
                            [
                                'let',
                                [[sl, ptr, ['i64->ptr', sl_a]]],
                                [store, i64, sl, 0, [shl, gen, 8]],
                                [store, i64, sl, 8, 0],
                                [store, i64, sl, 16, 0],
                                [store, i64, sl, 24, 0],
                                [store, i64, sl, 32, 0],
                                [store, i64, sl, 40, 0],
                                [store, i64, sl, 48, 0]
                            ],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73752]],
                                0,
                                ['-', [load, i64, ['i64->ptr', ['+', tc, 73752]], 0], 1]
                            ],
                            [ret, 0]
                        ]
                    ],
                    [
                        'if',
                        ['!=', quar_p, 0],
                        [
                            progn,
                            ['call-void', "rt_lib_eb_f_update", reg, tc_oid, sidx, 2, 3],
                            [
                                'let',
                                [[sl, ptr, ['i64->ptr', sl_a]]],
                                [store, i64, sl, 0, [shl, gen, 8]],
                                [store, i64, sl, 8, 0],
                                [store, i64, sl, 16, 0],
                                [store, i64, sl, 24, 0],
                                [store, i64, sl, 32, 0],
                                [store, i64, sl, 40, 0],
                                [store, i64, sl, 48, 0]
                            ],
                            [
                                store,
                                i64,
                                ['i64->ptr', ['+', tc, 73752]],
                                0,
                                ['-', [load, i64, ['i64->ptr', ['+', tc, 73752]], 0], 1]
                            ],
                            [ret, -13]
                        ]
                    ],
                    [store, i64, ['i64->ptr', sl_a], 0, ['or', [shl, gen, 8], 3]],
                    ['call-void', "rt_lib_eb_f_update", reg, tc_oid, sidx, 0, 2],
                    [ret, -13]
                ]
            ]
        ]
    ].

%% R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints.
% local
xa_air_rt_pal_ext_bytes_revoke_api() ->
    [
        [
            routine,
            "rt_lib_ext_bytes_pin",
            [[tok, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[tc, i64, [call, "rt_lib_eb_peek_tc"]]],
                ['if', ['or', ['<=', tc, 0], ['<=', tok, 0]], [ret, -12]],
                [
                    'let*',
                    [
                        [sidx, i64, ['and', tok, 4095]],
                        [gen, i64, [shr, tok, 12]],
                        [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                        [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]]
                    ],
                    ['if', ['or', ['==', tptr, 0], ['u>=', sidx, tcap]], [ret, -12]],
                    [
                        'let',
                        [[sl, ptr, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]]]],
                        ['if', ['!=', [load, i64, sl, 0], ['or', [shl, gen, 8], 1]], [ret, -12]],
                        [
                            'let',
                            [[pc, i64, [load, i64, sl, 24]]],
                            ['if', ['==', pc, -1], [ret, -5]],
                            [store, i64, sl, 24, ['+', pc, 1]],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_unpin",
            [[tok, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[tc, i64, [call, "rt_lib_eb_peek_tc"]]],
                ['if', ['or', ['<=', tc, 0], ['<=', tok, 0]], [ret, -12]],
                [
                    'let*',
                    [
                        [sidx, i64, ['and', tok, 4095]],
                        [gen, i64, [shr, tok, 12]],
                        [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                        [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]]
                    ],
                    ['if', ['or', ['==', tptr, 0], ['u>=', sidx, tcap]], [ret, -12]],
                    [
                        'let',
                        [[sl, ptr, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]]]],
                        ['if', ['!=', [load, i64, sl, 0], ['or', [shl, gen, 8], 1]], [ret, -12]],
                        [
                            'let',
                            [[pc, i64, [load, i64, sl, 24]]],
                            ['if', ['==', pc, 0], [ret, -5]],
                            [store, i64, sl, 24, ['-', pc, 1]],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_revoke",
            [[tok, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[tc, i64, [call, "rt_lib_eb_peek_tc"]]],
                ['if', ['<', tc, 0], [ret, -1]],
                ['if', ['==', tc, 0], [ret, -12]],
                ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0], [ret, -10]],
                ['if', ['<=', tok, 0], [ret, -12]],
                [
                    'let*',
                    [
                        [sidx, i64, ['and', tok, 4095]],
                        [gen, i64, [shr, tok, 12]],
                        [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                        [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]]
                    ],
                    ['if', ['or', ['==', tptr, 0], ['u>=', sidx, tcap]], [ret, -12]],
                    [
                        'let*',
                        [[sg, i64, [load, i64, ['i64->ptr', ['+', tptr, [shl, sidx, 6]]], 0]], [st, i64, ['and', sg, 255]]],
                        ['if', ['or', ['!=', [shr, sg, 8], gen], ['and', ['!=', st, 1], ['!=', st, 3]]], [ret, -12]],
                        [tailcall, "rt_lib_eb_revoke_slot", tc, sidx, 0, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_force_revoke_tag",
            [[owner_tag, i64], [flags_raw, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[flags, i64, ['and', flags_raw, 4294967295]]],
                ['if', ['and', ['!=', flags, 0], ['!=', flags, 1]], [ret, -1]],
                [
                    'let',
                    [[tc, i64, [call, "rt_lib_eb_peek_tc"]]],
                    ['if', ['<', tc, 0], [ret, -1]],
                    ['if', ['==', tc, 0], [ret, 0]],
                    ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0], [ret, -10]],
                    [
                        'let',
                        [
                            [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                            [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]],
                            [i, i64, 0],
                            [res, i64, 0]
                        ],
                        ['if', ['==', tptr, 0], [ret, 0]],
                        [
                            while,
                            ['<', i, tcap],
                            [
                                'let*',
                                [[sl, ptr, ['i64->ptr', ['+', tptr, [shl, i, 6]]]], [st, i64, ['and', [load, i64, sl, 0], 255]]],
                                [
                                    'if',
                                    ['and', ['or', ['==', st, 1], ['==', st, 3]], ['==', [load, i64, sl, 32], owner_tag]],
                                    ['if', ['!=', [call, "rt_lib_eb_revoke_slot", tc, i, 1, flags], 0], ['set!', res, -13]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_ext_bytes_force_revoke_thread",
            [[flags_raw, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[flags, i64, ['and', flags_raw, 4294967295]]],
                ['if', ['and', ['!=', flags, 0], ['!=', flags, 1]], [ret, -1]],
                [
                    'let',
                    [[tc, i64, [call, "rt_lib_eb_peek_tc"]]],
                    ['if', ['<', tc, 0], [ret, -1]],
                    ['if', ['==', tc, 0], [ret, 0]],
                    ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0], [ret, -10]],
                    [
                        'let',
                        [
                            [tptr, i64, [load, i64, ['i64->ptr', ['+', tc, 73736]], 0]],
                            [tcap, i64, [load, i64, ['i64->ptr', ['+', tc, 73744]], 0]],
                            [i, i64, 0],
                            [res, i64, 0]
                        ],
                        ['if', ['==', tptr, 0], [ret, 0]],
                        [
                            while,
                            ['<', i, tcap],
                            [
                                'let*',
                                [[sl, ptr, ['i64->ptr', ['+', tptr, [shl, i, 6]]]], [st, i64, ['and', [load, i64, sl, 0], 255]]],
                                [
                                    'if',
                                    ['or', ['==', st, 1], ['==', st, 3]],
                                    ['if', ['!=', [call, "rt_lib_eb_revoke_slot", tc, i, 1, flags], 0], ['set!', res, -13]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ]
    ].

%% No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves.
% local
xa_air_rt_pal_lib_cstr_len_byte() ->
    [
        [
            routine,
            "rt_lib_cstr_len",
            [[p, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', p, 0], [ret, -1]],
            [
                impl,
                [
                    'x86-64',
                    [
                        'let*',
                        [
                            [aligned, i64, ['and', p, -16]],
                            [off, i64, ['and', p, 15]],
                            [vz, [vec, i8, 16], [vbcast, [vec, i8, 16], 0]],
                            [m0, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], ['i64->ptr', aligned], 0], vz]], off]]
                        ],
                        ['if', ['!=', m0, 0], [ret, [ctz, m0]]],
                        [
                            'let',
                            [
                                [n, i64, ['-', 16, off]],
                                [m1, i64, [vmask, [veq, [vload, [vec, i8, 16], ['i64->ptr', aligned], 16], vz]]]
                            ],
                            ['if', ['!=', m1, 0], [ret, ['+', n, [ctz, m1]]]],
                            [
                                'let',
                                [[q, i64, ['+', aligned, 32]]],
                                ['set!', n, ['+', n, 16]],
                                [
                                    'if',
                                    ['!=', ['and', q, 16], 0],
                                    [
                                        progn,
                                        [
                                            'let',
                                            [[m2, i64, [vmask, [veq, [vload, [vec, i8, 16], ['i64->ptr', q], 0], vz]]]],
                                            ['if', ['!=', m2, 0], [ret, ['+', n, [ctz, m2]]]]
                                        ],
                                        ['set!', q, ['+', q, 16]],
                                        ['set!', n, ['+', n, 16]]
                                    ]
                                ],
                                [
                                    while,
                                    ['<', n, 16777216],
                                    [
                                        'let',
                                        [
                                            [v0, [vec, i8, 16], [veq, [vload, [vec, i8, 16], ['i64->ptr', q], 0], vz]],
                                            [v1, [vec, i8, 16], [veq, [vload, [vec, i8, 16], ['i64->ptr', q], 16], vz]]
                                        ],
                                        [
                                            'if',
                                            ['!=', [vmask, [vor, v0, v1]], 0],
                                            [
                                                'let*',
                                                [
                                                    [ma, i64, [vmask, v0]],
                                                    [res, i64, ['if', ['!=', ma, 0], ['+', n, [ctz, ma]], ['+', ['+', n, 16], [ctz, [vmask, v1]]]]]
                                                ],
                                                [ret, ['if', ['<', res, 16777216], res, -1]]
                                            ]
                                        ]
                                    ],
                                    ['set!', q, ['+', q, 32]],
                                    ['set!', n, ['+', n, 32]]
                                ],
                                [ret, -1]
                            ]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[n, i64, 0]],
                        [
                            while,
                            ['<', n, 16777216],
                            ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', p, n]], 0]], 0], [ret, n]],
                            ['set!', n, ['+', n, 1]]
                        ],
                        [ret, -1]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_cstr_find_byte_raw",
            [[sp, ptr], [pos, i64], [slen, i64], [target, i64]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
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
                                [vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                                [m0, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vt]]]
                            ],
                            ['if', ['!=', m0, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m0]], 3]]]],
                            ['set!', pos, ['+', pos, 16]],
                            [
                                while,
                                ['<=', ['+', pos, 32], slen],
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
                                ['<=', ['+', pos, 16], slen],
                                [
                                    'let',
                                    [[m1, i64, [vmask, [veq, [vload, [vec, i8, 16], sp, pos], vt]]]],
                                    ['if', ['!=', m1, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m1]], 3]]]],
                                    ['set!', pos, ['+', pos, 16]]
                                ]
                            ],
                            [
                                'if',
                                ['<', pos, slen],
                                [
                                    'let*',
                                    [
                                        [tpos, i64, ['-', slen, 16]],
                                        [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, tpos], vt]], ['-', pos, tpos]]]
                                    ],
                                    ['if', ['!=', mt, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, mt]], 3]]]]
                                ]
                            ],
                            [ret, ['i64->val', -8]]
                        ]
                    ],
                    [
                        'if',
                        ['>=', slen, 16],
                        [
                            'let*',
                            [
                                [tpos, i64, ['-', slen, 16]],
                                [vt, [vec, i8, 16], [vbcast, [vec, i8, 16], target]],
                                [mt, i64, [shr, [vmask, [veq, [vload, [vec, i8, 16], sp, tpos], vt]], ['-', pos, tpos]]]
                            ],
                            ['if', ['!=', mt, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, mt]], 3]]]],
                            [ret, ['i64->val', -8]]
                        ]
                    ],
                    [
                        while,
                        ['<', pos, slen],
                        ['if', ['==', [zext, i64, [load, i8, sp, pos]], target], [ret, ['fix-word', [shl, pos, 3]]]],
                        ['set!', pos, ['+', pos, 1]]
                    ],
                    [ret, ['i64->val', -8]]
                ],
                [
                    portable,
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
    ].

%% No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings.
% local
xa_air_rt_pal_lib_cstr_find() ->
    [
        [
            routine,
            "rt_lib_cstr_find_multi",
            [[hp, ptr], [hlen, i64], [np, ptr], [nlen, i64], [si, i64]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[lim, i64, ['-', hlen, nlen]]],
                ['if', ['>', si, lim], [ret, ['i64->val', -8]]],
                [
                    'let',
                    [
                        [last, i64, ['-', nlen, 1]],
                        [c0, i64, [zext, i64, [load, i8, np, 0]]],
                        [cl, i64, [zext, i64, [load, i8, np, ['-', nlen, 1]]]]
                    ],
                    [
                        impl,
                        [
                            'x86-64',
                            [
                                'if',
                                ['<=', ['+', si, 15], lim],
                                [
                                    'let',
                                    [
                                        [vc0, [vec, i8, 16], [vbcast, [vec, i8, 16], c0]],
                                        [vcl, [vec, i8, 16], [vbcast, [vec, i8, 16], cl]]
                                    ],
                                    [
                                        while,
                                        ['<=', ['+', si, 15], lim],
                                        [
                                            'let',
                                            [
                                                [
                                                    m,
                                                    i64,
                                                    [
                                                        'and',
                                                        [vmask, [veq, [vload, [vec, i8, 16], hp, si], vc0]],
                                                        [vmask, [veq, [vload, [vec, i8, 16], hp, ['+', si, last]], vcl]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                while,
                                                ['!=', m, 0],
                                                [
                                                    'let',
                                                    [[cand, i64, ['+', si, [ctz, m]]]],
                                                    ['if', ['==', nlen, 2], [ret, ['fix-word', [shl, cand, 3]]]],
                                                    [
                                                        'let',
                                                        [[ok, i64, 1], [k, i64, 1]],
                                                        [
                                                            while,
                                                            ['<=', ['+', k, 8], last],
                                                            [
                                                                'if',
                                                                ['!=', [load, i64, hp, ['+', cand, k]], [load, i64, np, k]],
                                                                [progn, ['set!', ok, 0], [break]]
                                                            ],
                                                            ['set!', k, ['+', k, 8]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['!=', ok, 0],
                                                            [
                                                                while,
                                                                ['<', k, last],
                                                                [
                                                                    'if',
                                                                    ['!=', [zext, i64, [load, i8, hp, ['+', cand, k]]], [zext, i64, [load, i8, np, k]]],
                                                                    [progn, ['set!', ok, 0], [break]]
                                                                ],
                                                                ['set!', k, ['+', k, 1]]
                                                            ]
                                                        ],
                                                        ['if', ['!=', ok, 0], [ret, ['fix-word', [shl, cand, 3]]]]
                                                    ]
                                                ],
                                                ['set!', m, ['and', m, ['-', m, 1]]]
                                            ]
                                        ],
                                        ['set!', si, ['+', si, 16]]
                                    ]
                                ]
                            ]
                        ],
                        [portable, [progn]]
                    ],
                    [
                        while,
                        ['<=', si, lim],
                        [
                            'if',
                            [
                                'and',
                                ['==', [zext, i64, [load, i8, hp, si]], c0],
                                ['==', [zext, i64, [load, i8, hp, ['+', si, last]]], cl]
                            ],
                            [
                                progn,
                                ['if', ['==', nlen, 2], [ret, ['fix-word', [shl, si, 3]]]],
                                [
                                    'let',
                                    [[ok, i64, 1], [k, i64, 1]],
                                    [
                                        while,
                                        ['<=', ['+', k, 8], last],
                                        ['if', ['!=', [load, i64, hp, ['+', si, k]], [load, i64, np, k]], [progn, ['set!', ok, 0], [break]]],
                                        ['set!', k, ['+', k, 8]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ok, 0],
                                        [
                                            while,
                                            ['<', k, last],
                                            [
                                                'if',
                                                ['!=', [zext, i64, [load, i8, hp, ['+', si, k]]], [zext, i64, [load, i8, np, k]]],
                                                [progn, ['set!', ok, 0], [break]]
                                            ],
                                            ['set!', k, ['+', k, 1]]
                                        ]
                                    ],
                                    ['if', ['!=', ok, 0], [ret, ['fix-word', [shl, si, 3]]]]
                                ]
                            ]
                        ],
                        ['set!', si, ['+', si, 1]]
                    ],
                    [ret, ['i64->val', -8]]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_cstr_find",
            [[hay, val], [needle, val], [start, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[wh, i64, ['val->i64', hay]], [wn, i64, ['val->i64', needle]], [ws, i64, ['val->i64', start]]],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ['xor', wh, 2], ['xor', wn, 2]], ws], 7], 0],
                    [ret, ['i64->val', 15]]
                ],
                [
                    'let*',
                    [
                        [hlen, i64, [load, i64, ['i64->ptr', wh], 6]],
                        [nlen, i64, [load, i64, ['i64->ptr', wn], 6]],
                        [si, i64, [sar, ws, 3]]
                    ],
                    ['if', ['<', si, 0], ['set!', si, 0]],
                    [
                        'if',
                        ['==', nlen, 0],
                        [ret, ['if', ['>', si, hlen], ['i64->val', -8], ['fix-word', [shl, si, 3]]]]
                    ],
                    [
                        'let*',
                        [
                            [hh, i64, [load, i64, ['i64->ptr', wh], -2]],
                            [nh, i64, [load, i64, ['i64->ptr', wn], -2]],
                            [hp, ptr, ['i64->ptr', ['if', ['<', hh, 0], [load, i64, ['i64->ptr', wh], 14], ['+', wh, 14]]]],
                            [np, ptr, ['i64->ptr', ['if', ['<', nh, 0], [load, i64, ['i64->ptr', wn], 14], ['+', wn, 14]]]]
                        ],
                        [
                            'if',
                            ['==', nlen, 1],
                            [
                                progn,
                                ['if', ['>=', si, hlen], [ret, ['i64->val', -8]]],
                                [tailcall, "rt_lib_cstr_find_byte_raw", hp, si, hlen, [zext, i64, [load, i8, np, 0]]]
                            ]
                        ],
                        [tailcall, "rt_lib_cstr_find_multi", hp, hlen, np, nlen, si]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_cstr_eq_at",
            [[s, val], [idx, val], [sub, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wsub, i64, ['val->i64', sub]], [wi, i64, ['val->i64', idx]]],
                [
                    'if',
                    ['!=', ['and', ['or', ['or', ['xor', ws, 2], ['xor', wsub, 2]], wi], 7], 0],
                    [ret, ['i64->val', 15]]
                ],
                [
                    'let*',
                    [
                        [i, i64, [sar, wi, 3]],
                        [slen, i64, [load, i64, ['i64->ptr', ws], 6]],
                        [n, i64, [load, i64, ['i64->ptr', wsub], 6]]
                    ],
                    ['if', ['or', ['<', slen, n], ['u>', i, ['-', slen, n]]], [ret, [nil]]],
                    [
                        'let*',
                        [
                            [tv, val, [load, val, ['i64->ptr', ['sym-addr', "rt_val_t"]], 0]],
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [bh, i64, [load, i64, ['i64->ptr', wsub], -2]],
                            [
                                a,
                                ptr,
                                ['i64->ptr', ['+', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]], i]]
                            ],
                            [b, ptr, ['i64->ptr', ['if', ['<', bh, 0], [load, i64, ['i64->ptr', wsub], 14], ['+', wsub, 14]]]]
                        ],
                        [
                            'if',
                            ['<', n, 16],
                            [
                                progn,
                                [
                                    'if',
                                    ['>=', n, 8],
                                    [
                                        ret,
                                        [
                                            select,
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [load, i64, a, 0], [load, i64, b, 0]],
                                                    ['xor', [load, i64, a, ['-', n, 8]], [load, i64, b, ['-', n, 8]]]
                                                ],
                                                0
                                            ],
                                            tv,
                                            [nil]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', n, 4],
                                    [
                                        ret,
                                        [
                                            select,
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [zext, i64, [load, i32, a, 0]], [zext, i64, [load, i32, b, 0]]],
                                                    ['xor', [zext, i64, [load, i32, a, ['-', n, 4]]], [zext, i64, [load, i32, b, ['-', n, 4]]]]
                                                ],
                                                0
                                            ],
                                            tv,
                                            [nil]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>=', n, 2],
                                    [
                                        ret,
                                        [
                                            select,
                                            [
                                                '==',
                                                [
                                                    'or',
                                                    ['xor', [zext, i64, [load, i16, a, 0]], [zext, i64, [load, i16, b, 0]]],
                                                    ['xor', [zext, i64, [load, i16, a, ['-', n, 2]]], [zext, i64, [load, i16, b, ['-', n, 2]]]]
                                                ],
                                                0
                                            ],
                                            tv,
                                            [nil]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', n, 1],
                                    [ret, [select, ['==', [zext, i64, [load, i8, a, 0]], [zext, i64, [load, i8, b, 0]]], tv, [nil]]]
                                ],
                                [ret, tv]
                            ]
                        ],
                        [
                            'let',
                            [[k, i64, 0]],
                            [
                                impl,
                                [
                                    'x86-64',
                                    [
                                        while,
                                        ['<=', ['+', k, 16], n],
                                        [
                                            'if',
                                            ['!=', [vmask, [veq, [vload, [vec, i8, 16], a, k], [vload, [vec, i8, 16], b, k]]], 65535],
                                            [ret, [nil]]
                                        ],
                                        ['set!', k, ['+', k, 16]]
                                    ],
                                    [
                                        'if',
                                        [
                                            '!=',
                                            [vmask, [veq, [vload, [vec, i8, 16], a, ['-', n, 16]], [vload, [vec, i8, 16], b, ['-', n, 16]]]],
                                            65535
                                        ],
                                        [ret, [nil]]
                                    ],
                                    [ret, tv]
                                ],
                                [
                                    portable,
                                    [
                                        while,
                                        ['<=', ['+', k, 8], n],
                                        ['if', ['!=', [load, i64, a, k], [load, i64, b, k]], [ret, [nil]]],
                                        ['set!', k, ['+', k, 8]]
                                    ],
                                    [
                                        while,
                                        ['<', k, n],
                                        ['if', ['!=', [zext, i64, [load, i8, a, k]], [zext, i64, [load, i8, b, k]]], [ret, [nil]]],
                                        ['set!', k, ['+', k, 1]]
                                    ],
                                    [ret, tv]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves.
% local
xa_air_rt_pal_lib_cstr_scan() ->
    [
        [
            routine,
            "rt_lib_cstr_find_byte",
            [[s, val], [start, val], [byte_v, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]], [wb, i64, ['val->i64', byte_v]]],
                ['if', ['!=', ['and', ['or', ['xor', ws, 2], ['or', wstart, wb]], 7], 0], [ret, ['i64->val', 15]]],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['<', pos, 0], [ret, ['i64->val', 15]]],
                    ['if', ['>=', pos, slen], [ret, ['i64->val', -8]]],
                    [
                        'let*',
                        [
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [sp, ptr, ['i64->ptr', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]]]]
                        ],
                        [tailcall, "rt_lib_cstr_find_byte_raw", sp, pos, slen, ['and', [sar, wb, 3], 255]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_cstr_find_byte_in",
            [[s, val], [start, val], ['end', val], [ch, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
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
                    [ret, ['i64->val', 15]]
                ],
                [
                    'let*',
                    [[n, i64, [load, i64, ['i64->ptr', ws], 6]], [lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                    ['if', ['<', hi, 0], ['set!', hi, 0]],
                    ['if', ['>', hi, n], ['set!', hi, n]],
                    ['if', ['<', lo, 0], ['set!', lo, 0]],
                    ['if', ['>', lo, hi], ['set!', lo, hi]],
                    ['if', ['==', lo, hi], [ret, ['i64->val', -8]]],
                    [
                        'let*',
                        [
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [sp, ptr, ['i64->ptr', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]]]]
                        ],
                        [tailcall, "rt_lib_cstr_find_byte_raw", sp, lo, hi, ['and', [sar, wch, 3], 255]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_lib_cstr_skip_ws",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                ['if', ['!=', ['and', ['or', ['xor', ws, 2], wstart], 7], 0], [ret, ['i64->val', 15]]],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['<', pos, 0], [ret, ['i64->val', 15]]],
                    ['if', ['>=', pos, slen], [ret, ['fix-word', [shl, slen, 3]]]],
                    [
                        'let*',
                        [
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [sp, ptr, ['i64->ptr', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]]]]
                        ],
                        [
                            while,
                            ['<', pos, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                [
                                    'if',
                                    ['and', ['!=', c, 32], ['and', ['!=', c, 9], ['and', ['!=', c, 10], ['!=', c, 13]]]],
                                    [ret, ['fix-word', [shl, pos, 3]]]
                                ]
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
            "rt_lib_cstr_find_json_special",
            [[s, val], [start, val], ['end', val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [a, i64, ['val->i64', start]], [b, i64, ['val->i64', 'end']]],
                ['if', ['!=', ['and', ['or', ['xor', ws, 2], ['or', a, b]], 7], 0], [ret, ['i64->val', 15]]],
                [
                    'let*',
                    [[n, i64, [load, i64, ['i64->ptr', ws], 6]], [lo, i64, [sar, a, 3]], [hi, i64, [sar, b, 3]]],
                    ['if', ['<', hi, 0], ['set!', hi, 0]],
                    ['if', ['>', hi, n], ['set!', hi, n]],
                    ['if', ['<', lo, 0], ['set!', lo, 0]],
                    ['if', ['>', lo, hi], ['set!', lo, hi]],
                    ['if', ['==', lo, hi], [ret, ['fix-word', [shl, hi, 3]]]],
                    [
                        'let*',
                        [
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [sp, ptr, ['i64->ptr', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]]]]
                        ],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['<=', ['+', lo, 16], hi],
                                    [
                                        'let',
                                        [
                                            [v32, [vec, i8, 16], [vbcast, [vec, i8, 16], 32]],
                                            [vq, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [vs, [vec, i8, 16], [vbcast, [vec, i8, 16], 92]]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', lo, 16], hi],
                                            [
                                                'let*',
                                                [
                                                    [w, [vec, i8, 16], [vload, [vec, i8, 16], sp, lo]],
                                                    [m, i64, [vmask, [vor, [vgt, v32, w], [vor, [veq, w, vq], [veq, w, vs]]]]]
                                                ],
                                                ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', lo, [ctz, m]], 3]]]]
                                            ],
                                            ['set!', lo, ['+', lo, 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [portable, [progn]]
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
            "rt_lib_cstr_find_html_special",
            [[s, val], [start, val]],
            '->',
            [val],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ws, i64, ['val->i64', s]], [wstart, i64, ['val->i64', start]]],
                ['if', ['!=', ['and', ['or', ['xor', ws, 2], wstart], 7], 0], [ret, ['i64->val', 15]]],
                [
                    'let',
                    [[pos, i64, [sar, wstart, 3]], [slen, i64, [load, i64, ['i64->ptr', ws], 6]]],
                    ['if', ['<', pos, 0], ['set!', pos, 0]],
                    ['if', ['>=', pos, slen], [ret, ['i64->val', -8]]],
                    [
                        'let*',
                        [
                            [sh, i64, [load, i64, ['i64->ptr', ws], -2]],
                            [sp, ptr, ['i64->ptr', ['if', ['<', sh, 0], [load, i64, ['i64->ptr', ws], 14], ['+', ws, 14]]]]
                        ],
                        [
                            impl,
                            [
                                'x86-64',
                                [
                                    'if',
                                    ['<=', ['+', pos, 16], slen],
                                    [
                                        'let',
                                        [
                                            [k34, [vec, i8, 16], [vbcast, [vec, i8, 16], 34]],
                                            [k1, [vec, i8, 16], [vbcast, [vec, i8, 16], 1]],
                                            [k39, [vec, i8, 16], [vbcast, [vec, i8, 16], 39]],
                                            [k2, [vec, i8, 16], [vbcast, [vec, i8, 16], 2]],
                                            [k62, [vec, i8, 16], [vbcast, [vec, i8, 16], 62]]
                                        ],
                                        [
                                            while,
                                            ['<=', ['+', pos, 16], slen],
                                            [
                                                'let*',
                                                [
                                                    [v, [vec, i8, 16], [vload, [vec, i8, 16], sp, pos]],
                                                    [m, i64, [vmask, [vor, [veq, v, k34], [vor, [veq, [vor, v, k1], k39], [veq, [vor, v, k2], k62]]]]]
                                                ],
                                                ['if', ['!=', m, 0], [ret, ['fix-word', [shl, ['+', pos, [ctz, m]], 3]]]]
                                            ],
                                            ['set!', pos, ['+', pos, 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [portable, [progn]]
                        ],
                        [
                            while,
                            ['<', pos, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, sp, pos]]]],
                                [
                                    'if',
                                    ['or', ['==', c, 34], ['==', ['or', c, 1], 39], ['==', ['or', c, 2], 62]],
                                    [ret, ['fix-word', [shl, pos, 3]]]
                                ]
                            ],
                            ['set!', pos, ['+', pos, 1]]
                        ],
                        [ret, ['i64->val', -8]]
                    ]
                ]
            ]
        ]
    ].

%% Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error).
xa_air_rt_pal_lib_routines() ->
    _Th1 = xa_air_rt_pal_lib_shutdown_and_error(),
    _Th2 = xa_append_fast(xa_air_rt_pal_lib_cstr_scan(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_lib_cstr_find(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_lib_cstr_len_byte(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke_api(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_pal_ext_bytes_reg(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_pal_ext_bytes_va_rel(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_pal_ext_bytes_va(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_pal_ext_bytes_core(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_pal_ffi_handles_ctl(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_pal_ffi_handles_rw(), _Th11),
    _Th13 = xa_append_fast(xa_air_rt_pal_lib_stop_threads(), _Th12),
    _Th14 = xa_append_fast(xa_air_rt_pal_lib_stop_pool(), _Th13),
    _Th15 = xa_append_fast(xa_air_rt_pal_lib_reap_and_free(), _Th14),
    _Th16 = xa_append_fast(xa_air_rt_pal_lib_wake_and_evict(), _Th15),
    _Th17 = xa_append_fast(xa_air_rt_pal_lib_detach_and_stop_check(), _Th16),
    _Th18 = xa_append_fast(xa_air_rt_pal_lib_init_and_attach(), _Th17),
    _Th19 = xa_append_fast(xa_air_rt_pal_lib_init_and_rollback(), _Th18),
    _Th20 = xa_append_fast(xa_air_rt_pal_lib_thread_contexts(), _Th19),
    _Th21 = xa_append_fast(xa_air_rt_pal_lib_messages_and_actors(), _Th20),
    xa_append_fast(xa_air_rt_pal_lib_lifecycle_state(), _Th21).

%% Provide fd I/O and normalize path and fd stat results.
% local
xa_air_rt_pal_fs_file_io() ->
    [
        [
            routine,
            "rt_pal_open",
            [[path, i64], [pal_flags, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[os_fl, i64, [call, "rt_pal_map_open_flags", pal_flags]]],
                [
                    impl,
                    [
                        apple,
                        [
                            'let',
                            [[fd, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "open", 2, path, os_fl, mode]]]]],
                            ['if', ['<', fd, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, fd]
                        ]
                    ],
                    [portable, [ret, [sys, openat, -100, path, os_fl, mode]]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_close",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "close", 0, fd]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, close, fd]]]
            ]
        ],
        [
            routine,
            "rt_pal_read",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, ['call-ext-raw', "read", 0, fd, buf, n]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, read, fd, buf, n]]]
            ]
        ],
        [
            routine,
            "rt_pal_write",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, ['call-ext-raw', "write", 0, fd, buf, n]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, write, fd, buf, n]]]
            ]
        ],
        [
            routine,
            "rt_pal_stat",
            [[path, i64], [nofollow, i64], [out_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [sb_i, i64, ['ptr->i64', [alloca, 160]]],
                            [
                                rc,
                                i64,
                                [
                                    'if',
                                    ['!=', nofollow, 0],
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "lstat", 0, path, sb_i]]],
                                    [sext, i64, [trunc, i32, ['call-ext-raw', "stat", 0, path, sb_i]]]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let*',
                            [
                                [sbp, ptr, ['i64->ptr', sb_i]],
                                [out, ptr, ['i64->ptr', out_i]],
                                [sdev, i64, [zext, i64, [load, i32, sbp, 0]]]
                            ],
                            [store, i32, out, 0, [zext, i32, [load, i16, sbp, 4]]],
                            [store, i32, out, 4, [trunc, i32, 0]],
                            [store, i64, out, 8, [load, i64, sbp, 96]],
                            [store, i64, out, 16, [load, i64, sbp, 48]],
                            [store, i64, out, 24, [load, i64, sbp, 56]],
                            [store, i64, out, 32, [load, i64, sbp, 8]],
                            [store, i64, out, 40, ['or', [shl, ['and', [shr, sdev, 24], 255], 32], ['and', sdev, 16777215]]],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[tmp, ptr, [alloca, 48]], [rc, i64, [call, "rt_w1s_stat_path", path, nofollow, tmp]]],
                        ['if', ['!=', rc, 0], [ret, rc]],
                        [
                            'let',
                            [[out, ptr, ['i64->ptr', out_i]]],
                            [store, i32, out, 0, [trunc, i32, [load, i64, tmp, 0]]],
                            [store, i32, out, 4, [trunc, i32, 0]],
                            [store, i64, out, 8, [load, i64, tmp, 8]],
                            [store, i64, out, 16, [load, i64, tmp, 16]],
                            [store, i64, out, 24, 0],
                            [store, i64, out, 32, [load, i64, tmp, 24]],
                            [store, i64, out, 40, [load, i64, tmp, 32]],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_fstat",
            [[fd, i64], [out_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [sb_i, i64, ['ptr->i64', [alloca, 160]]],
                            [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fstat", 0, fd, sb_i]]]]
                        ],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let*',
                            [
                                [sbp, ptr, ['i64->ptr', sb_i]],
                                [out, ptr, ['i64->ptr', out_i]],
                                [sdev, i64, [zext, i64, [load, i32, sbp, 0]]]
                            ],
                            [store, i32, out, 0, [zext, i32, [load, i16, sbp, 4]]],
                            [store, i32, out, 4, [trunc, i32, 0]],
                            [store, i64, out, 8, [load, i64, sbp, 96]],
                            [store, i64, out, 16, [load, i64, sbp, 48]],
                            [store, i64, out, 24, [load, i64, sbp, 56]],
                            [store, i64, out, 32, [load, i64, sbp, 8]],
                            [store, i64, out, 40, ['or', [shl, ['and', [shr, sdev, 24], 255], 32], ['and', sdev, 16777215]]],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[tmp, ptr, [alloca, 48]], [rc, i64, [call, "rt_w1s_stat_fd", fd, tmp]]],
                        ['if', ['!=', rc, 0], [ret, rc]],
                        [
                            'let',
                            [[out, ptr, ['i64->ptr', out_i]]],
                            [store, i32, out, 0, [trunc, i32, [load, i64, tmp, 0]]],
                            [store, i32, out, 4, [trunc, i32, 0]],
                            [store, i64, out, 8, [load, i64, tmp, 8]],
                            [store, i64, out, 16, [load, i64, tmp, 16]],
                            [store, i64, out, 24, 0],
                            [store, i64, out, 32, [load, i64, tmp, 24]],
                            [store, i64, out, 40, [load, i64, tmp, 32]],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Wrap path operations and descriptor flag changes in the PAL ABI.
% local
xa_air_rt_pal_fs_paths_and_flags() ->
    [
        [
            routine,
            "rt_pal_mkdir",
            [[path, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "mkdir", 0, path, mode]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, mkdirat, -100, path, mode]]]
            ]
        ],
        [
            routine,
            "rt_pal_unlink",
            [[path, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "unlink", 0, path]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, unlinkat, -100, path, 0]]]
            ]
        ],
        [
            routine,
            "rt_pal_rename",
            [[src, i64], [dst, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "rename", 0, src, dst]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, renameat, -100, src, -100, dst]]]
            ]
        ],
        [
            routine,
            "rt_pal_readlink",
            [[path, i64], [buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, ['call-ext-raw', "readlink", 0, path, buf, buflen]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, rc]
                    ]
                ],
                [portable, [ret, [sys, readlinkat, -100, path, buf, buflen]]]
            ]
        ],
        [
            routine,
            "rt_pal_getcwd",
            [[buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[p, i64, ['call-ext-raw', "getcwd", 0, buf, buflen]]],
                        ['if', ['==', p, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let',
                            [[n, i64, 0]],
                            [
                                while,
                                ['and', ['<', n, buflen], ['!=', [zext, i64, [load, i8, ['i64->ptr', ['+', buf, n]], 0]], 0]],
                                ['set!', n, ['+', n, 1]]
                            ],
                            [ret, ['+', n, 1]]
                        ]
                    ]
                ],
                [portable, [ret, [sys, getcwd, buf, buflen]]]
            ]
        ],
        [
            routine,
            "rt_pal_chmod",
            [[path, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "chmod", 0, path, mode]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, fchmodat, -100, path, mode, 0]]]
            ]
        ],
        [
            routine,
            "rt_pal_fcntl_nonblock",
            [[fd, i64], [on, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[fl, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 3]]]]],
                        ['if', ['<', fl, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let*',
                            [
                                [nfl, i64, ['if', ['!=', on, 0], ['or', fl, 4], ['and', fl, -5]]],
                                [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 4, nfl]]]]
                            ],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[fl, i64, [sys, fcntl, fd, 3, 0]]],
                        ['if', ['<', fl, 0], [ret, fl]],
                        [
                            'let',
                            [[nfl, i64, ['if', ['!=', on, 0], ['or', fl, 2048], ['and', fl, -2049]]]],
                            [ret, [sys, fcntl, fd, 4, nfl]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_fcntl_cloexec",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "fcntl", 2, fd, 2, 1]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [ret, 0]
                    ]
                ],
                [portable, [ret, [sys, fcntl, fd, 2, 1]]]
            ]
        ]
    ].

%% Provide clocks, RNG, exit, pipes, and executable path lookup.
% local
xa_air_rt_pal_fs_process_basics() ->
    [
        [
            routine,
            "rt_pal_clock_ns",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [ts_i, i64, ['ptr->i64', [alloca, 16]]],
                            [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "clock_gettime", 0, 6, ts_i]]]]
                        ],
                        ['if', ['<', rc, 0], [ret, 0]],
                        [
                            'let',
                            [[ts, ptr, ['i64->ptr', ts_i]]],
                            [ret, ['+', ['*', [load, i64, ts, 0], 1000000000], [load, i64, ts, 8]]]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[ts, ptr, [alloca, 16]], ['_rc', i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]]],
                        [ret, ['+', ['*', [load, i64, ts, 0], 1000000000], [load, i64, ts, 8]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_nanosleep",
            [[ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', ns, 0], [ret, 0]],
            [
                'let*',
                [[ts_i, i64, ['ptr->i64', [alloca, 16]]], [ts, ptr, ['i64->ptr', ts_i]]],
                [store, i64, ts, 0, [sdiv, ns, 1000000000]],
                [store, i64, ts, 8, [srem, ns, 1000000000]],
                [
                    impl,
                    [
                        apple,
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "nanosleep", 0, ts_i, 0]]]]],
                            ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                            [ret, 0]
                        ]
                    ],
                    [portable, [ret, [sys, nanosleep, ts_i, 0]]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_getrandom",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, ['call-ext-raw-void', "arc4random_buf", 0, buf, n], [ret, n]],
                [portable, [ret, [sys, getrandom, buf, n, 0]]]
            ]
        ],
        [
            routine,
            "rt_pal_exit",
            [[code, i64]],
            '->',
            nil,
            [attrs, noguard],
            [impl, [apple, ['call-ext-raw-void', "_exit", 0, code]], [portable, ['sys-void', exit_group, code]]]
        ],
        [
            routine,
            "rt_pal_pipe",
            [[fds_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "pipe", 0, fds_ptr]]]]],
                        ['if', ['<', rc, 0], [tailcall, "rt_pal_neg_errno"]],
                        [
                            'let',
                            [
                                [rfd, i64, [sext, i64, [load, i32, ['i64->ptr', fds_ptr], 0]]],
                                [wfd, i64, [sext, i64, [load, i32, ['i64->ptr', fds_ptr], 4]]]
                            ],
                            ['call-void', "rt_pal_fcntl_cloexec", rfd],
                            ['call-void', "rt_pal_fcntl_cloexec", wfd],
                            [ret, 0]
                        ]
                    ]
                ],
                [portable, [ret, [sys, pipe2, fds_ptr, 524288]]]
            ]
        ],
        [
            routine,
            "rt_pal_self_exe",
            [[buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [[sz_i, i64, ['ptr->i64', [alloca, 8]]]],
                        [store, i32, ['i64->ptr', sz_i], 0, [trunc, i32, buflen]],
                        [
                            'let',
                            [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "_NSGetExecutablePath", 0, buf, sz_i]]]]],
                            ['if', ['!=', rc, 0], [ret, -34]],
                            [
                                'let',
                                [[n, i64, 0]],
                                [
                                    while,
                                    ['and', ['<', n, buflen], ['!=', [zext, i64, [load, i8, ['i64->ptr', ['+', buf, n]], 0]], 0]],
                                    ['set!', n, ['+', n, 1]]
                                ],
                                [ret, n]
                            ]
                        ]
                    ]
                ],
                [ios, [ret, -38]],
                ['ios-sim', [ret, -38]],
                [portable, [ret, -38]]
            ]
        ]
    ].

%% Enumerate directory entries through the native filesystem ABI.
% local
xa_air_rt_pal_fs_directory_list() ->
    [
        [
            routine,
            "rt_pal_dir_list",
            [[path_cstr, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [[dirp, i64, ['call-ext-raw', "opendir", 0, path_cstr]]],
                        ['if', ['==', dirp, 0], [ret, [nil]]],
                        [
                            'let',
                            [[buf, i64, [sys, mmap, 0, 65536, 3, 34, -1, 0]], [cap, i64, 65536], [used, i64, 0], [oom, i64, 0]],
                            [
                                'if',
                                ['or', ['<=', buf, 0], ['u>', buf, -4096]],
                                [progn, ['call-ext-raw-void', "closedir", 0, dirp], ['call-void', "rt_gc_oom"], [ret, [nil]]]
                            ],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let',
                                    [[ent, i64, ['call-ext-raw', "readdir", 0, dirp]]],
                                    ['if', ['==', ent, 0], [break]],
                                    [
                                        'let*',
                                        [
                                            [namlen, i64, [zext, i64, [load, i16, ['i64->ptr', ent], 18]]],
                                            [name_p, i64, ['+', ent, 21]],
                                            [skip, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['==', namlen, 1],
                                            ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 0]], 46], ['set!', skip, 1]]
                                        ],
                                        [
                                            'if',
                                            ['==', namlen, 2],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 0]], 46],
                                                    ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 1]], 46]
                                                ],
                                                ['set!', skip, 1]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', skip, 0],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['u>', ['+', ['+', used, namlen], 2], cap],
                                                    [
                                                        'let',
                                                        [[nb, i64, [sys, mmap, 0, [shl, cap, 1], 3, 34, -1, 0]]],
                                                        ['if', ['or', ['<=', nb, 0], ['u>', nb, -4096]], [progn, ['set!', oom, 1], [break]]],
                                                        [memcpy, ['i64->ptr', nb], ['i64->ptr', buf], used],
                                                        ['sys-void', munmap, buf, cap],
                                                        ['set!', buf, nb],
                                                        ['set!', cap, [shl, cap, 1]]
                                                    ]
                                                ],
                                                [store, i16, ['i64->ptr', ['+', buf, used]], 0, [trunc, i16, namlen]],
                                                [
                                                    'if',
                                                    ['>', namlen, 0],
                                                    [memcpy, ['i64->ptr', ['+', ['+', buf, used], 2]], ['i64->ptr', name_p], namlen]
                                                ],
                                                ['set!', used, ['+', ['+', used, namlen], 2]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['call-ext-raw-void', "closedir", 0, dirp],
                            [
                                'if',
                                ['!=', oom, 0],
                                [progn, ['sys-void', munmap, buf, cap], ['call-void', "rt_gc_oom"], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[tc, i64, ['tc-load', base]], [acc, val, [nil]], [off, i64, 0]],
                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, cap],
                                [
                                    while,
                                    ['<', off, used],
                                    [
                                        'let*',
                                        [
                                            [nl, i64, [zext, i64, [load, i16, ['i64->ptr', ['+', buf, off]], 0]]],
                                            [s, val, [call, "rt_str_alloc", nl]],
                                            [dst, i64, ['+', ['-', ['val->i64', s], 2], 16]]
                                        ],
                                        ['if', ['>', nl, 0], [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', ['+', buf, off], 2]], nl]],
                                        ['set!', acc, [call, "rt_b_cons", s, acc]],
                                        ['set!', off, ['+', ['+', off, nl], 2]]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                ['sys-void', munmap, buf, cap],
                                [ret, acc]
                            ]
                        ]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ]
    ].

%% Provide process spawning and PATH-based executable lookup.
% local
xa_air_rt_pal_fs_spawn() ->
    [
        [
            routine,
            "rt_pal_posix_spawn",
            [[pid_out, i64], [path, i64], [file_actions, i64], [attrp, i64], [argv, i64], [envp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [
                            [
                                rc,
                                i64,
                                [
                                    sext,
                                    i64,
                                    [trunc, i32, ['call-ext-raw', "posix_spawn", 0, pid_out, path, file_actions, attrp, argv, envp]]
                                ]
                            ]
                        ],
                        ['if', ['!=', rc, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc]]]],
                        [ret, 0]
                    ]
                ],
                [ios, [ret, -38]],
                ['ios-sim', [ret, -38]],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_spawn_exec",
            [[path, i64], [argv, i64], [envp, i64], [in_fd, i64], [out_fd, i64], [err_fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let*',
                        [
                            [attr_i, i64, ['ptr->i64', [alloca, 8]]],
                            [fa_i, i64, ['ptr->i64', [alloca, 8]]],
                            [sigset_i, i64, ['ptr->i64', [alloca, 8]]],
                            [pid_i, i64, ['ptr->i64', [alloca, 8]]],
                            [rc1, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "posix_spawnattr_init", 0, attr_i]]]]
                        ],
                        ['if', ['!=', rc1, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc1]]]],
                        ['call-ext-raw-void', "posix_spawnattr_setflags", 0, attr_i, 16388],
                        [store, i32, ['i64->ptr', sigset_i], 0, [trunc, i32, 16781312]],
                        ['call-ext-raw-void', "posix_spawnattr_setsigdefault", 0, attr_i, sigset_i],
                        [
                            'let',
                            [[rc2, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "posix_spawn_file_actions_init", 0, fa_i]]]]],
                            [
                                'if',
                                ['!=', rc2, 0],
                                [
                                    progn,
                                    ['call-ext-raw-void', "posix_spawnattr_destroy", 0, attr_i],
                                    [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc2]]]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['>=', in_fd, 0], ['!=', in_fd, 0]],
                                ['call-ext-raw-void', "posix_spawn_file_actions_adddup2", 0, fa_i, in_fd, 0],
                                ['call-ext-raw-void', "posix_spawn_file_actions_addinherit_np", 0, fa_i, 0]
                            ],
                            [
                                'if',
                                ['and', ['>=', out_fd, 0], ['!=', out_fd, 1]],
                                ['call-ext-raw-void', "posix_spawn_file_actions_adddup2", 0, fa_i, out_fd, 1],
                                ['call-ext-raw-void', "posix_spawn_file_actions_addinherit_np", 0, fa_i, 1]
                            ],
                            [
                                'if',
                                ['and', ['>=', err_fd, 0], ['!=', err_fd, 2]],
                                ['call-ext-raw-void', "posix_spawn_file_actions_adddup2", 0, fa_i, err_fd, 2],
                                ['call-ext-raw-void', "posix_spawn_file_actions_addinherit_np", 0, fa_i, 2]
                            ],
                            [store, i32, ['i64->ptr', pid_i], 0, [trunc, i32, 0]],
                            [
                                'let',
                                [
                                    [
                                        rc3,
                                        i64,
                                        [
                                            sext,
                                            i64,
                                            [
                                                trunc,
                                                i32,
                                                [
                                                    'call-ext-raw',
                                                    "posix_spawn",
                                                    0,
                                                    pid_i,
                                                    path,
                                                    fa_i,
                                                    attr_i,
                                                    argv,
                                                    ['if', ['!=', envp, 0], envp, [load, i64, ['i64->ptr', ['call-ext-raw', "_NSGetEnviron", 0]], 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['call-ext-raw-void', "posix_spawn_file_actions_destroy", 0, fa_i],
                                ['call-ext-raw-void', "posix_spawnattr_destroy", 0, attr_i],
                                ['if', ['!=', rc3, 0], [ret, ['-', 0, [call, "rt_pal_map_os_errno", rc3]]]],
                                [ret, [sext, i64, [load, i32, ['i64->ptr', pid_i], 0]]]
                            ]
                        ]
                    ]
                ],
                [ios, [ret, -38]],
                ['ios-sim', [ret, -38]],
                [portable, [ret, -38]]
            ]
        ],
        [
            routine,
            "rt_pal_spawn_exec_search",
            [[cmd, i64], [argv, i64], [envp, i64], [in_fd, i64], [out_fd, i64], [err_fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    darwin,
                    [
                        'let',
                        [
                            [clen, i64, 0],
                            [has_slash, i64, 0],
                            [pid, i64, -2],
                            [k, i64, 0],
                            [pbuf, i64, ['ptr->i64', [alloca, 512]]],
                            [st_buf, i64, ['ptr->i64', [alloca, 160]]]
                        ],
                        [
                            while,
                            ['<', clen, 4096],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, ['i64->ptr', cmd], clen]]]],
                                ['if', ['==', c, 0], [break]],
                                ['if', ['==', c, 47], ['set!', has_slash, 1]]
                            ],
                            ['set!', clen, ['+', clen, 1]]
                        ],
                        ['if', ['==', clen, 0], [ret, -2]],
                        [
                            'if',
                            ['!=', has_slash, 0],
                            [tailcall, "rt_pal_spawn_exec", cmd, argv, envp, in_fd, out_fd, err_fd]
                        ],
                        ['if', ['>=', clen, 480], [ret, -36]],
                        [
                            while,
                            ['<', k, 3],
                            [
                                'let*',
                                [
                                    [
                                        pv,
                                        val,
                                        [
                                            'if',
                                            ['==', k, 0],
                                            [data, "rt_d_w1s_usrbin"],
                                            ['if', ['==', k, 1], [data, "rt_d_w1s_bin"], [data, "rt_d_w1s_usrlocbin"]]
                                        ]
                                    ],
                                    [po, i64, ['-', ['val->i64', pv], 2]],
                                    [pl, i64, [load, i64, ['i64->ptr', po], 8]]
                                ],
                                [memcpy, ['i64->ptr', pbuf], ['i64->ptr', ['+', po, 16]], pl],
                                [memcpy, ['i64->ptr', ['+', pbuf, pl]], ['i64->ptr', cmd], ['+', clen, 1]],
                                [
                                    'if',
                                    ['==', [sext, i64, [trunc, i32, ['call-ext-raw', "stat", 0, pbuf, st_buf]]], 0],
                                    [
                                        progn,
                                        ['set!', pid, [call, "rt_pal_spawn_exec", pbuf, argv, envp, in_fd, out_fd, err_fd]],
                                        [break]
                                    ]
                                ]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [ret, pid]
                    ]
                ],
                [portable, [ret, -38]]
            ]
        ]
    ].

%% Return PAL file, filesystem, time, RNG, and process routines.
xa_air_rt_pal_fs_routines() ->
    _Th1 = xa_air_rt_pal_fs_spawn(),
    _Th2 = xa_append_fast(xa_air_rt_pal_fs_directory_list(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_fs_process_basics(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_fs_paths_and_flags(), _Th3),
    xa_append_fast(xa_air_rt_pal_fs_file_io(), _Th4).

