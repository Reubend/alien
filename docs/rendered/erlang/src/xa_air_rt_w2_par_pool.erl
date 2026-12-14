% [Alien pure view (erlang) | 33 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w2p_pool_routines/0]).

%% Part 1 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_in_jit_call_p .. rt_w2p_call_clo_barrier (8 routines).
% local
xa_air_rt_w2p_pool_part_01() ->
    [
        [
            routine,
            "rt_w2p_in_jit_call_p",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[node, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 400]], 0]]],
                [
                    while,
                    ['!=', node, 0],
                    ['if', ['!=', [load, i64, ['i64->ptr', ['+', node, 33554352]], 0], 2], [ret, 1]],
                    ['set!', node, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_run_fresh_arena",
            [[th, val], [direct, i64]],
            '->',
            [val],
            [
                'let',
                [[d, i64, ['tc-load', 'arena-depth']]],
                [
                    'if',
                    ['==', d, 0],
                    [
                        ret,
                        [
                            'if',
                            ['!=', direct, 0],
                            [call, "rt_w2p_call_clo_barrier", th, 0, 0],
                            ['call-rt', "rt_b_xa_try", th]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [cd, i64, ['if', ['u>', d, 64], 64, d]],
                        [nb, i64, [shl, cd, 5]],
                        [sbuf, i64, ['ptr->i64', [alloca, 2560]]],
                        [abase, i64, ['tc-load', 'arena-base']],
                        [aep, i64, ['tc-load', 'arena-epoch']],
                        [ep0, i64, ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']]]
                    ],
                    [memcpy, ['i64->ptr', sbuf], ['i64->ptr', ['+', tc, 63424]], nb],
                    [
                        'if',
                        ['>', cd, 1],
                        [memcpy, ['i64->ptr', ['+', sbuf, 2048]], ['i64->ptr', ['+', tc, 72192]], [shl, cd, 3]]
                    ],
                    ['tc-store', 'arena-depth', 0],
                    ['tc-store', 'arena-base', 0],
                    ['tc-store', 'arena-epoch', 0],
                    [
                        'let',
                        [
                            [
                                res,
                                val,
                                [
                                    'if',
                                    ['!=', direct, 0],
                                    [call, "rt_w2p_call_clo_barrier", th, 0, 0],
                                    ['call-rt', "rt_b_xa_try", th]
                                ]
                            ]
                        ],
                        [memcpy, ['i64->ptr', ['+', tc, 63424]], ['i64->ptr', sbuf], nb],
                        [
                            'if',
                            ['>', cd, 1],
                            [memcpy, ['i64->ptr', ['+', tc, 72192]], ['i64->ptr', ['+', sbuf, 2048]], [shl, cd, 3]]
                        ],
                        ['tc-store', 'arena-depth', cd],
                        ['tc-store', 'arena-epoch', aep],
                        [
                            'if',
                            ['!=', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], ep0],
                            [
                                'let',
                                [[ns, i64, ['tc-load', 'nursery-start']], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, cd],
                                    [store, i64, ['i64->ptr', ['+', ['+', tc, 63424], [shl, i, 5]]], 0, ns],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['tc-store', 'arena-base', ns]
                            ],
                            ['tc-store', 'arena-base', abase]
                        ],
                        [
                            'let',
                            [[top, i64, ['+', ['+', tc, 63424], [shl, ['-', cd, 1], 5]]]],
                            [store, i64, ['i64->ptr', top], 16, ['or', [load, i64, ['i64->ptr', top], 16], 1]]
                        ],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_try_fresh_arena",
            [[th, val]],
            '->',
            [val],
            [tailcall, "rt_w2p_run_fresh_arena", th, 0]
        ],
        [
            routine,
            "rt_w2p_task_fresh_arena",
            [[th, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 0], [tailcall, "rt_w2p_run_fresh_arena", th, 1]],
            [
                'let*',
                [
                    [res, val, [call, "rt_w2p_run_fresh_arena", th, 0]],
                    [rp, ptr, ['i64->ptr', ['-', ['val->i64', res], 5]]],
                    [tag, val, [load, val, rp, 16]],
                    [payload, val, [load, val, rp, 24]]
                ],
                ['if', ['!=', [call, "rt_w2p_is_ok_sym", tag], 0], [ret, payload]],
                ['call-void', "rt_fatal_str", payload],
                [ret, [nil]]
            ]
        ],
        [
            routine,
            "rt_w2p_task_vec_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [fn, val, [load, val, sp, 40]],
                    [av, val, [load, val, sp, 48]]
                ],
                [ret, ['call-rt', "rt_call_clo_vec", fn, av]]
            ]
        ],
        [
            routine,
            "rt_w2p_task_fresh_p",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['tc-load', 'arena-depth'], 0], [ret, 0]],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                [ret, ['if', ['or', ['==', sb, 0], ['==', sb, 3]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_call_clo_task",
            [[clo, val], [argc, i64], [argv_i, i64]],
            '->',
            [val],
            [
                'if',
                ['and', ['==', argc, 0], ['!=', [call, "rt_w2p_task_fresh_p"], 0]],
                [tailcall, "rt_w2p_task_fresh_arena", clo]
            ],
            [tailcall, "rt_w2p_call_clo_barrier", clo, argc, argv_i]
        ],
        [
            routine,
            "rt_w2p_call_clo_barrier",
            [[clo, val], [argc, i64], [argv_i, i64]],
            '->',
            [val],
            [
                'let',
                [[saved_ct, i64, ['tc-load', 'catch-top']]],
                ['if', ['==', saved_ct, 0], [ret, ['call-rt', "rt_call_clo", clo, argc, argv_i]]],
                [
                    'let*',
                    [[tc, i64, ['tc-load', base]], [rec, i64, ['+', saved_ct, 32]]],
                    [
                        'if',
                        ['==', rec, ['+', tc, 63392]],
                        ['set!', rec, ['+', tc, 66624]],
                        ['if', ['u>=', rec, ['+', tc, 69632]], [progn, ['call-void', "rt_err_catch_depth"], [ret, [nil]]]]
                    ],
                    [
                        'let',
                        [[rp, ptr, ['i64->ptr', rec]]],
                        [store, i64, rp, 0, saved_ct],
                        [store, i64, rp, 8, ['fp-get']],
                        [store, i64, rp, 16, ['ptr->i64', [alloca, 8]]],
                        [store, i64, rp, 24, ['sym-addr', "rt_bad_ret"]],
                        ['tc-store', 'catch-top', rec],
                        [
                            'let',
                            [[res, val, ['call-rt', "rt_call_clo", clo, argc, argv_i]]],
                            ['tc-store', 'catch-top', saved_ct],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 2 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_call_clo_task_vec .. rt_w2p_actor_reclaim_heap (3 routines).
% local
xa_air_rt_w2p_pool_part_02() ->
    [
        [
            routine,
            "rt_call_clo_task_vec",
            [[clo, val], [args_vec, val]],
            '->',
            [val],
            [
                'if',
                ['!=', [call, "rt_w2p_task_fresh_p"], 0],
                [
                    'let',
                    [[th, val, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_task_vec_entry"], 0, 2, [nil]]]],
                    [store, val, ['i64->ptr', ['-', ['val->i64', th], 4]], 40, clo],
                    [store, val, ['i64->ptr', ['-', ['val->i64', th], 4]], 48, args_vec],
                    [tailcall, "rt_w2p_task_fresh_arena", th]
                ]
            ],
            [
                'let',
                [[saved_ct, i64, ['tc-load', 'catch-top']]],
                ['if', ['==', saved_ct, 0], [ret, ['call-rt', "rt_call_clo_vec", clo, args_vec]]],
                [
                    'let*',
                    [[tc, i64, ['tc-load', base]], [rec, i64, ['+', saved_ct, 32]]],
                    [
                        'if',
                        ['==', rec, ['+', tc, 63392]],
                        ['set!', rec, ['+', tc, 66624]],
                        ['if', ['u>=', rec, ['+', tc, 69632]], [progn, ['call-void', "rt_err_catch_depth"], [ret, [nil]]]]
                    ],
                    [
                        'let',
                        [[rp, ptr, ['i64->ptr', rec]]],
                        [store, i64, rp, 0, saved_ct],
                        [store, i64, rp, 8, ['fp-get']],
                        [store, i64, rp, 16, ['ptr->i64', [alloca, 8]]],
                        [store, i64, rp, 24, ['sym-addr', "rt_bad_ret"]],
                        ['tc-store', 'catch-top', rec],
                        [
                            'let',
                            [[res, val, ['call-rt', "rt_call_clo_vec", clo, args_vec]]],
                            ['tc-store', 'catch-top', saved_ct],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_apply1_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [fn, val, [load, val, sp, 40]],
                    [arg, val, [load, val, sp, 48]]
                ],
                [ret, ['call-clo', fn, arg]]
            ]
        ],
        [
            routine,
            "rt_w2p_actor_reclaim_heap",
            [[tc, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w2p_pool_reset_scratch"],
            ['tc-store', 'is-major', 0],
            [
                'if',
                ['==', [load, i64, ['i64->ptr', ['+', tc, 69632]], 0], 0],
                [
                    'let',
                    [
                        [os, i64, ['tc-load', 'old-start']],
                        [oe, i64, ['tc-load', 'old-end']],
                        [alt_s, i64, ['tc-load', 'old-alt-start']],
                        [alt_e, i64, ['tc-load', 'old-alt-end']],
                        [rb, i64, ['tc-load', 'remset-buf']],
                        [rc, i64, ['tc-load', 'remset-cap']],
                        [ns, i64, ['tc-load', 'nursery-start']],
                        [ne, i64, ['tc-load', 'nursery-end']]
                    ],
                    ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['sys-void', munmap, os, ['-', oe, os]]],
                    ['tc-store', 'old-start', 0],
                    ['tc-store', 'old-end', 0],
                    ['tc-store', 'old-bump', 0],
                    [
                        'if',
                        ['and', ['!=', alt_s, 0], ['!=', alt_s, os], ['!=', alt_s, ns], ['u>', alt_e, alt_s]],
                        ['sys-void', munmap, alt_s, ['-', alt_e, alt_s]]
                    ],
                    ['tc-store', 'old-alt-start', 0],
                    ['tc-store', 'old-alt-end', 0],
                    ['if', ['and', ['!=', rb, 0], ['>', rc, 0]], ['sys-void', munmap, rb, [shl, rc, 3]]],
                    ['tc-store', 'remset-buf', 0],
                    ['tc-store', 'remset-count', 0],
                    ['tc-store', 'remset-cap', 0],
                    [
                        'if',
                        ['and', ['!=', ns, 0], ['u>', ne, ns], ['u>', ['-', ne, ns], 65536]],
                        [
                            'let',
                            [[nend, i64, ['+', ns, 65536]]],
                            ['sys-void', munmap, nend, ['-', ne, nend]],
                            ['tc-store', 'nursery-end', nend],
                            ['tc-store', 'nursery-size', 65536],
                            ['hl-set', nend]
                        ]
                    ],
                    ['tc-store', 'semi-size', 65536]
                ]
            ]
        ]
    ].

%% Part 3 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_actor_catch (1 routine).
% local
xa_air_rt_w2p_pool_part_03() ->
    [
        [
            routine,
            "rt_w2p_actor_catch",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [act, i64, [load, i64, ['i64->ptr', ['+', tc, 264]], 0]],
                    [sv, i64, ['if', ['!=', act, 0], [load, i64, ['i64->ptr', act], 96], 0]],
                    [cur_msg, val, msg]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 63392]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 504]], 0, 0],
                [
                    'if',
                    ['==', sv, 0],
                    [
                        progn,
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
                        ['call-void', "rt_write_cstr", 2, cur_msg],
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                        ['sys-void', exit_group, 1],
                        [ret]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 344]], 0, [load, i64, ['i64->ptr', sv], 0]],
                [store, i64, ['i64->ptr', ['+', tc, 352]], 0, [load, i64, ['i64->ptr', sv], 8]],
                [store, i64, ['i64->ptr', ['+', tc, 360]], 0, [load, i64, ['i64->ptr', sv], 16]],
                [store, i64, ['i64->ptr', ['+', tc, 376]], 0, [load, i64, ['i64->ptr', sv], 24]],
                [store, i64, ['i64->ptr', ['+', tc, 384]], 0, [load, i64, ['i64->ptr', sv], 32]],
                [store, i64, ['i64->ptr', ['+', tc, 392]], 0, [load, i64, ['i64->ptr', sv], 40]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 69632]], 0], 0],
                    ['call-void', "rt_sb_unlock_locks", cur_msg],
                    [
                        'let*',
                        [
                            [sb_ptr, i64, [load, i64, ['i64->ptr', ['+', tc, 69632]], 0]],
                            [is_n, i64, [load, i64, ['i64->ptr', sb_ptr], 2376]],
                            [in_sblim, i64, ['tc-load', 'sb-stack-limit']],
                            [out_sblim, i64, [load, i64, ['i64->ptr', sb_ptr], 216]],
                            [mw, i64, ['val->i64', cur_msg]],
                            [mobj, i64, ['and', mw, -8]],
                            [ns0, i64, ['tc-load', 'nursery-start']],
                            [ne0, i64, ['tc-load', 'nursery-end']],
                            [os0, i64, ['tc-load', 'old-start']],
                            [oe0, i64, ['tc-load', 'old-end']]
                        ],
                        [
                            'if',
                            ['and', ['!=', in_sblim, 0], ['!=', in_sblim, out_sblim]],
                            [progn, ['tc-store', 'sb-stack-limit', 0], ['sys-void', munmap, ['-', in_sblim, 131072], 16777216]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['and', ['!=', ns0, 0], ['u>=', mobj, ns0], ['u<', mobj, ne0]],
                                ['and', ['!=', os0, 0], ['u>=', mobj, os0], ['u<', mobj, oe0]]
                            ],
                            ['set!', cur_msg, [data, "rt_d_msg_user"]]
                        ],
                        [
                            'if',
                            ['==', is_n, 0],
                            [
                                'let',
                                [[j0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_job"]], 0]]],
                                [
                                    'if',
                                    ['!=', j0, 0],
                                    [
                                        'let',
                                        [
                                            [jn, i64, [load, i64, ['i64->ptr', j0], 8]],
                                            [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                            [done_p, ptr, ['i64->ptr', ['sym-addr', "rt_pool_l0_done"]]]
                                        ],
                                        [xchg, i64, ['i64->ptr', j0], 16, jn],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            [
                                                'let',
                                                [[d, i64, ['load-acq', i64, done_p, 0]]],
                                                ['if', ['u>=', d, nw], [break]],
                                                ['sys-void', futex, ['sym-addr', "rt_pool_l0_done"], 128, d, 0, 0, 0]
                                            ]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_job"]], 0, 0],
                                        [
                                            'let',
                                            [
                                                [out_a, i64, [load, i64, ['i64->ptr', j0], 40]],
                                                [mbytes, i64, [load, i64, ['i64->ptr', j0], 48]],
                                                [k, i64, 0]
                                            ],
                                            [
                                                'if',
                                                ['!=', out_a, 0],
                                                [
                                                    while,
                                                    ['<', k, jn],
                                                    [
                                                        'let',
                                                        [[e, i64, [loadx, i64, ['i64->ptr', out_a], k, 8, 0]]],
                                                        [
                                                            'if',
                                                            ['or', ['==', ['and', e, 7], 1], ['==', ['and', e, 7], 3]],
                                                            ['call-void', "rt_w2p_msg_free", ['and', e, -8]]
                                                        ]
                                                    ],
                                                    ['set!', k, ['+', k, 1]]
                                                ]
                                            ],
                                            ['if', ['!=', mbytes, 0], ['sys-void', munmap, j0, mbytes]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[j1, i64, [xchg, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0, 0]]],
                                ['if', ['!=', j1, 0], [xchg, i64, ['i64->ptr', j1], 16, [load, i64, ['i64->ptr', j1], 8]]],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[h, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_helpers"]], 0]]],
                                        ['if', ['==', h, 0], [break]],
                                        ['sys-void', futex, ['sym-addr', "rt_pool_l1_helpers"], 128, h, 0, 0, 0]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', j1, 0],
                                    [
                                        'let',
                                        [
                                            [jn1, i64, [load, i64, ['i64->ptr', j1], 8]],
                                            [out_a, i64, [load, i64, ['i64->ptr', j1], 40]],
                                            [k, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['!=', out_a, 0],
                                            [
                                                while,
                                                ['<', k, jn1],
                                                [
                                                    'let',
                                                    [[e, i64, [loadx, i64, ['i64->ptr', out_a], k, 8, 0]]],
                                                    [
                                                        'if',
                                                        ['or', ['==', ['and', e, 7], 1], ['==', ['and', e, 7], 3]],
                                                        ['call-void', "rt_w2p_msg_free", ['and', e, -8]]
                                                    ]
                                                ],
                                                ['set!', k, ['+', k, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_w2p_pool_exit_steal", sb_ptr]
                    ]
                ],
                ['call-void', "rt_sb_unlock_locks", cur_msg],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                        ['if', ['==', node, 0], [break]],
                        [store, i64, ['i64->ptr', ['+', tc, 400]], 0, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]],
                        ['sys-void', munmap, node, 33554432]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 280]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 288]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 296]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 304]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 480]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 488]], 0, 0],
                [
                    'let',
                    [[sblim, i64, ['tc-load', 'sb-stack-limit']]],
                    [
                        'if',
                        ['!=', sblim, 0],
                        [progn, ['tc-store', 'sb-stack-limit', 0], ['sys-void', munmap, ['-', sblim, 131072], 16777216]]
                    ]
                ],
                ['call-void', "rt_w2p_actor_reclaim_heap", tc],
                ['call-void', "rt_sb_longjmp", [nil]],
                [ret]
            ]
        ]
    ].

%% Part 4 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_apply_list_entry .. rt_w2p_coll_elem (3 routines).
% local
xa_air_rt_w2p_pool_part_04() ->
    [
        [
            routine,
            "rt_w2p_apply_list_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [tc0, i64, ['tc-load', base]],
                    [act, i64, [load, i64, ['i64->ptr', ['+', tc0, 264]], 0]],
                    [sv, ptr, [alloca, 48]]
                ],
                [store, i64, sv, 0, [load, i64, ['i64->ptr', ['+', tc0, 344]], 0]],
                [store, i64, sv, 8, [load, i64, ['i64->ptr', ['+', tc0, 352]], 0]],
                [store, i64, sv, 16, [load, i64, ['i64->ptr', ['+', tc0, 360]], 0]],
                [store, i64, sv, 24, [load, i64, ['i64->ptr', ['+', tc0, 376]], 0]],
                [store, i64, sv, 32, [load, i64, ['i64->ptr', ['+', tc0, 384]], 0]],
                [store, i64, sv, 40, [load, i64, ['i64->ptr', ['+', tc0, 392]], 0]],
                [store, i64, ['i64->ptr', act], 96, ['ptr->i64', sv]],
                [store, i64, ['i64->ptr', ['+', tc0, 63392]], 0, ['sym-addr', "rt_w2p_actor_catch"]],
                ['tc-store', sandbox, 0],
                [
                    'let*',
                    [[fn, val, [load, val, ['i64->ptr', act], 80]], [amsg, i64, [load, i64, ['i64->ptr', act], 88]]],
                    [store, val, ['i64->ptr', act], 80, [nil]],
                    [
                        'let',
                        [[args, val, [nil]]],
                        [
                            'if',
                            ['!=', amsg, 0],
                            [
                                'let-mv',
                                [[dec, val], [ok, i64]],
                                [call, "rt_wire_decode", amsg],
                                [store, i64, ['i64->ptr', act], 88, 0],
                                ['call-void', "rt_w2p_msg_free", amsg],
                                ['if', ['!=', ok, 0], ['set!', args, dec]]
                            ]
                        ],
                        [
                            'let',
                            [['_ign', val, ['call-rt', "rt_apply_list", fn, args]]],
                            [
                                'let*',
                                [[tc1, i64, ['tc-load', base]], [act1, i64, [load, i64, ['i64->ptr', ['+', tc1, 264]], 0]]],
                                [store, i64, ['i64->ptr', ['+', tc1, 63392]], 0, 0],
                                ['if', ['!=', act1, 0], [store, i64, ['i64->ptr', act1], 96, 0]],
                                ['call-void', "rt_w2p_actor_reclaim_heap", tc1]
                            ],
                            [ret, [nil]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pmap_chunk_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [fn, val, [load, val, sp, 40]],
                    [v, val, [load, val, sp, 48]],
                    [lo, i64, [sar, ['val->i64', [load, val, sp, 56]], 3]],
                    [hi, i64, [sar, ['val->i64', [load, val, sp, 64]], 3]],
                    [cnt, i64, ['-', hi, lo]],
                    [out, val, [call, "rt_w2p_alloc_vec_nil", cnt]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let*',
                        [
                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], ['+', lo, i], 8, 16]],
                            [res, val, ['call-clo', fn, el]],
                            [oobj, i64, ['-', ['val->i64', out], 5]],
                            [ns, i64, ['tc-load', 'nursery-start']],
                            [ne, i64, ['tc-load', 'nursery-end']]
                        ],
                        [
                            'if',
                            ['and', ['u>=', oobj, ns], ['u<', oobj, ne]],
                            [storex, val, ['i64->ptr', oobj], i, 8, 16, res],
                            ['call-void', "rt_rem_slot", ['+', oobj, ['+', 16, [shl, i, 3]]], ['val->i64', res]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w2p_coll_elem",
            [[coll, val], [idx, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [w, i64, ['val->i64', coll]],
                    [sub, i64, ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248]],
                    [iv, val, ['fix-word', [shl, idx, 3]]]
                ],
                ['if', ['==', sub, 104], [ret, [loadx, val, ['i64->ptr', ['-', w, 5]], idx, 8, 16]]],
                ['if', ['==', sub, 136], [ret, [call, "rt_b_i64_vec_ref", coll, iv]]],
                ['if', ['==', sub, 56], [ret, [call, "rt_b_f64_vec_ref", coll, iv]]],
                ['if', ['==', sub, 88], [ret, [call, "rt_b_f32_vec_ref", coll, iv]]],
                ['if', ['==', sub, 184], [ret, [call, "rt_b_i32_vec_ref", coll, iv]]],
                [ret, [call, "rt_b_u8_vec_ref", coll, iv]]
            ]
        ]
    ].

%% Part 5 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pfold_chunk_entry .. rt_w2p_count_allowed_cpus (3 routines).
% local
xa_air_rt_w2p_pool_part_05() ->
    [
        [
            routine,
            "rt_w2p_pfold_chunk_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [map_fn, val, [load, val, sp, 40]],
                    [comb, val, [load, val, sp, 48]],
                    [acc, val, [load, val, sp, 56]],
                    [xs, val, [load, val, sp, 64]],
                    [lo, i64, [sar, ['val->i64', [load, val, sp, 72]], 3]],
                    [hi, i64, [sar, ['val->i64', [load, val, sp, 80]], 3]],
                    [sub, i64, ['and', [load, i64, ['i64->ptr', ['-', ['val->i64', xs], 5]], 0], 248]],
                    [i, i64, lo]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', sub, 104],
                        ['==', [load, i64, ['i64->ptr', ['-', ['val->i64', comb], 4]], 8], ['sym-addr', "rt_b_add"]]
                    ],
                    [
                        progn,
                        [
                            while,
                            ['<', i, hi],
                            [
                                'let*',
                                [
                                    [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', xs], 5]], i, 8, 16]],
                                    [mv, val, ['call-clo', map_fn, el]],
                                    [aw, i64, ['val->i64', acc]],
                                    [mw, i64, ['val->i64', mv]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', ['or', aw, mw], 7], 0],
                                    [
                                        'let-mv',
                                        [[sw, i64], [ov, b1]],
                                        ['add-ovf', aw, mw],
                                        ['if', ov, ['set!', acc, ['call-clo', comb, acc, mv]], ['set!', acc, ['i64->val', sw]]]
                                    ],
                                    ['set!', acc, ['call-clo', comb, acc, mv]]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [ret, acc]
                    ]
                ],
                [
                    'if',
                    ['==', sub, 104],
                    [
                        while,
                        ['<', i, hi],
                        [
                            'let*',
                            [
                                [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', xs], 5]], i, 8, 16]],
                                [mv, val, ['call-clo', map_fn, el]]
                            ],
                            ['set!', acc, ['call-clo', comb, acc, mv]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'if',
                        ['==', sub, 136],
                        [
                            while,
                            ['<', i, hi],
                            [
                                'let*',
                                [
                                    [raw, i64, [loadx, i64, ['i64->ptr', ['-', ['val->i64', xs], 5]], i, 8, 16]],
                                    [
                                        el,
                                        val,
                                        [
                                            'if',
                                            ['==', [sar, [shl, raw, 3], 3], raw],
                                            ['fix-word', [shl, raw, 3]],
                                            [call, "rt_i64_to_val", raw]
                                        ]
                                    ],
                                    [mv, val, ['call-clo', map_fn, el]]
                                ],
                                ['set!', acc, ['call-clo', comb, acc, mv]]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        [
                            'if',
                            ['==', sub, 248],
                            [
                                while,
                                ['<', i, hi],
                                [
                                    'let*',
                                    [
                                        [
                                            el,
                                            val,
                                            [
                                                'fix-word',
                                                [shl, [zext, i64, [load, i8, ['i64->ptr', ['+', ['-', ['val->i64', xs], 5], 16]], i]], 3]
                                            ]
                                        ],
                                        [mv, val, ['call-clo', map_fn, el]]
                                    ],
                                    ['set!', acc, ['call-clo', comb, acc, mv]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [
                                'if',
                                ['==', sub, 184],
                                [
                                    while,
                                    ['<', i, hi],
                                    [
                                        'let*',
                                        [
                                            [
                                                el,
                                                val,
                                                [
                                                    'fix-word',
                                                    [shl, [sext, i64, [loadx, i32, ['i64->ptr', ['-', ['val->i64', xs], 5]], i, 4, 16]], 3]
                                                ]
                                            ],
                                            [mv, val, ['call-clo', map_fn, el]]
                                        ],
                                        ['set!', acc, ['call-clo', comb, acc, mv]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [
                                    while,
                                    ['<', i, hi],
                                    [
                                        'let*',
                                        [[el, val, [call, "rt_w2p_coll_elem", xs, i]], [mv, val, ['call-clo', map_fn, el]]],
                                        ['set!', acc, ['call-clo', comb, acc, mv]]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [ret, acc]
            ]
        ],
        [
            routine,
            "rt_w2p_alloc_vec_nil",
            [[n, i64]],
            '->',
            [val],
            ['if', ['or', ['<', n, 0], ['>', n, 33554432]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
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
        ],
        [
            routine,
            "rt_w2p_count_allowed_cpus",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fd, i64, [sys, openat, -100, ['val->i64', [data, "rt_d_w2p_thread_status"]], 0, 0]]],
                ['if', ['<', fd, 0], [ret, 0]],
                [
                    'let*',
                    [[buf, ptr, [alloca, 4096]], [nr, i64, [sys, read, fd, ['ptr->i64', buf], 4096]], [i, i64, 0]],
                    ['sys-void', close, fd],
                    [
                        while,
                        ['<=', ['+', i, 13], nr],
                        [
                            'let',
                            [[p, ptr, ['ptr+', buf, i]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [load, i64, p, 0], 7812726516167831619],
                                    ['==', [zext, i64, [load, i32, p, 8]], 1684371311],
                                    ['==', [zext, i64, [load, i8, p, 12]], 58]
                                ],
                                [
                                    'let',
                                    [[cnt, i64, 0]],
                                    ['set!', i, ['+', i, 13]],
                                    [
                                        while,
                                        ['<', i, nr],
                                        [
                                            'let*',
                                            [[c, i64, [zext, i64, [load, i8, buf, i]]], [lc, i64, ['or', c, 32]]],
                                            ['if', ['==', c, 10], [ret, cnt]],
                                            [
                                                'if',
                                                ['and', ['>=', c, 48], ['<=', c, 57]],
                                                ['set!', cnt, ['+', cnt, [popcnt, ['-', c, 48]]]],
                                                [
                                                    'if',
                                                    ['and', ['>=', lc, 97], ['<=', lc, 102]],
                                                    ['set!', cnt, ['+', cnt, [popcnt, ['-', lc, 87]]]],
                                                    ['if', ['and', ['!=', c, 44], ['!=', c, 9], ['!=', c, 32]], [ret, 0]]
                                                ]
                                            ],
                                            ['set!', i, ['+', i, 1]]
                                        ]
                                    ],
                                    [ret, 0]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['and', ['<', i, nr], ['!=', [zext, i64, [load, i8, buf, i]], 10]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Part 6 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_count_online_cpus .. rt_w2p_pool_alloc_scratch (4 routines).
% local
xa_air_rt_w2p_pool_part_06() ->
    [
        [
            routine,
            "rt_w2p_count_online_cpus",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fd, i64, [sys, openat, -100, ['val->i64', [data, "rt_d_w2p_cpu_online"]], 0, 0]]],
                ['if', ['<', fd, 0], [ret, 4]],
                [
                    'let*',
                    [[buf, ptr, [alloca, 128]], [nr, i64, [sys, read, fd, ['ptr->i64', buf], 127]]],
                    ['sys-void', close, fd],
                    ['if', ['<=', nr, 0], [ret, 4]],
                    [
                        'let',
                        [[cnt, i64, 0], [i, i64, 0]],
                        [
                            while,
                            ['<', i, nr],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, buf, i]]]],
                                [
                                    'if',
                                    ['and', ['>=', c, 48], ['<=', c, 57]],
                                    [
                                        'let',
                                        [[a, i64, 0]],
                                        [
                                            while,
                                            [
                                                'and',
                                                ['<', i, nr],
                                                ['>=', [zext, i64, [load, i8, buf, i]], 48],
                                                ['<=', [zext, i64, [load, i8, buf, i]], 57]
                                            ],
                                            ['set!', a, ['+', ['*', a, 10], ['-', [zext, i64, [load, i8, buf, i]], 48]]],
                                            ['set!', i, ['+', i, 1]]
                                        ],
                                        [
                                            'if',
                                            ['and', ['<', i, nr], ['==', [zext, i64, [load, i8, buf, i]], 45]],
                                            [
                                                'let',
                                                [[b, i64, 0]],
                                                ['set!', i, ['+', i, 1]],
                                                [
                                                    while,
                                                    [
                                                        'and',
                                                        ['<', i, nr],
                                                        ['>=', [zext, i64, [load, i8, buf, i]], 48],
                                                        ['<=', [zext, i64, [load, i8, buf, i]], 57]
                                                    ],
                                                    ['set!', b, ['+', ['*', b, 10], ['-', [zext, i64, [load, i8, buf, i]], 48]]],
                                                    ['set!', i, ['+', i, 1]]
                                                ],
                                                ['if', ['>=', b, a], ['set!', cnt, ['+', cnt, ['+', ['-', b, a], 1]]]]
                                            ],
                                            ['set!', cnt, ['+', cnt, 1]]
                                        ]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ]
                            ]
                        ],
                        [ret, ['if', ['>', cnt, 0], cnt, 4]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_env_max_workers",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let-mv',
                [[vp, i64], [vl, i64]],
                [call, "rt_w2p_env_get", ['val->i64', [data, "rt_d_w2p_env_max_workers"]], 23],
                ['if', ['or', ['==', vp, 0], ['==', vl, 0]], [ret, -1]],
                [
                    'let',
                    [[acc, i64, 0], [i, i64, 0]],
                    [
                        while,
                        ['<', i, vl],
                        [
                            'let',
                            [[ch, i64, [zext, i64, [load, i8, ['i64->ptr', vp], i]]]],
                            ['if', ['or', ['<', ch, 48], ['>', ch, 57]], [ret, 1]],
                            [
                                'let',
                                [[d, i64, ['-', ch, 48]]],
                                [
                                    'if',
                                    ['or', ['u>', acc, 922337203685477580], ['and', ['==', acc, 922337203685477580], ['>', d, 7]]],
                                    [ret, 1]
                                ],
                                ['set!', acc, ['+', ['*', acc, 10], d]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['if', ['==', acc, 0], [ret, 1]],
                    [ret, ['if', ['>', acc, 1024], 1024, acc]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_worker_count",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ncpu0, i64, [call, "rt_w2p_count_allowed_cpus"]],
                    [ncpu, i64, ['if', ['<=', ncpu0, 0], [call, "rt_w2p_count_online_cpus"], ncpu0]],
                    [base, i64, [call, "rt_w2p_pool_cap_of", ncpu]],
                    [env_tot, i64, [call, "rt_w2p_env_max_workers"]]
                ],
                [
                    'if',
                    ['>=', env_tot, 1],
                    ['let', [[ecap, i64, ['-', env_tot, 1]]], [ret, ['if', ['<', ecap, base], ecap, base]]]
                ],
                [ret, base]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_nursery_sz",
            nil,
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [[semi, i64, [call, "rt_w2p_semi_sz"]], [wsz, i64, ['if', ['u>', semi, 16777216], 16777216, semi]]],
                ['if', ['u<', semi, 16777216], [ret, wsz, 34]],
                [
                    'if',
                    [
                        'and',
                        ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                        ['!=', [call, "rt_w1s_rlim_ge2", -1], 0]
                    ],
                    [ret, wsz, 16418]
                ],
                [ret, wsz, 34]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_alloc_scratch",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sc, i64, [call, "rt_perm_alloc", 2688]]],
                ['if', ['==', sc, 0], [ret, 0]],
                [
                    'let-mv',
                    [[ssz0, i64], [mfl0, i64]],
                    [call, "rt_w2p_pool_nursery_sz"],
                    [
                        'let*',
                        [[ssz, i64, ssz0], [mfl, i64, mfl0], [ns, i64, [sys, mmap, 0, ssz, 3, mfl, -1, 0]]],
                        [
                            'if',
                            ['and', ['or', ['<=', ns, 0], ['u>', ns, -4096]], ['!=', mfl, 34]],
                            [progn, ['set!', ssz, 16777216], ['set!', mfl, 34], ['set!', ns, [sys, mmap, 0, ssz, 3, 34, -1, 0]]]
                        ],
                        ['if', ['or', ['<=', ns, 0], ['u>', ns, -4096]], [ret, 0]],
                        ['if', ['==', mfl, 16418], ['call-void', "rt_w1s_thp_hint", ns, ssz, 0]],
                        [
                            'let',
                            [[os, i64, 0], [oe, i64, 0]],
                            [
                                'if',
                                ['==', mfl, 16418],
                                [
                                    'let*',
                                    [[osz, i64, [shl, ssz, 1]], [om, i64, [sys, mmap, 0, osz, 3, 16418, -1, 0]]],
                                    [
                                        'if',
                                        ['and', ['>', om, 0], ['u<=', om, -4096]],
                                        [progn, ['set!', os, om], ['set!', oe, ['+', om, osz]]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[sp, ptr, ['i64->ptr', sc]]],
                                [store, i64, sp, 0, ns],
                                [store, i64, sp, 8, ['+', ns, ssz]],
                                [store, i64, sp, 16, ssz],
                                [store, i64, sp, 24, os],
                                [store, i64, sp, 32, oe],
                                [store, i64, sp, 40, os],
                                [store, i64, sp, 48, 0],
                                [store, i64, sp, 56, 0],
                                [store, i64, sp, 64, ssz],
                                [store, i64, sp, 72, ['+', sc, 80]],
                                [store, i64, ['i64->ptr', ['+', sc, 2128]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', sc, 2136]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', sc, 2144]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', sc, 2152]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', sc, 2672]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', sc, 2680]], 0, 0],
                                [ret, sc]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 7 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_reset_scratch (1 routine).
% local
xa_air_rt_w2p_pool_part_07() ->
    [
        [
            routine,
            "rt_w2p_pool_reset_scratch",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [sc, ptr, ['i64->ptr', ['+', tc, 69648]]]],
                [
                    'if',
                    ['!=', [load, i64, sc, 0], 0],
                    ['call-void', "rt_w2p_sbin_release_all", 0],
                    [progn, [store, i64, sc, 56, 0], [store, i64, sc, 64, 0]]
                ],
                [
                    'if',
                    ['!=', [load, i64, sc, 72], 0],
                    [
                        progn,
                        ['call-void', "rt_w1s_fut_weak_release_all", tc, 0],
                        ['call-void', "rt_w2p_fut_drain_dead", tc]
                    ]
                ],
                [store, i64, sc, 104, 0],
                [store, i64, sc, 112, 0],
                [store, i64, sc, 120, 0],
                [store, i64, sc, 128, 0],
                [store, i64, sc, 136, 0],
                [store, i64, sc, 144, 0]
            ],
            [
                'let',
                [
                    [ns, i64, ['tc-load', 'nursery-start']],
                    [ne, i64, ['tc-load', 'nursery-end']],
                    [os, i64, ['tc-load', 'old-start']]
                ],
                ['hp-set', ns],
                ['hl-set', ne],
                ['tc-store', 'old-bump', os],
                ['tc-store', 'remset-count', 0],
                ['tc-store', 'arena-depth', 0],
                ['tc-store', 'arena-base', 0],
                ['tc-store', 'mv-count', 0],
                ['tc-store', 'mv-marker', 0],
                ['tc-store', 'catch-top', 0],
                ['tc-store', 'mv-roots', 0, [nil]],
                ['tc-store', 'mv-roots', 1, [nil]],
                ['tc-store', 'mv-roots', 2, [nil]],
                ['tc-store', 'mv-roots', 3, [nil]],
                ['tc-store', 'root-stash', [nil]]
            ]
        ]
    ].

%% Part 8 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_enter_steal (1 routine).
% local
xa_air_rt_w2p_pool_part_08() ->
    [
        [
            routine,
            "rt_w2p_pool_enter_steal",
            [[save_buf, i64], [is_nest, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[sc, i64, 0], [tc, i64, ['tc-load', base]]],
                [
                    'if',
                    ['==', is_nest, 0],
                    [
                        'let',
                        [[sc0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0]]],
                        ['set!', sc, sc0],
                        [
                            'if',
                            ['==', sc, 0],
                            [
                                progn,
                                ['set!', sc, [call, "rt_w2p_pool_alloc_scratch"]],
                                ['if', ['==', sc, 0], ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]]],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_scratch"]], 0, sc]
                            ]
                        ]
                    ],
                    [
                        progn,
                        ['set!', sc, [load, i64, ['i64->ptr', ['+', tc, 69640]], 0]],
                        [
                            'if',
                            ['==', sc, 0],
                            [
                                progn,
                                ['set!', sc, [call, "rt_w2p_pool_alloc_scratch"]],
                                ['if', ['==', sc, 0], ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]]],
                                [store, i64, ['i64->ptr', ['+', tc, 69640]], 0, sc]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[sb, ptr, ['i64->ptr', save_buf]]],
                    [store, i64, sb, 0, ['hp-get']],
                    [store, i64, sb, 8, ['hl-get']],
                    [store, i64, sb, 16, ['tc-load', 'nursery-start']],
                    [store, i64, sb, 24, ['tc-load', 'nursery-end']],
                    [store, i64, sb, 32, ['tc-load', 'nursery-size']],
                    [store, i64, sb, 40, ['tc-load', 'old-start']],
                    [store, i64, sb, 48, ['tc-load', 'old-end']],
                    [store, i64, sb, 56, ['tc-load', 'old-bump']],
                    [store, i64, sb, 64, ['tc-load', 'old-alt-start']],
                    [store, i64, sb, 72, ['tc-load', 'old-alt-end']],
                    [store, i64, sb, 80, ['tc-load', 'semi-size']],
                    [store, i64, sb, 88, ['tc-load', 'remset-buf']],
                    [store, i64, sb, 96, ['tc-load', 'remset-count']],
                    [store, i64, sb, 104, ['tc-load', 'remset-cap']],
                    [store, i64, sb, 112, ['tc-load', 'arena-base']],
                    [store, i64, sb, 120, ['tc-load', 'arena-depth']],
                    [store, i64, sb, 128, ['tc-load', 'non-main']],
                    [store, val, sb, 136, ['tc-load', 'mv-roots', 0]],
                    [store, val, sb, 144, ['tc-load', 'mv-roots', 1]],
                    [store, val, sb, 152, ['tc-load', 'mv-roots', 2]],
                    [store, val, sb, 160, ['tc-load', 'mv-roots', 3]],
                    [store, val, sb, 168, ['tc-load', 'root-stash']],
                    [store, i64, sb, 176, ['tc-load', 'catch-top']],
                    [store, i64, sb, 184, ['tc-load', 'mv-count']],
                    [store, i64, sb, 192, ['tc-load', 'mv-marker']],
                    [store, i64, sb, 200, sc],
                    [store, i64, sb, 208, ['tc-load', sandbox]],
                    [store, i64, sb, 216, ['tc-load', 'sb-stack-limit']],
                    [store, i64, sb, 224, [load, i64, ['i64->ptr', ['+', tc, 69632]], 0]],
                    [store, i64, sb, 232, [load, i64, ['i64->ptr', ['+', tc, 432]], 0]],
                    [store, i64, sb, 240, [load, i64, ['i64->ptr', ['+', tc, 69648]], 0]],
                    [store, i64, sb, 248, [load, i64, ['i64->ptr', ['+', tc, 69696]], 0]],
                    [store, i64, sb, 2304, [load, i64, ['i64->ptr', ['+', tc, 69704]], 0]],
                    [store, i64, sb, 2312, [load, i64, ['i64->ptr', ['+', tc, 69712]], 0]],
                    [store, i64, sb, 2320, [load, i64, ['i64->ptr', ['+', tc, 69720]], 0]],
                    [store, i64, sb, 2328, [load, i64, ['i64->ptr', ['+', tc, 69752]], 0]],
                    [store, i64, sb, 2336, [load, i64, ['i64->ptr', ['+', tc, 69760]], 0]],
                    [store, i64, sb, 2344, [load, i64, ['i64->ptr', ['+', tc, 69768]], 0]],
                    [store, i64, sb, 2352, [load, i64, ['i64->ptr', ['+', tc, 69776]], 0]],
                    [store, i64, sb, 2360, [load, i64, ['i64->ptr', ['+', tc, 69784]], 0]],
                    [store, i64, sb, 2368, [load, i64, ['i64->ptr', ['+', tc, 69792]], 0]],
                    [store, i64, sb, 2376, is_nest],
                    [store, i64, sb, 2384, ['tc-load', 'arena-epoch']],
                    [
                        'let',
                        [[ad, i64, ['tc-load', 'arena-depth']]],
                        [
                            'if',
                            ['>', ad, 0],
                            [
                                'let',
                                [[cad, i64, ['if', ['>', ad, 64], 64, ad]]],
                                [memcpy, ['i64->ptr', ['+', save_buf, 256]], ['i64->ptr', ['+', tc, 63424]], [shl, cad, 5]],
                                [
                                    'if',
                                    ['>', cad, 1],
                                    [memcpy, ['i64->ptr', ['+', save_buf, 2392]], ['i64->ptr', ['+', tc, 72192]], [shl, cad, 3]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[scp, ptr, ['i64->ptr', sc]]],
                        ['hp-set', [load, i64, scp, 0]],
                        ['hl-set', [load, i64, scp, 8]],
                        ['tc-store', 'nursery-start', [load, i64, scp, 0]],
                        ['tc-store', 'nursery-end', [load, i64, scp, 8]],
                        ['tc-store', 'nursery-size', [load, i64, scp, 16]],
                        ['tc-store', 'old-start', [load, i64, scp, 24]],
                        ['tc-store', 'old-end', [load, i64, scp, 32]],
                        ['tc-store', 'old-bump', [load, i64, scp, 40]],
                        ['tc-store', 'old-alt-start', 0],
                        ['tc-store', 'old-alt-end', 0],
                        ['tc-store', 'remset-buf', [load, i64, scp, 48]],
                        ['tc-store', 'remset-count', 0],
                        ['tc-store', 'remset-cap', [load, i64, scp, 56]],
                        ['tc-store', 'semi-size', [load, i64, scp, 64]],
                        ['tc-store', 'arena-base', 0],
                        ['tc-store', 'arena-depth', 0],
                        ['tc-store', 'arena-epoch', 0],
                        ['tc-store', 'non-main', 2],
                        ['tc-store', sandbox, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69632]], 0, save_buf],
                        [store, i64, ['i64->ptr', ['+', tc, 432]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69696]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69752]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69760]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69768]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69776]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69784]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69792]], 0, 0],
                        ['tc-store', 'catch-top', 0],
                        ['tc-store', 'mv-count', 0],
                        ['tc-store', 'mv-marker', 0],
                        ['tc-store', 'mv-roots', 0, [nil]],
                        ['tc-store', 'mv-roots', 1, [nil]],
                        ['tc-store', 'mv-roots', 2, [nil]],
                        ['tc-store', 'mv-roots', 3, [nil]],
                        ['tc-store', 'root-stash', [nil]]
                    ]
                ]
            ]
        ]
    ].

%% Part 9 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_exit_steal .. rt_w2p_pool_dec_out (3 routines).
% local
xa_air_rt_w2p_pool_part_09() ->
    [
        [
            routine,
            "rt_w2p_pool_exit_steal",
            [[save_buf, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [sb, ptr, ['i64->ptr', save_buf]],
                    [sc, i64, [load, i64, sb, 200]],
                    [scp, ptr, ['i64->ptr', sc]],
                    [tc, i64, ['tc-load', base]]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 69648]], 0], 0],
                    ['call-void', "rt_w2p_sbin_release_all", 1],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, 0]
                    ]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 69720]], 0], 0],
                    [
                        progn,
                        ['call-void', "rt_w1s_fut_weak_release_all", tc, 0],
                        ['call-void', "rt_w2p_fut_drain_dead", tc],
                        ['call-void', "rt_w1s_fut_weak_unmap_tab", tc]
                    ]
                ],
                [store, i64, scp, 0, ['tc-load', 'nursery-start']],
                [store, i64, scp, 8, ['tc-load', 'nursery-end']],
                [store, i64, scp, 16, ['tc-load', 'nursery-size']],
                [store, i64, scp, 24, ['tc-load', 'old-start']],
                [store, i64, scp, 32, ['tc-load', 'old-end']],
                [store, i64, scp, 40, ['tc-load', 'old-start']],
                [store, i64, scp, 48, ['tc-load', 'remset-buf']],
                [store, i64, scp, 56, ['tc-load', 'remset-cap']],
                [store, i64, scp, 64, ['tc-load', 'semi-size']],
                [
                    'let',
                    [[sa, i64, ['tc-load', 'old-alt-start']], [se, i64, ['tc-load', 'old-alt-end']]],
                    [
                        'if',
                        [
                            'and',
                            ['!=', sa, 0],
                            ['u>', se, sa],
                            ['!=', sa, ['tc-load', 'nursery-start']],
                            ['!=', sa, ['tc-load', 'old-start']]
                        ],
                        ['sys-void', munmap, sa, ['-', se, sa]]
                    ]
                ],
                ['hp-set', [load, i64, sb, 0]],
                ['hl-set', [load, i64, sb, 8]],
                ['tc-store', 'nursery-start', [load, i64, sb, 16]],
                ['tc-store', 'nursery-end', [load, i64, sb, 24]],
                ['tc-store', 'nursery-size', [load, i64, sb, 32]],
                ['tc-store', 'old-start', [load, i64, sb, 40]],
                ['tc-store', 'old-end', [load, i64, sb, 48]],
                ['tc-store', 'old-bump', [load, i64, sb, 56]],
                ['tc-store', 'old-alt-start', [load, i64, sb, 64]],
                ['tc-store', 'old-alt-end', [load, i64, sb, 72]],
                ['tc-store', 'semi-size', [load, i64, sb, 80]],
                ['tc-store', 'remset-buf', [load, i64, sb, 88]],
                ['tc-store', 'remset-count', [load, i64, sb, 96]],
                ['tc-store', 'remset-cap', [load, i64, sb, 104]],
                ['tc-store', 'arena-base', [load, i64, sb, 112]],
                ['tc-store', 'arena-epoch', [load, i64, sb, 2384]],
                [
                    'let',
                    [[ad, i64, [load, i64, sb, 120]]],
                    ['tc-store', 'arena-depth', ad],
                    [
                        'if',
                        ['>', ad, 0],
                        [
                            'let',
                            [[cad, i64, ['if', ['>', ad, 64], 64, ad]]],
                            [memcpy, ['i64->ptr', ['+', tc, 63424]], ['i64->ptr', ['+', save_buf, 256]], [shl, cad, 5]],
                            [
                                'if',
                                ['>', cad, 1],
                                [memcpy, ['i64->ptr', ['+', tc, 72192]], ['i64->ptr', ['+', save_buf, 2392]], [shl, cad, 3]]
                            ]
                        ]
                    ]
                ],
                ['tc-store', 'non-main', [load, i64, sb, 128]],
                ['tc-store', 'mv-roots', 0, [load, val, sb, 136]],
                ['tc-store', 'mv-roots', 1, [load, val, sb, 144]],
                ['tc-store', 'mv-roots', 2, [load, val, sb, 152]],
                ['tc-store', 'mv-roots', 3, [load, val, sb, 160]],
                ['tc-store', 'root-stash', [load, val, sb, 168]],
                ['tc-store', 'catch-top', [load, i64, sb, 176]],
                ['tc-store', 'mv-count', [load, i64, sb, 184]],
                ['tc-store', 'mv-marker', [load, i64, sb, 192]],
                ['tc-store', sandbox, [load, i64, sb, 208]],
                ['tc-store', 'sb-stack-limit', [load, i64, sb, 216]],
                [store, i64, ['i64->ptr', ['+', tc, 69632]], 0, [load, i64, sb, 224]],
                [store, i64, ['i64->ptr', ['+', tc, 432]], 0, [load, i64, sb, 232]],
                [store, i64, ['i64->ptr', ['+', tc, 69648]], 0, [load, i64, sb, 240]],
                [store, i64, ['i64->ptr', ['+', tc, 69696]], 0, [load, i64, sb, 248]],
                [store, i64, ['i64->ptr', ['+', tc, 69704]], 0, [load, i64, sb, 2304]],
                [store, i64, ['i64->ptr', ['+', tc, 69712]], 0, [load, i64, sb, 2312]],
                [store, i64, ['i64->ptr', ['+', tc, 69720]], 0, [load, i64, sb, 2320]],
                [store, i64, ['i64->ptr', ['+', tc, 69752]], 0, [load, i64, sb, 2328]],
                [store, i64, ['i64->ptr', ['+', tc, 69760]], 0, [load, i64, sb, 2336]],
                [store, i64, ['i64->ptr', ['+', tc, 69768]], 0, [load, i64, sb, 2344]],
                [store, i64, ['i64->ptr', ['+', tc, 69776]], 0, [load, i64, sb, 2352]],
                [store, i64, ['i64->ptr', ['+', tc, 69784]], 0, [load, i64, sb, 2360]],
                [store, i64, ['i64->ptr', ['+', tc, 69792]], 0, [load, i64, sb, 2368]]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_enc_out",
            [[v, val]],
            '->',
            [i64],
            [
                'let',
                [[w, i64, ['val->i64', v]]],
                ['if', ['or', ['==', ['and', w, 7], 0], ['==', w, 7]], [ret, w]],
                [
                    'let-mv',
                    [[m, i64], [st, i64]],
                    [call, "rt_w2p_xfer_pack", v],
                    ['if', ['==', m, 0], ['call-void', "rt_w2p_xfer_raise", st]],
                    [ret, ['or', m, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_dec_out",
            [[enc, i64], [keep, i64]],
            '->',
            [val],
            ['if', ['or', ['==', ['and', enc, 7], 0], ['==', enc, 7]], [ret, ['i64->val', enc]]],
            [
                'let*',
                [[msg, i64, ['and', enc, -8]], [v, val, [call, "rt_w2p_xfer_unpack", msg]]],
                ['if', ['==', keep, 0], ['call-void', "rt_w2p_msg_free", msg]],
                [ret, v]
            ]
        ]
    ].

%% Part 10 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_check_traps .. rt_w2p_is_ok_sym (5 routines).
% local
xa_air_rt_w2p_pool_part_10() ->
    [
        [
            routine,
            "rt_w2p_pool_check_traps",
            [[out_arr, i64], [n, i64], [free_job, i64], [job, i64], [lock_addr, i64]],
            '->',
            nil,
            [
                'let',
                [[i, i64, 0], [found, i64, -1]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [[e, i64, ['load-acq', i64, ['i64->ptr', ['+', out_arr, [shl, i, 3]]], 0]]],
                        ['if', ['==', ['and', e, 7], 3], [progn, ['set!', found, i], [break]]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                ['if', ['<', found, 0], [ret]],
                [
                    'let',
                    [[err_enc, i64, [loadx, i64, ['i64->ptr', out_arr], found, 8, 0]], [j, i64, 0]],
                    [
                        while,
                        ['<', j, n],
                        [
                            'if',
                            ['!=', j, found],
                            [
                                'let',
                                [[e, i64, [loadx, i64, ['i64->ptr', out_arr], j, 8, 0]]],
                                [
                                    'if',
                                    ['or', ['==', ['and', e, 7], 1], ['==', ['and', e, 7], 3]],
                                    ['call-void', "rt_w2p_msg_free", ['and', e, -8]]
                                ]
                            ]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ],
                    ['if', ['!=', free_job, 0], ['sys-void', munmap, job, [load, i64, ['i64->ptr', job], 48]]],
                    [
                        'if',
                        ['!=', lock_addr, 0],
                        [progn, ['call-void', "rt_w2p_tc_lock_clr", 12], ['call-void', "rt_spin_unlock", lock_addr]]
                    ],
                    [
                        'let',
                        [[one, i64, ['ptr->i64', [alloca, 8]]], [tcr, i64, ['tc-load', base]]],
                        [store, i64, ['i64->ptr', one], 0, err_enc],
                        [store, i64, ['i64->ptr', ['+', tcr, 69656]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tcr, 69664]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tcr, 69672]], 0, one],
                        [store, i64, ['i64->ptr', ['+', tcr, 69680]], 0, 1],
                        [store, i64, ['i64->ptr', ['+', tcr, 69688]], 0, 0]
                    ],
                    [
                        'let*',
                        [
                            [err_msg, val, [call, "rt_w2p_pool_dec_out", err_enc, 0]],
                            ['_clr', i64, [call, "rt_w2p_pool_rec_clear"]],
                            [
                                emsg,
                                val,
                                ['if', ['==', ['and', ['val->i64', err_msg], 7], 2], err_msg, [call, "rt_b_format_sexp", err_msg]]
                            ],
                            [av, ptr, [alloca, 8]]
                        ],
                        [store, val, av, 0, emsg],
                        ['call-void', "rt_b_error", 1, av]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pfold_take_err",
            [[res_arr, i64], [errj, i64], [nchunks, i64], [mbytes, i64], [job, i64]],
            '->',
            [val],
            [
                'let',
                [[err_enc, i64, [loadx, i64, ['i64->ptr', res_arr], errj, 8, 0]], [j, i64, ['+', errj, 1]]],
                [storex, i64, ['i64->ptr', res_arr], errj, 8, 0, 0],
                [
                    while,
                    ['<', j, nchunks],
                    [
                        'let',
                        [[e, i64, [loadx, i64, ['i64->ptr', res_arr], j, 8, 0]]],
                        [
                            'if',
                            ['or', ['==', ['and', e, 7], 1], ['==', ['and', e, 7], 3]],
                            ['call-void', "rt_w2p_msg_free", ['and', e, -8]]
                        ],
                        [storex, i64, ['i64->ptr', res_arr], j, 8, 0, 0]
                    ],
                    ['set!', j, ['+', j, 1]]
                ],
                ['if', ['!=', mbytes, 0], ['sys-void', munmap, job, mbytes]],
                [
                    'let',
                    [[one, i64, ['ptr->i64', [alloca, 8]]], [tcr, i64, ['tc-load', base]]],
                    [store, i64, ['i64->ptr', one], 0, err_enc],
                    [store, i64, ['i64->ptr', ['+', tcr, 69656]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tcr, 69664]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tcr, 69672]], 0, one],
                    [store, i64, ['i64->ptr', ['+', tcr, 69680]], 0, 1],
                    [store, i64, ['i64->ptr', ['+', tcr, 69688]], 0, 0]
                ],
                [
                    'let*',
                    [
                        [err_msg, val, [call, "rt_w2p_pool_dec_out", err_enc, 0]],
                        ['_clr', i64, [call, "rt_w2p_pool_rec_clear"]]
                    ],
                    [ret, err_msg]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_rec_clear",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [store, i64, ['i64->ptr', ['+', tc, 69656]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69664]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69672]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69680]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69688]], 0, 0],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_prep_job",
            [[kind, i64], [n, i64], [lock_to_unlk, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[j, i64, 0], [in_a, i64, 0], [out_a, i64, 0], [mbytes, i64, 0]],
                [
                    'if',
                    ['<=', n, 126],
                    [
                        progn,
                        ['set!', j, ['sym-addr', "rt_pool_l0_inline_job"]],
                        ['set!', in_a, ['+', j, 64]],
                        ['set!', out_a, ['+', j, 1088]]
                    ],
                    [
                        progn,
                        [
                            'if',
                            ['u>', n, 1048576],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', lock_to_unlk, 0],
                                    [progn, ['call-void', "rt_w2p_tc_lock_clr", 4], ['call-void', "rt_spin_unlock", lock_to_unlk]]
                                ],
                                ['call-void', "rt_prim_oob"],
                                [ret, 0]
                            ]
                        ],
                        ['set!', mbytes, ['and', ['+', [shl, n, 4], 4159], -4096]],
                        ['set!', j, [sys, mmap, 0, mbytes, 3, 34, -1, 0]],
                        [
                            'if',
                            ['or', ['<=', j, 0], ['u>', j, -4096]],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', lock_to_unlk, 0],
                                    [progn, ['call-void', "rt_w2p_tc_lock_clr", 4], ['call-void', "rt_spin_unlock", lock_to_unlk]]
                                ],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]],
                                [ret, 0]
                            ]
                        ],
                        ['set!', in_a, ['+', j, 64]],
                        ['set!', out_a, ['+', in_a, [shl, n, 3]]]
                    ]
                ],
                [
                    'let',
                    [[jp, ptr, ['i64->ptr', j]]],
                    [store, i64, jp, 0, kind],
                    [store, i64, jp, 8, n],
                    [store, i64, jp, 16, 0],
                    [store, i64, jp, 24, 0],
                    [store, i64, jp, 32, in_a],
                    [store, i64, jp, 40, out_a],
                    [store, i64, jp, 48, mbytes],
                    [store, val, jp, 56, [nil]],
                    [memset, ['i64->ptr', out_a], [trunc, i8, 0], [shl, n, 3]],
                    [ret, j]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_enc_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [sp, ptr, ['i64->ptr', ['-', ['val->i64', self], 4]]],
                    [payload, val, [load, val, sp, 40]],
                    [is_err, i64, [sar, ['val->i64', [load, val, sp, 48]], 3]],
                    [enc_box, val, [load, val, sp, 56]],
                    [enc, i64, 0]
                ],
                [
                    'if',
                    ['==', is_err, 0],
                    ['set!', enc, [call, "rt_w2p_pool_enc_out", payload]],
                    ['let-mv', [[e, i64], [eok, i64]], [call, "rt_w2p_pool_try_enc", payload, 1], ['set!', enc, e]]
                ],
                [store, i64, ['i64->ptr', ['-', ['val->i64', enc_box], 5]], 16, enc],
                [ret, ['$alien:sym:true']]
            ]
        ],
        [
            routine,
            "rt_w2p_is_ok_sym",
            [[x, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 3], [ret, 0]],
                [
                    'let*',
                    [[sn, val, [load, val, ['i64->ptr', ['-', w, 3]], 8]], [sw, i64, ['val->i64', sn]]],
                    ['if', ['!=', ['and', sw, 7], 2], [ret, 0]],
                    [
                        'let',
                        [[sp, ptr, ['i64->ptr', ['-', sw, 2]]]],
                        ['if', ['!=', [load, i64, sp, 8], 2], [ret, 0]],
                        [ret, [select, ['==', [zext, i64, [load, i16, sp, 16]], 27503], 1, 0]]
                    ]
                ]
            ]
        ]
    ].

%% Part 11 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_try_enc_opt .. rt_w2p_fut_build_clo (5 routines).
% local
xa_air_rt_w2p_pool_part_11() ->
    [
        [
            routine,
            "rt_w2p_pool_try_enc_opt",
            [[payload, val], [is_err, i64], [allow_small, i64]],
            '->',
            [i64, i64],
            [
                'if',
                ['==', is_err, 0],
                [
                    'let',
                    [[pw, i64, ['val->i64', payload]]],
                    ['if', ['or', ['==', ['and', pw, 7], 0], ['==', pw, 7]], [ret, pw, 1]]
                ]
            ],
            [
                'let-mv',
                [[msg, i64], [st, i64]],
                [call, "rt_w2p_xfer_pack_opt", payload, allow_small],
                ['if', ['!=', msg, 0], [ret, ['or', msg, ['if', ['==', is_err, 0], 1, 3]], 1]],
                ['if', ['==', st, 2], [ret, 3, 0]],
                [
                    'let',
                    [[why, val, [call, "rt_w2p_xfer_fail_msg", st]]],
                    [
                        'let-mv',
                        [[fmsg, i64], [fst, i64]],
                        [call, "rt_w2p_xfer_pack_opt", why, allow_small],
                        [ret, ['or', fmsg, 3], 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_try_enc",
            [[payload, val], [is_err, i64]],
            '->',
            [i64, i64],
            [tailcall, "rt_w2p_pool_try_enc_opt", payload, is_err, 0]
        ],
        [
            routine,
            "rt_pool_exec_task",
            [[job, i64], [idx, i64]],
            '->',
            nil,
            [
                'let*',
                [
                    [jp, ptr, ['i64->ptr', job]],
                    [kind, i64, [load, i64, jp, 0]],
                    [in_a, i64, [load, i64, jp, 32]],
                    [wclo, val, [nil]]
                ],
                [
                    'if',
                    ['==', kind, 5],
                    [
                        'let',
                        [[msg, i64, [loadx, i64, ['i64->ptr', in_a], idx, 8, 0]]],
                        [
                            'if',
                            ['!=', msg, 0],
                            [
                                'let',
                                [
                                    [dst, i64, [loadx, i64, ['i64->ptr', [load, i64, jp, 40]], idx, 8, 0]],
                                    [n, i64, [load, i64, ['i64->ptr', msg], 32]]
                                ],
                                [memcpy, ['i64->ptr', dst], ['i64->ptr', ['+', msg, 48]], n],
                                [call, "rt_w2p_xf_reloc_range", dst, n]
                            ]
                        ],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', kind, 0],
                    [
                        'let',
                        [[fn, val, [load, val, jp, 56]], [el, val, [loadx, val, ['i64->ptr', in_a], idx, 8, 0]]],
                        ['set!', wclo, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_apply1_entry"], 0, 2, [nil]]],
                        [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 40, fn],
                        [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 48, el]
                    ],
                    [
                        'if',
                        ['==', kind, 1],
                        ['set!', wclo, [loadx, val, ['i64->ptr', in_a], idx, 8, 0]],
                        [
                            'if',
                            ['==', kind, 3],
                            [
                                'let*',
                                [
                                    [bounds, i64, [loadx, i64, ['i64->ptr', in_a], idx, 8, 0]],
                                    [lo, i64, [shr, bounds, 32]],
                                    [hi, i64, ['and', bounds, 4294967295]],
                                    [fn, val, [load, val, jp, 56]],
                                    [vv, val, [load, val, jp, 24]]
                                ],
                                ['set!', wclo, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_pmap_chunk_entry"], 0, 4, [nil]]],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 40, fn],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 48, vv],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 56, ['fix-word', [shl, lo, 3]]],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 64, ['fix-word', [shl, hi, 3]]]
                            ],
                            [
                                'let*',
                                [
                                    [bounds, i64, [loadx, i64, ['i64->ptr', in_a], idx, 8, 0]],
                                    [lo, i64, [shr, bounds, 32]],
                                    [hi, i64, ['and', bounds, 4294967295]],
                                    [mfn, val, [load, val, jp, 56]],
                                    [ctxp, ptr, ['i64->ptr', [load, i64, jp, 24]]],
                                    [xs, val, [load, val, ctxp, 0]],
                                    [comb, val, [load, val, ctxp, 8]],
                                    [init_v, val, [load, val, ctxp, 16]]
                                ],
                                ['set!', wclo, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_pfold_chunk_entry"], 0, 6, [nil]]],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 40, mfn],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 48, comb],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 56, init_v],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 64, xs],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 72, ['fix-word', [shl, lo, 3]]],
                                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 80, ['fix-word', [shl, hi, 3]]]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [res, val, ['call-rt', "rt_b_xa_try", wclo]],
                        [rp, ptr, ['i64->ptr', ['-', ['val->i64', res], 5]]],
                        [tag, val, [load, val, rp, 16]],
                        [payload, val, [load, val, rp, 24]],
                        [is_err, i64, ['if', ['!=', [call, "rt_w2p_is_ok_sym", tag], 0], 0, 1]],
                        [pw, i64, ['val->i64', payload]]
                    ],
                    [
                        'if',
                        ['and', ['==', is_err, 0], ['or', ['==', ['and', pw, 7], 0], ['==', pw, 7]]],
                        [
                            'let',
                            [[out_a, i64, [load, i64, ['i64->ptr', job], 40]]],
                            ['store-rel', i64, ['i64->ptr', ['+', out_a, [shl, idx, 3]]], 0, pw],
                            ['call-void', "rt_w2p_pool_reset_scratch"]
                        ],
                        [
                            'let-mv',
                            [[enc, i64], [eok, i64]],
                            [call, "rt_w2p_pool_try_enc_opt", payload, is_err, 1],
                            [
                                'let',
                                [[out_a, i64, [load, i64, ['i64->ptr', job], 40]]],
                                ['store-rel', i64, ['i64->ptr', ['+', out_a, [shl, idx, 3]]], 0, enc]
                            ],
                            ['call-void', "rt_w2p_pool_reset_scratch"]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_fut_release_blk",
            [[blk, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['<=', blk, 2], [ret]],
            [
                'let',
                [[old, i64, [xadd, i64, ['i64->ptr', ['+', blk, 56]], 0, -1]]],
                [
                    'if',
                    ['==', old, 1],
                    [
                        'let',
                        [[enc, i64, ['load-acq', i64, ['i64->ptr', ['+', blk, 40]], 0]]],
                        [
                            'if',
                            ['and', ['!=', ['and', enc, 7], 0], ['!=', enc, 7]],
                            ['call-void', "rt_w2p_msg_free", ['and', enc, -8]]
                        ],
                        [store, i64, ['i64->ptr', blk], 8, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                        [store, i64, ['i64->ptr', blk], 16, 0],
                        ['call-void', "rt_w2p_msg_free", blk]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_fut_build_clo",
            [[blk, i64], [clear_env_first, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [bp, ptr, ['i64->ptr', blk]],
                    [env_msg, i64, ['if', ['!=', clear_env_first, 0], [xchg, i64, bp, 32, 0], [load, i64, bp, 32]]],
                    [env_lst, val, [nil]]
                ],
                [
                    'if',
                    ['!=', env_msg, 0],
                    [
                        'let',
                        [[ev, val, [call, "rt_w2p_xfer_unpack", env_msg]]],
                        ['if', ['==', clear_env_first, 0], [store, i64, ['i64->ptr', blk], 32, 0]],
                        ['call-void', "rt_w2p_msg_free", env_msg],
                        ['set!', env_lst, ev]
                    ]
                ],
                [
                    'let*',
                    [
                        [bp2, ptr, ['i64->ptr', blk]],
                        [fn_p, i64, [load, i64, bp2, 8]],
                        [ar, i64, [load, i64, bp2, 16]],
                        [nenv, i64, [load, i64, bp2, 24]],
                        [
                            sv,
                            val,
                            [
                                'if',
                                ['==', ['and', ['val->i64', env_lst], 7], 1],
                                [load, val, ['i64->ptr', ['-', ['val->i64', env_lst], 1]], 8],
                                [nil]
                            ]
                        ],
                        [clo, val, [call, "rt_alloc_clo", fn_p, ar, nenv, sv]],
                        [
                            cur,
                            val,
                            [
                                'if',
                                ['==', ['and', ['val->i64', env_lst], 7], 1],
                                [load, val, ['i64->ptr', ['-', ['val->i64', env_lst], 1]], 16],
                                [nil]
                            ]
                        ],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<', i, nenv],
                        [
                            'if',
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            [
                                'let',
                                [
                                    [ev, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    [nx, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                ],
                                [
                                    'call-void',
                                    "rt_rem_slot",
                                    ['+', ['-', ['val->i64', clo], 4], ['+', 40, ['*', i, 8]]],
                                    ['val->i64', ev]
                                ],
                                ['set!', cur, nx]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, clo]
                ]
            ]
        ]
    ].

%% Part 12 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_run_entry .. rt_w2p_exec_future_inline_try (3 routines).
% local
xa_air_rt_w2p_pool_part_12() ->
    [
        [
            routine,
            "rt_w2p_fut_run_entry",
            nil,
            '->',
            [val],
            [
                'let*',
                [
                    [self, val, ['clo-self']],
                    [blk, i64, ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', self], 4]], 40]]],
                    [clo, val, [call, "rt_w2p_fut_build_clo", blk, 0]]
                ],
                [ret, ['call-rt', "rt_call_clo", clo, 0, 0]]
            ]
        ],
        [
            routine,
            "rt_pool_exec_future",
            [[blk, i64]],
            '->',
            [val],
            [
                'let',
                [[wclo, val, [call, "rt_alloc_clo", ['sym-addr', "rt_w2p_fut_run_entry"], 0, 1, [nil]]]],
                [store, val, ['i64->ptr', ['-', ['val->i64', wclo], 4]], 40, ['i64->val', blk]],
                [
                    'let*',
                    [
                        [res, val, [call, "rt_w2p_try_fresh_arena", wclo]],
                        [left, i64, [xchg, i64, ['i64->ptr', blk], 32, 0]]
                    ],
                    ['if', ['!=', left, 0], ['call-void', "rt_w2p_msg_free", left]],
                    [
                        'let*',
                        [
                            [rp, ptr, ['i64->ptr', ['-', ['val->i64', res], 5]]],
                            [tag, val, [load, val, rp, 16]],
                            [payload, val, [load, val, rp, 24]],
                            [is_err, i64, ['if', ['!=', [call, "rt_w2p_is_ok_sym", tag], 0], 0, 1]]
                        ],
                        [
                            'let-mv',
                            [[enc, i64], [eok, i64]],
                            [call, "rt_w2p_pool_try_enc", payload, is_err],
                            [
                                'if',
                                ['and', ['==', is_err, 0], ['!=', eok, 0]],
                                [
                                    progn,
                                    ['store-rel', i64, ['i64->ptr', blk], 40, enc],
                                    ['store-rel', i64, ['i64->ptr', blk], 0, 2],
                                    ['sys-void', futex, blk, 129, 2147483647, 0, 0, 0],
                                    ['call-void', "rt_w2p_fut_release_blk", blk],
                                    [ret, payload]
                                ],
                                [
                                    progn,
                                    ['store-rel', i64, ['i64->ptr', blk], 40, enc],
                                    ['store-rel', i64, ['i64->ptr', blk], 0, 3],
                                    ['sys-void', futex, blk, 129, 2147483647, 0, 0, 0],
                                    ['call-void', "rt_w2p_fut_release_blk", blk],
                                    [ret, payload]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_exec_future_inline_try",
            [[blk, i64], [prev_blk, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [clo, val, [call, "rt_w2p_fut_build_clo", blk, 0]],
                    [payload, val, [call, "rt_call_clo_task", clo, 0, 0]]
                ],
                [
                    'let-mv',
                    [[enc, i64], [eok, i64]],
                    [call, "rt_w2p_pool_try_enc", payload, 0],
                    [store, i64, ['i64->ptr', ['+', ['tc-load', base], 69696]], 0, prev_blk],
                    [store, i64, ['i64->ptr', blk], 72, 0],
                    [
                        'if',
                        ['!=', eok, 0],
                        [
                            progn,
                            ['store-rel', i64, ['i64->ptr', blk], 40, enc],
                            ['store-rel', i64, ['i64->ptr', blk], 0, 2],
                            ['sys-void', futex, blk, 129, 2147483647, 0, 0, 0],
                            ['call-void', "rt_w2p_fut_release_blk", blk],
                            [ret, payload]
                        ],
                        [
                            progn,
                            ['store-rel', i64, ['i64->ptr', blk], 40, enc],
                            ['store-rel', i64, ['i64->ptr', blk], 0, 3],
                            ['sys-void', futex, blk, 129, 2147483647, 0, 0, 0],
                            ['call-void', "rt_w2p_fut_release_blk", blk],
                            [ret, payload]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 13 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_pool_worker_entry (1 routine).
% local
xa_air_rt_w2p_pool_part_13() ->
    [
        [
            routine,
            "rt_pool_worker_entry",
            [[arg, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[l0_gen_seen, i64, 0], [trim_gen, i64, ['if', ['!=', ['tc-load', 'old-start'], 0], 0, -1]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        impl,
                        [static, [progn]],
                        [
                            linux,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0], [break]]
                        ],
                        [
                            android,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0], [break]]
                        ],
                        [
                            apple,
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0], [break]]
                        ]
                    ],
                    [
                        'let',
                        [
                            [l0_gen, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_gen"]], 0]],
                            [did_work, i64, 0]
                        ],
                        [
                            'if',
                            ['!=', l0_gen, l0_gen_seen],
                            [
                                'let',
                                [[j0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_job"]], 0]]],
                                ['set!', l0_gen_seen, l0_gen],
                                [
                                    'if',
                                    ['!=', j0, 0],
                                    [
                                        'let',
                                        [[jn, i64, [load, i64, ['i64->ptr', j0], 8]]],
                                        [
                                            while,
                                            ['==', 1, 1],
                                            [
                                                'let',
                                                [[idx, i64, [xadd, i64, ['i64->ptr', j0], 16, 1]]],
                                                ['if', ['u>=', idx, jn], [break]],
                                                ['call-void', "rt_pool_exec_task", j0, idx],
                                                ['set!', did_work, 1]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [done_p, ptr, ['i64->ptr', ['sym-addr', "rt_pool_l0_done"]]],
                                                [prev, i64, [xadd, i64, done_p, 0, 1]]
                                            ],
                                            [
                                                'if',
                                                ['u>=', ['+', prev, 1], ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                                                ['sys-void', futex, ['sym-addr', "rt_pool_l0_done"], 129, 2147483647, 0, 0, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[j1, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0]]],
                            [
                                'if',
                                ['!=', j1, 0],
                                [
                                    progn,
                                    [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_helpers"]], 0, 1],
                                    [
                                        'let',
                                        [[j1b, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0]]],
                                        [
                                            'if',
                                            ['!=', j1b, 0],
                                            [
                                                'let',
                                                [[jn1, i64, [load, i64, ['i64->ptr', j1b], 8]]],
                                                [
                                                    while,
                                                    ['==', 1, 1],
                                                    [
                                                        'let',
                                                        [[idx, i64, [xadd, i64, ['i64->ptr', j1b], 16, 1]]],
                                                        ['if', ['u>=', idx, jn1], [break]],
                                                        ['call-void', "rt_pool_exec_task", j1b, idx],
                                                        ['set!', did_work, 1],
                                                        [
                                                            'let',
                                                            [[p1, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_done"]], 0, 1]]],
                                                            [
                                                                'if',
                                                                ['u>=', ['+', p1, 1], jn1],
                                                                ['sys-void', futex, ['sym-addr', "rt_pool_l1_done"], 129, 2147483647, 0, 0, 0]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[hp, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_helpers"]], 0, -1]]],
                                        [
                                            'if',
                                            ['==', hp, 1],
                                            ['sys-void', futex, ['sym-addr', "rt_pool_l1_helpers"], 129, 2147483647, 0, 0, 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[ring, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_ring"]], 0]]],
                            [
                                'if',
                                ['!=', ring, 0],
                                [
                                    'let',
                                    [
                                        [hd, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0]],
                                        [tl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0]]
                                    ],
                                    [
                                        'if',
                                        ['!=', hd, tl],
                                        [
                                            'let',
                                            [[flk, i64, ['sym-addr', "rt_pool_fut_lock"]], [blk, i64, 0]],
                                            ['call-void', "rt_spin_lock", flk],
                                            ['call-void', "rt_w2p_tc_lock_set", 32],
                                            [
                                                'let',
                                                [
                                                    [hd2, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0]],
                                                    [tl2, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0]]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', hd2, tl2],
                                                    [
                                                        progn,
                                                        ['set!', blk, [loadx, i64, ['i64->ptr', ring], ['and', hd2, 255], 8, 0]],
                                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0, ['+', hd2, 1]]
                                                    ]
                                                ]
                                            ],
                                            ['call-void', "rt_w2p_tc_lock_clr", 32],
                                            ['call-void', "rt_spin_unlock", flk],
                                            [
                                                'if',
                                                ['!=', blk, 0],
                                                [
                                                    'let-mv',
                                                    [[old, i64], [ok, b1]],
                                                    [cas, i64, ['i64->ptr', blk], 0, 0, 1],
                                                    [
                                                        'if',
                                                        ok,
                                                        [
                                                            progn,
                                                            [call, "rt_pool_exec_future", blk],
                                                            ['call-void', "rt_w2p_pool_reset_scratch"],
                                                            ['set!', did_work, 1]
                                                        ],
                                                        ['call-void', "rt_w2p_fut_release_blk", blk]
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
                            ['==', did_work, 0],
                            [
                                'let',
                                [[sp, i64, 0], [got_w, i64, 0]],
                                [
                                    while,
                                    ['<', sp, 256],
                                    [
                                        'if',
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_gen"]], 0], l0_gen_seen],
                                        [progn, ['set!', got_w, 1], [break]]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0], 0],
                                        [progn, ['set!', got_w, 1], [break]]
                                    ],
                                    [
                                        'let',
                                        [[r2, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_ring"]], 0]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', r2, 0],
                                                [
                                                    '!=',
                                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0],
                                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0]
                                                ]
                                            ],
                                            [progn, ['set!', got_w, 1], [break]]
                                        ]
                                    ],
                                    ['spin-hint'],
                                    ['set!', sp, ['+', sp, 1]]
                                ],
                                [
                                    'if',
                                    ['==', got_w, 0],
                                    [
                                        'let',
                                        [[ws2, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_gen"]], 0], l0_gen_seen],
                                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0], 0]
                                            ],
                                            [
                                                'let',
                                                [[r3, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_ring"]], 0]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', r3, 0],
                                                        [
                                                            '==',
                                                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0],
                                                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0]
                                                        ]
                                                    ],
                                                    ['set!', trim_gen, [call, "rt_w2p_pool_park", ws2, trim_gen, l0_gen_seen]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_w2p_poa_drop", ['+', ['tc-load', base], 69952]]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_park",
            [[ws2, i64], [trim_gen, i64], [gen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['and', ['>=', trim_gen, 0], ['!=', trim_gen, gen]],
                [
                    progn,
                    [
                        'if',
                        ['!=', [call, "rt_w2p_pool_park_grace", ws2], 0],
                        [ret, [call, "rt_w2p_pool_park_trim", trim_gen, gen]]
                    ],
                    [ret, trim_gen]
                ]
            ],
            [
                impl,
                [static, ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws2, 0, 0, 0]],
                [
                    linux,
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0],
                        ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws2, 0, 0, 0]
                    ]
                ],
                [
                    android,
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0],
                        ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws2, 0, 0, 0]
                    ]
                ],
                [
                    apple,
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_stop"]], 0], 0],
                        ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws2, 0, 0, 0]
                    ]
                ],
                [portable, ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws2, 0, 0, 0]]
            ],
            [ret, trim_gen]
        ],
        [
            routine,
            "rt_w2p_pool_park_grace",
            [[ws, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    static,
                    [
                        'let',
                        [[ts, ptr, [alloca, 16]]],
                        [store, i64, ts, 0, 0],
                        [store, i64, ts, 8, 50000000],
                        [
                            ret,
                            [
                                select,
                                ['==', [sys, futex, ['sym-addr', "rt_pool_wake_seq"], 128, ws, ['ptr->i64', ts], 0, 0], -110],
                                1,
                                0
                            ]
                        ]
                    ]
                ],
                [portable, [ret, 1]]
            ]
        ]
    ].

%% Part 14 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_init_abort (1 routine).
% local
xa_air_rt_w2p_pool_part_14() ->
    [
        [
            routine,
            "rt_w2p_pool_init_abort",
            [[spawned, i64], [plk, i64]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, spawned],
            [
                'if',
                ['>', spawned, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, ['or', 1, [shl, spawned, 8]]]
            ],
            ['call-void', "rt_spin_unlock", plk],
            [tailcall, "rt_fatal_str", [data, "rt_d_w2p_msg_clone_err"]]
        ]
    ].

%% Piece 1 of rt_pool_ensure_init: worker slot allocation and TC setup loop.
% local
xa_air_rt_w2p_pool_init_piece_1() ->
    [
        'let*',
        [
            [cap, i64, [call, "rt_w2p_pool_worker_count"]],
            [nw, i64, ['if', ['>', cap, 7], 7, cap]],
            [nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]],
            [descs, i64, ['ptr->i64', [alloca, 280]]],
            [i, i64, 0]
        ],
        [
            'if',
            ['<=', cap, 0],
            [
                progn,
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, 1],
                ['call-void', "rt_spin_unlock", plk],
                [ret]
            ]
        ],
        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, nw],
        [
            while,
            ['<', i, nw],
            [
                'let',
                [[blk, i64, [sys, mmap, 0, 2228224, 3, 34, -1, 0]]],
                [
                    'if',
                    ['or', ['<=', blk, 0], ['u>', blk, -4096]],
                    [
                        'let',
                        [[k, i64, 0]],
                        [
                            while,
                            ['<', k, i],
                            [
                                'let*',
                                [
                                    [dp, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                    [kb, i64, [load, i64, dp, 0]],
                                    [kn, i64, [load, i64, dp, 8]],
                                    [kw, i64, [load, i64, dp, 16]],
                                    [ko, i64, [load, i64, dp, 24]],
                                    [ke, i64, [load, i64, dp, 32]]
                                ],
                                ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                ['sys-void', munmap, kn, kw],
                                ['sys-void', munmap, kb, 2228224]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        ['call-void', "rt_w2p_pool_init_abort", 0, plk]
                    ]
                ],
                [
                    'if',
                    ['<', [sys, mprotect, blk, 4096, 0], 0],
                    [
                        'let',
                        [[k, i64, 0]],
                        ['sys-void', munmap, blk, 2228224],
                        [
                            while,
                            ['<', k, i],
                            [
                                'let*',
                                [
                                    [dp, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                    [kb, i64, [load, i64, dp, 0]],
                                    [kn, i64, [load, i64, dp, 8]],
                                    [kw, i64, [load, i64, dp, 16]],
                                    [ko, i64, [load, i64, dp, 24]],
                                    [ke, i64, [load, i64, dp, 32]]
                                ],
                                ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                ['sys-void', munmap, kn, kw],
                                ['sys-void', munmap, kb, 2228224]
                            ],
                            ['set!', k, ['+', k, 1]]
                        ],
                        ['call-void', "rt_w2p_pool_init_abort", 0, plk]
                    ]
                ],
                [
                    'let*',
                    [[wsz, i64, wsz0], [mfl, i64, mfl0], [ns, i64, [sys, mmap, 0, wsz, 3, mfl, -1, 0]]],
                    [
                        'if',
                        ['and', ['or', ['<=', ns, 0], ['u>', ns, -4096]], ['!=', mfl, 34]],
                        [progn, ['set!', wsz, 16777216], ['set!', mfl, 34], ['set!', ns, [sys, mmap, 0, wsz, 3, 34, -1, 0]]]
                    ],
                    [
                        'if',
                        ['or', ['<=', ns, 0], ['u>', ns, -4096]],
                        [
                            'let',
                            [[k, i64, 0]],
                            ['sys-void', munmap, blk, 2228224],
                            [
                                while,
                                ['<', k, i],
                                [
                                    'let*',
                                    [
                                        [dp, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                        [kb, i64, [load, i64, dp, 0]],
                                        [kn, i64, [load, i64, dp, 8]],
                                        [kw, i64, [load, i64, dp, 16]],
                                        [ko, i64, [load, i64, dp, 24]],
                                        [ke, i64, [load, i64, dp, 32]]
                                    ],
                                    ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                    ['sys-void', munmap, kn, kw],
                                    ['sys-void', munmap, kb, 2228224]
                                ],
                                ['set!', k, ['+', k, 1]]
                            ],
                            ['call-void', "rt_w2p_pool_init_abort", 0, plk]
                        ]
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
                                [tp, ptr, ['i64->ptr', tc]],
                                [dp, ptr, ['i64->ptr', ['+', descs, ['*', i, 40]]]]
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
                            [store, i64, dp, 0, blk],
                            [store, i64, dp, 8, ns],
                            [store, i64, dp, 16, wsz],
                            [store, i64, dp, 24, os],
                            [store, i64, dp, 32, oe]
                        ]
                    ]
                ]
            ],
            ['set!', i, ['+', i, 1]]
        ]
    ].

%% Piece 2 of rt_pool_ensure_init: thread spawn loop and pool publication.
% local
xa_air_rt_w2p_pool_init_piece_2() ->
    [
        ['set!', i, 0],
        [
            while,
            ['<', i, nw],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [
                            [dp, ptr, ['i64->ptr', ['+', descs, ['*', i, 40]]]],
                            [blk, i64, [load, i64, dp, 0]],
                            [tc, i64, ['+', blk, 2097152]],
                            [hout, i64, ['ptr->i64', [alloca, 8]]],
                            [
                                tid,
                                i64,
                                [call, "rt_pal_thread_spawn_tc_lib", ['sym-addr', "rt_pool_worker_entry"], 0, tc, hout, 0]
                            ]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['>=', tid, 0],
                                ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 0]
                            ],
                            [
                                'let',
                                [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, i, 4]]]]],
                                [store, i64, ep, 0, ['or', [load, i64, ['i64->ptr', hout], 0], [shl, 1, 63]]],
                                [store, i64, ep, 8, tc]
                            ]
                        ],
                        [
                            'if',
                            ['<', tid, 0],
                            [
                                'let',
                                [[k, i64, i]],
                                [
                                    while,
                                    ['<', k, nw],
                                    [
                                        'let*',
                                        [
                                            [dp2, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                            [kb, i64, [load, i64, dp2, 0]],
                                            [kn, i64, [load, i64, dp2, 8]],
                                            [kw, i64, [load, i64, dp2, 16]],
                                            [ko, i64, [load, i64, dp2, 24]],
                                            [ke, i64, [load, i64, dp2, 32]]
                                        ],
                                        ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                        ['sys-void', munmap, kn, kw],
                                        ['sys-void', munmap, kb, 2228224]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['call-void', "rt_w2p_pool_init_abort", i, plk]
                            ]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let*',
                        [
                            [dp, ptr, ['i64->ptr', ['+', descs, ['*', i, 40]]]],
                            [blk, i64, [load, i64, dp, 0]],
                            [tc, i64, ['+', blk, 2097152]],
                            [hout, i64, ['ptr->i64', [alloca, 8]]],
                            [tid, i64, [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_pool_worker_entry"], 0, tc, hout]]
                        ],
                        [
                            'if',
                            ['>=', tid, 0],
                            [
                                'let',
                                [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, i, 4]]]]],
                                [store, i64, ep, 0, [load, i64, ['i64->ptr', hout], 0]],
                                [store, i64, ep, 8, tc]
                            ]
                        ],
                        [
                            'if',
                            ['<', tid, 0],
                            [
                                'let',
                                [[k, i64, i]],
                                [
                                    while,
                                    ['<', k, nw],
                                    [
                                        'let*',
                                        [
                                            [dp2, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                            [kb, i64, [load, i64, dp2, 0]],
                                            [kn, i64, [load, i64, dp2, 8]],
                                            [kw, i64, [load, i64, dp2, 16]],
                                            [ko, i64, [load, i64, dp2, 24]],
                                            [ke, i64, [load, i64, dp2, 32]]
                                        ],
                                        ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                        ['sys-void', munmap, kn, kw],
                                        ['sys-void', munmap, kb, 2228224]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0, i],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0, ['or', 1, [shl, i, 8]]],
                                ['call-void', "rt_spin_unlock", plk],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [
                            [dp, ptr, ['i64->ptr', ['+', descs, ['*', i, 40]]]],
                            [blk, i64, [load, i64, dp, 0]],
                            [tc, i64, ['+', blk, 2097152]],
                            [
                                tid,
                                i64,
                                [call, "rt_pal_spawn_thread", ['sym-addr', "rt_pool_worker_entry"], 0, blk, 2097152, tc, 0]
                            ]
                        ],
                        [
                            impl,
                            [static, [progn]],
                            [
                                linux,
                                [
                                    'if',
                                    ['u<=', tid, -4096],
                                    [
                                        'let',
                                        [[ep, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_lib_pool_thr"], [shl, i, 4]]]]],
                                        [store, i64, ep, 0, tid],
                                        [store, i64, ep, 8, tc]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['u>', tid, -4096],
                            [
                                'let',
                                [[k, i64, i]],
                                [
                                    while,
                                    ['<', k, nw],
                                    [
                                        'let*',
                                        [
                                            [dp2, ptr, ['i64->ptr', ['+', descs, ['*', k, 40]]]],
                                            [kb, i64, [load, i64, dp2, 0]],
                                            [kn, i64, [load, i64, dp2, 8]],
                                            [kw, i64, [load, i64, dp2, 16]],
                                            [ko, i64, [load, i64, dp2, 24]],
                                            [ke, i64, [load, i64, dp2, 32]]
                                        ],
                                        ['if', ['and', ['!=', ko, 0], ['u>', ke, ko]], ['sys-void', munmap, ko, ['-', ke, ko]]],
                                        ['sys-void', munmap, kn, kw],
                                        ['sys-void', munmap, kb, 2228224]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['call-void', "rt_w2p_pool_init_abort", i, plk]
                            ]
                        ]
                    ]
                ]
            ],
            ['set!', i, ['+', i, 1]]
        ],
        [
            'store-rel',
            i64,
            ['i64->ptr', ['sym-addr', "rt_pool_inited"]],
            0,
            ['or', 1, [shl, ['if', ['==', mfl0, 16418], cap, nw], 8]]
        ],
        ['call-void', "rt_spin_unlock", plk]
    ].

%% Rebuilds rt_pool_ensure_init from quoted pieces so every helper stays under the size cap.
% local
xa_air_rt_w2p_pool_ensure_init_form() ->
    xa_air_rt_w2p_concat(
        [
            [
                routine,
                "rt_pool_ensure_init",
                nil,
                '->',
                nil,
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0], [ret]]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            'let',
                            [[plk, i64, ['sym-addr', "rt_pool_lock"]]],
                            ['call-void', "rt_spin_lock", plk],
                            [
                                'if',
                                ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_inited"]], 0], 0],
                                [progn, ['call-void', "rt_spin_unlock", plk], [ret]]
                            ]
                        ],
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    ['let-mv', [[wsz0, i64], [mfl0, i64]], [call, "rt_w2p_pool_nursery_sz"]],
                                    [xa_air_rt_w2p_concat([xa_air_rt_w2p_pool_init_piece_1(), xa_air_rt_w2p_pool_init_piece_2()])]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    ).

%% Part 15 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_run_l0 .. rt_b_pmap (2 routines).
% local
xa_air_rt_w2p_pool_part_15() ->
    [
        [
            routine,
            "rt_w2p_pool_run_l0",
            [[job, i64]],
            '->',
            nil,
            [
                'let',
                [[save_buf, i64, ['ptr->i64', [alloca, 3088]]], [jn, i64, [load, i64, ['i64->ptr', job], 8]]],
                ['call-void', "rt_w2p_pool_enter_steal", save_buf, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_done"]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_job"]], 0, job],
                [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_gen"]], 0, 1],
                [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                [
                    'sys-void',
                    futex,
                    ['sym-addr', "rt_pool_wake_seq"],
                    129,
                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0],
                    0,
                    0,
                    0
                ],
                ['call-void', "rt_w2p_pool_grow", ['-', jn, 1]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[idx, i64, [xadd, i64, ['i64->ptr', job], 16, 1]]],
                        ['if', ['u>=', idx, jn], [break]],
                        ['call-void', "rt_pool_exec_task", job, idx]
                    ]
                ],
                [
                    'let',
                    [
                        [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0]],
                        [done_p, ptr, ['i64->ptr', ['sym-addr', "rt_pool_l0_done"]]],
                        [sp, i64, 0]
                    ],
                    [
                        while,
                        ['<', sp, 1024],
                        ['if', ['u>=', ['load-acq', i64, done_p, 0], nw], [break]],
                        ['spin-hint'],
                        ['set!', sp, ['+', sp, 1]]
                    ],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[d, i64, ['load-acq', i64, done_p, 0]]],
                            ['if', ['u>=', d, nw], [break]],
                            ['sys-void', futex, ['sym-addr', "rt_pool_l0_done"], 128, d, 0, 0, 0]
                        ]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_job"]], 0, 0],
                ['call-void', "rt_w2p_pool_exit_steal", save_buf]
            ]
        ],
        [
            routine,
            "rt_b_pmap",
            [[fn, val], [xs, val]],
            '->',
            [val],
            ['if', ['==', ['tc-load', sandbox], 2], [progn, ['call-void', "rt_sb_cap_err"], [ret, [nil]]]],
            [
                'if',
                ['!=', ['and', ['val->i64', fn], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [
                impl,
                [wasm32, [progn]],
                [
                    portable,
                    ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn]],
                    ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', xs]]
                ]
            ],
            ['if', ['==', ['val->i64', xs], 7], [ret, [nil]]],
            [
                'let',
                [[cur, val, xs], [cnt, i64, 0]],
                [
                    while,
                    ['!=', ['val->i64', cur], 7],
                    [
                        'if',
                        ['!=', ['and', ['val->i64', cur], 7], 1],
                        [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
                    ],
                    ['set!', cnt, ['+', cnt, 1]],
                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                ],
                [
                    impl,
                    [
                        wasm32,
                        [
                            'let',
                            [[racc, val, [nil]], [c3, val, xs]],
                            [
                                while,
                                ['==', ['and', ['val->i64', c3], 7], 1],
                                [
                                    'let',
                                    [
                                        [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 8]],
                                        [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 16]]
                                    ],
                                    ['set!', c3, tl],
                                    [
                                        'let',
                                        [
                                            [
                                                rv,
                                                val,
                                                [
                                                    'if',
                                                    ['==', ['tc-load', 'arena-depth'], 0],
                                                    ['call-clo', fn, hd],
                                                    [call, "rt_w2p_wasm_call1", fn, hd]
                                                ]
                                            ]
                                        ],
                                        ['set!', racc, [call, "rt_b_cons", rv, racc]]
                                    ]
                                ]
                            ],
                            [ret, [call, "rt_b_reverse", racc]]
                        ]
                    ],
                    [
                        portable,
                        [
                            'if',
                            ['==', cnt, 1],
                            [
                                'let*',
                                [
                                    [el, val, [load, val, ['i64->ptr', ['-', ['val->i64', xs], 1]], 8]],
                                    [av, val, [call, "rt_w2p_alloc_vec_nil", 1]]
                                ],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', el]],
                                ['let', [[r, val, [call, "rt_call_clo_task_vec", fn, av]]], [ret, [call, "rt_b_cons", r, [nil]]]]
                            ]
                        ],
                        [
                            'let',
                            [[use_pool, i64, 0], [l0lk, i64, ['sym-addr', "rt_pool_l0_lock"]]],
                            [
                                'if',
                                ['and', ['!=', ['tc-load', 'non-main'], 2], ['==', [call, "rt_w2p_in_jit_call_p"], 0]],
                                [
                                    progn,
                                    ['call-void', "rt_w2p_enter_multicore"],
                                    ['call-void', "rt_pool_ensure_init"],
                                    [
                                        'if',
                                        ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 0],
                                        [
                                            'let-mv',
                                            [[old, i64], [ok, b1]],
                                            [cas, i64, ['i64->ptr', l0lk], 0, 0, 1],
                                            ['if', ok, [progn, ['call-void', "rt_w2p_tc_lock_set", 4], ['set!', use_pool, 1]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['!=', use_pool, 0],
                                [
                                    'let*',
                                    [
                                        [job, i64, [call, "rt_w2p_pool_prep_job", 0, cnt, l0lk]],
                                        [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                                        [c2, val, xs],
                                        [i, i64, 0]
                                    ],
                                    [store, val, ['i64->ptr', job], 56, fn],
                                    [
                                        while,
                                        ['<', i, cnt],
                                        [
                                            'let',
                                            [
                                                [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                                [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                                            ],
                                            [storex, val, ['i64->ptr', in_a], i, 8, 0, hd],
                                            ['set!', c2, tl],
                                            ['set!', i, ['+', i, 1]]
                                        ]
                                    ],
                                    ['call-void', "rt_w2p_pool_run_l0", job],
                                    [
                                        'let*',
                                        [
                                            [out_a, i64, [load, i64, ['i64->ptr', job], 40]],
                                            [mbytes, i64, [load, i64, ['i64->ptr', job], 48]],
                                            [local_out, i64, ['ptr->i64', [alloca, 1008]]],
                                            [res_arr, i64, out_a]
                                        ],
                                        [
                                            'if',
                                            ['==', mbytes, 0],
                                            [
                                                progn,
                                                [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, cnt, 3]],
                                                ['set!', res_arr, local_out]
                                            ]
                                        ],
                                        ['call-void', "rt_w2p_tc_lock_clr", 4],
                                        ['call-void', "rt_spin_unlock", l0lk],
                                        ['call-void', "rt_w2p_pool_check_traps", res_arr, cnt, ['if', ['!=', mbytes, 0], 1, 0], job, 0],
                                        [
                                            'let',
                                            [[tc0, i64, ['tc-load', base]]],
                                            [store, i64, ['i64->ptr', ['+', tc0, 69656]], 0, ['if', ['!=', mbytes, 0], job, 0]],
                                            [store, i64, ['i64->ptr', ['+', tc0, 69664]], 0, mbytes],
                                            [store, i64, ['i64->ptr', ['+', tc0, 69672]], 0, res_arr],
                                            [store, i64, ['i64->ptr', ['+', tc0, 69680]], 0, cnt],
                                            [store, i64, ['i64->ptr', ['+', tc0, 69688]], 0, 0]
                                        ],
                                        [
                                            'let',
                                            [[acc, val, [nil]], [k, i64, ['-', cnt, 1]]],
                                            [
                                                while,
                                                ['>=', k, 0],
                                                [
                                                    'let*',
                                                    [
                                                        [enc, i64, [loadx, i64, ['i64->ptr', res_arr], k, 8, 0]],
                                                        [dv, val, [call, "rt_w2p_pool_dec_out", enc, 0]]
                                                    ],
                                                    [storex, i64, ['i64->ptr', res_arr], k, 8, 0, 0],
                                                    ['set!', acc, [call, "rt_b_cons", dv, acc]]
                                                ],
                                                ['set!', k, ['-', k, 1]]
                                            ],
                                            ['if', ['!=', mbytes, 0], ['sys-void', munmap, job, mbytes]],
                                            [
                                                'let',
                                                [[tc1, i64, ['tc-load', base]]],
                                                [store, i64, ['i64->ptr', ['+', tc1, 69656]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc1, 69664]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc1, 69672]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc1, 69680]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc1, 69688]], 0, 0]
                                            ],
                                            [ret, acc]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[racc, val, [nil]], [c3, val, xs], [av, val, [call, "rt_w2p_alloc_vec_nil", 1]]],
                                [
                                    while,
                                    ['==', ['and', ['val->i64', c3], 7], 1],
                                    ['call-void', "rt_w1s_sb_tick"],
                                    [
                                        'let',
                                        [
                                            [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 8]],
                                            [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c3], 1]], 16]]
                                        ],
                                        ['set!', c3, tl],
                                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', hd]],
                                        [
                                            'let',
                                            [[rv, val, [call, "rt_call_clo_task_vec", fn, av]]],
                                            ['set!', racc, [call, "rt_b_cons", rv, racc]]
                                        ]
                                    ]
                                ],
                                [ret, [call, "rt_b_reverse", racc]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 16 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_pmap_vec (1 routine).
% local
xa_air_rt_w2p_pool_part_16() ->
    [
        [
            routine,
            "rt_b_pmap_vec",
            [[fn, val], [v, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', fn], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [
                'let',
                [[wv, i64, ['val->i64', v]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wv, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wv, 5]], 0], 248], 104]
                    ],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ],
                [
                    impl,
                    [wasm32, [progn]],
                    [
                        portable,
                        ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', fn]],
                        ['call-void', "rt_ext_bytes_prescan_no_host", wv]
                    ]
                ],
                [
                    'let',
                    [[n, i64, [load, i64, ['i64->ptr', ['-', wv, 5]], 8]]],
                    ['if', ['==', n, 0], [ret, [call, "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'let',
                                [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, n],
                                    [
                                        'let*',
                                        [
                                            [el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]],
                                            [
                                                rv,
                                                val,
                                                [
                                                    'if',
                                                    ['==', ['tc-load', 'arena-depth'], 0],
                                                    ['call-clo', fn, el],
                                                    [call, "rt_w2p_wasm_call1", fn, el]
                                                ]
                                            ]
                                        ],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, [shl, i, 3]]],
                                            ['val->i64', rv]
                                        ]
                                    ],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                [ret, out]
                            ]
                        ],
                        [
                            portable,
                            [
                                'let',
                                [[use_pool, i64, 0], [l0lk, i64, ['sym-addr', "rt_pool_l0_lock"]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', ['tc-load', sandbox], 2],
                                        ['!=', ['tc-load', 'non-main'], 2],
                                        ['>=', n, 4],
                                        ['==', [call, "rt_w2p_in_jit_call_p"], 0]
                                    ],
                                    [
                                        progn,
                                        ['call-void', "rt_w2p_enter_multicore"],
                                        ['call-void', "rt_pool_ensure_init"],
                                        [
                                            'if',
                                            ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 0],
                                            [
                                                'let-mv',
                                                [[old, i64], [ok, b1]],
                                                [cas, i64, ['i64->ptr', l0lk], 0, 0, 1],
                                                ['if', ok, [progn, ['call-void', "rt_w2p_tc_lock_set", 4], ['set!', use_pool, 1]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', use_pool, 0],
                                    [
                                        'if',
                                        ['<=', n, 126],
                                        [
                                            'let*',
                                            [
                                                [job, i64, [call, "rt_w2p_pool_prep_job", 0, n, l0lk]],
                                                [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                                                [i, i64, 0]
                                            ],
                                            [store, val, ['i64->ptr', job], 56, fn],
                                            [
                                                while,
                                                ['<', i, n],
                                                [
                                                    storex,
                                                    val,
                                                    ['i64->ptr', in_a],
                                                    i,
                                                    8,
                                                    0,
                                                    [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]
                                                ],
                                                ['set!', i, ['+', i, 1]]
                                            ],
                                            ['call-void', "rt_w2p_pool_run_l0", job],
                                            [
                                                'let',
                                                [[out_a, i64, [load, i64, ['i64->ptr', job], 40]], [local_out, i64, ['ptr->i64', [alloca, 1008]]]],
                                                [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, n, 3]],
                                                ['call-void', "rt_w2p_tc_lock_clr", 4],
                                                ['call-void', "rt_spin_unlock", l0lk],
                                                ['call-void', "rt_w2p_pool_check_traps", local_out, n, 0, 0, 0],
                                                [ret, [call, "rt_w2p_pmap_vec_dec_direct", local_out, n]]
                                            ]
                                        ],
                                        [
                                            'let*',
                                            [
                                                [nw, i64, [call, "rt_w2p_pool_chunk_workers"]],
                                                [nchunks, i64, [shl, ['+', nw, 1], 1]],
                                                [job, i64, [call, "rt_w2p_pool_prep_job", 3, nchunks, l0lk]],
                                                [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                                                [c, i64, 0],
                                                [prev, i64, 0]
                                            ],
                                            [store, val, ['i64->ptr', job], 56, fn],
                                            [store, val, ['i64->ptr', job], 24, v],
                                            [
                                                while,
                                                ['<', c, nchunks],
                                                [
                                                    'let',
                                                    [[hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]]],
                                                    [storex, i64, ['i64->ptr', in_a], c, 8, 0, ['or', [shl, prev, 32], hi]],
                                                    ['set!', prev, hi]
                                                ],
                                                ['set!', c, ['+', c, 1]]
                                            ],
                                            ['call-void', "rt_w2p_pool_run_l0", job],
                                            [
                                                'let',
                                                [[out_a, i64, [load, i64, ['i64->ptr', job], 40]], [local_out, i64, ['ptr->i64', [alloca, 256]]]],
                                                [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, nchunks, 3]],
                                                ['call-void', "rt_w2p_tc_lock_clr", 4],
                                                ['call-void', "rt_spin_unlock", l0lk],
                                                ['call-void', "rt_w2p_pool_check_traps", local_out, nchunks, 0, 0, 0],
                                                [ret, [call, "rt_w2p_pmap_vec_dec_chunks", local_out, nchunks, n]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [out, val, [call, "rt_w2p_alloc_vec_nil", n]],
                                        [i, i64, 0],
                                        [av, val, [call, "rt_w2p_alloc_vec_nil", 1]]
                                    ],
                                    [
                                        while,
                                        ['<', i, n],
                                        ['call-void', "rt_w1s_sb_tick"],
                                        [
                                            'let',
                                            [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16]]],
                                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av], 5], 16], ['val->i64', el]],
                                            [
                                                'let',
                                                [[rv, val, [call, "rt_call_clo_task_vec", fn, av]]],
                                                [
                                                    'call-void',
                                                    "rt_rem_slot",
                                                    ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', i, 8]]],
                                                    ['val->i64', rv]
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
                ]
            ]
        ]
    ].

%% Part 16b of the work-steal pool routine bundle: parallel decode of pmap-vec task images into the caller's heap.
% local
xa_air_rt_w2p_pool_part_16b() ->
    [
        [
            routine,
            "rt_w2p_pool_rec_set",
            [[arr, i64], [m, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [store, i64, ['i64->ptr', ['+', tc, 69656]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69664]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69672]], 0, arr],
                [store, i64, ['i64->ptr', ['+', tc, 69680]], 0, m],
                [store, i64, ['i64->ptr', ['+', tc, 69688]], 0, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_dec_par_p",
            [[e, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['and', e, 7], 1], [ret, 0]],
            [
                'let',
                [[msg, i64, ['and', e, -8]]],
                ['if', ['!=', [load, i64, ['i64->ptr', msg], 40], 0], [ret, 0]],
                [ret, [select, ['!=', [load, i64, ['i64->ptr', msg], 32], 0], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_decode_par",
            [[arr, i64], [m, i64]],
            '->',
            [i64],
            ['if', ['<', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 2], [ret, 0]],
            [
                'let',
                [[total, i64, 0], [k, i64, 0], [l0lk, i64, ['sym-addr', "rt_pool_l0_lock"]]],
                [
                    while,
                    ['<', k, m],
                    [
                        'let',
                        [[e, i64, [loadx, i64, ['i64->ptr', arr], k, 8, 0]]],
                        [
                            'if',
                            ['!=', [call, "rt_w2p_pool_dec_par_p", e], 0],
                            ['set!', total, ['+', total, [load, i64, ['i64->ptr', ['and', e, -8]], 32]]]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                ['if', ['or', ['u<', total, 65536], ['u>', total, 536870912]], [ret, 0]],
                [
                    'let-mv',
                    [[old, i64], [ok, b1]],
                    [cas, i64, ['i64->ptr', l0lk], 0, 0, 1],
                    ['if', ['not', ok], [ret, 0]]
                ],
                ['call-void', "rt_w2p_tc_lock_set", 4],
                [
                    'let*',
                    [
                        [base, i64, [call, "rt_alloc", total]],
                        [job, i64, [call, "rt_w2p_pool_prep_job", 5, m, l0lk]],
                        [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                        [out_a, i64, [load, i64, ['i64->ptr', job], 40]],
                        [off, i64, base]
                    ],
                    ['set!', k, 0],
                    [
                        while,
                        ['<', k, m],
                        [
                            'let',
                            [[e, i64, [loadx, i64, ['i64->ptr', arr], k, 8, 0]]],
                            [
                                'if',
                                ['!=', [call, "rt_w2p_pool_dec_par_p", e], 0],
                                [
                                    progn,
                                    [storex, i64, ['i64->ptr', in_a], k, 8, 0, ['and', e, -8]],
                                    [storex, i64, ['i64->ptr', out_a], k, 8, 0, off],
                                    ['set!', off, ['+', off, [load, i64, ['i64->ptr', ['and', e, -8]], 32]]]
                                ],
                                [storex, i64, ['i64->ptr', in_a], k, 8, 0, 0]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['call-void', "rt_w2p_pool_run_l0", job],
                    ['call-void', "rt_w2p_tc_lock_clr", 4],
                    ['call-void', "rt_spin_unlock", l0lk],
                    [ret, base]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pool_dec_at",
            [[e, i64], [dst, i64]],
            '->',
            [val],
            [
                'let*',
                [[msg, i64, ['and', e, -8]], [root, i64, [load, i64, ['i64->ptr', msg], 24]]],
                ['call-void', "rt_w2p_msg_free", msg],
                [
                    'if',
                    ['and', ['<', root, 0], ['!=', ['and', root, 7], 0]],
                    [ret, ['i64->val', ['+', root, ['xor', dst, -9223372036854775808]]]]
                ],
                [ret, ['i64->val', root]]
            ]
        ],
        [
            routine,
            "rt_w2p_pmap_vec_dec_direct",
            [[arr, i64], [n, i64]],
            '->',
            [val],
            ['call-void', "rt_w2p_pool_rec_set", arr, n],
            [
                'let*',
                [
                    [out, val, [call, "rt_w2p_alloc_vec_nil", n]],
                    [off, i64, [call, "rt_w2p_pool_decode_par", arr, n]],
                    [k, i64, 0]
                ],
                [
                    'if',
                    ['!=', off, 0],
                    [
                        while,
                        ['<', k, n],
                        [
                            'let',
                            [[e, i64, [loadx, i64, ['i64->ptr', arr], k, 8, 0]]],
                            [
                                'if',
                                ['!=', [call, "rt_w2p_pool_dec_par_p", e], 0],
                                [
                                    'let',
                                    [[sz, i64, [load, i64, ['i64->ptr', ['and', e, -8]], 32]]],
                                    [storex, i64, ['i64->ptr', arr], k, 8, 0, 5],
                                    [
                                        'let',
                                        [[dv, val, [call, "rt_w2p_pool_dec_at", e, off]]],
                                        [
                                            'call-void',
                                            "rt_rem_slot",
                                            ['+', ['-', ['val->i64', out], 5], ['+', 16, [shl, k, 3]]],
                                            ['val->i64', dv]
                                        ]
                                    ],
                                    ['set!', off, ['+', off, sz]]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ]
                ],
                ['set!', k, 0],
                [
                    while,
                    ['<', k, n],
                    [
                        'let',
                        [[e, i64, [loadx, i64, ['i64->ptr', arr], k, 8, 0]]],
                        [
                            'if',
                            ['!=', e, 5],
                            [
                                'let',
                                [[dv, val, [call, "rt_w2p_pool_dec_out", e, 0]]],
                                [storex, i64, ['i64->ptr', arr], k, 8, 0, 5],
                                [
                                    'call-void',
                                    "rt_rem_slot",
                                    ['+', ['-', ['val->i64', out], 5], ['+', 16, [shl, k, 3]]],
                                    ['val->i64', dv]
                                ]
                            ]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                [call, "rt_w2p_pool_rec_clear"],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w2p_pmap_vec_put_chunk",
            [[out, val], [subv, val], [lo, i64]],
            '->',
            nil,
            [
                'let',
                [[sn, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', subv], 5]], 8]], [si, i64, 0]],
                [
                    while,
                    ['<', si, sn],
                    [
                        'let',
                        [[el, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', subv], 5]], si, 8, 16]]],
                        [
                            'call-void',
                            "rt_rem_slot",
                            ['+', ['-', ['val->i64', out], 5], ['+', 16, [shl, ['+', lo, si], 3]]],
                            ['val->i64', el]
                        ]
                    ],
                    ['set!', si, ['+', si, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w2p_pmap_vec_dec_chunks",
            [[arr, i64], [nchunks, i64], [n, i64]],
            '->',
            [val],
            ['call-void', "rt_w2p_pool_rec_set", arr, nchunks],
            [
                'let*',
                [
                    [out, val, [call, "rt_w2p_alloc_vec_nil", n]],
                    [off, i64, [call, "rt_w2p_pool_decode_par", arr, nchunks]],
                    [ci, i64, 0]
                ],
                [
                    'if',
                    ['!=', off, 0],
                    [
                        while,
                        ['<', ci, nchunks],
                        [
                            'let',
                            [[e, i64, [loadx, i64, ['i64->ptr', arr], ci, 8, 0]]],
                            [
                                'if',
                                ['!=', [call, "rt_w2p_pool_dec_par_p", e], 0],
                                [
                                    'let',
                                    [[sz, i64, [load, i64, ['i64->ptr', ['and', e, -8]], 32]]],
                                    [storex, i64, ['i64->ptr', arr], ci, 8, 0, 5],
                                    [
                                        'let',
                                        [[subv, val, [call, "rt_w2p_pool_dec_at", e, off]]],
                                        ['call-void', "rt_w2p_pmap_vec_put_chunk", out, subv, [udiv, ['*', ci, n], nchunks]]
                                    ],
                                    ['set!', off, ['+', off, sz]]
                                ]
                            ]
                        ],
                        ['set!', ci, ['+', ci, 1]]
                    ]
                ],
                ['set!', ci, 0],
                [
                    while,
                    ['<', ci, nchunks],
                    [
                        'let',
                        [[e, i64, [loadx, i64, ['i64->ptr', arr], ci, 8, 0]]],
                        [
                            'if',
                            ['!=', e, 5],
                            [
                                'let',
                                [[subv, val, [call, "rt_w2p_pool_dec_out", e, 0]]],
                                [storex, i64, ['i64->ptr', arr], ci, 8, 0, 5],
                                ['call-void', "rt_w2p_pmap_vec_put_chunk", out, subv, [udiv, ['*', ci, n], nchunks]]
                            ]
                        ]
                    ],
                    ['set!', ci, ['+', ci, 1]]
                ],
                [call, "rt_w2p_pool_rec_clear"],
                [ret, out]
            ]
        ]
    ].

%% Piece 1 of rt_b_pfold: parallel chunk dispatch and work-steal execution.
% local
xa_air_rt_w2p_pfold_piece_1() ->
    [
        'let*',
        [
            [k0, i64, [shr, n, 5]],
            [nchunks, i64, ['if', ['<', k0, 1], 1, ['if', ['>', k0, 4096], 4096, k0]]],
            [use_pool, i64, 0],
            [l0lk, i64, ['sym-addr', "rt_pool_l0_lock"]]
        ],
        [
            'if',
            [
                'and',
                ['!=', ['tc-load', sandbox], 2],
                ['!=', ['tc-load', 'non-main'], 2],
                ['>=', nchunks, 2],
                ['==', [call, "rt_w2p_in_jit_call_p"], 0]
            ],
            [
                progn,
                ['call-void', "rt_w2p_enter_multicore"],
                ['call-void', "rt_pool_ensure_init"],
                [
                    'if',
                    ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 0],
                    [
                        'let-mv',
                        [[old, i64], [ok, b1]],
                        [cas, i64, ['i64->ptr', l0lk], 0, 0, 1],
                        ['if', ok, [progn, ['call-void', "rt_w2p_tc_lock_set", 4], ['set!', use_pool, 1]]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['!=', use_pool, 0],
            [
                'let',
                [[coll, val, xs]],
                [
                    'if',
                    ['!=', is_list, 0],
                    [
                        'let',
                        [[v, val, [call, "rt_w2p_alloc_vec_nil", n]], [c2, val, xs], [i, i64, 0]],
                        [
                            while,
                            ['<', i, n],
                            [
                                'let',
                                [
                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                    [tl, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                                ],
                                [storex, val, ['i64->ptr', ['-', ['val->i64', v], 5]], i, 8, 16, hd],
                                ['set!', c2, tl]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['set!', coll, v]
                    ]
                ],
                [
                    'let*',
                    [
                        [ctx, i64, ['ptr->i64', [alloca, 24]]],
                        [job, i64, [call, "rt_w2p_pool_prep_job", 4, nchunks, l0lk]],
                        [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                        [c, i64, 0],
                        [prev, i64, 0]
                    ],
                    [store, val, ['i64->ptr', ctx], 0, coll],
                    [store, val, ['i64->ptr', ctx], 8, combine],
                    [store, val, ['i64->ptr', ctx], 16, init],
                    [store, i64, ['i64->ptr', job], 24, ctx],
                    [store, val, ['i64->ptr', job], 56, map_fn],
                    [
                        while,
                        ['<', c, nchunks],
                        [
                            'let',
                            [[hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]]],
                            [storex, i64, ['i64->ptr', in_a], c, 8, 0, ['or', [shl, prev, 32], hi]],
                            ['set!', prev, hi]
                        ],
                        ['set!', c, ['+', c, 1]]
                    ],
                    ['call-void', "rt_w2p_pool_run_l0", job],
                    [
                        'let*',
                        [
                            [out_a, i64, [load, i64, ['i64->ptr', job], 40]],
                            [mbytes, i64, [load, i64, ['i64->ptr', job], 48]],
                            [local_out, i64, ['ptr->i64', [alloca, 1008]]],
                            [res_arr, i64, out_a]
                        ],
                        [
                            'if',
                            ['==', mbytes, 0],
                            [
                                progn,
                                [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, nchunks, 3]],
                                ['set!', res_arr, local_out]
                            ]
                        ],
                        ['call-void', "rt_w2p_tc_lock_clr", 4],
                        ['call-void', "rt_spin_unlock", l0lk],
                        [
                            'let',
                            [[tc0, i64, ['tc-load', base]]],
                            [store, i64, ['i64->ptr', ['+', tc0, 69656]], 0, ['if', ['!=', mbytes, 0], job, 0]],
                            [store, i64, ['i64->ptr', ['+', tc0, 69664]], 0, mbytes],
                            [store, i64, ['i64->ptr', ['+', tc0, 69672]], 0, res_arr],
                            [store, i64, ['i64->ptr', ['+', tc0, 69680]], 0, nchunks],
                            [store, i64, ['i64->ptr', ['+', tc0, 69688]], 0, 0]
                        ],
                        [
                            'let',
                            [
                                [cvec, val, [call, "rt_w2p_alloc_vec_nil", nchunks]],
                                [ci, i64, 0],
                                [errj, i64, -1],
                                [err_msg, val, [nil]]
                            ],
                            [
                                while,
                                ['<', ci, nchunks],
                                [
                                    'if',
                                    ['==', ['and', ['load-acq', i64, ['i64->ptr', ['+', res_arr, [shl, ci, 3]]], 0], 7], 3],
                                    [progn, ['set!', errj, ci], [break]]
                                ],
                                [
                                    'let',
                                    [[dv, val, [call, "rt_w2p_pool_dec_out", [loadx, i64, ['i64->ptr', res_arr], ci, 8, 0], 0]]],
                                    [storex, i64, ['i64->ptr', res_arr], ci, 8, 0, 0],
                                    [store, i64, ['i64->ptr', ['+', ['tc-load', base], 69688]], 0, ['+', ci, 1]],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', cvec], 5], ['+', 16, ['*', ci, 8]]],
                                        ['val->i64', dv]
                                    ]
                                ],
                                ['set!', ci, ['+', ci, 1]]
                            ],
                            [
                                'if',
                                ['<', errj, 0],
                                [
                                    progn,
                                    ['if', ['!=', mbytes, 0], ['sys-void', munmap, job, mbytes]],
                                    ['let', [['_clr', i64, [call, "rt_w2p_pool_rec_clear"]]], ['set!', '_clr', 0]]
                                ],
                                ['set!', err_msg, [call, "rt_w2p_pfold_take_err", res_arr, errj, nchunks, mbytes, job]]
                            ],
                            [
                                'let',
                                [
                                    [acc, val, [load, val, ['i64->ptr', ['-', ['val->i64', cvec], 5]], 16]],
                                    [av2, val, [call, "rt_w2p_alloc_vec_nil", 2]],
                                    [k, i64, 1],
                                    [kend, i64, ['if', ['<', errj, 0], nchunks, errj]]
                                ],
                                [
                                    while,
                                    ['<', k, kend],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', acc]],
                                    [
                                        'call-void',
                                        "rt_rem_slot",
                                        ['+', ['-', ['val->i64', av2], 5], 24],
                                        ['val->i64', [loadx, val, ['i64->ptr', ['-', ['val->i64', cvec], 5]], k, 8, 16]]
                                    ],
                                    ['set!', acc, [call, "rt_call_clo_task_vec", combine, av2]],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                [
                                    'if',
                                    ['>=', errj, 0],
                                    [
                                        'let',
                                        [
                                            [
                                                emsg,
                                                val,
                                                ['if', ['==', ['and', ['val->i64', err_msg], 7], 2], err_msg, [call, "rt_b_format_sexp", err_msg]]
                                            ],
                                            [av, ptr, [alloca, 8]]
                                        ],
                                        [store, val, av, 0, emsg],
                                        ['call-void', "rt_b_error", 1, av]
                                    ]
                                ],
                                [ret, acc]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Piece 2 of rt_b_pfold: deterministic binary tree reduction of chunk results.
% local
xa_air_rt_w2p_pfold_piece_2() ->
    [
        [
            'let',
            [
                [c, i64, 0],
                [idx, i64, 0],
                [cur, val, xs],
                [total, val, init],
                [av1, val, [call, "rt_w2p_alloc_vec_nil", 1]],
                [av2, val, [call, "rt_w2p_alloc_vec_nil", 2]]
            ],
            [
                while,
                ['<', c, nchunks],
                [
                    'let',
                    [[hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]], [cacc, val, init]],
                    [
                        while,
                        ['<', idx, hi],
                        ['call-void', "rt_w1s_sb_tick"],
                        [
                            'let',
                            [[el, val, [nil]]],
                            [
                                'if',
                                ['!=', is_list, 0],
                                [
                                    progn,
                                    ['set!', el, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                ],
                                ['set!', el, [call, "rt_w2p_coll_elem", xs, idx]]
                            ],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av1], 5], 16], ['val->i64', el]],
                            [
                                'let',
                                [[mv, val, [call, "rt_call_clo_task_vec", map_fn, av1]]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', cacc]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', mv]],
                                ['set!', cacc, [call, "rt_call_clo_task_vec", combine, av2]]
                            ]
                        ],
                        ['set!', idx, ['+', idx, 1]]
                    ],
                    [
                        'if',
                        ['==', c, 0],
                        ['set!', total, cacc],
                        [
                            progn,
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 16], ['val->i64', total]],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', av2], 5], 24], ['val->i64', cacc]],
                            ['set!', total, [call, "rt_call_clo_task_vec", combine, av2]]
                        ]
                    ]
                ],
                ['set!', c, ['+', c, 1]]
            ],
            [ret, total]
        ]
    ].

%% Wasm32 single-threaded pfold body matching rt_b_pfold's exact chunk reduction tree and error precedence.
% local
xa_air_rt_w2p_pfold_wasm_piece() ->
    [
        [
            'let*',
            [
                [k0, i64, [shr, n, 5]],
                [nchunks, i64, ['if', ['<', k0, 1], 1, ['if', ['>', k0, 4096], 4096, k0]]],
                [c, i64, 0],
                [idx, i64, 0],
                [cur, val, xs],
                [total, val, init]
            ],
            [
                while,
                ['<', c, nchunks],
                [
                    'let',
                    [[hi, i64, [udiv, ['*', ['+', c, 1], n], nchunks]], [cacc, val, init]],
                    [
                        while,
                        ['<', idx, hi],
                        [
                            'let',
                            [[el, val, [nil]]],
                            [
                                'if',
                                ['!=', is_list, 0],
                                [
                                    progn,
                                    ['set!', el, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                ],
                                ['set!', el, [call, "rt_w2p_coll_elem", xs, idx]]
                            ],
                            [
                                'let',
                                [
                                    [
                                        mv,
                                        val,
                                        [
                                            'if',
                                            ['==', ['tc-load', 'arena-depth'], 0],
                                            ['call-clo', map_fn, el],
                                            [call, "rt_w2p_wasm_call1", map_fn, el]
                                        ]
                                    ]
                                ],
                                [
                                    'set!',
                                    cacc,
                                    [
                                        'if',
                                        ['==', ['tc-load', 'arena-depth'], 0],
                                        ['call-clo', combine, cacc, mv],
                                        [call, "rt_w2p_wasm_call2", combine, cacc, mv]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', idx, ['+', idx, 1]]
                    ],
                    [
                        'if',
                        ['==', c, 0],
                        ['set!', total, cacc],
                        [
                            'set!',
                            total,
                            [
                                'if',
                                ['==', ['tc-load', 'arena-depth'], 0],
                                ['call-clo', combine, total, cacc],
                                [call, "rt_w2p_wasm_call2", combine, total, cacc]
                            ]
                        ]
                    ]
                ],
                ['set!', c, ['+', c, 1]]
            ],
            [ret, total]
        ]
    ].

%% Rebuilds rt_b_pfold from quoted pieces so every helper stays under the size cap.
% local
xa_air_rt_w2p_pfold_form() ->
    xa_air_rt_w2p_concat(
        [
            [
                routine,
                "rt_b_pfold",
                [[map_fn, val], [combine, val], [init, val], [xs, val]],
                '->',
                [val],
                [
                    'if',
                    ['or', ['!=', ['and', ['val->i64', map_fn], 7], 4], ['!=', ['and', ['val->i64', combine], 7], 4]],
                    [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
                ],
                [
                    impl,
                    [wasm32, [progn]],
                    [
                        portable,
                        ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', map_fn]],
                        ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', combine]],
                        ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', init]],
                        ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', xs]]
                    ]
                ],
                ['if', ['==', ['val->i64', xs], 7], [ret, init]]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            'let',
                            [[is_list, i64, 0], [n, i64, 0], [wx, i64, ['val->i64', xs]]],
                            [
                                'if',
                                ['==', ['and', wx, 7], 1],
                                [
                                    'let',
                                    [[cur, val, xs]],
                                    ['set!', is_list, 1],
                                    [
                                        while,
                                        ['!=', ['val->i64', cur], 7],
                                        [
                                            'if',
                                            ['!=', ['and', ['val->i64', cur], 7], 1],
                                            [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
                                        ],
                                        ['set!', n, ['+', n, 1]],
                                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', ['and', wx, 7], 5],
                                    [
                                        'let',
                                        [[sub, i64, ['and', [load, i64, ['i64->ptr', ['-', wx, 5]], 0], 248]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['==', sub, 104],
                                                ['==', sub, 136],
                                                ['==', sub, 56],
                                                ['==', sub, 88],
                                                ['==', sub, 184],
                                                ['==', sub, 248]
                                            ],
                                            ['set!', n, [load, i64, ['i64->ptr', ['-', wx, 5]], 8]],
                                            [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                                        ]
                                    ],
                                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                                ]
                            ],
                            ['if', ['==', n, 0], [ret, init]]
                        ],
                        [
                            [
                                impl,
                                al_cons(wasm32, xa_air_rt_w2p_pfold_wasm_piece()),
                                [portable, xa_air_rt_w2p_concat([xa_air_rt_w2p_pfold_piece_1(), xa_air_rt_w2p_pfold_piece_2()])]
                            ]
                        ]
                    ]
                )
            ]
        ]
    ).

%% Piece 1 of rt_b_par_run: L0 pool batch dispatch branch.
% local
xa_air_rt_w2p_par_run_piece_1() ->
    [
        'if',
        ['!=', ['tc-load', 'non-main'], 2],
        [
            'let',
            [[l0lk, i64, ['sym-addr', "rt_pool_l0_lock"]]],
            ['call-void', "rt_w2p_enter_multicore"],
            ['call-void', "rt_pool_ensure_init"],
            [
                'if',
                ['>', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 0],
                [
                    'let-mv',
                    [[old, i64], [ok, b1]],
                    [cas, i64, ['i64->ptr', l0lk], 0, 0, 1],
                    [
                        'if',
                        ok,
                        [
                            progn,
                            ['call-void', "rt_w2p_tc_lock_set", 4],
                            [
                                'let*',
                                [
                                    [job, i64, [call, "rt_w2p_pool_prep_job", 1, n, l0lk]],
                                    [in_a, i64, [load, i64, ['i64->ptr', job], 32]],
                                    [k, i64, 0]
                                ],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        storex,
                                        val,
                                        ['i64->ptr', in_a],
                                        k,
                                        8,
                                        0,
                                        [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['call-void', "rt_w2p_pool_run_l0", job],
                                [
                                    'let*',
                                    [
                                        [out_a, i64, [load, i64, ['i64->ptr', job], 40]],
                                        [mbytes, i64, [load, i64, ['i64->ptr', job], 48]],
                                        [local_out, i64, ['ptr->i64', [alloca, 1008]]],
                                        [res_arr, i64, out_a]
                                    ],
                                    [
                                        'if',
                                        ['==', mbytes, 0],
                                        [
                                            progn,
                                            [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, n, 3]],
                                            ['set!', res_arr, local_out]
                                        ]
                                    ],
                                    ['call-void', "rt_w2p_tc_lock_clr", 4],
                                    ['call-void', "rt_spin_unlock", l0lk],
                                    ['call-void', "rt_w2p_pool_check_traps", res_arr, n, ['if', ['!=', mbytes, 0], 1, 0], job, 0],
                                    [
                                        'let',
                                        [[tc0, i64, ['tc-load', base]]],
                                        [store, i64, ['i64->ptr', ['+', tc0, 69656]], 0, ['if', ['!=', mbytes, 0], job, 0]],
                                        [store, i64, ['i64->ptr', ['+', tc0, 69664]], 0, mbytes],
                                        [store, i64, ['i64->ptr', ['+', tc0, 69672]], 0, res_arr],
                                        [store, i64, ['i64->ptr', ['+', tc0, 69680]], 0, n],
                                        [store, i64, ['i64->ptr', ['+', tc0, 69688]], 0, 0]
                                    ],
                                    [
                                        'let',
                                        [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [m, i64, 0]],
                                        [
                                            while,
                                            ['<', m, n],
                                            [
                                                'let',
                                                [[dv, val, [call, "rt_w2p_pool_dec_out", [loadx, i64, ['i64->ptr', res_arr], m, 8, 0], 0]]],
                                                [storex, i64, ['i64->ptr', res_arr], m, 8, 0, 0],
                                                [store, i64, ['i64->ptr', ['+', ['tc-load', base], 69688]], 0, ['+', m, 1]],
                                                [
                                                    'call-void',
                                                    "rt_rem_slot",
                                                    ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', m, 8]]],
                                                    ['val->i64', dv]
                                                ]
                                            ],
                                            ['set!', m, ['+', m, 1]]
                                        ],
                                        ['if', ['!=', mbytes, 0], ['sys-void', munmap, job, mbytes]],
                                        [
                                            'let',
                                            [[tc1, i64, ['tc-load', base]]],
                                            [store, i64, ['i64->ptr', ['+', tc1, 69656]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc1, 69664]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc1, 69672]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc1, 69680]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc1, 69688]], 0, 0]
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
    ].

%% Piece 2 of rt_b_par_run: L1 nested pool dispatch branch.
% local
xa_air_rt_w2p_par_run_piece_2() ->
    [
        [
            'if',
            ['and', ['==', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69632]], 0], 0], ['<=', n, 16]],
            [
                'let',
                [[l1lk, i64, ['sym-addr', "rt_pool_l1_lock"]]],
                [
                    'let-mv',
                    [[old, i64], [ok, b1]],
                    [cas, i64, ['i64->ptr', l1lk], 0, 0, 1],
                    [
                        'if',
                        ok,
                        [
                            progn,
                            ['call-void', "rt_w2p_tc_lock_set", 8],
                            [
                                'let*',
                                [
                                    [j1, i64, ['sym-addr', "rt_pool_l1_inline_job"]],
                                    [j1p, ptr, ['i64->ptr', j1]],
                                    [in_a, i64, ['+', j1, 64]],
                                    [out_a, i64, ['+', j1, 192]],
                                    [save_buf, i64, ['ptr->i64', [alloca, 3088]]],
                                    [local_out, i64, ['ptr->i64', [alloca, 128]]],
                                    [k, i64, 0]
                                ],
                                [store, i64, j1p, 0, 1],
                                [store, i64, j1p, 8, n],
                                [store, i64, j1p, 16, 0],
                                [store, i64, j1p, 24, 0],
                                [store, i64, j1p, 32, in_a],
                                [store, i64, j1p, 40, out_a],
                                [store, i64, j1p, 48, 0],
                                [store, val, j1p, 56, [nil]],
                                [memset, ['i64->ptr', out_a], [trunc, i8, 0], [shl, n, 3]],
                                [
                                    while,
                                    ['<', k, n],
                                    [
                                        storex,
                                        val,
                                        ['i64->ptr', in_a],
                                        k,
                                        8,
                                        0,
                                        [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['call-void', "rt_w2p_pool_enter_steal", save_buf, 1],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_done"]], 0, 0],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0, j1],
                                [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                                [
                                    'sys-void',
                                    futex,
                                    ['sym-addr', "rt_pool_wake_seq"],
                                    129,
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0],
                                    0,
                                    0,
                                    0
                                ],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[idx, i64, [xadd, i64, ['i64->ptr', j1], 16, 1]]],
                                        ['if', ['u>=', idx, n], [break]],
                                        ['call-void', "rt_pool_exec_task", j1, idx],
                                        [
                                            'let',
                                            [[p1, i64, [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_done"]], 0, 1]]],
                                            [
                                                'if',
                                                ['u>=', ['+', p1, 1], n],
                                                ['sys-void', futex, ['sym-addr', "rt_pool_l1_done"], 129, 2147483647, 0, 0, 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[d, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_done"]], 0]]],
                                        ['if', ['u>=', d, n], [break]],
                                        ['sys-void', futex, ['sym-addr', "rt_pool_l1_done"], 128, d, 0, 0, 0]
                                    ]
                                ],
                                [xchg, i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_job"]], 0, 0],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let',
                                        [[h, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_helpers"]], 0]]],
                                        ['if', ['==', h, 0], [break]],
                                        ['sys-void', futex, ['sym-addr', "rt_pool_l1_helpers"], 128, h, 0, 0, 0]
                                    ]
                                ],
                                ['call-void', "rt_w2p_pool_exit_steal", save_buf],
                                [memcpy, ['i64->ptr', local_out], ['i64->ptr', out_a], [shl, n, 3]],
                                ['call-void', "rt_w2p_tc_lock_clr", 8],
                                ['call-void', "rt_spin_unlock", l1lk],
                                ['call-void', "rt_w2p_pool_check_traps", local_out, n, 0, 0, 0],
                                [
                                    'let',
                                    [[tc0, i64, ['tc-load', base]]],
                                    [store, i64, ['i64->ptr', ['+', tc0, 69656]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc0, 69664]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc0, 69672]], 0, local_out],
                                    [store, i64, ['i64->ptr', ['+', tc0, 69680]], 0, n],
                                    [store, i64, ['i64->ptr', ['+', tc0, 69688]], 0, 0]
                                ],
                                [
                                    'let',
                                    [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [m, i64, 0]],
                                    [
                                        while,
                                        ['<', m, n],
                                        [
                                            'let',
                                            [[dv, val, [call, "rt_w2p_pool_dec_out", [loadx, i64, ['i64->ptr', local_out], m, 8, 0], 0]]],
                                            [storex, i64, ['i64->ptr', local_out], m, 8, 0, 0],
                                            [store, i64, ['i64->ptr', ['+', ['tc-load', base], 69688]], 0, ['+', m, 1]],
                                            [
                                                'call-void',
                                                "rt_rem_slot",
                                                ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', m, 8]]],
                                                ['val->i64', dv]
                                            ]
                                        ],
                                        ['set!', m, ['+', m, 1]]
                                    ],
                                    [
                                        'let',
                                        [[tc1, i64, ['tc-load', base]]],
                                        [store, i64, ['i64->ptr', ['+', tc1, 69672]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc1, 69680]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc1, 69688]], 0, 0]
                                    ],
                                    [ret, out]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Wasm32 single-threaded par-run body executing thunks[0..n-1] sequentially with fresh arena budgets and GC rooting.
% local
xa_air_rt_w2p_par_run_wasm_piece() ->
    [
        [
            'let',
            [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [k, i64, 0]],
            [
                while,
                ['<', k, n],
                [
                    'let*',
                    [
                        [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]],
                        [
                            rv,
                            val,
                            ['if', ['==', ['tc-load', 'arena-depth'], 0], ['call-clo', th], [call, "rt_w2p_wasm_call0", th]]
                        ]
                    ],
                    [
                        'call-void',
                        "rt_rem_slot",
                        ['+', ['-', ['val->i64', out], 5], ['+', 16, [shl, k, 3]]],
                        ['val->i64', rv]
                    ]
                ],
                ['set!', k, ['+', k, 1]]
            ],
            [ret, out]
        ]
    ].

%% Rebuilds rt_b_par_run from quoted pieces so every helper stays under the size cap.
% local
xa_air_rt_w2p_par_run_form() ->
    xa_air_rt_w2p_concat(
        [
            [routine, "rt_b_par_run", [[thunks, val]], '->', [val]],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            'let',
                            [[wt, i64, ['val->i64', thunks]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', ['and', wt, 7], 5],
                                    ['!=', ['and', [load, i64, ['i64->ptr', ['-', wt, 5]], 0], 248], 104]
                                ],
                                [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                            ],
                            [impl, [wasm32, [progn]], [portable, ['call-void', "rt_ext_bytes_prescan_no_host", wt]]]
                        ],
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    [
                                        'let',
                                        [[n, i64, [load, i64, ['i64->ptr', ['-', wt, 5]], 8]], [i, i64, 0]],
                                        [
                                            while,
                                            ['<', i, n],
                                            [
                                                'let',
                                                [[th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], i, 8, 16]]],
                                                [
                                                    'if',
                                                    ['!=', ['and', ['val->i64', th], 7], 4],
                                                    [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
                                                ]
                                            ],
                                            ['set!', i, ['+', i, 1]]
                                        ],
                                        ['if', ['==', n, 0], [ret, [call, "rt_w2p_alloc_vec_nil", 0]]]
                                    ],
                                    [
                                        [
                                            impl,
                                            al_cons(wasm32, xa_air_rt_w2p_par_run_wasm_piece()),
                                            [portable | [
                                                xa_air_rt_w2p_concat(
                                                    [
                                                        [
                                                            'if',
                                                            ['and', ['!=', ['tc-load', sandbox], 2], ['>', n, 1], ['==', [call, "rt_w2p_in_jit_call_p"], 0]]
                                                        ],
                                                        [xa_air_rt_w2p_concat([xa_air_rt_w2p_par_run_piece_1(), xa_air_rt_w2p_par_run_piece_2()])]
                                                    ]
                                                ),
                                                [
                                                    'let',
                                                    [[out, val, [call, "rt_w2p_alloc_vec_nil", n]], [k, i64, 0]],
                                                    [
                                                        while,
                                                        ['<', k, n],
                                                        ['call-void', "rt_w1s_sb_tick"],
                                                        [
                                                            'let*',
                                                            [
                                                                [th, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunks], 5]], k, 8, 16]],
                                                                [rv, val, [call, "rt_call_clo_task", th, 0, 0]]
                                                            ],
                                                            [
                                                                'call-void',
                                                                "rt_rem_slot",
                                                                ['+', ['-', ['val->i64', out], 5], ['+', 16, ['*', k, 8]]],
                                                                ['val->i64', rv]
                                                            ]
                                                        ],
                                                        ['set!', k, ['+', k, 1]]
                                                    ],
                                                    [ret, out]
                                                ]
                                            ]]
                                        ]
                                    ]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    ).

%% Part 17 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_future .. rt_b_futurep (2 routines).
% local
xa_air_rt_w2p_pool_part_17() ->
    [
        [
            routine,
            "rt_b_future",
            [[thunk, val]],
            '->',
            [val],
            [
                'if',
                ['!=', ['and', ['val->i64', thunk], 7], 4],
                [progn, ['call-void', "rt_err_notfn"], [ret, [nil]]]
            ],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[fp, i64, [call, "rt_alloc", 24]]],
                        [store, i64, ['i64->ptr', fp], 0, 6320],
                        [store, i64, ['i64->ptr', fp], 16, 1],
                        ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                        [ret, ['i64->val', ['or', fp, 5]]]
                    ]
                ],
                [
                    portable,
                    ['call-void', "rt_ext_bytes_prescan_no_host", ['val->i64', thunk]],
                    [
                        'if',
                        ['or', ['==', ['tc-load', sandbox], 2], ['!=', [call, "rt_w2p_in_jit_call_p"], 0]],
                        [
                            'let',
                            [[fp, i64, [call, "rt_alloc", 24]]],
                            [store, i64, ['i64->ptr', fp], 0, 6320],
                            [store, i64, ['i64->ptr', fp], 16, 1],
                            ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                            [ret, ['i64->val', ['or', fp, 5]]]
                        ]
                    ],
                    ['call-void', "rt_w2p_enter_multicore"],
                    ['call-void', "rt_pool_ensure_init"],
                    [
                        'if',
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_pool_nworkers"]], 0], 0],
                        [
                            'let',
                            [[fp, i64, [call, "rt_alloc", 24]]],
                            [store, i64, ['i64->ptr', fp], 0, 6320],
                            [store, i64, ['i64->ptr', fp], 16, 1],
                            ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                            [ret, ['i64->val', ['or', fp, 5]]]
                        ]
                    ],
                    ['call-void', "rt_w2p_fut_gc_pressure"],
                    [
                        'let*',
                        [[fp0, i64, [call, "rt_alloc", 24]], [fval, val, ['i64->val', ['or', fp0, 5]]]],
                        [store, i64, ['i64->ptr', fp0], 0, 6320],
                        [store, val, ['i64->ptr', fp0], 8, [nil]],
                        [store, i64, ['i64->ptr', fp0], 16, 1],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', ['-', ['val->i64', thunk], 4]]],
                                [fn_p, i64, [load, i64, cp, 8]],
                                [ar, i64, [load, i64, cp, 16]],
                                [nenv, i64, [load, i64, cp, 24]],
                                [sv, val, [load, val, cp, 32]],
                                [env_msg, i64, 0]
                            ],
                            [
                                'if',
                                ['or', ['>', nenv, 0], ['!=', ['val->i64', sv], 7]],
                                [
                                    'let',
                                    [[acc, val, [nil]], [i, i64, ['-', nenv, 1]]],
                                    [
                                        while,
                                        ['>=', i, 0],
                                        [
                                            'let',
                                            [[ev, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', thunk], 4]], i, 8, 40]]],
                                            ['set!', acc, [call, "rt_b_cons", ev, acc]]
                                        ],
                                        ['set!', i, ['-', i, 1]]
                                    ],
                                    ['set!', acc, [call, "rt_b_cons", sv, acc]],
                                    [
                                        'let-mv',
                                        [[em, i64], [es, i64]],
                                        [call, "rt_w2p_xfer_pack", acc],
                                        ['if', ['==', em, 0], ['call-void', "rt_w2p_xfer_raise", es]],
                                        ['set!', env_msg, em]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[blk, i64, [call, "rt_w2p_msg_alloc", 0]]],
                                [
                                    'if',
                                    ['==', blk, 0],
                                    [
                                        progn,
                                        ['if', ['!=', env_msg, 0], ['call-void', "rt_w2p_msg_free", env_msg]],
                                        ['call-void', "rt_gc_oom"],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[bp, ptr, ['i64->ptr', blk]]],
                                    [store, i64, bp, 0, 0],
                                    [store, i64, bp, 8, fn_p],
                                    [store, i64, bp, 16, ar],
                                    [store, i64, bp, 24, nenv],
                                    [store, i64, bp, 32, env_msg],
                                    [store, i64, bp, 40, 0],
                                    [store, i64, bp, 48, ['tc-load', base]],
                                    [store, i64, bp, 56, 2],
                                    [store, i64, bp, 64, 0],
                                    [store, i64, bp, 72, 0]
                                ],
                                [
                                    'let',
                                    [
                                        [wreg, i64, [call, "rt_w1s_fut_weak_reg", ['-', ['val->i64', fval], 5], blk, 0]],
                                        [flk, i64, ['sym-addr', "rt_pool_fut_lock"]],
                                        [pushed, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['!=', wreg, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_spin_lock", flk],
                                            ['call-void', "rt_w2p_tc_lock_set", 32],
                                            [
                                                'let',
                                                [[ring, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_ring"]], 0]]],
                                                [
                                                    'if',
                                                    ['==', ring, 0],
                                                    [
                                                        progn,
                                                        ['set!', ring, [call, "rt_perm_alloc_try", 2048]],
                                                        ['if', ['!=', ring, 0], ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_ring"]], 0, ring]]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['!=', ring, 0],
                                                    [
                                                        'let*',
                                                        [
                                                            [hd, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_head"]], 0]],
                                                            [tl, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['<', ['-', tl, hd], 256],
                                                            [
                                                                progn,
                                                                [storex, i64, ['i64->ptr', ring], ['and', tl, 255], 8, 0, blk],
                                                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_tail"]], 0, ['+', tl, 1]],
                                                                ['set!', pushed, 1]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            ['call-void', "rt_w2p_tc_lock_clr", 32],
                                            ['call-void', "rt_spin_unlock", flk]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', pushed, 0],
                                        [
                                            progn,
                                            ['store-rel', i64, ['i64->ptr', ['-', ['val->i64', fval], 5]], 16, blk],
                                            [xadd, i64, ['i64->ptr', ['sym-addr', "rt_pool_wake_seq"]], 0, 1],
                                            ['sys-void', futex, ['sym-addr', "rt_pool_wake_seq"], 129, 1, 0, 0, 0],
                                            [ret, fval]
                                        ],
                                        [
                                            progn,
                                            ['if', ['!=', wreg, 0], ['call-void', "rt_w1s_fut_weak_unreg", blk]],
                                            [store, i64, ['i64->ptr', blk], 8, ['if', ['==', ['arch-id'], 1], 16384, 4096]],
                                            [store, i64, ['i64->ptr', blk], 16, 0],
                                            ['call-void', "rt_w2p_msg_free", blk],
                                            ['if', ['!=', env_msg, 0], ['call-void', "rt_w2p_msg_free", env_msg]],
                                            [
                                                'let',
                                                [[fp, i64, ['-', ['val->i64', fval], 5]]],
                                                ['call-void', "rt_rem_slot", ['+', fp, 8], ['val->i64', thunk]],
                                                ['store-rel', i64, ['i64->ptr', fp], 16, 1],
                                                [ret, fval]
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
        [
            routine,
            "rt_b_futurep",
            [[x, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', x]]],
                ['if', ['!=', ['and', w, 7], 5], [ret, [nil]]],
                [
                    'if',
                    ['==', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 176],
                    [ret, ['$alien:sym:true']]
                ],
                [ret, [nil]]
            ]
        ]
    ].

%% Part 18 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_gc_pressure .. rt_w2p_fut_cache_and_free (4 routines).
% local
xa_air_rt_w2p_pool_part_18() ->
    [
        [
            routine,
            "rt_w2p_fut_gc_pressure",
            nil,
            '->',
            nil,
            [
                'let',
                [
                    [tab, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 69720]], 0]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                ['if', ['==', tab, 0], [ret]],
                [
                    'let',
                    [[flen, i64, [load, i64, ['i64->ptr', tab], 8]], [fhd, i64, [load, i64, ['i64->ptr', tab], 24]]],
                    [
                        'if',
                        ['and', ['!=', sb, 1], ['!=', sb, 2], ['>=', flen, 64], ['>=', flen, [shl, [shr, fhd, 32], 1]]],
                        [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_entry"]]
                    ]
                ]
            ],
            ['call-void', "rt_w2p_fut_drain_dead", ['tc-load', base]]
        ],
        [
            routine,
            "rt_w2p_hold_gc_pressure",
            nil,
            '->',
            nil,
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['and', ['!=', sb, 1], ['!=', sb, 2]],
                    [
                        'let',
                        [[stats, ptr, ['i64->ptr', ['+', ['tc-load', base], 69704]]]],
                        [
                            'if',
                            ['or', ['u>=', [load, i64, stats, 0], 134217728], ['u>=', [load, i64, stats, 8], 256]],
                            [progn, ['tc-store', 'is-major', 1], ['call-void', "rt_gc_entry"]]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_w2p_fut_gc_pressure"]
        ],
        [
            routine,
            "rt_w2p_fut_can_cache",
            [[fobj, i64], [blk, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                ['if', ['!=', ['tc-load', 'arena-depth'], 0], [ret, 0]],
                ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 69632]], 0], 0], [ret, 0]],
                [
                    'if',
                    [
                        'and',
                        ['!=', blk, 0],
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', blk], 48], tc],
                            ['!=', ['load-acq', i64, ['i64->ptr', ['+', blk, 64]], 0], 0]
                        ]
                    ],
                    [ret, 0]
                ],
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
                            ['and', ['!=', ns, 0], ['u>=', fobj, ns], ['u<', fobj, ne]],
                            ['and', ['!=', os, 0], ['u>=', fobj, os], ['u<', fobj, oe]]
                        ],
                        [ret, 1]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2p_fut_cache_and_free",
            [[fut, val], [res, val], [blk, i64], [is_err, i64]],
            '->',
            [val],
            [
                'let',
                [[fobj0, i64, ['-', ['val->i64', fut], 5]]],
                ['if', ['==', [call, "rt_w2p_fut_can_cache", fobj0, blk], 0], [ret, res]],
                [
                    'let',
                    [[flk, i64, ['sym-addr', "rt_pool_fut_lock"]], [freed, i64, 0]],
                    ['call-void', "rt_spin_lock", flk],
                    ['call-void', "rt_w2p_tc_lock_set", 32],
                    [
                        'let',
                        [[fobj, i64, ['-', ['val->i64', fut], 5]]],
                        [
                            'if',
                            [
                                'and',
                                ['==', ['load-acq', i64, ['i64->ptr', fobj], 16], blk],
                                ['==', ['load-acq', i64, ['i64->ptr', ['+', blk, 64]], 0], 0]
                            ],
                            [
                                progn,
                                ['call-void', "rt_rem_slot", ['+', fobj, 8], ['val->i64', res]],
                                ['store-rel', i64, ['i64->ptr', fobj], 16, ['if', ['==', is_err, 0], 0, 2]],
                                ['set!', freed, 1]
                            ]
                        ]
                    ],
                    ['call-void', "rt_w2p_tc_lock_clr", 32],
                    ['call-void', "rt_spin_unlock", flk],
                    [
                        'if',
                        ['!=', freed, 0],
                        [progn, ['call-void', "rt_w1s_fut_weak_unreg", blk], ['call-void', "rt_w2p_fut_release_blk", blk]]
                    ],
                    [ret, res]
                ]
            ]
        ]
    ].

%% Part 19 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_force (1 routine).
% local
xa_air_rt_w2p_pool_part_19() ->
    [
        [
            routine,
            "rt_b_force",
            [[fut, val]],
            '->',
            [val],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[w, i64, ['val->i64', fut]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', w, 7], 5],
                                ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 176]
                            ],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_not_fut"]], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[st, i64, [load, i64, ['i64->ptr', ['-', w, 5]], 16]]],
                            ['if', ['==', st, 0], [ret, [load, val, ['i64->ptr', ['-', w, 5]], 8]]],
                            [
                                'if',
                                ['==', st, 2],
                                [progn, ['call-void', "rt_fatal_str", [load, val, ['i64->ptr', ['-', w, 5]], 8]], [ret, [nil]]]
                            ],
                            [
                                'let*',
                                [
                                    [th, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]],
                                    [
                                        rv,
                                        val,
                                        ['if', ['==', ['tc-load', 'arena-depth'], 0], ['call-clo', th], [call, "rt_w2p_wasm_call0", th]]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [fobj, i64, ['-', ['val->i64', fut], 5]],
                                        [ns, i64, ['tc-load', 'nursery-start']],
                                        [ne, i64, ['tc-load', 'nursery-end']],
                                        [os, i64, ['tc-load', 'old-start']],
                                        [oe, i64, ['tc-load', 'old-end']]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['and', ['!=', ns, 0], ['u>=', fobj, ns], ['u<', fobj, ne]],
                                            ['and', ['!=', os, 0], ['u>=', fobj, os], ['u<', fobj, oe]]
                                        ],
                                        [
                                            progn,
                                            ['call-void', "rt_rem_slot", ['+', fobj, 8], ['val->i64', rv]],
                                            [store, i64, ['i64->ptr', fobj], 16, 0]
                                        ]
                                    ]
                                ],
                                [ret, rv]
                            ]
                        ]
                    ]
                ],
                [
                    portable,
                    ['call-void', "rt_w2p_fut_drain_dead", ['tc-load', base]],
                    [
                        'let',
                        [[w, i64, ['val->i64', fut]]],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['and', w, 7], 5],
                                ['!=', ['and', [load, i64, ['i64->ptr', ['-', w, 5]], 0], 248], 176]
                            ],
                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_not_fut"]], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[st, i64, ['load-acq', i64, ['i64->ptr', ['-', w, 5]], 16]]],
                            ['if', ['==', st, 0], [ret, [load, val, ['i64->ptr', ['-', w, 5]], 8]]],
                            [
                                'if',
                                ['==', st, 2],
                                [
                                    'let',
                                    [[av, ptr, [alloca, 8]]],
                                    [store, val, av, 0, [load, val, ['i64->ptr', ['-', w, 5]], 8]],
                                    ['call-void', "rt_b_error", 1, av],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'if',
                                ['==', st, 1],
                                [
                                    'let*',
                                    [
                                        [th, val, [load, val, ['i64->ptr', ['-', w, 5]], 8]],
                                        [rv, val, [call, "rt_call_clo_task", th, 0, 0]],
                                        [fobj0, i64, ['-', ['val->i64', fut], 5]]
                                    ],
                                    [
                                        'if',
                                        ['!=', [call, "rt_w2p_fut_can_cache", fobj0, 0], 0],
                                        [
                                            'let',
                                            [[flk, i64, ['sym-addr', "rt_pool_fut_lock"]]],
                                            ['call-void', "rt_spin_lock", flk],
                                            ['call-void', "rt_w2p_tc_lock_set", 32],
                                            [
                                                'let',
                                                [[fobj, i64, ['-', ['val->i64', fut], 5]]],
                                                [
                                                    'if',
                                                    ['==', ['load-acq', i64, ['i64->ptr', fobj], 16], 1],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_rem_slot", ['+', fobj, 8], ['val->i64', rv]],
                                                        ['store-rel', i64, ['i64->ptr', fobj], 16, 0]
                                                    ]
                                                ]
                                            ],
                                            ['call-void', "rt_w2p_tc_lock_clr", 32],
                                            ['call-void', "rt_spin_unlock", flk]
                                        ]
                                    ],
                                    [ret, rv]
                                ]
                            ],
                            [
                                'let*',
                                [[blk, i64, st], [bst, i64, ['load-acq', i64, ['i64->ptr', blk], 0]]],
                                [
                                    'if',
                                    ['==', bst, 0],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', ['tc-load', sandbox], 2],
                                            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_sb_fut"]], [ret, [nil]]]
                                        ],
                                        [
                                            'let-mv',
                                            [[old, i64], [ok, b1]],
                                            [cas, i64, ['i64->ptr', blk], 0, 0, 1],
                                            [
                                                'if',
                                                ok,
                                                [
                                                    'let',
                                                    [[saved_sb, i64, ['tc-load', sandbox]], [rv, val, [nil]]],
                                                    [xadd, i64, ['i64->ptr', ['+', blk, 56]], 0, 1],
                                                    [
                                                        'if',
                                                        ['==', saved_sb, 3],
                                                        [
                                                            'let*',
                                                            [[tc, i64, ['tc-load', base]], [prev_blk, i64, [load, i64, ['i64->ptr', ['+', tc, 69696]], 0]]],
                                                            [store, i64, ['i64->ptr', blk], 72, prev_blk],
                                                            [store, i64, ['i64->ptr', ['+', tc, 69696]], 0, blk],
                                                            ['set!', rv, [call, "rt_w2p_exec_future_inline_try", blk, prev_blk]]
                                                        ],
                                                        [
                                                            progn,
                                                            ['tc-store', sandbox, 0],
                                                            ['set!', rv, [call, "rt_pool_exec_future", blk]],
                                                            ['tc-store', sandbox, saved_sb]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['==', ['load-acq', i64, ['i64->ptr', blk], 0], 3],
                                                        [
                                                            'let*',
                                                            [
                                                                [err_v, val, [call, "rt_w2p_pool_dec_out", ['load-acq', i64, ['i64->ptr', blk], 40], 1]],
                                                                [
                                                                    emsg,
                                                                    val,
                                                                    ['if', ['==', ['and', ['val->i64', err_v], 7], 2], err_v, [call, "rt_b_format_sexp", err_v]]
                                                                ]
                                                            ],
                                                            [call, "rt_w2p_fut_cache_and_free", fut, emsg, blk, 1],
                                                            [
                                                                'let',
                                                                [[av, ptr, [alloca, 8]]],
                                                                [store, val, av, 0, emsg],
                                                                ['call-void', "rt_b_error", 1, av],
                                                                [ret, [nil]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'let',
                                                        [[dv, val, [call, "rt_w2p_pool_dec_out", ['load-acq', i64, ['i64->ptr', blk], 40], 1]]],
                                                        [tailcall, "rt_w2p_fut_cache_and_free", fut, dv, blk, 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['==', 1, 1],
                                    ['set!', bst, ['load-acq', i64, ['i64->ptr', blk], 0]],
                                    ['if', ['or', ['==', bst, 2], ['==', bst, 3]], [break]],
                                    [
                                        'if',
                                        ['==', ['tc-load', sandbox], 2],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2p_msg_sb_fut"]], [ret, [nil]]]
                                    ],
                                    ['sys-void', futex, blk, 128, bst, 0, 0, 0]
                                ],
                                [
                                    'let',
                                    [[enc, i64, ['load-acq', i64, ['i64->ptr', blk], 40]]],
                                    [
                                        'if',
                                        ['==', bst, 2],
                                        [
                                            'let',
                                            [[dv, val, [call, "rt_w2p_pool_dec_out", enc, 1]]],
                                            [tailcall, "rt_w2p_fut_cache_and_free", fut, dv, blk, 0]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [err_msg, val, [call, "rt_w2p_pool_dec_out", enc, 1]],
                                            [
                                                emsg,
                                                val,
                                                ['if', ['==', ['and', ['val->i64', err_msg], 7], 2], err_msg, [call, "rt_b_format_sexp", err_msg]]
                                            ]
                                        ],
                                        [call, "rt_w2p_fut_cache_and_free", fut, emsg, blk, 1],
                                        [
                                            'let',
                                            [[av, ptr, [alloca, 8]]],
                                            [store, val, av, 0, emsg],
                                            ['call-void', "rt_b_error", 1, av],
                                            [ret, [nil]]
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

%% Part 20 of the work-steal pool routine bundle: wasm32 fresh-arena task helpers and unwind hooks (6 routines).
% local
xa_air_rt_w2p_pool_part_20() ->
    [
        [
            routine,
            "rt_w2p_wasm_arena_save",
            [[sbuf, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    wasm32,
                    ['if', ['==', sbuf, 0], [progn, ['call-void', "rt_w2p_wasm_arena_unwind", 0], [ret]]],
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [d, i64, ['tc-load', 'arena-depth']],
                            [cd, i64, ['if', ['u>', d, 64], 64, d]]
                        ],
                        [store, i64, ['i64->ptr', sbuf], 0, [load, i64, ['i64->ptr', ['+', tc, 70088]], 0]],
                        [store, i64, ['i64->ptr', sbuf], 8, cd],
                        [store, i64, ['i64->ptr', sbuf], 16, ['tc-load', 'arena-base']],
                        [
                            store,
                            i64,
                            ['i64->ptr', sbuf],
                            24,
                            ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']]
                        ],
                        [store, i64, ['i64->ptr', sbuf], 32, ['tc-load', 'arena-epoch']],
                        [memcpy, ['i64->ptr', ['+', sbuf, 40]], ['i64->ptr', ['+', tc, 63424]], [shl, cd, 5]],
                        [
                            'if',
                            ['>', cd, 1],
                            [memcpy, ['i64->ptr', ['+', sbuf, 2088]], ['i64->ptr', ['+', tc, 72192]], [shl, cd, 3]]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 70088]], 0, sbuf],
                        ['tc-store', 'arena-depth', 0],
                        ['tc-store', 'arena-base', 0],
                        ['tc-store', 'arena-epoch', 0],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w2p_wasm_arena_restore",
            [[sbuf, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    wasm32,
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [prev, i64, [load, i64, ['i64->ptr', sbuf], 0]],
                            [cd, i64, [load, i64, ['i64->ptr', sbuf], 8]],
                            [abase, i64, [load, i64, ['i64->ptr', sbuf], 16]],
                            [ep0, i64, [load, i64, ['i64->ptr', sbuf], 24]],
                            [aep, i64, [load, i64, ['i64->ptr', sbuf], 32]]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 70088]], 0, prev],
                        [memcpy, ['i64->ptr', ['+', tc, 63424]], ['i64->ptr', ['+', sbuf, 40]], [shl, cd, 5]],
                        [
                            'if',
                            ['>', cd, 1],
                            [memcpy, ['i64->ptr', ['+', tc, 72192]], ['i64->ptr', ['+', sbuf, 2088]], [shl, cd, 3]]
                        ],
                        ['tc-store', 'arena-depth', cd],
                        ['tc-store', 'arena-epoch', aep],
                        ['if', ['==', cd, 0], [progn, ['tc-store', 'arena-base', 0], [ret]]],
                        [
                            'if',
                            ['!=', ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']], ep0],
                            [
                                'let',
                                [[ns, i64, ['tc-load', 'nursery-start']], [i, i64, 0]],
                                [
                                    while,
                                    ['<', i, cd],
                                    [store, i64, ['i64->ptr', ['+', ['+', tc, 63424], [shl, i, 5]]], 0, ns],
                                    ['set!', i, ['+', i, 1]]
                                ],
                                ['tc-store', 'arena-base', ns]
                            ],
                            ['tc-store', 'arena-base', abase]
                        ],
                        [
                            'let',
                            [[top, i64, ['+', ['+', tc, 63424], [shl, ['-', cd, 1], 5]]]],
                            [store, i64, ['i64->ptr', top], 16, ['or', [load, i64, ['i64->ptr', top], 16], 1]]
                        ],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w2p_wasm_arena_unwind",
            [[limit_ssp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    wasm32,
                    [
                        'let*',
                        [[tc, i64, ['tc-load', base]], [node, i64, [load, i64, ['i64->ptr', ['+', tc, 70088]], 0]]],
                        [
                            while,
                            ['and', ['!=', node, 0], ['u<', node, limit_ssp]],
                            ['call-void', "rt_w2p_wasm_arena_restore", node],
                            ['set!', node, [load, i64, ['i64->ptr', ['+', tc, 70088]], 0]]
                        ],
                        [ret]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_w2p_wasm_call0",
            [[th, val]],
            '->',
            [val],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[sbuf, i64, ['ptr->i64', [alloca, 2600]]]],
                        ['call-void', "rt_w2p_wasm_arena_save", sbuf],
                        [
                            'let',
                            [[res, val, ['call-clo', th]]],
                            ['call-void', "rt_w2p_wasm_arena_restore", sbuf],
                            [ret, res]
                        ]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ],
        [
            routine,
            "rt_w2p_wasm_call1",
            [[fn, val], [a, val]],
            '->',
            [val],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[sbuf, i64, ['ptr->i64', [alloca, 2600]]]],
                        ['call-void', "rt_w2p_wasm_arena_save", sbuf],
                        [
                            'let',
                            [[res, val, ['call-clo', fn, a]]],
                            ['call-void', "rt_w2p_wasm_arena_restore", sbuf],
                            [ret, res]
                        ]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ],
        [
            routine,
            "rt_w2p_wasm_call2",
            [[fn, val], [a, val], [b, val]],
            '->',
            [val],
            [
                impl,
                [
                    wasm32,
                    [
                        'let',
                        [[sbuf, i64, ['ptr->i64', [alloca, 2600]]]],
                        ['call-void', "rt_w2p_wasm_arena_save", sbuf],
                        [
                            'let',
                            [[res, val, ['call-clo', fn, a, b]]],
                            ['call-void', "rt_w2p_wasm_arena_restore", sbuf],
                            [ret, res]
                        ]
                    ]
                ],
                [portable, [ret, [nil]]]
            ]
        ]
    ].

%% Returns Wave 2 Parallel work-stealing pool, pmap/pfold/par-run, and future routines.
xa_air_rt_w2p_pool_routines() ->
    xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_pool_part_01(),
            xa_air_rt_w2p_pool_part_02(),
            xa_air_rt_w2p_pool_part_03(),
            xa_air_rt_w2p_pool_part_04(),
            xa_air_rt_w2p_pool_part_05(),
            xa_air_rt_w2p_pool_part_06(),
            xa_air_rt_w2p_pool_part_07(),
            xa_air_rt_w2p_pool_part_08(),
            xa_air_rt_w2p_pool_part_09(),
            xa_air_rt_w2p_pool_part_10(),
            xa_air_rt_w2p_pool_part_11(),
            xa_air_rt_w2p_pool_part_12(),
            xa_air_rt_w2p_pool_part_13(),
            xa_air_rt_w2p_pool_part_14(),
            [xa_air_rt_w2p_pool_ensure_init_form()],
            xa_air_rt_w2p_pool_part_15(),
            xa_air_rt_w2p_pool_part_16(),
            xa_air_rt_w2p_pool_part_16b(),
            [xa_air_rt_w2p_pfold_form()],
            [xa_air_rt_w2p_par_run_form()],
            xa_air_rt_w2p_pool_part_17(),
            xa_air_rt_w2p_pool_part_18(),
            xa_air_rt_w2p_pool_part_19(),
            xa_air_rt_w2p_pool_part_20()
        ]
    ).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

