% [Alien pure view (erlang) | 21 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w2s_guard_routines/0, xa_air_rt_w2s_jev_routines/0, xa_air_rt_w2s_sb_routines/0]).

%% Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks.
% local
xa_air_rt_w2s_guard_part_01() ->
    [[routine, "rt_sb_unlock_locks", [[msg, val]], '->', nil, [attrs, noguard], [
        'let*',
        [[tc, i64, ['tc-load', base]], [locks, i64, [load, i64, ['i64->ptr', ['+', tc, 432]], 0]]],
        [
            'if',
            ['!=', locks, 0],
            [
                progn,
                [
                    'if',
                    ['!=', ['and', locks, 1], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_perm_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 2], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_sym_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 4], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 8], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 16], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_ux_fd_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 32], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_lock"]], 0, 0]
                ],
                [
                    'if',
                    ['!=', ['and', locks, 64], 0],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_peer_lock"]], 0, 0]
                ]
            ]
        ],
        [store, i64, ['i64->ptr', ['+', tc, 432]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 440]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 456]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 464]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 472]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 496]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 504]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 63400]], 0, 0],
        [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, 0],
        [
            'let',
            [
                [jht, i64, [load, i64, ['i64->ptr', ['+', tc, 69728]], 0]],
                [jhsz, i64, [load, i64, ['i64->ptr', ['+', tc, 69736]], 0]]
            ],
            [store, i64, ['i64->ptr', ['+', tc, 69728]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69736]], 0, 0],
            [store, val, ['i64->ptr', ['+', tc, 69744]], 0, [nil]],
            ['if', ['!=', jht, 0], ['sys-void', munmap, jht, jhsz]]
        ],
        ['tc-store', 'is-major', 0],
        ['tc-store', 'mv-count', 0],
        [
            'let',
            [[mv, ptr, ['i64->ptr', ['+', tc, 232]]]],
            [store, val, mv, 0, [nil]],
            [store, val, mv, 8, [nil]],
            [store, val, mv, 16, [nil]],
            [store, val, mv, 24, [nil]]
        ],
        [
            'if',
            ['==', ['tc-load', sandbox], 3],
            [
                'let',
                [[stop_node, i64, [load, i64, ['i64->ptr', ['+', tc, 63408]], 0]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                        ['if', ['or', ['==', node, 0], ['==', node, stop_node]], [break]],
                        ['if', ['!=', [load, i64, ['i64->ptr', ['+', node, 33554352]], 0], 1], [break]],
                        [store, i64, ['i64->ptr', ['+', tc, 280]], 0, [load, i64, ['i64->ptr', ['+', node, 33554360]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 288]], 0, [load, i64, ['i64->ptr', ['+', node, 33554368]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 296]], 0, [load, i64, ['i64->ptr', ['+', node, 33554376]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 304]], 0, [load, i64, ['i64->ptr', ['+', node, 33554384]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 480]], 0, [load, i64, ['i64->ptr', ['+', node, 33554392]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 488]], 0, [load, i64, ['i64->ptr', ['+', node, 33554400]], 0]],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]],
                            [store, i64, ['i64->ptr', ['+', tc, 400]], 0, nxt],
                            ['sys-void', munmap, node, 33554432]
                        ]
                    ]
                ]
            ]
        ],
        [
            'let',
            [
                [maddr, i64, [load, i64, ['i64->ptr', ['+', tc, 88]], 0]],
                [msz, i64, [load, i64, ['i64->ptr', ['+', tc, 312]], 0]]
            ],
            [
                'if',
                ['!=', maddr, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                    ['sys-void', munmap, maddr, msz]
                ]
            ]
        ],
        [
            'let',
            [
                [ebuf, i64, [load, i64, ['i64->ptr', ['+', tc, 65504]], 0]],
                [esz, i64, [load, i64, ['i64->ptr', ['+', tc, 65512]], 0]]
            ],
            [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, 0],
            ['if', ['!=', ebuf, 0], ['sys-void', munmap, ebuf, esz]]
        ],
        [
            'let',
            [[fdp1, i64, [load, i64, ['i64->ptr', ['+', tc, 65520]], 0]]],
            [
                'if',
                ['!=', fdp1, 0],
                [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, ['-', fdp1, 1]]]
            ]
        ],
        [
            'let',
            [
                [pjob, i64, [load, i64, ['i64->ptr', ['+', tc, 69656]], 0]],
                [pmbytes, i64, [load, i64, ['i64->ptr', ['+', tc, 69664]], 0]],
                [pout, i64, [load, i64, ['i64->ptr', ['+', tc, 69672]], 0]],
                [pcnt, i64, [load, i64, ['i64->ptr', ['+', tc, 69680]], 0]],
                [pidx, i64, [load, i64, ['i64->ptr', ['+', tc, 69688]], 0]]
            ],
            [store, i64, ['i64->ptr', ['+', tc, 69656]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69664]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69672]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69680]], 0, 0],
            [store, i64, ['i64->ptr', ['+', tc, 69688]], 0, 0],
            [
                'if',
                ['!=', pout, 0],
                [
                    'let',
                    [[i, i64, pidx]],
                    [
                        while,
                        ['<', i, pcnt],
                        [
                            'let',
                            [[e, i64, [loadx, i64, ['i64->ptr', pout], i, 8, 0]]],
                            [
                                'if',
                                ['or', ['==', ['and', e, 7], 1], ['==', ['and', e, 7], 3]],
                                ['call-void', "rt_w2p_msg_free", ['and', e, -8]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ],
            ['if', ['and', ['!=', pjob, 0], ['!=', pmbytes, 0]], ['sys-void', munmap, pjob, pmbytes]]
        ],
        [
            'let',
            [[fblk, i64, [load, i64, ['i64->ptr', ['+', tc, 69696]], 0]]],
            [store, i64, ['i64->ptr', ['+', tc, 69696]], 0, 0],
            [
                while,
                ['!=', fblk, 0],
                [
                    'let',
                    [
                        [nxt_fblk, i64, [load, i64, ['i64->ptr', fblk], 72]],
                        [fenv, i64, [load, i64, ['i64->ptr', fblk], 32]]
                    ],
                    [store, i64, ['i64->ptr', fblk], 72, 0],
                    [
                        'if',
                        ['!=', fenv, 0],
                        [progn, [store, i64, ['i64->ptr', fblk], 32, 0], ['call-void', "rt_w2p_msg_free", fenv]]
                    ],
                    [
                        'let-mv',
                        [[fenc, i64], [fok, i64]],
                        [call, "rt_w2p_pool_try_enc", msg, 1],
                        ['store-rel', i64, ['i64->ptr', fblk], 40, fenc]
                    ],
                    ['store-rel', i64, ['i64->ptr', fblk], 0, 3],
                    ['sys-void', futex, fblk, 129, 2147483647, 0, 0, 0],
                    ['call-void', "rt_w2p_fut_release_blk", fblk],
                    ['set!', fblk, nxt_fblk]
                ]
            ]
        ]
    ]]].

%% Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str.
% local
xa_air_rt_w2s_guard_part_02() ->
    [
        [
            routine,
            "rt_w2s_unwind_try_jit",
            [[msg_in, val]],
            '->',
            [val],
            [attrs, noguard],
            ['call-void', "rt_w2s_jev_memo_end"],
            [
                'let',
                [
                    [tc, i64, ['tc-load', base]],
                    [
                        stop_node,
                        i64,
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 3],
                            [load, i64, ['i64->ptr', ['+', ['tc-load', base], 63408]], 0],
                            0
                        ]
                    ],
                    [msg, val, msg_in]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                        ['if', ['or', ['==', node, 0], ['==', node, stop_node]], [break]],
                        ['if', ['!=', [load, i64, ['i64->ptr', ['+', node, 33554352]], 0], 1], [break]],
                        [store, i64, ['i64->ptr', ['+', tc, 280]], 0, [load, i64, ['i64->ptr', ['+', node, 33554360]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 288]], 0, [load, i64, ['i64->ptr', ['+', node, 33554368]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 296]], 0, [load, i64, ['i64->ptr', ['+', node, 33554376]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 304]], 0, [load, i64, ['i64->ptr', ['+', node, 33554384]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 480]], 0, [load, i64, ['i64->ptr', ['+', node, 33554392]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 488]], 0, [load, i64, ['i64->ptr', ['+', node, 33554400]], 0]],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]],
                            [store, i64, ['i64->ptr', ['+', tc, 400]], 0, nxt]
                        ],
                        [
                            'let',
                            [
                                [maddr, i64, [load, i64, ['i64->ptr', ['+', tc, 88]], 0]],
                                [msz, i64, [load, i64, ['i64->ptr', ['+', tc, 312]], 0]]
                            ],
                            [
                                'if',
                                ['!=', maddr, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                    ['sys-void', munmap, maddr, msz]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [
                                [ebuf, i64, [load, i64, ['i64->ptr', ['+', tc, 65504]], 0]],
                                [esz, i64, [load, i64, ['i64->ptr', ['+', tc, 65512]], 0]]
                            ],
                            [
                                'if',
                                ['!=', ebuf, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, 0],
                                    ['sys-void', munmap, ebuf, esz]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[fdp1, i64, [load, i64, ['i64->ptr', ['+', tc, 65520]], 0]]],
                            [
                                'if',
                                ['!=', fdp1, 0],
                                [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, ['-', fdp1, 1]]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, node],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 33554432],
                        [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 472]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, 0],
                        [
                            'let',
                            [[stash0, val, ['tc-load', 'root-stash']]],
                            ['tc-store', 'root-stash', [nil]],
                            ['if', ['==', ['and', ['val->i64', msg], 7], 4], ['set!', msg, [data, "rt_d_w2s_msg_clo_jit"]]],
                            ['set!', msg, [call, "rt_jit_evacuate_val", msg, node, ['+', node, 33554432]]],
                            [
                                'let',
                                [[sw, i64, ['val->i64', stash0]]],
                                [
                                    'if',
                                    ['!=', sw, 7],
                                    [
                                        'if',
                                        ['==', ['and', sw, 7], 0],
                                        ['tc-store', 'root-stash', stash0],
                                        [
                                            'if',
                                            ['!=', ['and', sw, 7], 4],
                                            ['tc-store', 'root-stash', [call, "rt_jit_evacuate_val", stash0, node, ['+', node, 33554432]]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                        ['sys-void', munmap, node, 33554432]
                    ]
                ],
                [ret, msg]
            ]
        ],
        [
            routine,
            "rt_fatal_str",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['call-void', "rt_restore_heap_regs"],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['!=', sb, 0],
                    [
                        'let',
                        [[tc, ptr, ['i64->ptr', ['tc-load', base]]]],
                        ['tc-store', 'stack-limit', 0],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                progn,
                                [store, i64, tc, 416, ['hp-get']],
                                ['let', [[orig_hl, i64, [load, i64, tc, 368]]], ['if', ['!=', orig_hl, 0], ['hl-set', orig_hl]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', sb, 3],
                            [
                                'let',
                                [[node, i64, ['val->i64', ['tc-load', 'jit-chain']]]],
                                [
                                    'if',
                                    ['and', ['!=', node, 0], ['!=', node, [load, i64, tc, 63408]]],
                                    ['set!', msg, [call, "rt_w2s_unwind_try_jit", msg]]
                                ]
                            ]
                        ],
                        ['call-void', "rt_sb_unlock_locks", msg],
                        ['call-void', "rt_sb_longjmp", msg],
                        [ret]
                    ]
                ]
            ],
            [
                'let',
                [[act_catch, i64, [load, i64, ['i64->ptr', ['tc-load', base]], 63392]]],
                ['call-void', "rt_w2s_jev_memo_end"],
                [
                    'if',
                    ['!=', act_catch, 0],
                    [
                        'let',
                        [[av, ptr, [alloca, 8]]],
                        [store, val, av, 0, msg],
                        [
                            'let',
                            [['_ign', val, ['call-rt', "rt_jit_invoke_tramp", act_catch, 1, ['ptr->i64', av], 0, 0, 0, 0]]],
                            ['sys-void', exit_group, 1],
                            [ret]
                        ]
                    ]
                ]
            ],
            ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
            ['call-void', "rt_write_cstr", 2, msg],
            ['call-void', "rt_fatal_nl", msg],
            ['call-void', "rt_print_backtrace"],
            ['sys-void', exit_group, 1],
            [ret]
        ]
    ].

%% Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught.
% local
xa_air_rt_w2s_guard_part_03() ->
    [
        [
            routine,
            "rt_b_error",
            [[argc, i64], [argv, ptr]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]]],
                ['call-void', "rt_restore_heap_regs"],
                [
                    'let',
                    [[sb, i64, ['tc-load', sandbox]]],
                    ['if', ['==', sb, 0], [tailcall, "rt_w2s_error_uncaught", argc, ['i64->ptr', av]]],
                    ['if', ['<=', argc, 0], [tailcall, "rt_fatal_str", [data, "rt_d_msg_error"]]],
                    ['if', ['>', argc, 1], [tailcall, "rt_w2s_error_join_fatal", argc, ['i64->ptr', av]]],
                    [
                        'let*',
                        [[msg, val, [load, val, ['i64->ptr', av], 0]], [tg, i64, ['and', ['val->i64', msg], 7]]],
                        ['if', ['==', tg, 2], [tailcall, "rt_fatal_str", msg]],
                        [
                            'if',
                            ['and', ['==', sb, 2], ['!=', tg, 0], ['!=', tg, 3], ['!=', tg, 7]],
                            [tailcall, "rt_fatal_str", [data, "rt_d_w2s_msg_sb_err"]]
                        ],
                        [tailcall, "rt_w2s_error_format", msg]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_error_format",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['let', [[s, val, [call, "rt_b_format_sexp", msg]]], [tailcall, "rt_fatal_str", s]]
        ],
        [
            routine,
            "rt_w2s_error_join_fatal",
            [[argc, i64], [argv, ptr]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['let', [[s, val, [call, "rt_w2s_error_join", argc, argv]]], [tailcall, "rt_fatal_str", s]]
        ],
        [
            routine,
            "rt_w2s_error_join",
            [[argc, i64], [argv, ptr]],
            '->',
            [val],
            ['if', ['<=', argc, 0], [ret, [data, "rt_d_msg_error"]]],
            [
                'let',
                [[av, i64, ['ptr->i64', argv]], [i, i64, 0]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        while,
                        ['<', i, argc],
                        [
                            'let',
                            [[tg, i64, ['and', ['val->i64', [loadx, val, ['i64->ptr', av], i, 8, 0]], 7]]],
                            [
                                'if',
                                ['and', ['!=', tg, 0], ['!=', tg, 2], ['!=', tg, 3], ['!=', tg, 7]],
                                [ret, [data, "rt_d_w2s_msg_sb_err"]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [
                    'let',
                    [[acc, val, [call, "rt_w2s_error_part", [load, val, ['i64->ptr', av], 0]]], [j, i64, 1]],
                    [
                        while,
                        ['<', j, argc],
                        [
                            'let*',
                            [
                                [sp, val, [call, "rt_str_append2", acc, [data, "rt_d_sp"]]],
                                [part, val, [call, "rt_w2s_error_part", [loadx, val, ['i64->ptr', av], j, 8, 0]]]
                            ],
                            ['set!', acc, [call, "rt_str_append2", sp, part]]
                        ],
                        ['set!', j, ['+', j, 1]]
                    ],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_error_part",
            [[x, val]],
            '->',
            [val],
            ['if', ['==', ['and', ['val->i64', x], 7], 2], [ret, x]],
            [tailcall, "rt_b_format_sexp", x]
        ],
        [
            routine,
            "rt_w2s_error_uncaught",
            [[argc, i64], [argv, ptr]],
            '->',
            nil,
            [attrs, noguard, noreturn],
            [
                'let',
                [[act_catch, i64, [load, i64, ['i64->ptr', ['tc-load', base]], 63392]]],
                ['call-void', "rt_w2s_jev_memo_end"],
                [
                    'if',
                    ['!=', act_catch, 0],
                    [
                        'let',
                        [[msg, val, [call, "rt_w2s_error_join", argc, argv]]],
                        [
                            'let',
                            [[av, ptr, [alloca, 8]]],
                            [store, val, av, 0, msg],
                            [
                                'let',
                                [['_ign', val, ['call-rt', "rt_jit_invoke_tramp", act_catch, 1, ['ptr->i64', av], 0, 0, 0, 0]]],
                                ['sys-void', exit_group, 1],
                                [ret]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[av_i, i64, ['ptr->i64', argv]], [i, i64, 0]],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_err_pfx"]],
                ['if', ['<=', argc, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_msg_error"]]],
                [
                    while,
                    ['<', i, argc],
                    ['if', ['>', i, 0], ['call-void', "rt_write_cstr", 2, [data, "rt_d_sp"]]],
                    [
                        'let',
                        [[arg, val, [loadx, val, ['i64->ptr', av_i], i, 8, 0]]],
                        [
                            'if',
                            ['==', ['and', ['val->i64', arg], 7], 2],
                            ['call-void', "rt_write_cstr", 2, arg],
                            ['let', [[s, val, [call, "rt_b_format_sexp", arg]]], ['call-void', "rt_write_cstr", 2, s]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                ['call-void', "rt_print_backtrace"],
                ['sys-void', exit_group, 1],
                [ret]
            ]
        ]
    ].

%% Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap.
% local
xa_air_rt_w2s_guard_part_04() ->
    [
        [
            routine,
            "rt_sb_stack_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_fatal_str", [data, "rt_d_w2s_msg_sb_stack"]]],
            [tailcall, "rt_fatal_str", [data, "rt_d_msg_stk_ovf"]]
        ],
        [
            routine,
            "rt_sandbox_stack_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_w2s_msg_sb_stack"]]
        ],
        [
            routine,
            "rt_sandbox_fuel_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_w2s_msg_sb_fuel"]]
        ],
        [
            routine,
            "rt_sandbox_mem_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            ['let', [[tc, i64, ['tc-load', base]]], [store, i64, ['i64->ptr', ['+', tc, 424]], 0, 1]],
            [tailcall, "rt_fatal_str", [data, "rt_d_w2s_msg_sb_mem"]]
        ],
        [
            routine,
            "rt_sandbox_tick",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let*',
                    [[tc, ptr, ['i64->ptr', ['tc-load', base]]], [f, i64, ['-', [load, i64, tc, 328], 1]]],
                    [store, i64, tc, 328, f],
                    ['if', ['<', f, 0], [tailcall, "rt_sandbox_fuel_err"]]
                ]
            ],
            [
                'let',
                [[slim, i64, ['tc-load', 'stack-limit']]],
                ['if', ['and', ['!=', slim, 0], ['u<=', ['fp-get'], slim]], ['call-void', "rt_sb_stack_err"]]
            ]
        ],
        [
            routine,
            "rt_sb_chk_cap",
            [[need, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'if',
                    ['or', ['==', need, 0], ['!=', ['and', ['tc-load', 'caps-mask'], need], need]],
                    ['call-void', "rt_sb_cap_err"]
                ]
            ]
        ]
    ].

%% Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow.
% local
xa_air_rt_w2s_guard_part_05() ->
    [[
        routine,
        "rt_alloc_slow",
        [[nbytes, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['u>', nbytes, 536870912], [progn, ['call-void', "rt_prim_oob"], [ret, 0]]],
        [
            'let*',
            [
                [sz, i64, ['if', ['<=', nbytes, 0], 8, ['and', ['+', nbytes, 7], -8]]],
                [tc, i64, ['tc-load', base]]
            ],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [
                    'let*',
                    [
                        [tc_p, ptr, ['i64->ptr', tc]],
                        [cur_hp, i64, ['hp-get']],
                        [sbhp, i64, [load, i64, tc_p, 408]],
                        [used, i64, ['-', cur_hp, sbhp]],
                        [mlft, i64, [load, i64, tc_p, 336]]
                    ],
                    ['if', ['u>', used, mlft], [progn, ['call-void', "rt_sandbox_mem_err"], [ret, 0]]],
                    [
                        'let',
                        [['rem', i64, ['-', mlft, used]]],
                        ['if', ['u>', sz, 'rem'], [progn, ['call-void', "rt_sandbox_mem_err"], [ret, 0]]],
                        [
                            'let*',
                            [
                                [nrem, i64, ['-', 'rem', sz]],
                                [orig_hl, i64, [load, i64, tc_p, 368]],
                                [avail, i64, ['-', orig_hl, cur_hp]]
                            ],
                            [store, i64, tc_p, 336, nrem],
                            [
                                'if',
                                ['u<=', sz, avail],
                                [
                                    'let',
                                    [[nhp, i64, ['+', cur_hp, sz]]],
                                    ['hp-set', nhp],
                                    [store, i64, tc_p, 408, nhp],
                                    [store, i64, tc_p, 416, nhp],
                                    ['hl-set', ['if', ['u<', nrem, ['-', avail, sz]], ['+', nhp, nrem], orig_hl]],
                                    [ret, cur_hp]
                                ]
                            ],
                            ['hl-set', orig_hl]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [[c0, i64, ['hp-get']], [l0, i64, ['hl-get']], [n0, i64, ['+', c0, sz]]],
                [
                    'if',
                    [
                        'and',
                        ['not', ['and', ['u>=', n0, c0], ['u<=', n0, l0]]],
                        ['or', ['u<', n0, c0], ['==', [call, "rt_w1s_arena_grow", n0], 0]]
                    ],
                    [
                        progn,
                        [
                            'if',
                            ['!=', [call, "rt_w2s_large_old_p", sz], 0],
                            [
                                'let*',
                                [
                                    [sbm, i64, ['tc-load', sandbox]],
                                    [ac, i64, ['and', [load, i64, ['i64->ptr', ['+', tc, 122992]], 0], 1048575]],
                                    [nsz0, i64, ['tc-load', 'nursery-size']],
                                    [adep, i64, ['tc-load', 'arena-depth']],
                                    [ac_lim, i64, ['if', ['>', adep, 0], ['-', ac, [shr, ac, 2]], [shr, ac, 1]]]
                                ],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0],
                                        ['!=', ac, 0],
                                        ['u<', nsz0, ac],
                                        ['u<=', sz, 131072],
                                        ['u<=', sz, ac_lim],
                                        ['==', [load, i64, ['i64->ptr', ['+', tc, 122904]], 0], 0],
                                        ['or', ['==', sbm, 0], ['==', sbm, 3]]
                                    ],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, sz],
                                        ['call-void', "rt_gc_entry"],
                                        [store, i64, ['i64->ptr', ['+', tc, 123000]], 0, 0],
                                        [
                                            'let*',
                                            [
                                                [cg, i64, ['hp-get']],
                                                [lg, i64, ['hl-get']],
                                                [ng, i64, ['+', cg, sz]],
                                                [nsz1, i64, ['tc-load', 'nursery-size']],
                                                [nlim, i64, ['if', ['>', adep, 0], ['-', nsz1, [shr, nsz1, 2]], [shr, nsz1, 1]]]
                                            ],
                                            [
                                                'if',
                                                ['and', ['u>=', ng, cg], ['u<=', ng, lg], ['u<=', sz, nlim]],
                                                [progn, ['hp-set', ng], [ret, cg]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['==', sbm, 2], [store, i64, ['i64->ptr', tc], 408, ['hp-get']]],
                                [
                                    'let',
                                    [[lp, i64, [call, "rt_w2s_alloc_old_large", sz]]],
                                    [
                                        'if',
                                        ['==', sbm, 2],
                                        [
                                            'let*',
                                            [
                                                [tc_p, ptr, ['i64->ptr', tc]],
                                                [lhp, i64, ['hp-get']],
                                                [lhl0, i64, [load, i64, tc_p, 368]],
                                                [lhl, i64, ['if', ['==', lhl0, 0], ['hl-get'], lhl0]],
                                                [lmlft, i64, [load, i64, tc_p, 336]],
                                                [lavail, i64, ['if', ['u>=', lhl, lhp], ['-', lhl, lhp], 0]]
                                            ],
                                            [store, i64, tc_p, 368, lhl],
                                            [store, i64, tc_p, 408, lhp],
                                            [store, i64, tc_p, 416, lhp],
                                            ['hl-set', ['if', ['u<', lmlft, lavail], ['+', lhp, lmlft], lhl]]
                                        ]
                                    ],
                                    [ret, lp]
                                ]
                            ]
                        ],
                        ['call-void', "rt_gc_entry"],
                        [
                            'let*',
                            [[c1, i64, ['hp-get']], [l1, i64, ['hl-get']], [n1, i64, ['+', c1, sz]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['not', ['and', ['u>=', n1, c1], ['u<=', n1, l1]]],
                                    ['==', [call, "rt_w1s_nursery_lift", n1], 0]
                                ],
                                [
                                    progn,
                                    ['call-void', "rt_gc_grow_for", sz],
                                    [
                                        'let*',
                                        [[c2, i64, ['hp-get']], [l2, i64, ['hl-get']], [n2, i64, ['+', c2, sz]]],
                                        [
                                            'if',
                                            ['not', ['and', ['u>=', n2, c2], ['u<=', n2, l2]]],
                                            [progn, ['call-void', "rt_gc_oom"], [ret, 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [[p, i64, ['hp-get']], [np, i64, ['+', p, sz]]],
                ['hp-set', np],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let*',
                        [
                            [tc_p, ptr, ['i64->ptr', tc]],
                            [nhl, i64, ['hl-get']],
                            [mlft2, i64, [load, i64, tc_p, 336]],
                            [avail2, i64, ['-', nhl, np]]
                        ],
                        [store, i64, tc_p, 368, nhl],
                        [store, i64, tc_p, 408, np],
                        [store, i64, tc_p, 416, np],
                        ['if', ['u<', mlft2, avail2], ['hl-set', ['+', np, mlft2]]]
                    ]
                ],
                [ret, p]
            ]
        ]
    ]].

%% Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj.
% local
xa_air_rt_w2s_guard_part_06() ->
    [
        [
            routine,
            "rt_w2s_large_old_p",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[nsz, i64, ['tc-load', 'nursery-size']]],
                ['if', ['or', ['==', nsz, 0], ['==', ['tc-load', 'nursery-start'], 0]], [ret, 0]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [
                            lim,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['>', ['tc-load', 'arena-depth'], 0],
                                    ['!=', [load, i64, ['i64->ptr', ['+', tc, 122888]], 0], 0]
                                ],
                                ['-', nsz, [shr, nsz, 2]],
                                [shr, nsz, 1]
                            ]
                        ]
                    ],
                    ['if', ['u<=', sz, lim], [ret, 0]]
                ],
                [ret, ['if', ['or', ['u<', nsz, 4194304], ['u>', sz, [shl, nsz, 2]]], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_w2s_alloc_old_large",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, [call, "rt_old_alloc", sz]]],
                ['if', ['==', p, 0], [ret, 0]],
                ['if', ['==', ['tc-load', 'non-main'], 2], [memset, ['i64->ptr', p], [trunc, i8, 0], sz]],
                [store, i64, ['i64->ptr', p], 0, ['or', [shl, sz, 8], 16]],
                ['call-void', "rt_w2s_rem_push_obj", p],
                [
                    'let',
                    [[ad, i64, ['tc-load', 'arena-depth']]],
                    [
                        'if',
                        ['>', ad, 0],
                        [
                            'let*',
                            [
                                [ent, i64, ['+', ['+', ['tc-load', base], 63424], [shl, ['-', ad, 1], 5]]],
                                [fl, i64, [load, i64, ['i64->ptr', ent], 16]]
                            ],
                            [store, i64, ['i64->ptr', ent], 16, ['or', fl, 2]]
                        ]
                    ]
                ],
                [ret, p]
            ]
        ],
        [
            routine,
            "rt_w2s_rem_push_obj",
            [[obj, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [cnt, i64, ['tc-load', 'remset-count']],
                    [cap, i64, ['tc-load', 'remset-cap']],
                    [buf, i64, ['tc-load', 'remset-buf']]
                ],
                [
                    'if',
                    ['or', ['==', buf, 0], ['>=', cnt, cap]],
                    [
                        'let*',
                        [
                            [ncap, i64, ['if', ['<=', cap, 0], 512, [shl, cap, 1]]],
                            [nbytes, i64, [shl, ncap, 3]],
                            [m, i64, [sys, mmap, 0, nbytes, 3, 34, -1, 0]]
                        ],
                        ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                        [
                            'if',
                            ['and', ['!=', buf, 0], ['>', cnt, 0]],
                            [memcpy, ['i64->ptr', m], ['i64->ptr', buf], [shl, cnt, 3]]
                        ],
                        ['if', ['and', ['!=', buf, 0], ['>', cap, 0]], ['sys-void', munmap, buf, [shl, cap, 3]]],
                        ['set!', buf, m],
                        ['tc-store', 'remset-buf', m],
                        ['tc-store', 'remset-cap', ncap]
                    ]
                ],
                [storex, i64, ['i64->ptr', buf], cnt, 8, 0, ['or', obj, 1]],
                ['tc-store', 'remset-count', ['+', cnt, 1]]
            ]
        ]
    ].

%% Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
%% fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
xa_air_rt_w2s_guard_routines() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_guard_part_01(),
            xa_air_rt_w2s_guard_part_02(),
            xa_air_rt_w2s_guard_part_03(),
            xa_air_rt_w2s_guard_part_04(),
            xa_air_rt_w2s_guard_part_05(),
            xa_air_rt_w2s_guard_part_06()
        ]
    ).

%% Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync.
% local
xa_air_rt_w2s_jev_part_01() ->
    [
        [
            routine,
            "rt_w2s_jev_charge",
            [[nbytes, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [left, i64, [load, i64, ['i64->ptr', ['+', tc, 65528]], 0]]],
                [
                    'if',
                    ['!=', left, 0],
                    [
                        'if',
                        ['u>=', nbytes, left],
                        [progn, ['call-void', "rt_w2s_jev_memo_end"], ['call-void', "rt_sandbox_mem_err"]],
                        [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, ['-', left, nbytes]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_depth_inc",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [d, i64, ['+', [load, i64, ['i64->ptr', ['+', tc, 448]], 0], 1]]],
                [
                    'if',
                    ['u>', d, 256],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                        ['call-void', "rt_w2s_jev_memo_end"],
                        ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_depth"]],
                        [ret]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 448]], 0, d]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_depth_dec",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [d, i64, [load, i64, ['i64->ptr', ['+', tc, 448]], 0]]],
                ['if', ['>', d, 0], [store, i64, ['i64->ptr', ['+', tc, 448]], 0, ['-', d, 1]]]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_memo_end",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [ht, i64, [load, i64, ['i64->ptr', ['+', tc, 69728]], 0]],
                    [hbytes, i64, [load, i64, ['i64->ptr', ['+', tc, 69736]], 0]]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69728]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69736]], 0, 0],
                [store, val, ['i64->ptr', ['+', tc, 69744]], 0, [nil]],
                ['if', ['!=', ht, 0], ['sys-void', munmap, ht, hbytes]]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_memo_sync",
            [[ht, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[ep, i64, ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']]]],
                ['if', ['==', ep, [load, i64, ['i64->ptr', ht], 32]], [ret]],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [cap, i64, [load, i64, ['i64->ptr', ht], 0]],
                        [vlen, i64, [load, i64, ['i64->ptr', ht], 16]],
                        [slots, i64, ['+', ht, 48]],
                        [mask, i64, ['-', cap, 1]],
                        [vv, val, [load, val, ['i64->ptr', ['+', tc, 69744]], 0]],
                        [vv_p, i64, ['-', ['val->i64', vv], 5]],
                        [i, i64, 0]
                    ],
                    [memset, ['i64->ptr', slots], 0, [shl, cap, 4]],
                    [
                        while,
                        ['<', i, vlen],
                        [
                            'let*',
                            [
                                [orig, val, [loadx, val, ['i64->ptr', vv_p], [shl, i, 1], 8, 16]],
                                [ek, i64, ['val->i64', orig]],
                                [k, i64, [shr, ek, 3]],
                                [j, i64, ['and', ['*', ['xor', k, [shr, k, 30]], -7046029254386353131], mask]]
                            ],
                            [
                                while,
                                ['!=', [load, i64, ['i64->ptr', slots], [shl, j, 4]], 0],
                                ['set!', j, ['and', ['+', j, 1], mask]]
                            ],
                            [
                                'let',
                                [[off, i64, [shl, j, 4]]],
                                [store, i64, ['i64->ptr', slots], off, ek],
                                [store, i64, ['i64->ptr', slots], ['+', off, 8], ['+', i, 1]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, i64, ['i64->ptr', ht], 32, ep]
                ]
            ]
        ]
    ].

%% Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put.
% local
xa_air_rt_w2s_jev_part_02() ->
    [[
        routine,
        "rt_w2s_jev_memo_get",
        [[src_val, val]],
        '->',
        [val, i64],
        [attrs, noguard],
        [
            'let*',
            [[tc, i64, ['tc-load', base]], [ht, i64, [load, i64, ['i64->ptr', ['+', tc, 69728]], 0]]],
            ['if', ['==', ht, 0], [ret, [nil], 0]],
            ['call-void', "rt_w2s_jev_memo_sync", ht],
            [
                'let*',
                [
                    [key, i64, ['val->i64', src_val]],
                    [cap, i64, [load, i64, ['i64->ptr', ht], 0]],
                    [mask, i64, ['-', cap, 1]],
                    [k, i64, [shr, key, 3]],
                    [idx, i64, ['and', ['*', ['xor', k, [shr, k, 30]], -7046029254386353131], mask]],
                    [slots, i64, ['+', ht, 48]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [[off, i64, [shl, idx, 4]], [ek, i64, [load, i64, ['i64->ptr', slots], off]]],
                        ['if', ['==', ek, 0], [ret, [nil], 0]],
                        [
                            'if',
                            ['==', ek, key],
                            [
                                'let*',
                                [
                                    [sidx, i64, ['-', [load, i64, ['i64->ptr', slots], ['+', off, 8]], 1]],
                                    [vv, val, [load, val, ['i64->ptr', ['+', tc, 69744]], 0]]
                                ],
                                [ret, [loadx, val, ['i64->ptr', ['-', ['val->i64', vv], 5]], ['+', [shl, sidx, 1], 1], 8, 16], 1]
                            ]
                        ],
                        ['set!', idx, ['and', ['+', idx, 1], mask]]
                    ]
                ],
                [ret, [nil], 0]
            ]
        ]
    ], [routine, "rt_w2s_jev_memo_put", [[src_val, val], [ev_val, val]], '->', nil, [
        'let*',
        [[tc, i64, ['tc-load', base]], [ht, i64, [load, i64, ['i64->ptr', ['+', tc, 69728]], 0]]],
        [
            'if',
            ['==', ht, 0],
            [
                'let',
                [[m, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [progn, ['call-void', "rt_gc_oom"], [ret]]],
                [store, i64, ['i64->ptr', m], 0, 128],
                [store, i64, ['i64->ptr', m], 8, 0],
                [store, i64, ['i64->ptr', m], 16, 0],
                [store, i64, ['i64->ptr', m], 24, 64],
                [store, i64, ['i64->ptr', m], 32, ['+', ['tc-load', 'gc-minor-cnt'], ['tc-load', 'gc-major-cnt']]],
                [store, i64, ['i64->ptr', m], 40, 0],
                [store, i64, ['i64->ptr', ['+', tc, 69728]], 0, m],
                [store, i64, ['i64->ptr', ['+', tc, 69736]], 0, 4096],
                ['set!', ht, m],
                [
                    'let*',
                    [[vp, i64, [call, "rt_alloc", 1040]], [vpp, ptr, ['i64->ptr', vp]], [i, i64, 0]],
                    [store, i64, vpp, 0, ['or', [shl, 1040, 8], 104]],
                    [store, i64, vpp, 8, 128],
                    [while, ['<', i, 128], [storex, val, vpp, i, 8, 16, [nil]], ['set!', i, ['+', i, 1]]],
                    [store, val, ['i64->ptr', ['+', tc, 69744]], 0, ['i64->val', ['or', vp, 5]]]
                ]
            ]
        ],
        [
            'let',
            [
                [cap, i64, [load, i64, ['i64->ptr', ht], 0]],
                [cnt, i64, [load, i64, ['i64->ptr', ht], 8]],
                [vlen, i64, [load, i64, ['i64->ptr', ht], 16]],
                [vcap, i64, [load, i64, ['i64->ptr', ht], 24]]
            ],
            [
                'if',
                ['>=', vlen, vcap],
                [
                    'let*',
                    [
                        [nvcap, i64, [shl, vcap, 1]],
                        [nlen, i64, [shl, nvcap, 1]],
                        [ntot, i64, ['+', 16, [shl, nvcap, 4]]],
                        [nvp, i64, [call, "rt_alloc", ntot]],
                        [nvpp, ptr, ['i64->ptr', nvp]],
                        [old_vv, val, [load, val, ['i64->ptr', ['+', tc, 69744]], 0]],
                        [old_p, i64, ['-', ['val->i64', old_vv], 5]],
                        [copy_cnt, i64, [shl, vlen, 1]],
                        [i, i64, 0]
                    ],
                    [store, i64, nvpp, 0, ['or', [shl, ntot, 8], 104]],
                    [store, i64, nvpp, 8, nlen],
                    [while, ['<', i, nlen], [storex, val, nvpp, i, 8, 16, [nil]], ['set!', i, ['+', i, 1]]],
                    ['set!', i, 0],
                    [
                        while,
                        ['<', i, copy_cnt],
                        [
                            'call-void',
                            "rt_rem_slot",
                            ['+', nvp, ['+', 16, [shl, i, 3]]],
                            ['val->i64', [loadx, val, ['i64->ptr', old_p], i, 8, 16]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [store, val, ['i64->ptr', ['+', tc, 69744]], 0, ['i64->val', ['or', nvp, 5]]],
                    [store, i64, ['i64->ptr', ht], 24, nvcap]
                ]
            ],
            ['call-void', "rt_w2s_jev_memo_sync", ht],
            [
                'if',
                ['>=', [shl, cnt, 1], cap],
                [
                    'let*',
                    [
                        [old_bytes, i64, [load, i64, ['i64->ptr', ['+', tc, 69736]], 0]],
                        [new_bytes, i64, [shl, old_bytes, 1]],
                        [new_cap, i64, [shl, cap, 1]],
                        [nmask, i64, ['-', new_cap, 1]],
                        [nht, i64, [sys, mmap, 0, new_bytes, 3, 34, -1, 0]]
                    ],
                    [
                        'if',
                        ['or', ['<=', nht, 0], ['u>', nht, -4096]],
                        [progn, ['call-void', "rt_w2s_jev_memo_end"], ['call-void', "rt_gc_oom"], [ret]]
                    ],
                    [store, i64, ['i64->ptr', nht], 0, new_cap],
                    [store, i64, ['i64->ptr', nht], 8, cnt],
                    [store, i64, ['i64->ptr', nht], 16, vlen],
                    [store, i64, ['i64->ptr', nht], 24, [load, i64, ['i64->ptr', ht], 24]],
                    [store, i64, ['i64->ptr', nht], 32, [load, i64, ['i64->ptr', ht], 32]],
                    [store, i64, ['i64->ptr', nht], 40, 0],
                    [
                        'let',
                        [[oslots, i64, ['+', ht, 48]], [nslots, i64, ['+', nht, 48]], [i, i64, 0]],
                        [
                            while,
                            ['<', i, cap],
                            [
                                'let*',
                                [[off, i64, [shl, i, 4]], [ek, i64, [load, i64, ['i64->ptr', oslots], off]]],
                                [
                                    'if',
                                    ['!=', ek, 0],
                                    [
                                        'let*',
                                        [
                                            [ev, i64, [load, i64, ['i64->ptr', oslots], ['+', off, 8]]],
                                            [k, i64, [shr, ek, 3]],
                                            [j, i64, ['and', ['*', ['xor', k, [shr, k, 30]], -7046029254386353131], nmask]]
                                        ],
                                        [
                                            while,
                                            ['!=', [load, i64, ['i64->ptr', nslots], [shl, j, 4]], 0],
                                            ['set!', j, ['and', ['+', j, 1], nmask]]
                                        ],
                                        [
                                            'let',
                                            [[noff, i64, [shl, j, 4]]],
                                            [store, i64, ['i64->ptr', nslots], noff, ek],
                                            [store, i64, ['i64->ptr', nslots], ['+', noff, 8], ev]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ]
                    ],
                    ['sys-void', munmap, ht, old_bytes],
                    [store, i64, ['i64->ptr', ['+', tc, 69728]], 0, nht],
                    [store, i64, ['i64->ptr', ['+', tc, 69736]], 0, new_bytes],
                    ['set!', ht, nht],
                    ['set!', cap, new_cap]
                ]
            ],
            [
                'let*',
                [
                    [sk, i64, ['val->i64', src_val]],
                    [mask, i64, ['-', cap, 1]],
                    [k, i64, [shr, sk, 3]],
                    [idx, i64, ['and', ['*', ['xor', k, [shr, k, 30]], -7046029254386353131], mask]],
                    [slots, i64, ['+', ht, 48]],
                    [vv, val, [load, val, ['i64->ptr', ['+', tc, 69744]], 0]],
                    [vp, i64, ['-', ['val->i64', vv], 5]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [[off, i64, [shl, idx, 4]], [ek, i64, [load, i64, ['i64->ptr', slots], off]]],
                        [
                            'if',
                            ['==', ek, sk],
                            [
                                'let',
                                [[sidx, i64, ['-', [load, i64, ['i64->ptr', slots], ['+', off, 8]], 1]]],
                                ['call-void', "rt_rem_slot", ['+', vp, ['+', 24, [shl, sidx, 4]]], ['val->i64', ev_val]],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['==', ek, 0],
                            [
                                progn,
                                ['call-void', "rt_rem_slot", ['+', vp, ['+', 16, [shl, vlen, 4]]], sk],
                                ['call-void', "rt_rem_slot", ['+', vp, ['+', 24, [shl, vlen, 4]]], ['val->i64', ev_val]],
                                [store, i64, ['i64->ptr', ht], 16, ['+', vlen, 1]],
                                [store, i64, ['i64->ptr', slots], off, sk],
                                [store, i64, ['i64->ptr', slots], ['+', off, 8], ['+', vlen, 1]],
                                [store, i64, ['i64->ptr', ht], 8, ['+', cnt, 1]],
                                [ret]
                            ]
                        ],
                        ['set!', idx, ['and', ['+', idx, 1], mask]]
                    ]
                ]
            ]
        ]
    ]]].

%% Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map.
% local
xa_air_rt_w2s_jev_part_03() ->
    [
        [
            routine,
            "rt_w2s_jev_rawbox",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]], [obj, i64, ['-', w, tg]]],
                ['if', ['or', ['u<', obj, lo], ['u>=', obj, hi]], [ret, v]],
                [
                    'let*',
                    [[hdr, i64, [load, i64, ['i64->ptr', obj], 0]], [totb, i64, [shr, hdr, 8]]],
                    ['call-void', "rt_w2s_jev_charge", totb],
                    [
                        'let*',
                        [[dst, i64, [call, "rt_alloc", totb]], [src, i64, ['-', ['val->i64', v], tg]]],
                        [memcpy, ['i64->ptr', dst], ['i64->ptr', src], totb],
                        [
                            'let',
                            [[res, val, ['i64->val', ['or', dst, tg]]]],
                            ['call-void', "rt_w2s_jev_memo_put", v, res],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_tagbox1",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['call-void', "rt_w2s_jev_depth_inc"],
            [
                'let*',
                [
                    [w0, i64, ['val->i64', v]],
                    [obj0, i64, ['-', w0, 5]],
                    [in_jit, i64, ['if', ['and', ['u>=', obj0, lo], ['u<', obj0, hi]], 1, 0]]
                ],
                [
                    'if',
                    ['!=', in_jit, 0],
                    [
                        'let*',
                        [[hdr0, i64, [load, i64, ['i64->ptr', obj0], 0]], [totb, i64, [shr, hdr0, 8]]],
                        ['call-void', "rt_w2s_jev_charge", totb],
                        [
                            'let*',
                            [[dst, i64, [call, "rt_alloc", totb]], [dv, val, ['i64->val', ['or', dst, 5]]]],
                            [memcpy, ['i64->ptr', dst], ['i64->ptr', obj0], totb],
                            [store, val, ['i64->ptr', dst], 8, [nil]],
                            ['call-void', "rt_w2s_jev_memo_put", v, dv],
                            [
                                'let*',
                                [[f0, val, [load, val, ['i64->ptr', obj0], 8]], [f1, val, [call, "rt_w2s_jev_rec", f0, lo, hi]]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', dv], 5], 8], ['val->i64', f1]],
                                ['call-void', "rt_w2s_jev_depth_dec"],
                                [ret, dv]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [f0, val, [load, val, ['i64->ptr', obj0], 8]],
                        [f1, val, [call, "rt_w2s_jev_rec", f0, lo, hi]],
                        [obj, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [
                        'if',
                        ['==', ['val->i64', f1], ['val->i64', [load, val, ['i64->ptr', obj], 8]]],
                        [progn, ['call-void', "rt_w2s_jev_memo_put", v, v], ['call-void', "rt_w2s_jev_depth_dec"], [ret, v]]
                    ],
                    [
                        'let',
                        [[totb, i64, [shr, [load, i64, ['i64->ptr', obj], 0], 8]]],
                        ['call-void', "rt_w2s_jev_charge", totb],
                        [
                            'let*',
                            [[dst, i64, [call, "rt_alloc", totb]], [src, i64, ['-', ['val->i64', v], 5]]],
                            [memcpy, ['i64->ptr', dst], ['i64->ptr', src], totb],
                            ['call-void', "rt_rem_slot", ['+', dst, 8], ['val->i64', f1]],
                            [
                                'let',
                                [[res, val, ['i64->val', ['or', dst, 5]]]],
                                ['call-void', "rt_w2s_jev_memo_put", v, res],
                                ['call-void', "rt_w2s_jev_depth_dec"],
                                [ret, res]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_map",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['call-void', "rt_w2s_jev_depth_inc"],
            [
                'let*',
                [
                    [obj0, i64, ['-', ['val->i64', v], 5]],
                    [in_jit, i64, ['if', ['and', ['u>=', obj0, lo], ['u<', obj0, hi]], 1, 0]]
                ],
                [
                    'if',
                    ['!=', in_jit, 0],
                    [
                        progn,
                        ['call-void', "rt_w2s_jev_charge", 24],
                        [
                            'let*',
                            [
                                [dst, i64, [call, "rt_alloc", 24]],
                                [dp, ptr, ['i64->ptr', dst]],
                                [dv, val, ['i64->val', ['or', dst, 5]]]
                            ],
                            [store, i64, dp, 0, 6312],
                            [store, i64, dp, 8, [load, i64, ['i64->ptr', obj0], 8]],
                            [store, val, dp, 16, [nil]],
                            ['call-void', "rt_w2s_jev_memo_put", v, dv],
                            [
                                'let*',
                                [[r0, val, [load, val, ['i64->ptr', obj0], 16]], [r1, val, [call, "rt_w2s_jev_rec", r0, lo, hi]]],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', dv], 5], 16], ['val->i64', r1]],
                                ['call-void', "rt_w2s_jev_depth_dec"],
                                [ret, dv]
                            ]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [r0, val, [load, val, ['i64->ptr', obj0], 16]],
                        [r1, val, [call, "rt_w2s_jev_rec", r0, lo, hi]],
                        [obj, i64, ['-', ['val->i64', v], 5]]
                    ],
                    [
                        'if',
                        ['==', ['val->i64', r1], ['val->i64', [load, val, ['i64->ptr', obj], 16]]],
                        [progn, ['call-void', "rt_w2s_jev_memo_put", v, v], ['call-void', "rt_w2s_jev_depth_dec"], [ret, v]]
                    ],
                    ['call-void', "rt_w2s_jev_charge", 24],
                    [
                        'let*',
                        [
                            [dst, i64, [call, "rt_alloc", 24]],
                            [src, i64, ['-', ['val->i64', v], 5]],
                            [dp, ptr, ['i64->ptr', dst]]
                        ],
                        [store, i64, dp, 0, 6312],
                        [store, i64, dp, 8, [load, i64, ['i64->ptr', src], 8]],
                        ['call-void', "rt_rem_slot", ['+', dst, 16], ['val->i64', r1]],
                        [
                            'let',
                            [[res, val, ['i64->val', ['or', dst, 5]]]],
                            ['call-void', "rt_w2s_jev_memo_put", v, res],
                            ['call-void', "rt_w2s_jev_depth_dec"],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec.
% local
xa_air_rt_w2s_jev_part_04() ->
    [
        [
            routine,
            "rt_w2s_jev_hnode",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['call-void', "rt_w2s_jev_depth_inc"],
            [
                'let*',
                [
                    [obj0, i64, ['-', ['val->i64', v], 5]],
                    [hdr0, i64, [load, i64, ['i64->ptr', obj0], 0]],
                    [totb, i64, [shr, hdr0, 8]],
                    [nslots, i64, [shr, ['-', totb, 16], 3]],
                    [in_jit, i64, ['if', ['and', ['u>=', obj0, lo], ['u<', obj0, hi]], 1, 0]],
                    [dv, val, v],
                    [cloned, i64, 0],
                    [k, i64, 0]
                ],
                [
                    'if',
                    ['!=', in_jit, 0],
                    [
                        progn,
                        ['call-void', "rt_w2s_jev_charge", totb],
                        [
                            'let*',
                            [
                                [dst, i64, [call, "rt_alloc", totb]],
                                [obj, i64, ['-', ['val->i64', v], 5]],
                                [dp, ptr, ['i64->ptr', dst]],
                                [i, i64, 0]
                            ],
                            [store, i64, dp, 0, [load, i64, ['i64->ptr', obj], 0]],
                            [store, i64, dp, 8, [load, i64, ['i64->ptr', obj], 8]],
                            [while, ['<', i, nslots], [storex, val, dp, i, 8, 16, [nil]], ['set!', i, ['+', i, 1]]],
                            ['set!', dv, ['i64->val', ['or', dst, 5]]],
                            ['set!', cloned, 1],
                            ['call-void', "rt_w2s_jev_memo_put", v, dv]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', k, nslots],
                    [
                        'let*',
                        [
                            [src_i, i64, ['-', ['val->i64', v], 5]],
                            [ov, val, [loadx, val, ['i64->ptr', src_i], k, 8, 16]],
                            [nv, val, [call, "rt_w2s_jev_rec", ov, lo, hi]]
                        ],
                        [
                            'if',
                            ['==', cloned, 0],
                            [
                                'let',
                                [[ov2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], k, 8, 16]]],
                                [
                                    'if',
                                    ['!=', ['val->i64', nv], ['val->i64', ov2]],
                                    [
                                        progn,
                                        ['call-void', "rt_w2s_jev_charge", totb],
                                        [
                                            'let*',
                                            [
                                                [dst, i64, [call, "rt_alloc", totb]],
                                                [src2, i64, ['-', ['val->i64', v], 5]],
                                                [dp, ptr, ['i64->ptr', dst]],
                                                [j, i64, 0]
                                            ],
                                            [store, i64, dp, 0, [load, i64, ['i64->ptr', src2], 0]],
                                            [store, i64, dp, 8, [load, i64, ['i64->ptr', src2], 8]],
                                            [while, ['<', j, nslots], [storex, val, dp, j, 8, 16, [nil]], ['set!', j, ['+', j, 1]]],
                                            ['set!', dv, ['i64->val', ['or', dst, 5]]],
                                            ['set!', cloned, 1],
                                            ['set!', j, 0],
                                            [
                                                while,
                                                ['<', j, k],
                                                [
                                                    'let',
                                                    [[el_j, val, [loadx, val, ['i64->ptr', src2], j, 8, 16]], [dst_j, i64, ['-', ['val->i64', dv], 5]]],
                                                    ['call-void', "rt_rem_slot", ['+', dst_j, 16, ['*', j, 8]], ['val->i64', el_j]]
                                                ],
                                                ['set!', j, ['+', j, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', cloned, 0],
                            [
                                'let',
                                [[dst_i, i64, ['-', ['val->i64', dv], 5]]],
                                ['call-void', "rt_rem_slot", ['+', dst_i, 16, ['*', k, 8]], ['val->i64', nv]]
                            ]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                ['if', ['==', in_jit, 0], ['call-void', "rt_w2s_jev_memo_put", v, dv]],
                ['call-void', "rt_w2s_jev_depth_dec"],
                [ret, dv]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_vec",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['call-void', "rt_w2s_jev_depth_inc"],
            [
                'let*',
                [
                    [obj0, i64, ['-', ['val->i64', v], 5]],
                    [n, i64, [load, i64, ['i64->ptr', obj0], 8]],
                    [totb, i64, ['+', 16, ['*', n, 8]]],
                    [in_jit, i64, ['if', ['and', ['u>=', obj0, lo], ['u<', obj0, hi]], 1, 0]],
                    [dv, val, v],
                    [cloned, i64, 0],
                    [k, i64, 0]
                ],
                [
                    'if',
                    ['!=', in_jit, 0],
                    [
                        progn,
                        ['call-void', "rt_w2s_jev_charge", totb],
                        [
                            'let*',
                            [[dst, i64, [call, "rt_alloc", totb]], [dp, ptr, ['i64->ptr', dst]], [i, i64, 0]],
                            [store, i64, dp, 0, ['or', [shl, totb, 8], 104]],
                            [store, i64, dp, 8, n],
                            [while, ['<', i, n], [storex, val, dp, i, 8, 16, [nil]], ['set!', i, ['+', i, 1]]],
                            ['set!', dv, ['i64->val', ['or', dst, 5]]],
                            ['set!', cloned, 1],
                            ['call-void', "rt_w2s_jev_memo_put", v, dv]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', k, n],
                    [
                        'let*',
                        [
                            [src_i, i64, ['-', ['val->i64', v], 5]],
                            [ov, val, [loadx, val, ['i64->ptr', src_i], k, 8, 16]],
                            [nv, val, [call, "rt_w2s_jev_rec", ov, lo, hi]]
                        ],
                        [
                            'if',
                            ['==', cloned, 0],
                            [
                                'let',
                                [[ov2, val, [loadx, val, ['i64->ptr', ['-', ['val->i64', v], 5]], k, 8, 16]]],
                                [
                                    'if',
                                    ['!=', ['val->i64', nv], ['val->i64', ov2]],
                                    [
                                        progn,
                                        ['call-void', "rt_w2s_jev_charge", totb],
                                        [
                                            'let*',
                                            [
                                                [dst, i64, [call, "rt_alloc", totb]],
                                                [src2, i64, ['-', ['val->i64', v], 5]],
                                                [dp, ptr, ['i64->ptr', dst]],
                                                [j, i64, 0]
                                            ],
                                            [store, i64, dp, 0, ['or', [shl, totb, 8], 104]],
                                            [store, i64, dp, 8, n],
                                            [while, ['<', j, n], [storex, val, dp, j, 8, 16, [nil]], ['set!', j, ['+', j, 1]]],
                                            ['set!', dv, ['i64->val', ['or', dst, 5]]],
                                            ['set!', cloned, 1],
                                            ['set!', j, 0],
                                            [
                                                while,
                                                ['<', j, k],
                                                [
                                                    'let',
                                                    [[el_j, val, [loadx, val, ['i64->ptr', src2], j, 8, 16]], [dst_j, i64, ['-', ['val->i64', dv], 5]]],
                                                    ['call-void', "rt_rem_slot", ['+', dst_j, 16, ['*', j, 8]], ['val->i64', el_j]]
                                                ],
                                                ['set!', j, ['+', j, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', cloned, 0],
                            [
                                'let',
                                [[dst_i, i64, ['-', ['val->i64', dv], 5]]],
                                ['call-void', "rt_rem_slot", ['+', dst_i, 16, ['*', k, 8]], ['val->i64', nv]]
                            ]
                        ]
                    ],
                    ['set!', k, ['+', k, 1]]
                ],
                ['if', ['==', in_jit, 0], ['call-void', "rt_w2s_jev_memo_put", v, dv]],
                ['call-void', "rt_w2s_jev_depth_dec"],
                [ret, dv]
            ]
        ]
    ].

%% Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair.
% local
xa_air_rt_w2s_jev_part_05() ->
    [
        [
            routine,
            "rt_w2s_jev_pair_mark_clean",
            [[v, val], [clean_cnt, i64]],
            '->',
            [val],
            [
                'let',
                [[p, val, v], [i, i64, 0]],
                [
                    while,
                    ['<', i, clean_cnt],
                    ['call-void', "rt_w2s_jev_memo_put", p, p],
                    ['set!', p, [load, val, ['i64->ptr', ['-', ['val->i64', p], 1]], 16]],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            ['call-void', "rt_w2s_jev_depth_dec"],
            [ret, v]
        ],
        [
            routine,
            "rt_w2s_jev_pair_copy_prefix",
            [[v, val], [clean_cnt, i64]],
            '->',
            [val, val],
            [
                'let',
                [[head_res, val, [nil]], [prev, val, [nil]], [p, val, v], [i, i64, 0]],
                [
                    while,
                    ['<', i, clean_cnt],
                    ['call-void', "rt_w2s_jev_charge", 24],
                    [
                        'let*',
                        [
                            [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', p], 1]], 8]],
                            [nc, val, [call, "rt_b_cons", hd, [nil]]]
                        ],
                        ['call-void', "rt_w2s_jev_memo_put", p, nc],
                        ['set!', p, [load, val, ['i64->ptr', ['-', ['val->i64', p], 1]], 16]],
                        [
                            'if',
                            ['==', ['val->i64', prev], 7],
                            ['set!', head_res, nc],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', nc]]
                        ],
                        ['set!', prev, nc]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, head_res, prev]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_pair_finish_prefix",
            [[v, val], [clean_cnt, i64], [tail, val]],
            '->',
            [val],
            [
                'let',
                [[head_res, val, [nil]], [prev, val, [nil]]],
                [
                    'let-mv',
                    [[hp, val], [pv, val]],
                    [call, "rt_w2s_jev_pair_copy_prefix", v, clean_cnt],
                    ['set!', head_res, hp],
                    ['set!', prev, pv]
                ],
                [
                    'if',
                    ['==', ['val->i64', prev], 7],
                    ['set!', head_res, tail],
                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', tail]]
                ],
                ['call-void', "rt_w2s_jev_depth_dec"],
                [ret, head_res]
            ]
        ],
        [
            routine,
            "rt_w2s_jev_pair",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['call-void', "rt_w2s_jev_depth_inc"],
            [
                'let',
                [[cur, val, v], [clean_cnt, i64, 0], [dirty_has_eh, i64, 0], [first_eh, val, [nil]]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let',
                        [[obj, i64, ['-', ['val->i64', cur], 1]]],
                        ['if', ['and', ['u>=', obj, lo], ['u<', obj, hi]], [break]],
                        [
                            'let-mv',
                            [[cached, val], [hit, i64]],
                            [call, "rt_w2s_jev_memo_get", cur],
                            [
                                'if',
                                ['!=', hit, 0],
                                [
                                    'if',
                                    ['==', ['val->i64', cached], ['val->i64', cur]],
                                    [tailcall, "rt_w2s_jev_pair_mark_clean", v, clean_cnt],
                                    [tailcall, "rt_w2s_jev_pair_finish_prefix", v, clean_cnt, cached]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [hd, val, [load, val, ['i64->ptr', obj], 8]],
                                [eh, val, [call, "rt_w2s_jev_rec", hd, lo, hi]],
                                [hd2, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]
                            ],
                            [
                                'if',
                                ['!=', ['val->i64', eh], ['val->i64', hd2]],
                                [progn, ['set!', first_eh, eh], ['set!', dirty_has_eh, 1], [break]]
                            ],
                            ['set!', clean_cnt, ['+', clean_cnt, 1]],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', ['and', ['val->i64', cur], 7], 1],
                    [
                        'let',
                        [[acc, val, [call, "rt_w2s_jev_rec", cur, lo, hi]]],
                        [
                            'if',
                            ['==', ['val->i64', acc], ['val->i64', cur]],
                            [tailcall, "rt_w2s_jev_pair_mark_clean", v, clean_cnt],
                            [tailcall, "rt_w2s_jev_pair_finish_prefix", v, clean_cnt, acc]
                        ]
                    ]
                ],
                [
                    'let',
                    [[head_res, val, [nil]], [prev, val, [nil]]],
                    [
                        'let-mv',
                        [[hp, val], [pv, val]],
                        [call, "rt_w2s_jev_pair_copy_prefix", v, clean_cnt],
                        ['set!', head_res, hp],
                        ['set!', prev, pv]
                    ],
                    [
                        'if',
                        ['!=', dirty_has_eh, 0],
                        [
                            progn,
                            ['call-void', "rt_w2s_jev_charge", 24],
                            [
                                'let',
                                [[nc, val, [call, "rt_b_cons", first_eh, [nil]]]],
                                ['call-void', "rt_w2s_jev_memo_put", cur, nc],
                                [
                                    'if',
                                    ['==', ['val->i64', prev], 7],
                                    ['set!', head_res, nc],
                                    ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', nc]]
                                ],
                                ['set!', prev, nc],
                                ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                            ]
                        ]
                    ],
                    [
                        while,
                        ['==', ['and', ['val->i64', cur], 7], 1],
                        [
                            'let-mv',
                            [[cached, val], [hit, i64]],
                            [call, "rt_w2s_jev_memo_get", cur],
                            [
                                'if',
                                ['!=', hit, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', ['val->i64', prev], 7],
                                        ['set!', head_res, cached],
                                        ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', cached]]
                                    ],
                                    ['call-void', "rt_w2s_jev_depth_dec"],
                                    [ret, head_res]
                                ]
                            ]
                        ],
                        ['call-void', "rt_w2s_jev_charge", 24],
                        [
                            'let',
                            [[nc, val, [call, "rt_b_cons", [nil], [nil]]]],
                            ['call-void', "rt_w2s_jev_memo_put", cur, nc],
                            [
                                'if',
                                ['==', ['val->i64', prev], 7],
                                ['set!', head_res, nc],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', nc]]
                            ],
                            ['set!', prev, nc],
                            [
                                'let*',
                                [
                                    [hd, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    [eh, val, [call, "rt_w2s_jev_rec", hd, lo, hi]]
                                ],
                                ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', nc], 1], 8], ['val->i64', eh]],
                                ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[acc, val, [call, "rt_w2s_jev_rec", cur, lo, hi]]],
                        [
                            'if',
                            ['==', ['val->i64', prev], 7],
                            ['set!', head_res, acc],
                            ['call-void', "rt_rem_slot", ['+', ['-', ['val->i64', prev], 1], 16], ['val->i64', acc]]
                        ],
                        ['call-void', "rt_w2s_jev_depth_dec"],
                        [ret, head_res]
                    ]
                ]
            ]
        ]
    ].

%% Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain.
% local
xa_air_rt_w2s_jev_part_06() ->
    [
        [
            routine,
            "rt_w2s_jev_rec",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', w, 7]], [ret, v]],
                [
                    'let*',
                    [[tc, i64, ['tc-load', base]], [bud, i64, [load, i64, ['i64->ptr', ['+', tc, 472]], 0]]],
                    [
                        'if',
                        ['!=', bud, 0],
                        [
                            'let',
                            [[nb, i64, ['-', bud, 1]]],
                            [
                                'if',
                                ['<=', nb, 0],
                                [progn, ['call-void', "rt_w2s_jev_memo_end"], ['call-void', "rt_sandbox_mem_err"]]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 472]], 0, nb]
                        ]
                    ]
                ],
                [
                    'if',
                    ['==', tg, 4],
                    [
                        progn,
                        ['call-void', "rt_w2s_jev_memo_end"],
                        ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_clo_jit"]],
                        [ret, [nil]]
                    ]
                ],
                [
                    'let*',
                    [[obj, i64, ['-', w, tg]], [in_jit, i64, ['if', ['and', ['u>=', obj, lo], ['u<', obj, hi]], 1, 0]]],
                    [
                        'if',
                        ['==', tg, 3],
                        [
                            'let*',
                            [[sv, val, [load, val, ['i64->ptr', obj], 8]], [so, i64, ['-', ['val->i64', sv], 2]]],
                            [
                                'if',
                                ['or', ['!=', in_jit, 0], ['and', ['u>=', so, lo], ['u<', so, hi]]],
                                [
                                    progn,
                                    [
                                        'let-mv',
                                        [[cached, val], [hit, i64]],
                                        [call, "rt_w2s_jev_memo_get", v],
                                        ['if', ['!=', hit, 0], [ret, cached]]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                                            [chgb, i64, ['+', 32, ['and', ['+', slen, 24], -8]]]
                                        ],
                                        ['call-void', "rt_w2s_jev_charge", chgb],
                                        [
                                            'let',
                                            [[res, val, [call, "rt_b_string_to_symbol", sv]]],
                                            ['call-void', "rt_w2s_jev_memo_put", v, res],
                                            [ret, res]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, v]
                        ]
                    ],
                    [
                        'if',
                        ['==', tg, 6],
                        [
                            progn,
                            ['if', ['==', in_jit, 0], [ret, v]],
                            [
                                'let-mv',
                                [[cached, val], [hit, i64]],
                                [call, "rt_w2s_jev_memo_get", v],
                                ['if', ['!=', hit, 0], [ret, cached]]
                            ],
                            [tailcall, "rt_w2s_jev_rawbox", v, lo, hi]
                        ]
                    ],
                    [
                        'if',
                        ['==', tg, 2],
                        [
                            progn,
                            ['if', ['==', in_jit, 0], [ret, v]],
                            [
                                'let-mv',
                                [[cached, val], [hit, i64]],
                                [call, "rt_w2s_jev_memo_get", v],
                                ['if', ['!=', hit, 0], [ret, cached]]
                            ],
                            [
                                'let*',
                                [[slen, i64, [load, i64, ['i64->ptr', obj], 8]], [chgb, i64, ['and', ['+', slen, 24], -8]]],
                                ['call-void', "rt_w2s_jev_charge", chgb],
                                [
                                    'let',
                                    [[res, val, [call, "rt_w2s_str_from_buf", ['+', obj, 16], slen]]],
                                    ['call-void', "rt_w2s_jev_memo_put", v, res],
                                    [ret, res]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', tg, 1],
                        [
                            progn,
                            [
                                'let-mv',
                                [[cached, val], [hit, i64]],
                                [call, "rt_w2s_jev_memo_get", v],
                                ['if', ['!=', hit, 0], [ret, cached]]
                            ],
                            [tailcall, "rt_w2s_jev_pair", v, lo, hi]
                        ]
                    ],
                    [
                        'if',
                        ['==', tg, 5],
                        [
                            'let',
                            [[sub, i64, ['and', [load, i64, ['i64->ptr', obj], 0], 248]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', sub, 56],
                                    ['==', sub, 72],
                                    ['==', sub, 88],
                                    ['==', sub, 136],
                                    ['==', sub, 184],
                                    ['==', sub, 208],
                                    ['==', sub, 216],
                                    ['==', sub, 248]
                                ],
                                [
                                    progn,
                                    ['if', ['==', in_jit, 0], [ret, v]],
                                    [
                                        'let-mv',
                                        [[cached, val], [hit, i64]],
                                        [call, "rt_w2s_jev_memo_get", v],
                                        ['if', ['!=', hit, 0], [ret, cached]]
                                    ],
                                    [tailcall, "rt_w2s_jev_rawbox", v, lo, hi]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', sub, 104],
                                    ['==', sub, 232],
                                    ['==', sub, 168],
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
                                        'let-mv',
                                        [[cached, val], [hit, i64]],
                                        [call, "rt_w2s_jev_memo_get", v],
                                        ['if', ['!=', hit, 0], [ret, cached]]
                                    ],
                                    ['if', ['==', sub, 104], [tailcall, "rt_w2s_jev_vec", v, lo, hi]],
                                    ['if', ['==', sub, 232], [tailcall, "rt_w2s_jev_hnode", v, lo, hi]],
                                    ['if', ['==', sub, 168], [tailcall, "rt_w2s_jev_map", v, lo, hi]],
                                    [tailcall, "rt_w2s_jev_tagbox1", v, lo, hi]
                                ]
                            ]
                        ]
                    ],
                    [ret, v]
                ]
            ]
        ],
        [
            routine,
            "rt_jit_evacuate_val",
            [[v, val], [lo, i64], [hi, i64]],
            '->',
            [val],
            ['if', ['!=', [call, "rt_ext_bytes_prescan_no_host_chk", ['val->i64', v]], 0], [ret, [nil]]],
            [
                'let*',
                [[w, i64, ['val->i64', v]], [tg, i64, ['and', w, 7]]],
                ['if', ['or', ['==', tg, 0], ['==', w, 7]], [ret, v]],
                [
                    'let',
                    [[res, val, [call, "rt_w2s_jev_rec", v, lo, hi]]],
                    ['call-void', "rt_w2s_jev_memo_end"],
                    [ret, res]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_cleanup_jit_chain",
            [[stop_node, i64], [kept_in, val]],
            '->',
            [val],
            [
                'let',
                [[tc, i64, ['tc-load', base]], [kept, val, kept_in]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                        ['if', ['or', ['==', node, 0], ['==', node, stop_node]], [break]],
                        [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 472]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, 0],
                        ['set!', kept, [call, "rt_jit_evacuate_val", kept, node, ['+', node, 33554432]]],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]],
                            [store, i64, ['i64->ptr', ['+', tc, 400]], 0, nxt],
                            ['sys-void', munmap, node, 33554432]
                        ]
                    ]
                ],
                [ret, kept]
            ]
        ]
    ].

%% Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
%% map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
xa_air_rt_w2s_jev_routines() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_jev_part_01(),
            xa_air_rt_w2s_jev_part_02(),
            xa_air_rt_w2s_jev_part_03(),
            xa_air_rt_w2s_jev_part_04(),
            xa_air_rt_w2s_jev_part_05(),
            xa_air_rt_w2s_jev_part_06()
        ]
    ).

%% Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps.
% local
xa_air_rt_w2s_sb_part_01() ->
    [
        [
            routine,
            "rt_sb_parse_cap_tok",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', buf]]],
                [
                    'if',
                    ['==', n, 2],
                    [
                        'let',
                        [[c0, i64, [zext, i64, [load, i8, p, 0]]], [c1, i64, [zext, i64, [load, i8, p, 1]]]],
                        ['if', ['and', ['==', c0, 105], ['==', c1, 111]], [ret, 1]],
                        ['if', ['and', ['==', c0, 102], ['==', c1, 115]], [ret, 6]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', n, 3],
                    [
                        'let',
                        [
                            [c0, i64, [zext, i64, [load, i8, p, 0]]],
                            [c1, i64, [zext, i64, [load, i8, p, 1]]],
                            [c2, i64, [zext, i64, [load, i8, p, 2]]]
                        ],
                        ['if', ['and', ['==', c0, 110], ['==', c1, 101], ['==', c2, 116]], [ret, 8]],
                        ['if', ['and', ['==', c0, 106], ['==', c1, 105], ['==', c2, 116]], [ret, 0]],
                        ['if', ['and', ['==', c0, 102], ['==', c1, 102], ['==', c2, 105]], [ret, 0]],
                        ['if', ['and', ['==', c0, 116], ['==', c1, 114], ['==', c2, 121]], [ret, 128]],
                        ['if', ['and', ['==', c0, 100], ['==', c1, 121], ['==', c2, 110]], [ret, 256]],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', n, 4],
                    [
                        'if',
                        [
                            'and',
                            ['==', [zext, i64, [load, i8, p, 0]], 101],
                            ['==', [zext, i64, [load, i8, p, 1]], 120],
                            ['==', [zext, i64, [load, i8, p, 2]], 101],
                            ['==', [zext, i64, [load, i8, p, 3]], 99]
                        ],
                        [ret, 16],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', n, 5],
                    [
                        progn,
                        [
                            'if',
                            [
                                'and',
                                ['==', [zext, i64, [load, i8, p, 0]], 102],
                                ['==', [zext, i64, [load, i8, p, 1]], 115],
                                ['==', [zext, i64, [load, i8, p, 2]], 45],
                                ['==', [zext, i64, [load, i8, p, 3]], 114]
                            ],
                            [
                                'let',
                                [[c4, i64, [zext, i64, [load, i8, p, 4]]]],
                                ['if', ['==', c4, 111], [ret, 2]],
                                ['if', ['==', c4, 119], [ret, 6]]
                            ]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['==', n, 6],
                    [
                        'if',
                        [
                            'and',
                            ['==', [zext, i64, [load, i8, p, 0]], 97],
                            ['==', [zext, i64, [load, i8, p, 1]], 99],
                            ['==', [zext, i64, [load, i8, p, 2]], 116],
                            ['==', [zext, i64, [load, i8, p, 3]], 111],
                            ['==', [zext, i64, [load, i8, p, 4]], 114],
                            ['==', [zext, i64, [load, i8, p, 5]], 115]
                        ],
                        [ret, 32]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_sb_is_all_str",
            [[s, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', s], 2]],
                    [sp, ptr, ['i64->ptr', obj]],
                    [slen, i64, [load, i64, sp, 8]]
                ],
                ['if', ['and', ['==', slen, 1], ['==', [zext, i64, [load, i8, sp, 16]], 42]], [ret, 191]],
                [
                    'if',
                    [
                        'and',
                        ['==', slen, 3],
                        ['==', [zext, i64, [load, i8, sp, 16]], 97],
                        ['==', [zext, i64, [load, i8, sp, 17]], 108],
                        ['==', [zext, i64, [load, i8, sp, 18]], 108]
                    ],
                    [ret, 191]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w2s_sb_parse_str_csv",
            [[s, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [obj, i64, ['-', ['val->i64', s], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                    [base_p, i64, ['+', obj, 16]],
                    [i, i64, 0],
                    [mask, i64, 0]
                ],
                [
                    while,
                    ['<', i, slen],
                    [
                        'let',
                        [[start, i64, i]],
                        [
                            while,
                            ['and', ['<', i, slen], ['!=', [zext, i64, [load, i8, ['i64->ptr', base_p], i]], 44]],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['set!', mask, ['or', mask, [call, "rt_sb_parse_cap_tok", ['+', base_p, start], ['-', i, start]]]],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, mask]
            ]
        ],
        [
            routine,
            "rt_sb_parse_caps",
            [[caps, val]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[w, i64, ['val->i64', caps]], [tg, i64, ['and', w, 7]]],
                ['if', ['==', w, 7], [ret, 0]],
                [
                    'if',
                    ['or', ['==', tg, 2], ['==', tg, 3]],
                    [
                        'let*',
                        [
                            [sv, val, ['if', ['==', tg, 2], caps, [load, val, ['i64->ptr', ['-', w, 3]], 8]]],
                            [allm, i64, [call, "rt_w2s_sb_is_all_str", sv]]
                        ],
                        ['if', ['!=', allm, 0], [ret, allm]],
                        [tailcall, "rt_w2s_sb_parse_str_csv", sv]
                    ]
                ],
                ['if', ['!=', tg, 1], [ret, 0]],
                [
                    'let',
                    [
                        [hd, val, [load, val, ['i64->ptr', ['-', w, 1]], 8]],
                        [tl, val, [load, val, ['i64->ptr', ['-', w, 1]], 16]]
                    ],
                    [
                        'if',
                        ['==', ['val->i64', tl], 7],
                        [
                            'let*',
                            [[hw, i64, ['val->i64', hd]], [htg, i64, ['and', hw, 7]]],
                            [
                                'if',
                                ['or', ['==', htg, 2], ['==', htg, 3]],
                                [
                                    'let*',
                                    [
                                        [sv, val, ['if', ['==', htg, 2], hd, [load, val, ['i64->ptr', ['-', hw, 3]], 8]]],
                                        [allm, i64, [call, "rt_w2s_sb_is_all_str", sv]]
                                    ],
                                    ['if', ['!=', allm, 0], [ret, allm]],
                                    [
                                        ret,
                                        [
                                            call,
                                            "rt_sb_parse_cap_tok",
                                            ['+', ['-', ['val->i64', sv], 2], 16],
                                            [load, i64, ['i64->ptr', ['-', ['val->i64', sv], 2]], 8]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ],
                    [
                        'let',
                        [[cur, val, caps], [mask, i64, 0]],
                        [
                            while,
                            ['==', ['and', ['val->i64', cur], 7], 1],
                            [
                                'let*',
                                [
                                    [el, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]],
                                    [ew, i64, ['val->i64', el]],
                                    [etg, i64, ['and', ew, 7]]
                                ],
                                [
                                    'if',
                                    ['or', ['==', etg, 2], ['==', etg, 3]],
                                    [
                                        'let',
                                        [[sv, val, ['if', ['==', etg, 2], el, [load, val, ['i64->ptr', ['-', ew, 3]], 8]]]],
                                        [
                                            'set!',
                                            mask,
                                            [
                                                'or',
                                                mask,
                                                [
                                                    call,
                                                    "rt_sb_parse_cap_tok",
                                                    ['+', ['-', ['val->i64', sv], 2], 16],
                                                    [load, i64, ['i64->ptr', ['-', ['val->i64', sv], 2]], 8]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ],
                        [ret, mask]
                    ]
                ]
            ]
        ]
    ].

%% Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler.
% local
xa_air_rt_w2s_unbacked_jit_routines() ->
    [
        [
            routine,
            "rt_aot_jit_call",
            [[forms, val], [fn_name, val], [args, val]],
            '->',
            [val],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_sb_jitcall"]], [ret, [nil]]]
            ],
            [
                'if',
                ['!=', ['and', ['val->i64', fn_name], 7], 2],
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            ],
            ['call-void', "rt_w2s_check_no_nul", fn_name],
            ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_nojit"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_aot_jit_cli_exec",
            [[forms, val], [fn_name, i64], [args, val]],
            '->',
            [val],
            ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_nojit"]],
            [ret, [nil]]
        ],
        [routine, "rt_aot_jit_unwind", [[msg, val]], '->', [val], [attrs, noguard], [ret, msg]],
        [
            routine,
            "rt_sb_unlock_locks_nopar",
            [[msg, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [locks, i64, [load, i64, ['i64->ptr', ['+', tc, 432]], 0]]],
                [
                    'if',
                    ['!=', locks, 0],
                    [
                        progn,
                        [
                            'if',
                            ['!=', ['and', locks, 1], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_perm_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 2], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_sym_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 4], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l0_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 8], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_l1_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 16], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_ux_fd_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 32], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_pool_fut_lock"]], 0, 0]
                        ],
                        [
                            'if',
                            ['!=', ['and', locks, 64], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_peer_lock"]], 0, 0]
                        ]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', tc, 432]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 440]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 456]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 464]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 472]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 496]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 504]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 63400]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, 0],
                [
                    'let',
                    [
                        [jht, i64, [load, i64, ['i64->ptr', ['+', tc, 69728]], 0]],
                        [jhsz, i64, [load, i64, ['i64->ptr', ['+', tc, 69736]], 0]]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 69728]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 69736]], 0, 0],
                    [store, val, ['i64->ptr', ['+', tc, 69744]], 0, [nil]],
                    ['if', ['!=', jht, 0], ['sys-void', munmap, jht, jhsz]]
                ],
                ['tc-store', 'is-major', 0],
                ['tc-store', 'mv-count', 0],
                [
                    'let',
                    [[mv, ptr, ['i64->ptr', ['+', tc, 232]]]],
                    [store, val, mv, 0, [nil]],
                    [store, val, mv, 8, [nil]],
                    [store, val, mv, 16, [nil]],
                    [store, val, mv, 24, [nil]]
                ],
                [
                    'let',
                    [
                        [maddr, i64, [load, i64, ['i64->ptr', ['+', tc, 88]], 0]],
                        [msz, i64, [load, i64, ['i64->ptr', ['+', tc, 312]], 0]]
                    ],
                    [
                        'if',
                        ['!=', maddr, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                            ['sys-void', munmap, maddr, msz]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [ebuf, i64, [load, i64, ['i64->ptr', ['+', tc, 65504]], 0]],
                        [esz, i64, [load, i64, ['i64->ptr', ['+', tc, 65512]], 0]]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, 0],
                    ['if', ['!=', ebuf, 0], ['sys-void', munmap, ebuf, esz]]
                ],
                [
                    'let',
                    [[fdp1, i64, [load, i64, ['i64->ptr', ['+', tc, 65520]], 0]]],
                    [
                        'if',
                        ['!=', fdp1, 0],
                        [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, ['-', fdp1, 1]]]
                    ]
                ]
            ]
        ]
    ].

%% Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call.
% local
xa_air_rt_w2s_sb_part_02() ->
    [[routine, "rt_b_xa_jit_call", [[forms, val], [fn_name, val], [args, val]], '->', [val], [
        'if',
        ['==', ['tc-load', sandbox], 2],
        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_sb_jitcall"]], [ret, [nil]]]
    ], [
        'if',
        ['!=', ['and', ['val->i64', fn_name], 7], 2],
        [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
    ], ['call-void', "rt_w2s_check_no_nul", fn_name], ['let', [
        [
            comp_clo,
            val,
            [
                call,
                "rt_w2s_host_export_cached",
                8,
                ['+', ['-', ['val->i64', [data, "rt_d_w2s_jit_comp"]], 2], 16]
            ]
        ]
    ], [
        'if',
        ['==', ['val->i64', comp_clo], 0],
        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_nojit"]], [ret, [nil]]]
    ], [
        'let*',
        [
            [tc, i64, ['tc-load', base]],
            [sb0, i64, ['tc-load', sandbox]],
            [saved_jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
            [saved_jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
            [saved_exp, i64, [load, i64, ['i64->ptr', ['+', tc, 296]], 0]],
            [saved_ini, i64, [load, i64, ['i64->ptr', ['+', tc, 304]], 0]],
            [saved_480, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
            [saved_488, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]],
            [saved_chain, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]],
            [jit_buf, i64, [call, "rt_w2s_jit_acquire"]]
        ],
        [
            'if',
            ['<=', jit_buf, 0],
            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]], [ret, [nil]]]
        ],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554352]], 0, ['if', ['==', sb0, 3], 1, 0]],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554360]], 0, saved_jrs],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554368]], 0, saved_jre],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554376]], 0, saved_exp],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554384]], 0, saved_ini],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554392]], 0, saved_480],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554400]], 0, saved_488],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554408]], 0, 0],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554416]], 0, 0],
        [store, i64, ['i64->ptr', ['+', jit_buf, 33554424]], 0, saved_chain],
        [store, i64, ['i64->ptr', ['+', tc, 400]], 0, jit_buf],
        [
            'let*',
            [
                [symalist, val, [call, "rt_build_jit_symalist"]],
                [
                    cargs,
                    val,
                    [
                        call,
                        "rt_b_cons",
                        forms,
                        [call, "rt_b_cons", symalist, [call, "rt_b_cons", ['i64->val', [shl, jit_buf, 3]], [nil]]]
                    ]
                ],
                [pkg, val, [call, "rt_apply_list", comp_clo, cargs]]
            ],
            [
                'let-mv',
                [[init_fn, i64], [jit_exp, i64], [r_start, i64], [r_end, i64]],
                [call, "rt_w2s_install_jit", jit_buf, pkg],
                [
                    'if',
                    ['==', init_fn, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                        ['call-void', "rt_w2s_jit_release", jit_buf],
                        ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]],
                        [ret, [nil]]
                    ]
                ],
                [
                    'let',
                    [
                        [saved_ct, i64, ['tc-load', 'catch-top']],
                        [saved_224, i64, [load, i64, ['i64->ptr', ['+', tc, 224]], 0]]
                    ],
                    [
                        'if',
                        ['!=', saved_ct, 0],
                        [
                            'let',
                            [[rec, i64, ['+', saved_ct, 32]]],
                            [
                                'if',
                                ['==', rec, ['+', tc, 63392]],
                                ['set!', rec, ['+', tc, 66624]],
                                [
                                    'if',
                                    ['u>=', rec, ['+', tc, 69632]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                                        ['call-void', "rt_w2s_jit_release", jit_buf],
                                        ['call-void', "rt_err_catch_depth"],
                                        [ret, [nil]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[rp, ptr, ['i64->ptr', rec]]],
                                [store, i64, rp, 0, saved_ct],
                                [store, i64, rp, 8, ['fp-get']],
                                [store, i64, rp, 16, ['ptr->i64', [alloca, 8]]],
                                [store, i64, rp, 24, ['sym-addr', "rt_bad_ret"]],
                                ['tc-store', 'catch-top', rec]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', saved_480, 0],
                        [
                            progn,
                            [store, i64, ['i64->ptr', ['+', tc, 480]], 0, saved_jrs],
                            [store, i64, ['i64->ptr', ['+', tc, 488]], 0, saved_jre]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 280]], 0, r_start],
                    [store, i64, ['i64->ptr', ['+', tc, 288]], 0, r_end],
                    [store, i64, ['i64->ptr', ['+', tc, 296]], 0, jit_exp],
                    [store, i64, ['i64->ptr', ['+', tc, 304]], 0, init_fn],
                    [
                        'let',
                        [['_init_ign', val, ['call-rt', "rt_jit_invoke_tramp", init_fn, 0, 0, 0, 0, 0, 0]]],
                        [
                            'let',
                            [[fn_clo, val, [call, "rt_find_export", jit_exp, ['+', ['-', ['val->i64', fn_name], 2], 16]]]],
                            [
                                'if',
                                ['==', ['val->i64', fn_clo], 0],
                                [
                                    progn,
                                    ['tc-store', 'catch-top', saved_ct],
                                    [store, i64, ['i64->ptr', ['+', tc, 224]], 0, saved_224],
                                    ['tc-store', 'mv-count', 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 280]], 0, saved_jrs],
                                    [store, i64, ['i64->ptr', ['+', tc, 288]], 0, saved_jre],
                                    [store, i64, ['i64->ptr', ['+', tc, 296]], 0, saved_exp],
                                    [store, i64, ['i64->ptr', ['+', tc, 304]], 0, saved_ini],
                                    [store, i64, ['i64->ptr', ['+', tc, 480]], 0, saved_480],
                                    [store, i64, ['i64->ptr', ['+', tc, 488]], 0, saved_488],
                                    [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                                    ['call-void', "rt_w2s_jit_release", jit_buf],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_notfound"]],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let',
                                [[raw_res, val, [call, "rt_apply_list", fn_clo, args]]],
                                ['tc-store', 'catch-top', saved_ct],
                                [store, i64, ['i64->ptr', ['+', tc, 224]], 0, saved_224],
                                ['tc-store', 'mv-count', 0],
                                [
                                    'let*',
                                    [
                                        [ev_res, val, [call, "rt_jit_evacuate_val", raw_res, jit_buf, ['+', jit_buf, 33554432]]],
                                        [stash0, val, ['tc-load', 'root-stash']]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['val->i64', stash0], 7],
                                        ['tc-store', 'root-stash', [call, "rt_jit_evacuate_val", stash0, jit_buf, ['+', jit_buf, 33554432]]]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', tc, 280]], 0, saved_jrs],
                                    [store, i64, ['i64->ptr', ['+', tc, 288]], 0, saved_jre],
                                    [store, i64, ['i64->ptr', ['+', tc, 296]], 0, saved_exp],
                                    [store, i64, ['i64->ptr', ['+', tc, 304]], 0, saved_ini],
                                    [store, i64, ['i64->ptr', ['+', tc, 480]], 0, saved_480],
                                    [store, i64, ['i64->ptr', ['+', tc, 488]], 0, saved_488],
                                    [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                                    ['call-void', "rt_w2s_jit_release", jit_buf],
                                    [ret, ev_res]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]].

%% Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec.
% local
xa_air_rt_w2s_sb_part_03() ->
    [
        [
            routine,
            "rt_w2s_jit_cli_cleanup",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [node, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]],
                [
                    'if',
                    ['and', ['!=', node, 0], ['==', [load, i64, ['i64->ptr', ['+', node, 33554352]], 0], 2]],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 280]], 0, [load, i64, ['i64->ptr', ['+', node, 33554360]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 288]], 0, [load, i64, ['i64->ptr', ['+', node, 33554368]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 296]], 0, [load, i64, ['i64->ptr', ['+', node, 33554376]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 304]], 0, [load, i64, ['i64->ptr', ['+', node, 33554384]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 480]], 0, [load, i64, ['i64->ptr', ['+', node, 33554392]], 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 488]], 0, [load, i64, ['i64->ptr', ['+', node, 33554400]], 0]],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', ['+', node, 33554424]], 0]]],
                            [store, i64, ['i64->ptr', ['+', tc, 400]], 0, nxt],
                            [
                                'if',
                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0], 0],
                                ['sys-void', munmap, node, 33554432]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w2s_jit_cli_exec",
            [[forms, val], [call_name_cstr, i64], [call_args, val]],
            '->',
            [val],
            [
                'let',
                [
                    [
                        comp_clo,
                        val,
                        [
                            call,
                            "rt_w2s_host_export_cached",
                            8,
                            ['+', ['-', ['val->i64', [data, "rt_d_w2s_jit_comp"]], 2], 16]
                        ]
                    ],
                    [dem_clo, val, ['i64->val', 0]]
                ],
                [
                    'if',
                    ['==', ['val->i64', comp_clo], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_nojit"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['!=', call_name_cstr, 0],
                    [
                        'set!',
                        dem_clo,
                        [
                            call,
                            "rt_find_export",
                            ['sym-addr', "xa_exports_table"],
                            ['+', ['-', ['val->i64', [data, "rt_d_w2s_jit_dem"]], 2], 16]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [tc, i64, ['tc-load', base]],
                        [saved_jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                        [saved_jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
                        [saved_exp, i64, [load, i64, ['i64->ptr', ['+', tc, 296]], 0]],
                        [saved_ini, i64, [load, i64, ['i64->ptr', ['+', tc, 304]], 0]],
                        [saved_480, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
                        [saved_488, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]],
                        [saved_chain, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]],
                        [jit_buf, i64, [call, "rt_w2s_jit_mmap"]]
                    ],
                    [
                        'if',
                        ['<=', jit_buf, 0],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]], [ret, [nil]]]
                    ],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554352]], 0, 2],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554360]], 0, saved_jrs],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554368]], 0, saved_jre],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554376]], 0, saved_exp],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554384]], 0, saved_ini],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554392]], 0, saved_480],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554400]], 0, saved_488],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554408]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554416]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', jit_buf, 33554424]], 0, saved_chain],
                    [store, i64, ['i64->ptr', ['+', tc, 400]], 0, jit_buf],
                    [
                        'let*',
                        [[symalist, val, [call, "rt_build_jit_symalist"]], [pkg, val, [nil]]],
                        [
                            'if',
                            ['!=', ['val->i64', dem_clo], 0],
                            [
                                'set!',
                                pkg,
                                [
                                    call,
                                    "rt_apply_list",
                                    dem_clo,
                                    [
                                        call,
                                        "rt_b_cons",
                                        forms,
                                        [
                                            call,
                                            "rt_b_cons",
                                            symalist,
                                            [
                                                call,
                                                "rt_b_cons",
                                                ['i64->val', [shl, jit_buf, 3]],
                                                [call, "rt_b_cons", [call, "rt_w1s_str_from_cstr", call_name_cstr], [nil]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'set!',
                                pkg,
                                [
                                    call,
                                    "rt_apply_list",
                                    comp_clo,
                                    [
                                        call,
                                        "rt_b_cons",
                                        forms,
                                        [call, "rt_b_cons", symalist, [call, "rt_b_cons", ['i64->val', [shl, jit_buf, 3]], [nil]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let-mv',
                            [[init_fn, i64], [jit_exp, i64], [r_start, i64], [r_end, i64]],
                            [call, "rt_w2s_install_jit", jit_buf, pkg],
                            [
                                'if',
                                ['==', init_fn, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                                    ['sys-void', munmap, jit_buf, 33554432],
                                    ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'if',
                                ['==', saved_480, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 480]], 0, saved_jrs],
                                    [store, i64, ['i64->ptr', ['+', tc, 488]], 0, saved_jre]
                                ]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 280]], 0, r_start],
                            [store, i64, ['i64->ptr', ['+', tc, 288]], 0, r_end],
                            [store, i64, ['i64->ptr', ['+', tc, 296]], 0, jit_exp],
                            [store, i64, ['i64->ptr', ['+', tc, 304]], 0, init_fn],
                            [
                                'let',
                                [['_init_ign', val, ['call-rt', "rt_jit_invoke_tramp", init_fn, 0, 0, 0, 0, 0, 0]]],
                                ['call-void', "rt_w2s_cli_freeze", 1],
                                ['if', ['==', call_name_cstr, 0], [progn, ['call-void', "rt_w2s_jit_cli_cleanup"], [ret, [nil]]]],
                                [
                                    'let',
                                    [[fn_clo, val, [call, "rt_find_export", jit_exp, call_name_cstr]]],
                                    [
                                        'if',
                                        ['==', ['val->i64', fn_clo], 0],
                                        [
                                            progn,
                                            ['call-void', "rt_w2s_jit_cli_cleanup"],
                                            ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_notfound"]],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    ['let', [[raw_res, val, [call, "rt_apply_list", fn_clo, call_args]]], [ret, raw_res]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner.
% local
xa_air_rt_w2s_sb_part_04() ->
    [[
        routine,
        "rt_w2s_capture_sb_stats",
        [[stats_ptr, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [sp, ptr, ['i64->ptr', stats_ptr]],
                [now, i64, [call, "rt_w2s_now_ns"]],
                [t0, i64, [load, i64, sp, 0]],
                [ns_el, i64, ['-', now, t0]]
            ],
            ['if', ['<', ns_el, 0], ['set!', ns_el, 0]],
            [store, i64, sp, 40, ns_el],
            [
                'if',
                ['==', [load, i64, sp, 8], 0],
                [progn, [store, i64, sp, 24, 0], [store, i64, sp, 32, 0], [store, i64, sp, 16, 1], [ret]]
            ],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [max_s, i64, [load, i64, sp, 56]],
                    [rem_s, i64, [load, i64, ['i64->ptr', ['+', tc, 328]], 0]],
                    [st_used, i64, ['-', max_s, rem_s]]
                ],
                ['if', ['<', st_used, 0], ['set!', st_used, 0]],
                ['if', ['>', st_used, max_s], ['set!', st_used, max_s]],
                [store, i64, sp, 24, st_used],
                [
                    'let',
                    [[mem_b, i64, [load, i64, sp, 64]], [oom_f, i64, [load, i64, ['i64->ptr', ['+', tc, 424]], 0]]],
                    [
                        'if',
                        ['!=', oom_f, 0],
                        [store, i64, sp, 32, mem_b],
                        [
                            'let*',
                            [
                                [hwm, i64, [load, i64, ['i64->ptr', ['+', tc, 416]], 0]],
                                [sbhp, i64, [load, i64, ['i64->ptr', ['+', tc, 408]], 0]],
                                [rem_m, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]],
                                [cur_used, i64, ['if', ['u>', hwm, sbhp], ['-', hwm, sbhp], 0]],
                                [m_used, i64, ['-', mem_b, ['-', rem_m, cur_used]]]
                            ],
                            ['if', ['<', m_used, 0], ['set!', m_used, 0]],
                            ['if', ['>', m_used, mem_b], ['set!', m_used, mem_b]],
                            [store, i64, sp, 32, m_used]
                        ]
                    ]
                ],
                [store, i64, sp, 16, 1]
            ]
        ]
    ], [
        routine,
        "rt_w2s_sb_runner",
        [[req, val], [stats_ptr, i64]],
        '->',
        [val],
        [
            'let*',
            [
                [rp, ptr, ['i64->ptr', ['-', ['val->i64', req], 5]]],
                [forms, val, [load, val, rp, 16]],
                [fn_name, val, [load, val, rp, 24]],
                [fn_args, val, [load, val, rp, 32]],
                [caps, val, [load, val, rp, 40]],
                [sp, ptr, ['i64->ptr', stats_ptr]],
                [want_stats, i64, [load, i64, sp, 48]],
                [max_steps, i64, [load, i64, sp, 56]],
                [mem_bytes, i64, [load, i64, sp, 64]],
                [caps_mask, i64, [load, i64, sp, 72]],
                [tc, i64, ['tc-load', base]],
                [saved_chain, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]]
            ],
            ['if', ['!=', want_stats, 0], [store, i64, ['i64->ptr', stats_ptr], 0, [call, "rt_w2s_now_ns"]]],
            [
                'let',
                [[jit_buf, i64, [call, "rt_w2s_jit_mmap"]]],
                [
                    'if',
                    ['<=', jit_buf, 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]], [ret, [nil]]]
                ],
                [
                    store,
                    i64,
                    ['i64->ptr', ['+', jit_buf, 33554376]],
                    0,
                    [load, i64, ['i64->ptr', ['+', tc, 296]], 0]
                ],
                [store, i64, ['i64->ptr', ['+', jit_buf, 33554408]], 0, 0],
                [store, i64, ['i64->ptr', ['+', jit_buf, 33554416]], 0, 0],
                [store, i64, ['i64->ptr', ['+', jit_buf, 33554424]], 0, saved_chain],
                [store, i64, ['i64->ptr', ['+', tc, 400]], 0, jit_buf],
                [
                    'let*',
                    [
                        [symalist, val, [call, "rt_build_jit_symalist"]],
                        [
                            cargs,
                            val,
                            [
                                call,
                                "rt_b_cons",
                                forms,
                                [
                                    call,
                                    "rt_b_cons",
                                    symalist,
                                    [call, "rt_b_cons", ['i64->val', [shl, jit_buf, 3]], [call, "rt_b_cons", caps, [nil]]]
                                ]
                            ]
                        ],
                        [
                            comp_clo,
                            val,
                            [
                                call,
                                "rt_w2s_host_export_cached",
                                16,
                                ['+', ['-', ['val->i64', [data, "rt_d_w2s_jit_sb"]], 2], 16]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['val->i64', comp_clo], 0],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_nojit"]], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[pkg, val, [call, "rt_apply_list", comp_clo, cargs]]],
                        [
                            'let-mv',
                            [[init_fn, i64], [jit_exp, i64], [r_start, i64], [r_end, i64]],
                            [call, "rt_w2s_install_jit", jit_buf, pkg],
                            [
                                'if',
                                ['==', init_fn, 0],
                                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', ['+', tc, 480]], 0], 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 480]], 0, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                                    [store, i64, ['i64->ptr', ['+', tc, 488]], 0, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]]
                                ]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 280]], 0, r_start],
                            [store, i64, ['i64->ptr', ['+', tc, 288]], 0, r_end],
                            [store, i64, ['i64->ptr', ['+', tc, 296]], 0, jit_exp],
                            [store, i64, ['i64->ptr', ['+', tc, 304]], 0, init_fn],
                            [
                                'let',
                                [[cur_hp, i64, ['hp-get']], [cur_hl, i64, [call, "rt_w1s_nursery_unsoft"]]],
                                [store, i64, ['i64->ptr', ['+', tc, 328]], 0, max_steps],
                                [store, i64, ['i64->ptr', ['+', tc, 336]], 0, mem_bytes],
                                [store, i64, ['i64->ptr', ['+', tc, 368]], 0, cur_hl],
                                [store, i64, ['i64->ptr', ['+', tc, 408]], 0, cur_hp],
                                [store, i64, ['i64->ptr', ['+', tc, 416]], 0, cur_hp],
                                [store, i64, ['i64->ptr', ['+', tc, 424]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', tc, 496]], 0, caps_mask],
                                ['if', ['u<', mem_bytes, ['-', cur_hl, cur_hp]], ['hl-set', ['+', cur_hp, mem_bytes]]]
                            ],
                            [store, i64, ['i64->ptr', stats_ptr], 8, 1],
                            ['if', ['!=', want_stats, 0], [store, i64, ['i64->ptr', stats_ptr], 0, [call, "rt_w2s_now_ns"]]],
                            ['tc-store', sandbox, 2],
                            [
                                'let',
                                [['_init_ign', val, ['call-rt', "rt_jit_invoke_tramp", init_fn, 0, 0, 0, 0, 0, 0]]],
                                [
                                    'let',
                                    [[fn_clo, val, [call, "rt_find_export", jit_exp, ['+', ['-', ['val->i64', fn_name], 2], 16]]]],
                                    [
                                        'if',
                                        ['==', ['val->i64', fn_clo], 0],
                                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_notfound"]], [ret, [nil]]]
                                    ],
                                    [
                                        'let',
                                        [[raw_res, val, [call, "rt_apply_list", fn_clo, fn_args]]],
                                        [store, i64, ['i64->ptr', ['+', tc, 416]], 0, ['hp-get']],
                                        ['hl-set', [load, i64, ['i64->ptr', ['+', tc, 368]], 0]],
                                        ['tc-store', 'caps-mask', 0],
                                        ['tc-store', sandbox, 1],
                                        [store, i64, ['i64->ptr', stats_ptr], 16, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 448]], 0, 0],
                                        [
                                            'let*',
                                            [
                                                [bud0, i64, [shr, mem_bytes, 3]],
                                                [bud1, i64, ['if', ['u<', bud0, 65536], 65536, bud0]],
                                                [bud2, i64, ['if', ['u>', bud1, 4194304], 4194304, bud1]]
                                            ],
                                            [store, i64, ['i64->ptr', ['+', tc, 472]], 0, bud2]
                                        ],
                                        [
                                            'let',
                                            [[cap_b, i64, ['if', ['u<', mem_bytes, 16777216], mem_bytes, 16777216]]],
                                            [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, ['+', cap_b, 1]]
                                        ],
                                        [
                                            'let',
                                            [[ev_res, val, [call, "rt_jit_evacuate_val", raw_res, jit_buf, ['+', jit_buf, 33554432]]]],
                                            [store, i64, ['i64->ptr', ['+', tc, 472]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc, 65528]], 0, 0],
                                            ['if', ['!=', want_stats, 0], ['call-void', "rt_w2s_capture_sb_stats", stats_ptr]],
                                            [ret, ev_res]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]].

%% Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats.
% local
xa_air_rt_w2s_sb_part_05() ->
    [[
        routine,
        "rt_w2s_sb_early_err",
        [[msg, val], [want_stats, i64], [t0, i64]],
        '->',
        [val],
        [
            'let',
            [[esym, val, [call, "rt_intern_buf", ['+', ['-', ['val->i64', [data, "rt_d_w2s_err"]], 2], 16], 3]]],
            ['if', ['==', want_stats, 0], [tailcall, "rt_w2s_iso_mk_pair", esym, msg]],
            [
                'let*',
                [
                    [el0, i64, ['-', [call, "rt_w2s_now_ns"], t0]],
                    [el, i64, ['if', ['<', el0, 0], 0, el0]],
                    [nv, val, ['call-rt', "rt_u64_to_val", el]],
                    [vp, i64, [call, "rt_alloc", 56]],
                    [vpp, ptr, ['i64->ptr', vp]]
                ],
                [store, i64, vpp, 0, 14440],
                [store, i64, vpp, 8, 5],
                [storex, val, vpp, 0, 8, 16, esym],
                [storex, val, vpp, 1, 8, 16, msg],
                [storex, val, vpp, 2, 8, 16, ['i64->val', 0]],
                [storex, val, vpp, 3, 8, 16, ['i64->val', 0]],
                [storex, val, vpp, 4, 8, 16, nv],
                [ret, ['i64->val', ['or', vp, 5]]]
            ]
        ]
    ], [
        routine,
        "rt_w2s_sb_common",
        [[argc, i64], [argv, ptr], [want_stats, i64]],
        '->',
        [val],
        [
            'if',
            ['!=', argc, 6],
            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_sb_arity"]], [ret, [nil]]]
        ],
        [
            'if',
            ['!=', ['tc-load', sandbox], 0],
            [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_sb_nested"]], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [av, i64, ['ptr->i64', argv]],
                [t0, i64, ['if', ['!=', want_stats, 0], [call, "rt_w2s_now_ns"], 0]],
                [forms, val, [loadx, val, ['i64->ptr', av], 0, 8, 0]],
                [fn_name, val, [loadx, val, ['i64->ptr', av], 1, 8, 0]],
                [fn_args, val, [loadx, val, ['i64->ptr', av], 2, 8, 0]],
                [caps, val, [loadx, val, ['i64->ptr', av], 3, 8, 0]],
                [mem_v, val, [loadx, val, ['i64->ptr', av], 4, 8, 0]],
                [steps_v, val, [loadx, val, ['i64->ptr', av], 5, 8, 0]],
                [mw, i64, ['val->i64', mem_v]],
                [sw, i64, ['val->i64', steps_v]]
            ],
            [
                'if',
                ['!=', ['and', mw, 7], 0],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_msg_not_num"], want_stats, t0]]
            ],
            [
                'if',
                ['<=', mw, 0],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_w2s_msg_sb_lim"], want_stats, t0]]
            ],
            [
                'if',
                ['!=', ['and', sw, 7], 0],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_msg_not_num"], want_stats, t0]]
            ],
            [
                'if',
                ['<=', sw, 0],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_w2s_msg_sb_lim"], want_stats, t0]]
            ],
            [
                'if',
                ['!=', ['and', ['val->i64', fn_name], 7], 2],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_msg_not_str"], want_stats, t0]]
            ],
            [
                'if',
                ['!=', [call, "rt_w2s_str_has_nul", fn_name], 0],
                [ret, [call, "rt_w2s_sb_early_err", [data, "rt_d_w1s_io"], want_stats, t0]]
            ],
            [
                'let',
                [[mem_b0, i64, [sar, mw, 3]], [steps0, i64, [sar, sw, 3]]],
                [
                    'let*',
                    [
                        [mem_bytes, i64, ['if', ['>', mem_b0, 67108864], 67108864, mem_b0]],
                        [max_steps, i64, ['if', ['>', steps0, 1000000000], 1000000000, steps0]],
                        [caps_mask, i64, [call, "rt_sb_parse_caps", caps]],
                        [tc, i64, ['tc-load', base]],
                        [saved_jrs, i64, [load, i64, ['i64->ptr', ['+', tc, 280]], 0]],
                        [saved_jre, i64, [load, i64, ['i64->ptr', ['+', tc, 288]], 0]],
                        [saved_exp, i64, [load, i64, ['i64->ptr', ['+', tc, 296]], 0]],
                        [saved_ini, i64, [load, i64, ['i64->ptr', ['+', tc, 304]], 0]],
                        [saved_480, i64, [load, i64, ['i64->ptr', ['+', tc, 480]], 0]],
                        [saved_488, i64, [load, i64, ['i64->ptr', ['+', tc, 488]], 0]],
                        [saved_chain, i64, [load, i64, ['i64->ptr', ['+', tc, 400]], 0]],
                        [saved_stash, val, ['tc-load', 'root-stash']],
                        [stats_i, i64, ['ptr->i64', [alloca, 96]]],
                        [sb_stk, i64, [sys, mmap, 0, 16777216, 3, 16418, -1, 0]]
                    ],
                    [
                        'if',
                        ['or', ['<=', sb_stk, 0], ['u>', sb_stk, -4096]],
                        [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['<', [sys, mprotect, sb_stk, 65536, 0], 0],
                        [
                            progn,
                            ['sys-void', munmap, sb_stk, 16777216],
                            ['call-void', "rt_fatal_str", [data, "rt_d_w2s_msg_jit_oom"]],
                            [ret, [nil]]
                        ]
                    ],
                    ['tc-store', 'root-stash', [nil]],
                    ['tc-store', 'sb-stack-limit', ['+', sb_stk, 131072]],
                    [memset, ['i64->ptr', stats_i], 0, 96],
                    [store, i64, ['i64->ptr', stats_i], 48, want_stats],
                    [store, i64, ['i64->ptr', stats_i], 56, max_steps],
                    [store, i64, ['i64->ptr', stats_i], 64, mem_bytes],
                    [store, i64, ['i64->ptr', stats_i], 72, caps_mask],
                    [
                        'let*',
                        [[req_p, i64, [call, "rt_alloc", 48]], [req_pp, ptr, ['i64->ptr', req_p]]],
                        [store, i64, req_pp, 0, 12392],
                        [store, i64, req_pp, 8, 4],
                        [storex, val, req_pp, 0, 8, 16, forms],
                        [storex, val, req_pp, 1, 8, 16, fn_name],
                        [storex, val, req_pp, 2, 8, 16, fn_args],
                        [storex, val, req_pp, 3, 8, 16, caps],
                        [
                            'let*',
                            [[req, val, ['i64->val', ['or', req_p, 5]]], [rav, ptr, [alloca, 16]]],
                            [store, val, rav, 0, req],
                            [store, i64, rav, 8, stats_i],
                            [
                                'let',
                                [
                                    [
                                        res_pair,
                                        val,
                                        [
                                            'call-rt',
                                            "rt_jit_invoke_tramp",
                                            ['sym-addr', "rt_w2s_sb_runner"],
                                            2,
                                            ['ptr->i64', rav],
                                            1,
                                            max_steps,
                                            mem_bytes,
                                            caps_mask
                                        ]
                                    ]
                                ],
                                ['tc-store', 'sb-stack-limit', 0],
                                ['sys-void', munmap, sb_stk, 16777216],
                                [
                                    'if',
                                    ['and', ['!=', want_stats, 0], ['==', [load, i64, ['i64->ptr', stats_i], 16], 0]],
                                    ['call-void', "rt_w2s_capture_sb_stats", stats_i]
                                ],
                                [
                                    'let*',
                                    [
                                        [rp, ptr, ['i64->ptr', ['-', ['val->i64', res_pair], 5]]],
                                        [tag_s, val, [load, val, rp, 16]],
                                        [payload, val, [load, val, rp, 24]],
                                        [ev_pl, val, [call, "rt_w2s_cleanup_jit_chain", saved_chain, payload]]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', tc, 280]], 0, saved_jrs],
                                    [store, i64, ['i64->ptr', ['+', tc, 288]], 0, saved_jre],
                                    [store, i64, ['i64->ptr', ['+', tc, 296]], 0, saved_exp],
                                    [store, i64, ['i64->ptr', ['+', tc, 304]], 0, saved_ini],
                                    [store, i64, ['i64->ptr', ['+', tc, 480]], 0, saved_480],
                                    [store, i64, ['i64->ptr', ['+', tc, 488]], 0, saved_488],
                                    [store, i64, ['i64->ptr', ['+', tc, 400]], 0, saved_chain],
                                    [store, i64, ['i64->ptr', ['+', tc, 424]], 0, 0],
                                    ['tc-store', 'root-stash', saved_stash],
                                    ['if', ['==', want_stats, 0], [tailcall, "rt_w2s_iso_mk_pair", tag_s, ev_pl]],
                                    [
                                        'let*',
                                        [
                                            [sv, val, ['call-rt', "rt_u64_to_val", [load, i64, ['i64->ptr', stats_i], 24]]],
                                            [mv, val, ['call-rt', "rt_u64_to_val", [load, i64, ['i64->ptr', stats_i], 32]]],
                                            [nv, val, ['call-rt', "rt_u64_to_val", [load, i64, ['i64->ptr', stats_i], 40]]],
                                            [vp, i64, [call, "rt_alloc", 56]],
                                            [vpp, ptr, ['i64->ptr', vp]]
                                        ],
                                        [store, i64, vpp, 0, 14440],
                                        [store, i64, vpp, 8, 5],
                                        [storex, val, vpp, 0, 8, 16, tag_s],
                                        [storex, val, vpp, 1, 8, 16, ev_pl],
                                        [storex, val, vpp, 2, 8, 16, sv],
                                        [storex, val, vpp, 3, 8, 16, mv],
                                        [storex, val, vpp, 4, 8, 16, nv],
                                        [ret, ['i64->val', ['or', vp, 5]]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        routine,
        "rt_b_xa_jit_sandbox",
        [[argc, i64], [argv, ptr]],
        '->',
        [val],
        [tailcall, "rt_w2s_sb_common", argc, argv, 0]
    ], [
        routine,
        "rt_b_xa_jit_sandbox_stats",
        [[argc, i64], [argv, ptr]],
        '->',
        [val],
        [tailcall, "rt_w2s_sb_common", argc, argv, 1]
    ]].

%% Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
%% xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
xa_air_rt_w2s_sb_routines() ->
    xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_sb_part_01(),
            xa_air_rt_w2s_unbacked_jit_routines(),
            xa_air_rt_w2s_sb_part_02(),
            xa_air_rt_w2s_sb_part_03(),
            xa_air_rt_w2s_sb_part_04(),
            xa_air_rt_w2s_sb_part_05()
        ]
    ).

