% [Alien pure view (erlang) | 32 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_links_data_forms/0, xa_acr_links_dimg_pack/0, xa_acr_links_dimg_unpack/0, xa_acr_links_mlane/0, xa_acr_rt_core_main_actor/0, xa_acr_links_stpl_alloc/0, xa_acr_links_data_ir/1, xa_acr_links_data_labels/0, xa_acr_links_recv_pbatch_form/1, xa_acr_links_io_fast_handoff_form/1, xa_acr_links_worker_spin/0, xa_acr_links_routines/0, xa_acr_links_expected_sigs/0]).

%% Return static AIR (data ...) forms for supervision exit symbols and error diagnostics.
xa_acr_links_data_forms() ->
    [
        [data, "acr_d_sym_exit", "string", "exit"],
        [data, "acr_d_sym_kill", "string", "kill"],
        [data, "acr_d_msg_noproc", "string", "link: target process does not exist\n"],
        [data, "acr_d_msg_killed", "string", "actor exited by signal\n"]
    ].

%% Collect the locked link-list operations that manage peer pins and in-flight nodes.
% local
xa_acr_links_link_nodes() ->
    [
        [
            routine,
            "rt_acr_otp_link_has_locked",
            [[act, i64], [peer, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', act], 176]]],
                [
                    while,
                    ['!=', cur, 0],
                    ['if', ['==', [load, i64, ['i64->ptr', cur], 0], peer], [ret, 1]],
                    ['set!', cur, [load, i64, ['i64->ptr', cur], 8]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_otp_link_remove_locked",
            [[act, i64], [peer, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', act], 176]], [prev, i64, 0]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', cur], 0], peer],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', prev, 0],
                                    [store, i64, ['i64->ptr', act], 176, nxt],
                                    [store, i64, ['i64->ptr', prev], 8, nxt]
                                ],
                                ['call-void', "rt_w2p_mon_free", cur],
                                ['call-void', "rt_acr_desc_release", peer],
                                [ret, 1]
                            ]
                        ],
                        ['set!', prev, cur],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_otp_link_remove_lid_locked",
            [[act, i64], [lid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', act], 176]], [prev, i64, 0]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let*',
                        [
                            [nxt, i64, [load, i64, ['i64->ptr', cur], 8]],
                            [praw, i64, [load, i64, ['i64->ptr', cur], 0]],
                            [peer, i64, ['and', praw, -2]]
                        ],
                        [
                            'if',
                            ['and', ['!=', peer, 0], ['==', ['and', [load, i64, ['i64->ptr', peer], 0], 4294967295], lid]],
                            [
                                progn,
                                ['if', ['!=', ['and', praw, 1], 0], [ret, 2]],
                                [
                                    'if',
                                    ['==', prev, 0],
                                    [store, i64, ['i64->ptr', act], 176, nxt],
                                    [store, i64, ['i64->ptr', prev], 8, nxt]
                                ],
                                ['call-void', "rt_w2p_mon_free", cur],
                                ['call-void', "rt_acr_desc_release", peer],
                                [ret, 1]
                            ]
                        ],
                        ['set!', prev, cur],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_otp_link_mark_locked",
            [[act, i64], [peer, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', act], 176]]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', cur], 0], peer],
                        [progn, [store, i64, ['i64->ptr', cur], 0, ['or', peer, 1]], [ret, 1]]
                    ],
                    ['set!', cur, [load, i64, ['i64->ptr', cur], 8]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_otp_link_unmark_locked",
            [[act, i64], [peer, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cur, i64, [load, i64, ['i64->ptr', act], 176]], [prev, i64, 0], [tag, i64, ['or', peer, 1]]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 8]]],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', cur], 0], tag],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', prev, 0],
                                    [store, i64, ['i64->ptr', act], 176, nxt],
                                    [store, i64, ['i64->ptr', prev], 8, nxt]
                                ],
                                ['call-void', "rt_w2p_mon_free", cur],
                                ['call-void', "rt_acr_desc_release", peer],
                                [ret, 1]
                            ]
                        ],
                        ['set!', prev, cur],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Collect helpers to force a local exit or deliver a detached exit message.
% local
xa_acr_links_exit_delivery() ->
    [
        [
            routine,
            "rt_acr_otp_force_exit",
            [[target, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[widx, i64, ['load-acq', i64, ['i64->ptr', target], 8]]],
                ['if', ['<', widx, 0], [ret]],
                [
                    'let',
                    [[warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]]],
                    ['if', ['==', warr, 0], [ret]],
                    [
                        'let',
                        [
                            [mlk, i64, ['+', target, 64]],
                            [w, i64, 0],
                            [need_wake, i64, 0],
                            [pushed, i64, 0],
                            [marked, i64, 0]
                        ],
                        ['call-void', "rt_spin_lock", mlk],
                        [
                            'if',
                            ['!=', ['load-acq', i64, ['i64->ptr', target], 88], 0],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', target], 192, 2],
                                [
                                    'let',
                                    [[tc, i64, ['load-acq', i64, ['i64->ptr', target], 32]]],
                                    [
                                        'if',
                                        ['!=', tc, 0],
                                        [
                                            'let',
                                            [[job, i64, ['load-acq', i64, ['i64->ptr', ['+', tc, 122984]], 0]]],
                                            [
                                                'if',
                                                ['!=', job, 0],
                                                [
                                                    'let',
                                                    [[child_pid, i64, ['load-acq', i64, ['i64->ptr', job], 120]]],
                                                    ['if', ['>', child_pid, 1], ['sys-void', kill, child_pid, 9]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', marked, 1],
                                ['set!', widx, ['load-acq', i64, ['i64->ptr', target], 8]],
                                [
                                    'if',
                                    ['>=', widx, 0],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        ['set!', w, ['+', warr, ['*', widx, 192]]],
                                        ['call-void', "rt_spin_lock", w],
                                        [
                                            'let',
                                            [[widx2, i64, ['load-acq', i64, ['i64->ptr', target], 8]]],
                                            [
                                                'if',
                                                ['==', widx2, widx],
                                                [
                                                    progn,
                                                    [
                                                        'if',
                                                        ['==', [load, i64, ['i64->ptr', target], 16], 4],
                                                        [
                                                            'let-mv',
                                                            [['_old_fe', i64], [fe_ok, b1]],
                                                            [cas, i64, ['i64->ptr', target], 16, 4, 0],
                                                            [
                                                                'if',
                                                                fe_ok,
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_acr_timer_remove_locked", w, target],
                                                                    [store, i64, ['i64->ptr', target], 128, 0],
                                                                    ['call-void', "rt_acr_runq_push_locked", w, target],
                                                                    ['set!', pushed, 1],
                                                                    ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", w]]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    ['call-void', "rt_spin_unlock", w],
                                                    [break]
                                                ],
                                                [progn, ['call-void', "rt_spin_unlock", w], ['set!', widx, widx2], ['if', ['<', widx, 0], [break]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", mlk],
                        [
                            'if',
                            ['!=', need_wake, 0],
                            ['call-void', "rt_acr_signal_worker", w, need_wake],
                            ['if', ['!=', pushed, 0], ['call-void', "rt_acr_wake_sleeping_peer", w]]
                        ],
                        ['if', ['!=', marked, 0], ['call-void', "rt_acr_reactor_cancel_actor", target]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_otp_deliver_exit_sym",
            [[dst_act, i64], [raw_pid, i64], [kind, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[enc, i64, [call, "rt_w2p_msg_alloc", 0]]],
                ['if', ['==', enc, 0], [ret]],
                [
                    'let',
                    [[p, ptr, ['i64->ptr', ['+', enc, 24]]], [plen, i64, 33]],
                    [store, i8, p, 0, [trunc, i8, 5]],
                    [store, i8, p, 1, [trunc, i8, 4]],
                    [store, i32, p, 2, [trunc, i32, 4]],
                    [store, i8, p, 6, [trunc, i8, 101]],
                    [store, i8, p, 7, [trunc, i8, 120]],
                    [store, i8, p, 8, [trunc, i8, 105]],
                    [store, i8, p, 9, [trunc, i8, 116]],
                    [store, i8, p, 10, [trunc, i8, 5]],
                    [store, i8, p, 11, [trunc, i8, 8]],
                    [store, i64, p, 12, raw_pid],
                    [store, i8, p, 20, [trunc, i8, 5]],
                    [store, i8, p, 21, [trunc, i8, 4]],
                    [
                        'if',
                        ['==', kind, 0],
                        [
                            progn,
                            [store, i32, p, 22, [trunc, i32, 6]],
                            [store, i8, p, 26, [trunc, i8, 110]],
                            [store, i8, p, 27, [trunc, i8, 111]],
                            [store, i8, p, 28, [trunc, i8, 114]],
                            [store, i8, p, 29, [trunc, i8, 109]],
                            [store, i8, p, 30, [trunc, i8, 97]],
                            [store, i8, p, 31, [trunc, i8, 108]],
                            [store, i8, p, 32, [trunc, i8, 0]],
                            ['set!', plen, 33]
                        ],
                        [
                            'if',
                            ['==', kind, 3],
                            [
                                progn,
                                [store, i32, p, 22, [trunc, i32, 6]],
                                [store, i8, p, 26, [trunc, i8, 110]],
                                [store, i8, p, 27, [trunc, i8, 111]],
                                [store, i8, p, 28, [trunc, i8, 112]],
                                [store, i8, p, 29, [trunc, i8, 114]],
                                [store, i8, p, 30, [trunc, i8, 111]],
                                [store, i8, p, 31, [trunc, i8, 99]],
                                [store, i8, p, 32, [trunc, i8, 0]],
                                ['set!', plen, 33]
                            ],
                            [
                                progn,
                                [store, i32, p, 22, [trunc, i32, 5]],
                                [store, i8, p, 26, [trunc, i8, 101]],
                                [store, i8, p, 27, [trunc, i8, 114]],
                                [store, i8, p, 28, [trunc, i8, 114]],
                                [store, i8, p, 29, [trunc, i8, 111]],
                                [store, i8, p, 30, [trunc, i8, 114]],
                                [store, i8, p, 31, [trunc, i8, 0]],
                                ['set!', plen, 32]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', enc], 16, plen],
                    [
                        'if',
                        ['<=', [call, "rt_acr_deliver_msg", dst_act, enc, 0], 0],
                        ['call-void', "rt_w2p_msg_free", enc]
                    ]
                ]
            ]
        ]
    ].

%% Collect local link, unlink, liveness and trap-exit entry points.
% local
xa_acr_links_link_api() ->
    [
        [
            routine,
            "rt_acr_link",
            [[target_pid_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', target_pid_val]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                ['call-void', "rt_w2p_enter_multicore"],
                [
                    'let*',
                    [
                        [self_act, i64, [call, "rt_acr_current_actor"]],
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', target_pid_val], 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    [
                        'if',
                        ['or', ['==', dst_node, my_node], ['==', dst_node, 0]],
                        [
                            'let',
                            [[target, i64, [call, "rt_acr_tbl_lookup", dst_local]]],
                            [
                                'if',
                                ['==', target, self_act],
                                [progn, ['call-void', "rt_acr_desc_release", target], [ret, ['$alien:sym:true']]]
                            ],
                            [
                                'if',
                                ['!=', target, 0],
                                [
                                    'let',
                                    [[n1, i64, [call, "rt_w2p_mon_alloc"]], [n2, i64, [call, "rt_w2p_mon_alloc"]]],
                                    [
                                        'if',
                                        ['or', ['==', n1, 0], ['==', n2, 0]],
                                        [
                                            progn,
                                            ['if', ['!=', n1, 0], ['call-void', "rt_w2p_mon_free", n1]],
                                            ['if', ['!=', n2, 0], ['call-void', "rt_w2p_mon_free", n2]],
                                            ['call-void', "rt_acr_desc_release", target],
                                            ['call-void', "rt_gc_oom"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        'let*',
                                        [
                                            [lo, i64, ['if', ['u<', self_act, target], self_act, target]],
                                            [hi, i64, ['if', ['u<', self_act, target], target, self_act]],
                                            [lo_lk, i64, ['+', lo, 64]],
                                            [hi_lk, i64, ['+', hi, 64]],
                                            [linked, i64, 0]
                                        ],
                                        ['call-void', "rt_spin_lock", lo_lk],
                                        ['call-void', "rt_spin_lock", hi_lk],
                                        [
                                            'if',
                                            ['!=', ['load-acq', i64, ['i64->ptr', target], 88], 0],
                                            [
                                                progn,
                                                ['set!', linked, 1],
                                                [
                                                    'if',
                                                    ['==', [call, "rt_acr_otp_link_has_locked", self_act, target], 0],
                                                    [
                                                        progn,
                                                        [xadd, i64, ['i64->ptr', self_act], 208, 1],
                                                        [xadd, i64, ['i64->ptr', target], 208, 1],
                                                        [store, i64, ['i64->ptr', n1], 0, target],
                                                        [store, i64, ['i64->ptr', n1], 8, [load, i64, ['i64->ptr', self_act], 176]],
                                                        [store, i64, ['i64->ptr', self_act], 176, n1],
                                                        [store, i64, ['i64->ptr', n2], 0, self_act],
                                                        [store, i64, ['i64->ptr', n2], 8, [load, i64, ['i64->ptr', target], 176]],
                                                        [store, i64, ['i64->ptr', target], 176, n2],
                                                        ['set!', n1, 0],
                                                        ['set!', n2, 0]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['call-void', "rt_spin_unlock", hi_lk],
                                        ['call-void', "rt_spin_unlock", lo_lk],
                                        ['if', ['!=', n1, 0], ['call-void', "rt_w2p_mon_free", n1]],
                                        ['if', ['!=', n2, 0], ['call-void', "rt_w2p_mon_free", n2]],
                                        ['call-void', "rt_acr_desc_release", target],
                                        ['if', ['!=', linked, 0], [ret, ['$alien:sym:true']]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', self_act], 184], 0],
                        [
                            progn,
                            ['call-void', "rt_acr_otp_deliver_exit_sym", self_act, raw_pid, 3],
                            [ret, ['$alien:sym:true']]
                        ],
                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_noproc"]], [ret, [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_unlink",
            [[target_pid_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', target_pid_val]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                ['call-void', "rt_w2p_enter_multicore"],
                [
                    'let*',
                    [
                        [self_act, i64, [call, "rt_acr_current_actor"]],
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', target_pid_val], 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    [
                        'if',
                        ['or', ['==', dst_node, my_node], ['==', dst_node, 0]],
                        [
                            'let',
                            [[target, i64, [call, "rt_acr_tbl_lookup", dst_local]]],
                            [
                                'if',
                                ['and', ['!=', target, 0], ['!=', target, self_act]],
                                [
                                    'let*',
                                    [
                                        [lo, i64, ['if', ['u<', self_act, target], self_act, target]],
                                        [hi, i64, ['if', ['u<', self_act, target], target, self_act]],
                                        [lo_lk, i64, ['+', lo, 64]],
                                        [hi_lk, i64, ['+', hi, 64]]
                                    ],
                                    ['call-void', "rt_spin_lock", lo_lk],
                                    ['call-void', "rt_spin_lock", hi_lk],
                                    [
                                        'let',
                                        [
                                            ['_r1', i64, [call, "rt_acr_otp_link_remove_locked", self_act, target]],
                                            ['_r2', i64, [call, "rt_acr_otp_link_remove_locked", target, self_act]]
                                        ],
                                        ['call-void', "rt_spin_unlock", hi_lk],
                                        ['call-void', "rt_spin_unlock", lo_lk]
                                    ]
                                ]
                            ],
                            ['if', ['!=', target, 0], ['call-void', "rt_acr_desc_release", target]],
                            [
                                'if',
                                ['!=', target, self_act],
                                [
                                    'let',
                                    [[mlk, i64, ['+', self_act, 64]], [st, i64, 0]],
                                    [
                                        while,
                                        ['==', 1, 1],
                                        ['call-void', "rt_spin_lock", mlk],
                                        ['set!', st, [call, "rt_acr_otp_link_remove_lid_locked", self_act, dst_local]],
                                        ['call-void', "rt_spin_unlock", mlk],
                                        ['if', ['!=', st, 2], [break]],
                                        ['sys-void', sched_yield]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_pid_alive",
            [[target_pid_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', target_pid_val]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', wp, 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    ['if', ['and', ['!=', dst_node, my_node], ['!=', dst_node, 0]], [ret, ['$alien:sym:true']]],
                    [
                        'let',
                        [[lf, i64, [call, "rt_acr_tbl_alive_lf", dst_local]]],
                        ['if', ['>=', lf, 0], [ret, ['if', ['!=', lf, 0], ['$alien:sym:true'], [nil]]]]
                    ],
                    [
                        'let',
                        [[target, i64, [call, "rt_acr_tbl_lookup", dst_local]]],
                        ['if', ['==', target, 0], [ret, [nil]]],
                        [
                            'let',
                            [[live, i64, ['load-acq', i64, ['i64->ptr', target], 88]]],
                            ['call-void', "rt_acr_desc_release", target],
                            [ret, ['if', ['!=', live, 0], ['$alien:sym:true'], [nil]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_trap_exit",
            [[flag_val, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [self_act, i64, [call, "rt_acr_current_actor"]],
                    [new_f, i64, ['if', ['==', ['val->i64', flag_val], 7], 0, 1]],
                    [mlk, i64, ['+', self_act, 64]],
                    [prev, i64, 0]
                ],
                ['call-void', "rt_spin_lock", mlk],
                ['set!', prev, [load, i64, ['i64->ptr', self_act], 184]],
                ['store-rel', i64, ['i64->ptr', self_act], 184, new_f],
                ['call-void', "rt_spin_unlock", mlk],
                [ret, ['if', ['!=', prev, 0], ['$alien:sym:true'], [nil]]]
            ]
        ]
    ].

%% Collect the explicit exit-signal entry point and the reaper propagation hook.
% local
xa_acr_links_exit_propagation() ->
    [
        [
            routine,
            "rt_acr_exit_signal",
            [[target_pid_val, val], [reason_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[wp, i64, ['val->i64', target_pid_val]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', wp, 7], 5],
                        ['!=', ['and', [load, i64, ['i64->ptr', ['-', wp, 5]], 0], 248], 72]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_pid"]], [ret, [nil]]]
                ],
                ['call-void', "rt_w2p_enter_multicore"],
                [
                    'let*',
                    [
                        [pid_keep, val, target_pid_val],
                        [reason_keep, val, reason_val],
                        [kill_sym, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_kill"]]],
                        [norm_sym, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_normal"]]],
                        [is_kill, i64, ['if', ['==', ['val->i64', reason_keep], ['val->i64', kill_sym]], 1, 0]],
                        [is_norm, i64, ['if', ['==', ['val->i64', reason_keep], ['val->i64', norm_sym]], 1, 0]],
                        [raw_pid, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', pid_keep], 5]], 8]],
                        [dst_node, i64, [shr, raw_pid, 32]],
                        [dst_local, i64, ['and', raw_pid, 4294967295]],
                        [my_node, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]
                    ],
                    [
                        'let',
                        [[self_act, i64, [call, "rt_acr_current_actor"]]],
                        ['if', ['and', ['!=', dst_node, my_node], ['!=', dst_node, 0]], [ret, ['$alien:sym:true']]],
                        [
                            'let',
                            [[target, i64, [call, "rt_acr_tbl_lookup", dst_local]]],
                            ['if', ['==', target, 0], [ret, ['$alien:sym:true']]],
                            [
                                'if',
                                ['!=', is_kill, 0],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['and', ['==', target, self_act], ['>=', ['load-acq', i64, ['i64->ptr', target], 8], 0]],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_desc_release", target],
                                            ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]],
                                            [ret, ['$alien:sym:true']]
                                        ]
                                    ],
                                    ['call-void', "rt_acr_otp_force_exit", target],
                                    ['call-void', "rt_acr_desc_release", target],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ],
                            [
                                'let',
                                [[trap, i64, ['load-acq', i64, ['i64->ptr', target], 184]]],
                                [
                                    'if',
                                    ['==', trap, 0],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', is_norm, 0],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['and', ['==', target, self_act], ['>=', ['load-acq', i64, ['i64->ptr', target], 8], 0]],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_acr_desc_release", target],
                                                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]],
                                                        [ret, ['$alien:sym:true']]
                                                    ]
                                                ],
                                                ['call-void', "rt_acr_otp_force_exit", target]
                                            ]
                                        ],
                                        ['call-void', "rt_acr_desc_release", target],
                                        [ret, ['$alien:sym:true']]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_acr_desc_release", target],
                            [
                                'let*',
                                [
                                    [sender_pid, val, [call, "rt_acr_self"]],
                                    [exit_sym, val, [call, "rt_b_string_to_symbol", [data, "acr_d_sym_exit"]]],
                                    [tail1, val, [call, "rt_b_cons", reason_keep, [nil]]],
                                    [tail2, val, [call, "rt_b_cons", sender_pid, tail1]],
                                    [msg_val, val, [call, "rt_b_cons", exit_sym, tail2]],
                                    [enc, i64, [call, "rt_wire_encode", msg_val, 256]]
                                ],
                                [
                                    'if',
                                    ['!=', enc, 0],
                                    [
                                        'let',
                                        [[dst, i64, [call, "rt_acr_tbl_lookup", dst_local]], [delivered, i64, 0]],
                                        [
                                            'if',
                                            ['!=', dst, 0],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['!=', ['load-acq', i64, ['i64->ptr', dst], 184], 0],
                                                    ['set!', delivered, [call, "rt_acr_deliver_msg", dst, enc, 0]],
                                                    [
                                                        'if',
                                                        ['==', is_norm, 0],
                                                        [
                                                            'if',
                                                            ['and', ['==', dst, self_act], ['>=', ['load-acq', i64, ['i64->ptr', dst], 8], 0]],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w2p_msg_free", enc],
                                                                ['set!', enc, 0],
                                                                ['call-void', "rt_acr_desc_release", dst],
                                                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]],
                                                                [ret, ['$alien:sym:true']]
                                                            ],
                                                            ['call-void', "rt_acr_otp_force_exit", dst]
                                                        ]
                                                    ]
                                                ],
                                                ['call-void', "rt_acr_desc_release", dst]
                                            ]
                                        ],
                                        ['if', ['and', ['!=', enc, 0], ['<=', delivered, 0]], ['call-void', "rt_w2p_msg_free", enc]]
                                    ]
                                ],
                                [ret, ['$alien:sym:true']]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_propagate_links",
            [[dying_act, i64], [is_err, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[mlk, i64, ['+', dying_act, 64]], [links, i64, 0]],
                ['call-void', "rt_spin_lock", mlk],
                ['set!', links, [load, i64, ['i64->ptr', dying_act], 176]],
                [store, i64, ['i64->ptr', dying_act], 176, 0],
                ['call-void', "rt_spin_unlock", mlk],
                ['if', ['==', links, 0], [ret]],
                [
                    'let*',
                    [
                        [nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]],
                        [lid, i64, ['and', [load, i64, ['i64->ptr', dying_act], 0], 4294967295]],
                        [raw_pid, i64, ['or', [shl, nid, 32], lid]],
                        [cur, i64, links]
                    ],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [
                                [peer, i64, ['and', [load, i64, ['i64->ptr', cur], 0], -2]],
                                [nxt, i64, [load, i64, ['i64->ptr', cur], 8]]
                            ],
                            ['call-void', "rt_w2p_mon_free", cur],
                            [
                                'if',
                                ['and', ['!=', peer, 0], ['!=', peer, dying_act]],
                                [
                                    'let',
                                    [[plk, i64, ['+', peer, 64]], [marked, i64, 0], [palive, i64, 0], [ptrap, i64, 0]],
                                    ['call-void', "rt_spin_lock", plk],
                                    ['set!', marked, [call, "rt_acr_otp_link_mark_locked", peer, dying_act]],
                                    ['set!', palive, ['load-acq', i64, ['i64->ptr', peer], 88]],
                                    ['set!', ptrap, ['load-acq', i64, ['i64->ptr', peer], 184]],
                                    ['call-void', "rt_spin_unlock", plk],
                                    [
                                        'if',
                                        ['and', ['!=', marked, 0], ['!=', palive, 0]],
                                        [
                                            'if',
                                            ['!=', ptrap, 0],
                                            ['call-void', "rt_acr_otp_deliver_exit_sym", peer, raw_pid, ['if', ['==', is_err, 0], 0, 1]],
                                            ['if', ['!=', is_err, 0], ['call-void', "rt_acr_otp_force_exit", peer]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', marked, 0],
                                        [
                                            progn,
                                            ['call-void', "rt_spin_lock", plk],
                                            [
                                                'let',
                                                [['_r', i64, [call, "rt_acr_otp_link_unmark_locked", peer, dying_act]]],
                                                ['call-void', "rt_spin_unlock", plk]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_acr_desc_release", peer],
                            ['set!', cur, nxt]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect connection lifecycle and outgoing remote-monitor bookkeeping routines.
% local
xa_acr_links_remote_monitor_nodes() ->
    [
        [
            routine,
            "rt_acr_conn_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_conn_fl_lock"]],
                    [fl, i64, ['sym-addr', "acr_conn_fl_head"]],
                    [n, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                ['set!', n, [load, i64, ['i64->ptr', fl], 0]],
                ['if', ['!=', n, 0], [store, i64, ['i64->ptr', fl], 0, [load, i64, ['i64->ptr', n], 0]]],
                ['call-void', "rt_spin_unlock", lk],
                ['if', ['==', n, 0], ['set!', n, [call, "rt_perm_alloc_try", 48]]],
                [
                    'if',
                    ['!=', n, 0],
                    [
                        'let',
                        [[np, ptr, ['i64->ptr', n]]],
                        [store, i64, np, 0, 0],
                        ['store-rel', i64, np, 8, -1],
                        ['store-rel', i64, np, 16, 1],
                        [store, i64, np, 24, -1],
                        [store, i64, np, 32, 0],
                        [store, i64, np, 40, 0]
                    ]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_conn_release",
            [[conn, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', conn, 0], [ret]],
            [
                'let',
                [[prev, i64, [xadd, i64, ['i64->ptr', conn], 16, -1]]],
                [
                    'if',
                    ['==', prev, 1],
                    [
                        'let',
                        [[lk, i64, ['sym-addr', "acr_conn_fl_lock"]], [fl, i64, ['sym-addr', "acr_conn_fl_head"]]],
                        ['call-void', "rt_spin_lock", lk],
                        [store, i64, ['i64->ptr', conn], 0, [load, i64, ['i64->ptr', fl], 0]],
                        [store, i64, ['i64->ptr', fl], 0, conn],
                        ['call-void', "rt_spin_unlock", lk]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_conn_close",
            [[conn, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', conn, 0], [ret]],
            [
                'let',
                [[old_fd, i64, -1]],
                ['call-void', "rt_spin_lock", conn],
                ['set!', old_fd, ['load-acq', i64, ['i64->ptr', conn], 8]],
                ['store-rel', i64, ['i64->ptr', conn], 8, -1],
                ['call-void', "rt_spin_unlock", conn],
                ['if', ['>=', old_fd, 0], ['sys-void', close, old_fd]]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_rmon_fl_lock"]],
                    [fl, i64, ['sym-addr', "acr_rmon_fl_head"]],
                    [n, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                ['set!', n, [load, i64, ['i64->ptr', fl], 0]],
                ['if', ['!=', n, 0], [store, i64, ['i64->ptr', fl], 0, [load, i64, ['i64->ptr', n], 0]]],
                ['call-void', "rt_spin_unlock", lk],
                ['if', ['==', n, 0], ['set!', n, [call, "rt_perm_alloc_try", 64]]],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_free",
            [[n, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', n, 0], [ret]],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_rmon_fl_lock"]], [fl, i64, ['sym-addr', "acr_rmon_fl_head"]]],
                ['call-void', "rt_spin_lock", lk],
                [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', fl], 0]],
                [store, i64, ['i64->ptr', fl], 0, n],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_add",
            [
                [ref, i64],
                [watcher_node, i64],
                [watcher_lid, i64],
                [remote_pid, i64],
                [target_node, i64],
                [conn_gen, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[n, i64, [call, "rt_acr_rmon_alloc"]]],
                ['if', ['==', n, 0], [ret, 0]],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_rmon_lock"]], [hd, i64, ['sym-addr', "acr_rmon_head"]]],
                    [store, i64, ['i64->ptr', n], 8, ref],
                    [store, i64, ['i64->ptr', n], 16, watcher_lid],
                    [store, i64, ['i64->ptr', n], 24, remote_pid],
                    [store, i64, ['i64->ptr', n], 32, target_node],
                    [store, i64, ['i64->ptr', n], 40, conn_gen],
                    [store, i64, ['i64->ptr', n], 48, watcher_node],
                    [store, i64, ['i64->ptr', n], 56, 0],
                    ['call-void', "rt_spin_lock", lk],
                    [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', hd], 0]],
                    ['store-rel', i64, ['i64->ptr', hd], 0, n],
                    ['call-void', "rt_spin_unlock", lk],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_take_node",
            [[ref, i64], [req_owner, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_rmon_lock"]], [hd, i64, ['sym-addr', "acr_rmon_head"]], [node, i64, 0]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [load, i64, ['i64->ptr', cur], 8], ref],
                                    ['or', ['==', req_owner, 0], ['==', [load, i64, ['i64->ptr', cur], 16], req_owner]]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', hd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    ['set!', node, cur],
                                    [break]
                                ]
                            ],
                            ['set!', prev, cur],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [ret, node]
            ]
        ]
    ].

%% Collect the encoding and authenticated delivery routines for remote DOWN messages.
% local
xa_acr_links_remote_monitor_delivery() ->
    [
        [
            routine,
            "rt_acr_deliver_rmon_down",
            [[dst_act, i64], [ref, i64], [remote_pid, i64], [reason_code, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[enc, i64, [call, "rt_w2p_msg_alloc", 0]]],
                ['if', ['==', enc, 0], [ret]],
                [
                    'let',
                    [[p, ptr, ['i64->ptr', ['+', enc, 24]]], [plen, i64, 44]],
                    [store, i8, p, 0, [trunc, i8, 5]],
                    [store, i8, p, 1, [trunc, i8, 4]],
                    [store, i32, p, 2, [trunc, i32, 5]],
                    [store, i8, p, 6, [trunc, i8, 58]],
                    [store, i8, p, 7, [trunc, i8, 100]],
                    [store, i8, p, 8, [trunc, i8, 111]],
                    [store, i8, p, 9, [trunc, i8, 119]],
                    [store, i8, p, 10, [trunc, i8, 110]],
                    [store, i8, p, 11, [trunc, i8, 5]],
                    [store, i8, p, 12, [trunc, i8, 1]],
                    [store, i64, p, 13, ref],
                    [store, i8, p, 21, [trunc, i8, 5]],
                    [store, i8, p, 22, [trunc, i8, 8]],
                    [store, i64, p, 23, remote_pid],
                    [store, i8, p, 31, [trunc, i8, 5]],
                    [store, i8, p, 32, [trunc, i8, 4]],
                    [
                        'if',
                        ['==', reason_code, 0],
                        [
                            progn,
                            [store, i32, p, 33, [trunc, i32, 6]],
                            [store, i8, p, 37, [trunc, i8, 110]],
                            [store, i8, p, 38, [trunc, i8, 111]],
                            [store, i8, p, 39, [trunc, i8, 114]],
                            [store, i8, p, 40, [trunc, i8, 109]],
                            [store, i8, p, 41, [trunc, i8, 97]],
                            [store, i8, p, 42, [trunc, i8, 108]],
                            [store, i8, p, 43, [trunc, i8, 0]],
                            ['set!', plen, 44]
                        ],
                        [
                            'if',
                            ['==', reason_code, 1],
                            [
                                progn,
                                [store, i32, p, 33, [trunc, i32, 5]],
                                [store, i8, p, 37, [trunc, i8, 101]],
                                [store, i8, p, 38, [trunc, i8, 114]],
                                [store, i8, p, 39, [trunc, i8, 114]],
                                [store, i8, p, 40, [trunc, i8, 111]],
                                [store, i8, p, 41, [trunc, i8, 114]],
                                [store, i8, p, 42, [trunc, i8, 0]],
                                ['set!', plen, 43]
                            ],
                            [
                                'if',
                                ['==', reason_code, 2],
                                [
                                    progn,
                                    [store, i32, p, 33, [trunc, i32, 6]],
                                    [store, i8, p, 37, [trunc, i8, 110]],
                                    [store, i8, p, 38, [trunc, i8, 111]],
                                    [store, i8, p, 39, [trunc, i8, 112]],
                                    [store, i8, p, 40, [trunc, i8, 114]],
                                    [store, i8, p, 41, [trunc, i8, 111]],
                                    [store, i8, p, 42, [trunc, i8, 99]],
                                    [store, i8, p, 43, [trunc, i8, 0]],
                                    ['set!', plen, 44]
                                ],
                                [
                                    progn,
                                    [store, i32, p, 33, [trunc, i32, 13]],
                                    [store, i8, p, 37, [trunc, i8, 58]],
                                    [store, i8, p, 38, [trunc, i8, 110]],
                                    [store, i8, p, 39, [trunc, i8, 111]],
                                    [store, i8, p, 40, [trunc, i8, 99]],
                                    [store, i8, p, 41, [trunc, i8, 111]],
                                    [store, i8, p, 42, [trunc, i8, 110]],
                                    [store, i8, p, 43, [trunc, i8, 110]],
                                    [store, i8, p, 44, [trunc, i8, 101]],
                                    [store, i8, p, 45, [trunc, i8, 99]],
                                    [store, i8, p, 46, [trunc, i8, 116]],
                                    [store, i8, p, 47, [trunc, i8, 105]],
                                    [store, i8, p, 48, [trunc, i8, 111]],
                                    [store, i8, p, 49, [trunc, i8, 110]],
                                    [store, i8, p, 50, [trunc, i8, 0]],
                                    ['set!', plen, 51]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', enc], 16, plen],
                    [
                        'if',
                        ['<=', [call, "rt_acr_deliver_msg", dst_act, enc, 0], 0],
                        ['call-void', "rt_w2p_msg_free", enc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_handle_down",
            [[peer_node, i64], [conn_gen, i64], [ref, i64], [remote_pid, i64], [reason_code, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['or', ['<', reason_code, 0], ['>', reason_code, 3], ['!=', [shr, remote_pid, 32], peer_node]],
                [ret]
            ],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_rmon_lock"]],
                    [hd, i64, ['sym-addr', "acr_rmon_head"]],
                    [wl, i64, 0],
                    [node, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [cp, ptr, ['i64->ptr', cur]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [load, i64, cp, 8], ref],
                                    ['==', [load, i64, cp, 24], remote_pid],
                                    ['==', [load, i64, cp, 32], peer_node],
                                    ['==', [load, i64, cp, 40], conn_gen]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', hd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    ['set!', wl, [load, i64, cp, 16]],
                                    ['set!', node, cur],
                                    [break]
                                ]
                            ],
                            ['set!', prev, cur],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [
                    'if',
                    ['!=', node, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_rmon_free", node],
                        [
                            'let',
                            [[wact, i64, [call, "rt_acr_tbl_lookup", wl]]],
                            [
                                'if',
                                ['!=', wact, 0],
                                [
                                    progn,
                                    ['call-void', "rt_acr_deliver_rmon_down", wact, ref, remote_pid, reason_code],
                                    ['call-void', "rt_acr_desc_release", wact]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect generation-scoped remote-monitor cleanup and incoming watcher allocation.
% local
xa_acr_links_remote_monitor_cleanup() ->
    [
        [
            routine,
            "rt_acr_rmon_flush_node_gen",
            [[peer_node, i64], [conn_gen, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_rmon_head"]], 0], 0], [ret]],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_rmon_lock"]],
                    [hd, i64, ['sym-addr', "acr_rmon_head"]],
                    [detached, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [load, i64, ['i64->ptr', cur], 32], peer_node],
                                    ['==', [load, i64, ['i64->ptr', cur], 40], conn_gen]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', hd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    [store, i64, ['i64->ptr', cur], 0, detached],
                                    ['set!', detached, cur]
                                ],
                                ['set!', prev, cur]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [
                    'let',
                    [[c, i64, detached]],
                    [
                        while,
                        ['!=', c, 0],
                        [
                            'let',
                            [
                                [nxt, i64, [load, i64, ['i64->ptr', c], 0]],
                                [ref, i64, [load, i64, ['i64->ptr', c], 8]],
                                [wl, i64, [load, i64, ['i64->ptr', c], 16]],
                                [rp, i64, [load, i64, ['i64->ptr', c], 24]]
                            ],
                            ['call-void', "rt_acr_rmon_free", c],
                            [
                                'let',
                                [[wact, i64, [call, "rt_acr_tbl_lookup", wl]]],
                                [
                                    'if',
                                    ['!=', wact, 0],
                                    [
                                        progn,
                                        ['call-void', "rt_acr_deliver_rmon_down", wact, ref, rp, 3],
                                        ['call-void', "rt_acr_desc_release", wact]
                                    ]
                                ]
                            ],
                            ['set!', c, nxt]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rmon_purge_watcher",
            [[watcher_lid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_rmon_lock"]],
                    [hd, i64, ['sym-addr', "acr_rmon_head"]],
                    [detached, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', hd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', cur], 16], watcher_lid],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', hd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    [store, i64, ['i64->ptr', cur], 0, detached],
                                    ['set!', detached, cur]
                                ],
                                ['set!', prev, cur]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [
                    'let',
                    [[c, i64, detached]],
                    [
                        while,
                        ['!=', c, 0],
                        [
                            'let*',
                            [
                                [cp, ptr, ['i64->ptr', c]],
                                [nxt, i64, [load, i64, cp, 0]],
                                [ref, i64, [load, i64, cp, 8]],
                                [rp, i64, [load, i64, cp, 24]],
                                [tn, i64, [load, i64, cp, 32]],
                                [cgen, i64, [load, i64, cp, 40]],
                                [wn, i64, [load, i64, cp, 48]]
                            ],
                            ['call-void', "rt_acr_rmon_free", c],
                            ['call-void', "rt_acr_node_send_demon_async", rp, tn, wn, watcher_lid, ref, cgen],
                            ['set!', c, nxt]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rwatch_alloc",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [lk, i64, ['sym-addr', "acr_rwatch_fl_lock"]],
                    [fl, i64, ['sym-addr', "acr_rwatch_fl_head"]],
                    [n, i64, 0]
                ],
                ['call-void', "rt_spin_lock", lk],
                ['set!', n, [load, i64, ['i64->ptr', fl], 0]],
                ['if', ['!=', n, 0], [store, i64, ['i64->ptr', fl], 0, [load, i64, ['i64->ptr', n], 0]]],
                ['call-void', "rt_spin_unlock", lk],
                ['if', ['==', n, 0], ['set!', n, [call, "rt_perm_alloc_try", 64]]],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_rwatch_free",
            [[n, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', n, 0], [ret]],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_rwatch_fl_lock"]], [fl, i64, ['sym-addr', "acr_rwatch_fl_head"]]],
                ['call-void', "rt_spin_lock", lk],
                [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', fl], 0]],
                [store, i64, ['i64->ptr', fl], 0, n],
                ['call-void', "rt_spin_unlock", lk]
            ]
        ]
    ].

%% Collect the operations that attach, remove and purge incoming watchers.
% local
xa_acr_links_remote_watcher_registry() ->
    [
        [
            routine,
            "rt_acr_rwatch_attach",
            [
                [target_lid, i64],
                [remote_pid, i64],
                [watcher_node, i64],
                [watcher_lid, i64],
                [ref, i64],
                [conn, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', conn, 0], [ret, -1]],
            [
                'let',
                [[target, i64, [call, "rt_acr_tbl_lookup", target_lid]]],
                ['if', ['==', target, 0], [ret, 0]],
                [
                    'let',
                    [[rn, i64, [call, "rt_acr_rwatch_alloc"]]],
                    ['if', ['==', rn, 0], [progn, ['call-void', "rt_acr_desc_release", target], [ret, -1]]],
                    [
                        'let',
                        [[mlk, i64, ['+', target, 64]], [status, i64, 0]],
                        [store, i64, ['i64->ptr', rn], 8, target_lid],
                        [store, i64, ['i64->ptr', rn], 16, remote_pid],
                        [store, i64, ['i64->ptr', rn], 24, watcher_node],
                        [store, i64, ['i64->ptr', rn], 32, watcher_lid],
                        [store, i64, ['i64->ptr', rn], 40, ref],
                        [store, i64, ['i64->ptr', rn], 48, conn],
                        [store, i64, ['i64->ptr', rn], 56, 0],
                        ['call-void', "rt_spin_lock", mlk],
                        [
                            'if',
                            ['!=', ['load-acq', i64, ['i64->ptr', target], 88], 0],
                            [
                                'let',
                                [
                                    [rlk, i64, ['sym-addr', "acr_rwatch_lock"]],
                                    [rhd, i64, ['sym-addr', "acr_rwatch_head"]],
                                    [dup, i64, 0]
                                ],
                                ['call-void', "rt_spin_lock", rlk],
                                [
                                    'let',
                                    [[cur, i64, [load, i64, ['i64->ptr', rhd], 0]]],
                                    [
                                        while,
                                        ['!=', cur, 0],
                                        [
                                            'let',
                                            [[cp, ptr, ['i64->ptr', cur]]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', [load, i64, cp, 24], watcher_node],
                                                    ['==', [load, i64, cp, 32], watcher_lid],
                                                    ['==', [load, i64, cp, 40], ref]
                                                ],
                                                [progn, ['set!', dup, 1], [break]]
                                            ]
                                        ],
                                        ['set!', cur, [load, i64, ['i64->ptr', cur], 0]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', dup, 0],
                                    ['set!', status, 2],
                                    [
                                        'let',
                                        [
                                            [gcnt, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0]],
                                            [ccnt, i64, [load, i64, ['i64->ptr', conn], 32]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['>=', ccnt, 4096], ['>=', gcnt, 16384]],
                                            ['set!', status, -1],
                                            [
                                                progn,
                                                [xadd, i64, ['i64->ptr', conn], 16, 1],
                                                [store, i64, ['i64->ptr', conn], 32, ['+', ccnt, 1]],
                                                [store, i64, ['i64->ptr', rn], 0, [load, i64, ['i64->ptr', rhd], 0]],
                                                ['store-rel', i64, ['i64->ptr', rhd], 0, rn],
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0, 1],
                                                ['set!', status, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                ['call-void', "rt_spin_unlock", rlk]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", mlk],
                        ['call-void', "rt_acr_desc_release", target],
                        ['if', ['!=', status, 1], ['call-void', "rt_acr_rwatch_free", rn]],
                        [ret, status]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rwatch_remove",
            [[conn, i64], [target_lid, i64], [watcher_node, i64], [watcher_lid, i64], [ref, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['==', conn, 0],
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0], 0]
                ],
                [ret]
            ],
            [
                'let',
                [
                    [rlk, i64, ['sym-addr', "acr_rwatch_lock"]],
                    [rhd, i64, ['sym-addr', "acr_rwatch_head"]],
                    [found, i64, 0]
                ],
                ['call-void', "rt_spin_lock", rlk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', rhd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [cp, ptr, ['i64->ptr', cur]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', [load, i64, cp, 48], conn],
                                    ['==', [load, i64, cp, 8], target_lid],
                                    ['==', [load, i64, cp, 24], watcher_node],
                                    ['==', [load, i64, cp, 32], watcher_lid],
                                    ['==', [load, i64, cp, 40], ref]
                                ],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', rhd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    [store, i64, ['i64->ptr', conn], 32, ['-', [load, i64, ['i64->ptr', conn], 32], 1]],
                                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0, -1],
                                    ['set!', found, cur],
                                    [break]
                                ]
                            ],
                            ['set!', prev, cur],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", rlk],
                [
                    'if',
                    ['!=', found, 0],
                    [progn, ['call-void', "rt_acr_rwatch_free", found], ['call-void', "rt_acr_conn_release", conn]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_rwatch_purge_conn",
            [[conn, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['==', conn, 0],
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0], 0]
                ],
                [ret]
            ],
            [
                'let',
                [
                    [rlk, i64, ['sym-addr', "acr_rwatch_lock"]],
                    [rhd, i64, ['sym-addr', "acr_rwatch_head"]],
                    [detached, i64, 0],
                    [removed, i64, 0]
                ],
                ['call-void', "rt_spin_lock", rlk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', rhd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', cur], 48], conn],
                                [
                                    progn,
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', rhd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    [store, i64, ['i64->ptr', cur], 0, detached],
                                    ['set!', detached, cur],
                                    ['set!', removed, ['+', removed, 1]]
                                ],
                                ['set!', prev, cur]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                [
                    'if',
                    ['>', removed, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', conn], 32, ['-', [load, i64, ['i64->ptr', conn], 32], removed]],
                        [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0, ['-', 0, removed]]
                    ]
                ],
                ['call-void', "rt_spin_unlock", rlk],
                [
                    'let',
                    [[c, i64, detached]],
                    [
                        while,
                        ['!=', c, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', c], 0]]],
                            ['call-void', "rt_acr_rwatch_free", c],
                            ['call-void', "rt_acr_conn_release", conn],
                            ['set!', c, nxt]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect the reaper notification and outgoing demonitor routines.
% local
xa_acr_links_remote_watch_exit() ->
    [
        [
            routine,
            "rt_acr_rwatch_on_exit",
            [[target_lid, i64], [is_err, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [rlk, i64, ['sym-addr', "acr_rwatch_lock"]],
                    [rhd, i64, ['sym-addr', "acr_rwatch_head"]],
                    [detached, i64, 0],
                    [removed, i64, 0]
                ],
                ['call-void', "rt_spin_lock", rlk],
                [
                    'let',
                    [[cur, i64, [load, i64, ['i64->ptr', rhd], 0]], [prev, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', cur], 8], target_lid],
                                [
                                    'let',
                                    [[cn, i64, [load, i64, ['i64->ptr', cur], 48]]],
                                    [
                                        'if',
                                        ['==', prev, 0],
                                        ['store-rel', i64, ['i64->ptr', rhd], 0, nxt],
                                        [store, i64, ['i64->ptr', prev], 0, nxt]
                                    ],
                                    [
                                        'if',
                                        ['!=', cn, 0],
                                        [store, i64, ['i64->ptr', cn], 32, ['-', [load, i64, ['i64->ptr', cn], 32], 1]]
                                    ],
                                    [store, i64, ['i64->ptr', cur], 0, detached],
                                    ['set!', detached, cur],
                                    ['set!', removed, ['+', removed, 1]]
                                ],
                                ['set!', prev, cur]
                            ],
                            ['set!', cur, nxt]
                        ]
                    ]
                ],
                [
                    'if',
                    ['>', removed, 0],
                    [xadd, i64, ['i64->ptr', ['sym-addr', "acr_rwatch_cnt"]], 0, ['-', 0, removed]]
                ],
                ['call-void', "rt_spin_unlock", rlk],
                [
                    'let',
                    [[c, i64, detached], [rc, i64, ['if', ['==', is_err, 0], 0, 1]]],
                    [
                        while,
                        ['!=', c, 0],
                        [
                            'let*',
                            [
                                [nxt, i64, [load, i64, ['i64->ptr', c], 0]],
                                [rpid, i64, [load, i64, ['i64->ptr', c], 16]],
                                [wl, i64, [load, i64, ['i64->ptr', c], 32]],
                                [ref, i64, [load, i64, ['i64->ptr', c], 40]],
                                [conn, i64, [load, i64, ['i64->ptr', c], 48]]
                            ],
                            ['call-void', "rt_acr_rwatch_free", c],
                            ['call-void', "rt_acr_node_send_down_async", conn, rpid, wl, ref, rc],
                            ['set!', c, nxt]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_demonitor",
            [[ref_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 32],
            [
                'let',
                [[w, i64, ['val->i64', ref_val]]],
                ['if', ['!=', ['and', w, 7], 0], [ret, ['$alien:sym:true']]],
                [
                    'let',
                    [[ref, i64, [sar, w, 3]]],
                    ['if', ['<=', ref, 0], [ret, ['$alien:sym:true']]],
                    ['call-void', "rt_w2p_enter_multicore"],
                    [
                        'let*',
                        [
                            [self_act, i64, [call, "rt_acr_current_actor"]],
                            [my_lid, i64, ['and', [load, i64, ['i64->ptr', self_act], 0], 4294967295]],
                            [node, i64, [call, "rt_acr_rmon_take_node", ref, my_lid]]
                        ],
                        [
                            'if',
                            ['!=', node, 0],
                            [
                                'let*',
                                [
                                    [np, ptr, ['i64->ptr', node]],
                                    [rpid, i64, [load, i64, np, 24]],
                                    [tn, i64, [load, i64, np, 32]],
                                    [cgen, i64, [load, i64, np, 40]],
                                    [wn, i64, [load, i64, np, 48]]
                                ],
                                ['call-void', "rt_acr_rmon_free", node],
                                ['call-void', "rt_acr_node_send_demon_async", rpid, tn, wn, my_lid, ref, cgen]
                            ]
                        ],
                        [ret, ['$alien:sym:true']]
                    ]
                ]
            ]
        ]
    ].

%% Emit the per-word delta pack and relative-word recheck routines for template-delta parked images.
xa_acr_links_dimg_pack() ->
    [
        [
            routine,
            "rt_acr_dimg_pack",
            [[p, i64], [n, i64], [bit0, i64], [d, i64], [ctx, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', d, 0], [ret, 0]],
            [
                'let',
                [[true, i64, [load, i64, ['i64->ptr', ctx], 16]], [i, i64, 0], [q, i64, d]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [idx, i64, ['+', bit0, i]],
                            [sh, i64, ['and', idx, 63]],
                            [room, i64, ['-', 64, sh]],
                            [take, i64, ['if', ['<', ['-', n, i], room], ['-', n, i], room]],
                            [msk, i64, ['if', ['<', take, 64], ['-', [shl, 1, take], 1], -1]],
                            [wo, i64, ['+', true, [shl, [shr, idx, 6], 3]]],
                            [rtw, i64, ['and', [shr, [load, i64, ['i64->ptr', wo], 32], sh], msk]],
                            [raw, i64, ['and', [shr, [load, i64, ['i64->ptr', wo], 80], sh], msk]],
                            [mm, i64, 0],
                            [k, i64, 0],
                            [pp, i64, ['+', p, [shl, i, 3]]],
                            [tp, i64, ['+', ['+', true, 176], [shl, idx, 3]]],
                            [bit, i64, 1]
                        ],
                        [
                            while,
                            ['<=', ['+', k, 4], take],
                            [
                                'let',
                                [[pp_p, ptr, ['i64->ptr', pp]], [tp_p, ptr, ['i64->ptr', tp]]],
                                [
                                    'if',
                                    [
                                        '!=',
                                        [
                                            'or',
                                            [
                                                'or',
                                                ['xor', [load, i64, pp_p, 0], [load, i64, tp_p, 0]],
                                                ['xor', [load, i64, pp_p, 8], [load, i64, tp_p, 8]]
                                            ],
                                            [
                                                'or',
                                                ['xor', [load, i64, pp_p, 16], [load, i64, tp_p, 16]],
                                                ['xor', [load, i64, pp_p, 24], [load, i64, tp_p, 24]]
                                            ]
                                        ],
                                        0
                                    ],
                                    [
                                        progn,
                                        ['if', ['!=', [load, i64, pp_p, 0], [load, i64, tp_p, 0]], ['set!', mm, ['or', mm, bit]]],
                                        ['if', ['!=', [load, i64, pp_p, 8], [load, i64, tp_p, 8]], ['set!', mm, ['or', mm, [shl, bit, 1]]]],
                                        [
                                            'if',
                                            ['!=', [load, i64, pp_p, 16], [load, i64, tp_p, 16]],
                                            ['set!', mm, ['or', mm, [shl, bit, 2]]]
                                        ],
                                        [
                                            'if',
                                            ['!=', [load, i64, pp_p, 24], [load, i64, tp_p, 24]],
                                            ['set!', mm, ['or', mm, [shl, bit, 3]]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', pp, ['+', pp, 32]],
                            ['set!', tp, ['+', tp, 32]],
                            ['set!', bit, [shl, bit, 4]],
                            ['set!', k, ['+', k, 4]]
                        ],
                        [
                            while,
                            ['<', k, take],
                            [
                                'if',
                                ['!=', [load, i64, ['i64->ptr', pp], 0], [load, i64, ['i64->ptr', tp], 0]],
                                ['set!', mm, ['or', mm, bit]]
                            ],
                            ['set!', pp, ['+', pp, 8]],
                            ['set!', tp, ['+', tp, 8]],
                            ['set!', bit, [shl, bit, 1]],
                            ['set!', k, ['+', k, 1]]
                        ],
                        [
                            'if',
                            ['!=', rtw, 0],
                            [
                                'let',
                                [
                                    [otop, i64, [load, i64, ['i64->ptr', ctx], 24]],
                                    [pp0, ptr, ['i64->ptr', ['+', p, [shl, i, 3]]]],
                                    [tp0, ptr, ['i64->ptr', ['+', ['+', true, 176], [shl, idx, 3]]]]
                                ],
                                [
                                    while,
                                    ['!=', rtw, 0],
                                    [
                                        'let*',
                                        [[rk, i64, [ctz, rtw]], [rb, i64, [shl, 1, rk]]],
                                        [
                                            'if',
                                            ['==', [loadx, i64, pp0, rk, 8, 0], ['+', [loadx, i64, tp0, rk, 8, 0], otop]],
                                            ['set!', mm, ['and', mm, ['xor', rb, -1]]],
                                            ['set!', mm, ['or', mm, rb]]
                                        ],
                                        ['set!', rtw, ['and', rtw, ['-', rtw, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', raw, 0],
                            [
                                'let',
                                [
                                    [act, i64, [load, i64, ['i64->ptr', ctx], 32]],
                                    [pp0, ptr, ['i64->ptr', ['+', p, [shl, i, 3]]]],
                                    [tp0, ptr, ['i64->ptr', ['+', ['+', true, 176], [shl, idx, 3]]]]
                                ],
                                [
                                    while,
                                    ['!=', raw, 0],
                                    [
                                        'let*',
                                        [[rk, i64, [ctz, raw]], [rb, i64, [shl, 1, rk]]],
                                        [
                                            'if',
                                            ['==', [loadx, i64, pp0, rk, 8, 0], ['+', [loadx, i64, tp0, rk, 8, 0], act]],
                                            ['set!', mm, ['and', mm, ['xor', rb, -1]]],
                                            ['set!', mm, ['or', mm, rb]]
                                        ],
                                        ['set!', raw, ['and', raw, ['-', raw, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', mm, 0],
                            [
                                'let',
                                [
                                    [bp, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', ctx], 0], [shl, [shr, idx, 6], 3]]]],
                                    [lim, i64, [load, i64, ['i64->ptr', ctx], 8]],
                                    [pp0, ptr, ['i64->ptr', ['+', p, [shl, i, 3]]]]
                                ],
                                [store, i64, bp, 0, ['or', [load, i64, bp, 0], [shl, mm, sh]]],
                                [
                                    while,
                                    ['!=', mm, 0],
                                    ['if', ['u>', ['+', q, 8], lim], [ret, 0]],
                                    [store, i64, ['i64->ptr', q], 0, [loadx, i64, pp0, [ctz, mm], 8, 0]],
                                    ['set!', q, ['+', q, 8]],
                                    ['set!', mm, ['and', mm, ['-', mm, 1]]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, take]]
                    ]
                ],
                [ret, q]
            ]
        ]
    ].

%% Emit the per-word delta unpack and whole-image trial pack for template-delta parked images.
xa_acr_links_dimg_unpack() ->
    [
        [
            routine,
            "rt_acr_dimg_unpack",
            [[p, i64], [n, i64], [bit0, i64], [q0, i64], [ctx, i64], [skipz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[true, i64, [load, i64, ['i64->ptr', ctx], 16]], [i, i64, 0], [q, i64, q0]],
                [
                    'if',
                    ['==', skipz, 0],
                    [
                        'if',
                        ['>=', n, 16],
                        [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', ['+', true, 176], [shl, bit0, 3]]], [shl, n, 3]],
                        [
                            'let',
                            [[dst, i64, p], [src, i64, ['+', ['+', true, 176], [shl, bit0, 3]]], ['rem', i64, n]],
                            [
                                while,
                                ['>=', 'rem', 4],
                                [
                                    'let',
                                    [[dp, ptr, ['i64->ptr', dst]], [sp, ptr, ['i64->ptr', src]]],
                                    [store, i64, dp, 0, [load, i64, sp, 0]],
                                    [store, i64, dp, 8, [load, i64, sp, 8]],
                                    [store, i64, dp, 16, [load, i64, sp, 16]],
                                    [store, i64, dp, 24, [load, i64, sp, 24]]
                                ],
                                ['set!', dst, ['+', dst, 32]],
                                ['set!', src, ['+', src, 32]],
                                ['set!', 'rem', ['-', 'rem', 4]]
                            ],
                            [
                                while,
                                ['>', 'rem', 0],
                                [store, i64, ['i64->ptr', dst], 0, [load, i64, ['i64->ptr', src], 0]],
                                ['set!', dst, ['+', dst, 8]],
                                ['set!', src, ['+', src, 8]],
                                ['set!', 'rem', ['-', 'rem', 1]]
                            ]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [idx, i64, ['+', bit0, i]],
                            [sh, i64, ['and', idx, 63]],
                            [room, i64, ['-', 64, sh]],
                            [take, i64, ['if', ['<', ['-', n, i], room], ['-', n, i], room]],
                            [msk, i64, ['if', ['<', take, 64], ['-', [shl, 1, take], 1], -1]],
                            [widx, i64, [shl, [shr, idx, 6], 3]],
                            [wo, i64, ['+', true, widx]],
                            [
                                bw,
                                i64,
                                [
                                    'and',
                                    [shr, [load, i64, ['i64->ptr', ['+', [load, i64, ['i64->ptr', ctx], 0], widx]], 0], sh],
                                    msk
                                ]
                            ],
                            [nbw, i64, ['xor', bw, -1]],
                            [rtw, i64, ['and', ['and', [shr, [load, i64, ['i64->ptr', wo], 32], sh], msk], nbw]],
                            [raw, i64, ['and', ['and', [shr, [load, i64, ['i64->ptr', wo], 80], sh], msk], nbw]],
                            [pp, ptr, ['i64->ptr', ['+', p, [shl, i, 3]]]],
                            [tp, ptr, ['i64->ptr', ['+', ['+', true, 176], [shl, idx, 3]]]]
                        ],
                        [
                            'if',
                            ['!=', skipz, 0],
                            [
                                'let',
                                [[nzw, i64, ['and', ['and', [shr, [load, i64, ['i64->ptr', wo], 128], sh], msk], nbw]]],
                                [
                                    while,
                                    ['!=', nzw, 0],
                                    [
                                        'let',
                                        [[k, i64, [ctz, nzw]]],
                                        [storex, i64, pp, k, 8, 0, [loadx, i64, tp, k, 8, 0]],
                                        ['set!', nzw, ['and', nzw, ['-', nzw, 1]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['or', ['or', rtw, raw], bw], 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', rtw, 0],
                                    [
                                        'let',
                                        [[otop, i64, [load, i64, ['i64->ptr', ctx], 24]]],
                                        [
                                            while,
                                            ['!=', rtw, 0],
                                            [
                                                'let',
                                                [[k, i64, [ctz, rtw]]],
                                                [storex, i64, pp, k, 8, 0, ['+', [loadx, i64, tp, k, 8, 0], otop]],
                                                ['set!', rtw, ['and', rtw, ['-', rtw, 1]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', raw, 0],
                                    [
                                        'let',
                                        [[act, i64, [load, i64, ['i64->ptr', ctx], 32]]],
                                        [
                                            while,
                                            ['!=', raw, 0],
                                            [
                                                'let',
                                                [[k, i64, [ctz, raw]]],
                                                [storex, i64, pp, k, 8, 0, ['+', [loadx, i64, tp, k, 8, 0], act]],
                                                ['set!', raw, ['and', raw, ['-', raw, 1]]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    while,
                                    ['!=', bw, 0],
                                    [storex, i64, pp, [ctz, bw], 8, 0, [load, i64, ['i64->ptr', q], 0]],
                                    ['set!', q, ['+', q, 8]],
                                    ['set!', bw, ['and', bw, ['-', bw, 1]]]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, take]]
                    ]
                ],
                [ret, q]
            ]
        ],
        [
            routine,
            "rt_acr_dimg_try",
            [
                [true, i64],
                [tc, i64],
                [srsp, i64],
                [used, i64],
                [bm, i64],
                [nbw, i64],
                [lim, i64],
                [otop, i64],
                [act, i64]
            ],
            '->',
            [i64],
            [attrs, noguard],
            [memset, ['i64->ptr', bm], [trunc, i8, 0], [shl, nbw, 3]],
            [
                'let',
                [[ctx, i64, ['ptr->i64', [alloca, 40]]]],
                [store, i64, ['i64->ptr', ctx], 0, bm],
                [store, i64, ['i64->ptr', ctx], 8, lim],
                [store, i64, ['i64->ptr', ctx], 16, true],
                [store, i64, ['i64->ptr', ctx], 24, otop],
                [store, i64, ['i64->ptr', ctx], 32, act],
                [
                    'let*',
                    [
                        [q0, i64, [call, "rt_acr_dimg_pack", ['+', tc, 122880], 14, 0, ['+', bm, [shl, nbw, 3]], ctx]],
                        [q1, i64, [call, "rt_acr_dimg_pack", ['+', tc, 8], 63, 14, q0, ctx]],
                        [q2, i64, [call, "rt_acr_dimg_pack", ['+', tc, 63392], 4, 77, q1, ctx]],
                        [q3, i64, [call, "rt_acr_dimg_pack", ['+', tc, 65472], 8, 81, q2, ctx]],
                        [q4, i64, [call, "rt_acr_dimg_pack", ['+', tc, 69632], 21, 89, q3, ctx]]
                    ],
                    [ret, [call, "rt_acr_dimg_pack", srsp, [shr, used, 3], 110, q4, ctx]]
                ]
            ]
        ]
    ].

%% Emit the lock-free fan-in lane of native main's mailbox: green senders on workers push single immediate words onto
%% a Treiber stack instead of contending for main's mailbox lock. Every locked delivery to main first spills the lane
%% into the queue, and main takes the lane under its lock only once the queue is empty. The head word packs the
%% newest node with the lane depth in bits 48..63; nodes are 16 bytes (+0 next, +8 word) from worker magazines
%% (sched TC+127696) refilled from the worker return batch (slot+8) or the shared free stack acr_mlane_free.
xa_acr_links_mlane() ->
    [
        [
            routine,
            "rt_acr_mlane_node",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 127696], 0]]
                ],
                ['if', ['==', slot, 0], [ret, 0]],
                [
                    'let',
                    [[h, i64, [load, i64, ['i64->ptr', slot], 0]]],
                    [
                        'if',
                        ['==', h, 0],
                        [
                            progn,
                            ['set!', h, [load, i64, ['i64->ptr', slot], 8]],
                            [
                                'if',
                                ['!=', h, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', slot], 8, 0],
                                    [store, i64, ['i64->ptr', slot], 16, 0],
                                    [store, i64, ['i64->ptr', slot], 24, 0]
                                ],
                                ['set!', h, [xchg, i64, ['i64->ptr', ['sym-addr', "acr_mlane_free"]], 0, 0]]
                            ],
                            [
                                'if',
                                ['==', h, 0],
                                [
                                    'let',
                                    [[m, i64, [sys, mmap, 0, 65536, 3, 34, -1, 0]], [i, i64, 1]],
                                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                                    [
                                        while,
                                        ['<', i, 4096],
                                        [
                                            store,
                                            i64,
                                            ['i64->ptr', ['+', m, [shl, i, 4]]],
                                            0,
                                            ['if', ['<', i, 4095], ['+', m, [shl, ['+', i, 1], 4]], 0]
                                        ],
                                        ['set!', i, ['+', i, 1]]
                                    ],
                                    [store, i64, ['i64->ptr', m], 0, ['+', m, 16]],
                                    ['set!', h, m]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', h], 0]],
                    [ret, h]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_free_chain",
            [[first, i64], [last, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[fp, i64, ['sym-addr', "acr_mlane_free"]], [done, i64, 0]],
                [
                    while,
                    ['==', done, 0],
                    [
                        'let',
                        [[old, i64, ['load-acq', i64, ['i64->ptr', fp], 0]]],
                        [store, i64, ['i64->ptr', last], 0, old],
                        [
                            'let-mv',
                            [['_seen', i64], [ok, b1]],
                            [cas, i64, ['i64->ptr', fp], 0, old, first],
                            ['if', ok, ['set!', done, 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_push",
            [[act, i64], [word, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [impl, ['acr-lib', [ret, 0]]],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0], [ret, 0]],
            [
                'let*',
                [
                    [mcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_mbox"]], 0]],
                    [hp, i64, ['sym-addr', "acr_mlane_head"]],
                    [h, i64, ['load-acq', i64, ['i64->ptr', hp], 0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', mcap, 65536],
                        [
                            '>=',
                            [
                                '+',
                                [
                                    '+',
                                    ['+', [shr, h, 48], ['load-acq', i64, ['i64->ptr', act], 168]],
                                    ['load-acq', i64, ['i64->ptr', act], 224]
                                ],
                                8192
                            ],
                            mcap
                        ]
                    ],
                    [ret, 0]
                ],
                [
                    'if',
                    ['>=', [shr, h, 48], 64],
                    [
                        'let',
                        [[mlk, i64, ['+', act, 64]]],
                        [
                            'if',
                            ['==', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0],
                            [
                                'let',
                                [[sr, i64, [call, "rt_acr_mlane_spill_locked", act]]],
                                ['store-rel', i64, ['i64->ptr', mlk], 0, 0],
                                ['if', ['<', sr, 0], [ret, 0]],
                                ['set!', h, ['load-acq', i64, ['i64->ptr', hp], 0]]
                            ]
                        ]
                    ]
                ],
                ['if', ['>=', [shr, h, 48], 4096], [ret, 0]],
                [
                    'let',
                    [[n, i64, [call, "rt_acr_mlane_node"]], [done, i64, 0]],
                    ['if', ['==', n, 0], [ret, 0]],
                    [store, i64, ['i64->ptr', n], 8, word],
                    [
                        while,
                        ['==', done, 0],
                        [store, i64, ['i64->ptr', n], 0, ['and', h, 281474976710655]],
                        [
                            'let-mv',
                            [[seen, i64], [ok, b1]],
                            [cas, i64, ['i64->ptr', hp], 0, h, ['or', n, [shl, ['+', [shr, h, 48], 1], 48]]],
                            [
                                'if',
                                ok,
                                ['set!', done, 1],
                                [
                                    progn,
                                    ['set!', h, seen],
                                    [
                                        'if',
                                        ['>=', [shr, h, 48], 4096],
                                        [
                                            'let',
                                            [[slot, i64, [call, "rt_acr_mag_slot", 127696]]],
                                            [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', slot], 0]],
                                            [store, i64, ['i64->ptr', slot], 0, n],
                                            [ret, 0]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['==', h, 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 120], 0]],
                        [
                            progn,
                            [xadd, i64, ['i64->ptr', act], 152, 1],
                            ['sys-void', futex, ['+', act, 152], 129, 1, 0, 0, 0]
                        ]
                    ],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "acr_wake_stats"]], 0], 1],
                        ['call-void', "rt_acr_wake_stat_k", 6]
                    ],
                    [ret, 1]
                ]
            ]
        ]
    ].

%% Emit lock-free per-green-actor immediate fan-in lane (act+152) and worker return-batch helpers.
% local
xa_acr_links_glane_routines() ->
    [
        [
            routine,
            "rt_acr_mlane_ret_one",
            [[node, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 127696], 0]]
                ],
                ['if', ['==', slot, 0], [progn, ['call-void', "rt_acr_mlane_free_chain", node, node], [ret]]],
                [
                    'let',
                    [
                        [hd, i64, [load, i64, ['i64->ptr', slot], 8]],
                        [cnt, i64, ['+', [load, i64, ['i64->ptr', slot], 24], 1]]
                    ],
                    [store, i64, ['i64->ptr', node], 0, hd],
                    [store, i64, ['i64->ptr', slot], 8, node],
                    ['if', ['==', hd, 0], [store, i64, ['i64->ptr', slot], 16, node]],
                    [
                        'if',
                        ['>=', cnt, 256],
                        [
                            'let',
                            [[tl, i64, [load, i64, ['i64->ptr', slot], 16]]],
                            [store, i64, ['i64->ptr', slot], 8, 0],
                            [store, i64, ['i64->ptr', slot], 16, 0],
                            [store, i64, ['i64->ptr', slot], 24, 0],
                            ['call-void', "rt_acr_mlane_free_chain", node, tl]
                        ],
                        [store, i64, ['i64->ptr', slot], 24, cnt]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_mlane_free_list",
            [[first, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', first, 0], [ret]],
            [
                'let',
                [[p, i64, first], [last, i64, first]],
                [while, ['!=', p, 0], ['set!', last, p], ['set!', p, [load, i64, ['i64->ptr', p], 0]]],
                ['call-void', "rt_acr_mlane_free_chain", first, last]
            ]
        ],
        [
            routine,
            "rt_acr_glane_wake",
            [[act, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [mlk, i64, ['+', act, 64]],
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [cur_w, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [w, i64, 0],
                    [need_wake, i64, 0],
                    [wake_peer, i64, 0]
                ],
                ['if', ['!=', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0], ['call-void', "rt_spin_lock", mlk]],
                [
                    'if',
                    [
                        'and',
                        ['!=', [load, i64, ['i64->ptr', act], 88], 0],
                        ['==', ['load-acq', i64, ['i64->ptr', act], 16], 4],
                        ['!=', warr, 0]
                    ],
                    [
                        'let',
                        [[widx, i64, ['load-acq', i64, ['i64->ptr', act], 8]]],
                        [
                            'if',
                            [
                                'and',
                                ['>=', widx, 0],
                                ['==', ['load-acq', i64, ['i64->ptr', act], 128], 0],
                                ['==', ['load-acq', i64, ['i64->ptr', act], 144], 0],
                                ['==', ['load-acq', i64, ['i64->ptr', act], 16], 4],
                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0]
                            ],
                            [
                                'let*',
                                [[tw, i64, ['+', warr, ['*', widx, 192]]], [tstc, i64, ['load-acq', i64, ['i64->ptr', tw], 48]]],
                                [
                                    'if',
                                    ['!=', tstc, 0],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', act], 16, 0],
                                        [store, i64, ['i64->ptr', act], 128, 0],
                                        [
                                            'let',
                                            [[ir, i64, [call, "rt_acr_inbox_push", tw, act, 0]]],
                                            ['store-rel', i64, ['i64->ptr', mlk], 0, 0],
                                            ['call-void', "rt_acr_inbox_wake", tw, ir],
                                            [ret]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            while,
                            ['>=', widx, 0],
                            ['set!', w, ['+', warr, ['*', widx, 192]]],
                            ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]],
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
                                            ['==', [load, i64, ['i64->ptr', act], 16], 4],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['!=', [load, i64, ['i64->ptr', act], 144], 0],
                                                    ['call-void', "rt_acr_timer_remove_locked", w, act]
                                                ],
                                                [store, i64, ['i64->ptr', act], 16, 0],
                                                [store, i64, ['i64->ptr', act], 128, 0],
                                                ['call-void', "rt_acr_runq_push_locked", w, act],
                                                ['set!', wake_peer, 1],
                                                ['if', ['!=', w, cur_w], ['set!', need_wake, [call, "rt_acr_claim_worker_wake_ex", w]]]
                                            ]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', w], 0, 0],
                                        [break]
                                    ],
                                    [progn, ['store-rel', i64, ['i64->ptr', w], 0, 0], ['set!', widx, widx2]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', mlk], 0, 0],
                ['if', ['!=', need_wake, 0], ['call-void', "rt_acr_signal_worker", w, need_wake]],
                [
                    'if',
                    ['and', ['!=', wake_peer, 0], ['==', need_wake, 0]],
                    ['call-void', "rt_acr_wake_sleeping_peer", w]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_glane_push",
            [[act, i64], [word, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [impl, ['acr-lib', [ret, 0]]],
            [
                'let*',
                [
                    [mcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_mbox"]], 0]],
                    [hp, i64, ['+', act, 152]],
                    [h, i64, ['load-acq', i64, ['i64->ptr', hp], 0]]
                ],
                ['if', ['!=', ['and', h, 1], 0], [ret, -3]],
                ['if', ['or', ['==', ['and', h, 2], 0], ['<', mcap, 65536], ['>=', [shr, h, 48], 4096]], [ret, 0]],
                [
                    'let',
                    [[dm, i64, ['+', [shr, h, 48], ['load-acq', i64, ['i64->ptr', act], 168]]]],
                    [
                        'if',
                        ['>=', ['+', dm, 12288], mcap],
                        [
                            'let',
                            [
                                [
                                    plen,
                                    i64,
                                    [
                                        'if',
                                        ['==', ['load-acq', i64, ['i64->ptr', act], 112], 0],
                                        ['load-acq', i64, ['i64->ptr', act], 224],
                                        0
                                    ]
                                ]
                            ],
                            ['if', ['>=', ['+', ['+', dm, plen], 8192], mcap], [ret, 0]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                        [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 127696], 0]],
                        [n, i64, ['if', ['!=', slot, 0], [load, i64, ['i64->ptr', slot], 0], 0]],
                        [done, i64, 0]
                    ],
                    [
                        'if',
                        ['!=', n, 0],
                        [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', n], 0]],
                        ['set!', n, [call, "rt_acr_mlane_node"]]
                    ],
                    ['if', ['==', n, 0], [ret, 0]],
                    [store, i64, ['i64->ptr', n], 8, word],
                    [
                        while,
                        ['==', done, 0],
                        [
                            'if',
                            ['!=', ['and', h, 3], 2],
                            [
                                progn,
                                [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', slot], 0]],
                                [store, i64, ['i64->ptr', slot], 0, n],
                                [ret, ['if', ['!=', ['and', h, 1], 0], -3, 0]]
                            ]
                        ],
                        [
                            'if',
                            ['>=', [shr, h, 48], 4096],
                            [
                                progn,
                                [store, i64, ['i64->ptr', n], 0, [load, i64, ['i64->ptr', slot], 0]],
                                [store, i64, ['i64->ptr', slot], 0, n],
                                [ret, 0]
                            ]
                        ],
                        [store, i64, ['i64->ptr', n], 0, ['and', h, 281474976710652]],
                        [
                            'let-mv',
                            [[seen, i64], [ok, b1]],
                            [cas, i64, ['i64->ptr', hp], 0, h, ['or', ['or', n, 2], [shl, ['+', [shr, h, 48], 1], 48]]],
                            ['if', ok, ['set!', done, 1], [progn, ['spin-hint'], ['set!', h, seen]]]
                        ]
                    ],
                    ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 16], 4], ['call-void', "rt_acr_glane_wake", act]],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_glane_spill_locked",
            [[act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[hp, i64, ['+', act, 152]], [h0, i64, ['load-acq', i64, ['i64->ptr', hp], 0]]],
                ['if', ['or', ['==', [shr, h0, 48], 0], ['!=', ['and', h0, 1], 0]], [ret, 0]],
                [
                    'let',
                    [[c, i64, [xchg, i64, ['i64->ptr', hp], 0, 2]]],
                    ['if', ['==', [shr, c, 48], 0], [ret, 0]],
                    [
                        'let',
                        [
                            [
                                'rem',
                                i64,
                                [
                                    call,
                                    "rt_acr_mlane_append_chain",
                                    act,
                                    [call, "rt_acr_mlane_reverse", ['and', c, 281474976710652]]
                                ]
                            ]
                        ],
                        ['if', ['!=', 'rem', 0], [progn, ['call-void', "rt_acr_mlane_free_list", 'rem'], [ret, -2]]],
                        [ret, 0]
                    ]
                ]
            ]
        ]
    ].

%% Emit batched worker local ID allocation and worker send-target cache helpers.
% local
xa_acr_links_fast_helpers() ->
    [
        [
            routine,
            "rt_acr_alloc_lid",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['>', [load, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], 256],
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0]
                ],
                [
                    'let*',
                    [
                        [mw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                        [slot, i64, ['if', ['!=', mw, 0], ['+', [load, i64, ['i64->ptr', mw], 48], 127552], 0]]
                    ],
                    [
                        'if',
                        ['!=', slot, 0],
                        [
                            'let',
                            [[cur, i64, [load, i64, ['i64->ptr', slot], 0]], ['end', i64, [load, i64, ['i64->ptr', slot], 8]]],
                            ['if', ['<', cur, 'end'], [progn, [store, i64, ['i64->ptr', slot], 0, ['+', cur, 1]], [ret, cur]]],
                            [
                                'let',
                                [[ap, ptr, ['i64->ptr', ['sym-addr', "rt_next_local_id"]]]],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let*',
                                        [[g, i64, ['load-acq', i64, ap, 0]], [base, i64, ['if', ['<', g, 2], 2, g]]],
                                        ['if', ['u>=', base, 4294967230], [break]],
                                        [
                                            'let-mv',
                                            [['_old', i64], [ok, b1]],
                                            [cas, i64, ap, 0, g, ['+', base, 64]],
                                            [
                                                'if',
                                                ok,
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', slot], 0, ['+', base, 1]],
                                                    [store, i64, ['i64->ptr', slot], 8, ['+', base, 64]],
                                                    [ret, base]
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
            [tailcall, "rt_w2p_alloc_local_id"]
        ],
        [
            routine,
            "rt_acr_wsc_set",
            [[w, i64], [act, i64], [lid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [stc, i64, [load, i64, ['i64->ptr', w], 48]],
                    [old, i64, [load, i64, ['i64->ptr', ['+', stc, 127536]], 0]]
                ],
                ['if', ['==', old, act], [progn, ['call-void', "rt_acr_desc_release", act], [ret]]],
                [store, i64, ['i64->ptr', ['+', stc, 127536]], 0, act],
                [store, i64, ['i64->ptr', ['+', stc, 127544]], 0, lid],
                ['if', ['!=', old, 0], ['call-void', "rt_acr_desc_release", old]]
            ]
        ],
        [
            routine,
            "rt_acr_wsc_clear",
            [[stc, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[old, i64, [load, i64, ['i64->ptr', ['+', stc, 127536]], 0]]],
                [
                    'if',
                    ['!=', old, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', stc, 127536]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', stc, 127544]], 0, 0],
                        ['call-void', "rt_acr_desc_release", old]
                    ]
                ]
            ]
        ]
    ].

%% Emit zero-GC scheduler-side direct park evacuation for small pid/pair-only nurseries (inverse of park_heap_direct).
% local
xa_acr_links_park_direct() ->
    [
        [
            routine,
            "rt_acr_nursery_direct_p",
            [[tc, i64], [cns, i64], [used, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', used, 0], ['>', used, 128], ['!=', ['and', used, 7], 0]], [ret, 0]],
            [
                'let',
                [[tp, ptr, ['i64->ptr', tc]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, tp, 40], 0],
                        ['!=', [load, i64, tp, 64], 0],
                        ['!=', [load, i64, tp, 72], 0],
                        ['!=', [load, i64, tp, 96], 0],
                        ['!=', [load, i64, tp, 104], 0],
                        ['!=', [load, i64, tp, 112], 0],
                        ['!=', [load, i64, tp, 128], 0],
                        ['!=', [load, i64, tp, 200], 0],
                        ['==', [load, i64, tp, 272], 0],
                        ['!=', [load, i64, tp, 280], 0],
                        ['!=', [load, i64, tp, 320], 0],
                        ['!=', [load, i64, tp, 400], 0],
                        ['!=', [load, i64, tp, 480], 0],
                        ['!=', [load, i64, tp, 65496], 0],
                        ['!=', [load, i64, tp, 69648], 0],
                        ['!=', [load, i64, tp, 69720], 0],
                        ['!=', [load, i64, tp, 70056], 0],
                        ['!=', [load, i64, tp, 73696], 0],
                        ['!=', [load, i64, tp, 73704], 0]
                    ],
                    [ret, 0]
                ]
            ],
            [
                'let',
                [[p, i64, cns], ['end', i64, ['+', cns, used]]],
                [
                    while,
                    ['u<', p, 'end'],
                    [
                        'let',
                        [[h, i64, [load, i64, ['i64->ptr', p], 0]]],
                        [
                            'if',
                            ['==', h, 4168],
                            ['set!', p, ['+', p, 16]],
                            ['if', ['==', h, 6152], ['set!', p, ['+', p, 24]], [ret, 0]]
                        ]
                    ]
                ],
                [ret, ['if', ['==', p, 'end'], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_park_evac_direct",
            [[act, i64], [atc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stk, i64, [load, i64, ['i64->ptr', act], 40]],
                    [ssz, i64, [load, i64, ['i64->ptr', act], 48]],
                    [srsp, i64, [load, i64, ['i64->ptr', act], 24]],
                    [top, i64, ['+', ['+', stk, ssz], 2560]],
                    [cns, i64, ['+', top, 896]],
                    [nsz, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nursery_bytes"]], 0]],
                    [x64, i64, ['if', ['==', ['arch-id'], 0], 1, 0]]
                ],
                ['if', ['or', ['==', stk, 0], ['==', srsp, 0], ['==', atc, ['+', stk, ssz]]], [ret, 0]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', atc], 16], cns],
                        ['!=', [load, i64, ['i64->ptr', atc], 24], ['+', cns, nsz]],
                        ['!=', [load, i64, ['i64->ptr', atc], 120], ['+', cns, nsz]],
                        ['!=', [load, i64, ['i64->ptr', atc], 136], 512]
                    ],
                    [ret, 0]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', atc], 344], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 352], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 360], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 376], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 384], 0],
                        ['!=', [load, i64, ['i64->ptr', atc], 392], 0]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [[sv, i64, [load, i64, ['i64->ptr', ['+', atc, 122920]], 0]]],
                    ['if', ['or', ['u<', sv, srsp], ['u>', ['+', sv, 48], top]], [ret, 0]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [load, i64, ['i64->ptr', sv], 0], 0],
                            ['!=', [load, i64, ['i64->ptr', sv], 8], 0],
                            ['!=', [load, i64, ['i64->ptr', sv], 16], 0],
                            ['!=', [load, i64, ['i64->ptr', sv], 24], 0],
                            ['!=', [load, i64, ['i64->ptr', sv], 32], 0],
                            ['!=', [load, i64, ['i64->ptr', sv], 40], 0]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    'let*',
                    [
                        [hp_off, i64, ['if', ['!=', x64, 0], 24, 80]],
                        [saved_hp, i64, [load, i64, ['i64->ptr', ['+', srsp, hp_off]], 0]],
                        [hlen, i64, ['-', saved_hp, cns]],
                        [stk_u, i64, ['-', top, srsp]]
                    ],
                    [
                        'if',
                        ['or', ['<=', stk_u, 0], ['>', ['+', 96, stk_u], 2048], ['!=', ['and', stk_u, 7], 0]],
                        [ret, 0]
                    ],
                    ['if', ['==', [call, "rt_acr_nursery_direct_p", atc, cns, hlen], 0], [ret, 0]],
                    [
                        'let*',
                        [
                            [soff, i64, ['+', 64, ['and', ['+', hlen, 15], -16]]],
                            [hkey, i64, ['+', [shl, stk_u, 16], hlen]],
                            [hc, i64, [call, "rt_acr_dimg_hint", hkey, 32]],
                            [
                                cls,
                                i64,
                                [
                                    'if',
                                    ['<', hc, 32],
                                    hc,
                                    [shr, ['-', ['+', ['+', soff, [call, "rt_acr_park_snap_bytes", atc]], stk_u], 1], 6]
                                ]
                            ],
                            [blk, i64, ['if', ['<=', cls, 31], [call, "rt_acr_cblk_alloc", cls], 0]]
                        ],
                        ['if', ['==', blk, 0], [ret, 0]],
                        [
                            'if',
                            ['>', hlen, 0],
                            [
                                'let*',
                                [
                                    [hb, i64, ['+', blk, 64]],
                                    [delta, i64, ['-', hb, cns]],
                                    [rs, i64, ['+', srsp, ['if', ['!=', x64, 0], 0, 16]]],
                                    [fp, i64, [load, i64, ['i64->ptr', ['+', srsp, ['if', ['!=', x64, 0], 40, 0]]], 0]]
                                ],
                                [memcpy, ['i64->ptr', hb], ['i64->ptr', cns], hlen],
                                [
                                    'call-void',
                                    "rt_acr_rebase_range",
                                    rs,
                                    ['+', rs, ['if', ['!=', x64, 0], 16, 32]],
                                    cns,
                                    hlen,
                                    delta
                                ],
                                [
                                    'if',
                                    ['!=', x64, 0],
                                    ['call-void', "rt_acr_rebase_range", ['+', srsp, 32], ['+', srsp, 40], cns, hlen, delta]
                                ],
                                [
                                    while,
                                    ['and', ['!=', fp, 0], ['==', ['and', fp, 7], 0]],
                                    [
                                        'let',
                                        [[n, i64, [load, i64, ['i64->ptr', ['-', fp, 8]], 0]]],
                                        [
                                            'if',
                                            ['and', ['>', n, 0], ['<', n, 65536]],
                                            [
                                                'call-void',
                                                "rt_acr_rebase_range",
                                                ['-', fp, [shl, ['+', n, 1], 3]],
                                                ['-', fp, 8],
                                                cns,
                                                hlen,
                                                delta
                                            ]
                                        ]
                                    ],
                                    ['set!', fp, [load, i64, ['i64->ptr', fp], 0]]
                                ],
                                ['call-void', "rt_acr_rebase_range", ['+', atc, 232], ['+', atc, 264], cns, hlen, delta],
                                ['call-void', "rt_acr_rebase_range", ['+', atc, 65480], ['+', atc, 65488], cns, hlen, delta],
                                ['call-void', "rt_acr_rebase_range", ['+', atc, 69744], ['+', atc, 69800], cns, hlen, delta],
                                ['call-void', "rt_acr_rebase_pairs", hb, ['+', hb, hlen], cns, hlen, delta],
                                [store, i64, ['i64->ptr', ['+', srsp, hp_off]], 0, cns]
                            ]
                        ],
                        [store, i64, ['i64->ptr', blk], 0, cls],
                        [store, i64, ['i64->ptr', blk], 8, 0],
                        [store, i64, ['i64->ptr', blk], 16, hlen],
                        [store, i64, ['i64->ptr', blk], 24, 0],
                        [store, i64, ['i64->ptr', blk], 56, ['or', hkey, ['if', ['<', hc, 32], [shl, 1, 40], 0]]],
                        [store, i64, ['i64->ptr', act], 248, blk],
                        [ret, blk]
                    ]
                ]
            ]
        ]
    ].

%% Emit frameless leaf local green immediate delivery and dTLB-clean recv-match stash helpers.
% local
xa_acr_links_fast_msg() ->
    [[routine, "rt_acr_deliver_imm_wake", [[cur_w, i64], [mlk, i64], [old_rn, i64]], '->', [i64], [attrs, noguard], ['if', ['!=', old_rn, 0], [progn, xa_acr_cl_push_pub_form(cur_w, old_rn, nil), ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['call-void', "rt_acr_wake_sleeping_peer", cur_w], [ret, 1]]], ['call-void', "rt_acr_signal_sleeping_peer", cur_w], [ret, 1]], [routine, "rt_acr_deliver_imm_fast", [[act, i64], [payload, i64], [cur_w, i64]], '->', [i64], [attrs, noguard], ['if', ['or', ['==', cur_w, 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_glane_any"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0], ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_max_mbox"]], 0], 1], ['!=', [load, i64, ['i64->ptr', cur_w], 80], 0], ['!=', ['load-acq', i64, ['i64->ptr', cur_w], 8], 0]], [tailcall, "rt_acr_deliver_msg", act, payload, 1]], ['let', [[cl_em0, i64, 0]], xa_acr_cl_owner_empty_form(cur_w, cl_em0), ['if', ['==', cl_em0, 0], [tailcall, "rt_acr_deliver_msg", act, payload, 1]]], ['let', [[mlk, i64, ['+', act, 64]]], ['if', ['!=', [xchg, i64, ['i64->ptr', mlk], 0, 1], 0], [tailcall, "rt_acr_deliver_msg", act, payload, 1]], ['let', [[btc, i64, [load, i64, ['i64->ptr', act], 32]]], ['if', ['or', ['==', [load, i64, ['i64->ptr', act], 88], 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 16], 4], ['!=', [load, i64, ['i64->ptr', act], 168], 0], ['and', ['==', ['load-acq', i64, ['i64->ptr', act], 112], 0], ['!=', ['load-acq', i64, ['i64->ptr', act], 224], 0]], ['!=', [load, i64, ['i64->ptr', act], 144], 0], ['==', [load, i64, ['i64->ptr', act], 128], -2], ['!=', ['load-acq', i64, ['i64->ptr', act], 8], [load, i64, ['i64->ptr', cur_w], 72]], ['!=', ['load-acq', i64, ['i64->ptr', act], 152], 0], ['==', btc, 0], ['==', [load, i64, ['i64->ptr', act], 24], 0], ['!=', [load, i64, ['i64->ptr', act], 248], 0], ['!=', [load, i64, ['i64->ptr', ['+', btc, 122960]], 0], 0]], [progn, ['store-rel', i64, ['i64->ptr', mlk], 0, 0], [tailcall, "rt_acr_deliver_msg", act, payload, 1]]], [store, i64, ['i64->ptr', act], 16, 0], [store, i64, ['i64->ptr', ['+', btc, 122960]], 0, ['xor', payload, 3]], ['let', [[old_rn, i64, [xchg, i64, ['i64->ptr', cur_w], 80, act]]], ['if', ['!=', old_rn, 0], [tailcall, "rt_acr_deliver_imm_wake", cur_w, mlk, old_rn]], ['let', [[wake_i, i64, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0]], 1, 0]]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['!=', wake_i, 0], [tailcall, "rt_acr_deliver_imm_wake", cur_w, 0, 0]], [ret, 1]]]]]], [routine, "rt_acr_recv_stash_take", nil, '->', [val], [attrs, noguard], ['if', ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]], [tailcall, "rt_w2p_sb_cap_err_val"]], ['if', ['==', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122968]], 0], 0], [ret, [nil]]], ['let', [[st, val, ['tc-load', 'root-stash']]], ['tc-store', 'root-stash', [nil]], [ret, ['if', ['==', ['val->i64', st], 0], [nil], st]]]], [routine, "rt_acr_recv_stash_put", [[lst, val]], '->', [val], [attrs, noguard], ['if', ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 32], 0]], [tailcall, "rt_w2p_sb_cap_err_val"]], ['let', [[tc, i64, ['tc-load', base]]], ['if', ['!=', ['val->i64', lst], 7], [progn, ['if', ['!=', ['and', ['val->i64', lst], 7], 1], [tailcall, "rt_w2p_err_type_val"]], [store, i64, ['i64->ptr', ['+', tc, 122968]], 0, 1], ['let', [[ad, i64, ['tc-load', 'arena-depth']]], ['if', ['>', ad, 0], ['let', [[obj, i64, ['-', ['val->i64', lst], 1]], [a0, i64, [load, i64, ['i64->ptr', ['+', tc, 63424]], 0]], [cur_hp, i64, ['hp-get']]], ['if', ['and', ['u>=', obj, a0], ['u<', obj, cur_hp]], ['let', [[top, ptr, ['i64->ptr', ['+', ['+', tc, 63424], [shl, ['-', ad, 1], 5]]]]], [store, i64, top, 16, ['or', [load, i64, top, 16], 1]]]]]]]]], ['if', ['!=', [load, i64, ['i64->ptr', ['+', tc, 122968]], 0], 0], ['tc-store', 'root-stash', lst]], [ret, [nil]]]], [routine, "rt_acr_pool_lock", [[lk, i64]], '->', nil, [attrs, noguard], ['let', [[lp, ptr, ['i64->ptr', lk]]], ['if', ['==', [xchg, i64, lp, 0, 1], 0], [ret]], ['let', [[sp, i64, 0]], [while, ['==', 1, 1], [while, ['!=', ['load-acq', i64, lp, 0], 0], ['set!', sp, ['+', sp, 1]], ['if', ['>=', sp, 64], [progn, ['sys-void', sched_yield], ['set!', sp, 0]], ['spin-hint']]], ['if', ['==', [xchg, i64, lp, 0, 1], 0], [ret]]]]]]].

%% Emit native-main actor bootstrap and current-actor lookup (shared by xa-acr-rt-core-routines).
xa_acr_rt_core_main_actor() ->
    [
        [
            routine,
            "rt_acr_no_thp_main",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                impl,
                [
                    'linux-kernel',
                    [store, i64, ['i64->ptr', ['+', ['tc-load', base], 123000]], 0, 1],
                    [
                        'if',
                        [
                            'and',
                            ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                            ['!=', ['tc-load', sandbox], 2]
                        ],
                        [
                            'let*',
                            [
                                [ns, i64, ['tc-load', 'nursery-start']],
                                [rb, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_base"]], 0]],
                                [re, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_nur_rsv_end"]], 0]],
                                [os, i64, ['tc-load', 'old-start']],
                                [oe, i64, ['tc-load', 'old-end']],
                                [as, i64, ['tc-load', 'old-alt-start']],
                                [ae, i64, ['tc-load', 'old-alt-end']]
                            ],
                            [
                                'if',
                                ['and', ['!=', rb, 0], ['==', rb, ns], ['u>', re, rb]],
                                ['sys-void', madvise, rb, ['-', re, rb], 15]
                            ],
                            [
                                'if',
                                ['!=', ['and', as, 1], 0],
                                [
                                    'let*',
                                    [[sb, i64, ['and', as, -2]], [rr, i64, ['-', ae, sb]]],
                                    ['if', ['and', ['!=', os, 0], ['u>', rr, 0]], ['sys-void', madvise, os, rr, 15]],
                                    ['if', ['and', ['!=', sb, 0], ['u>', rr, 0]], ['sys-void', madvise, sb, rr, 15]]
                                ],
                                ['if', ['and', ['!=', os, 0], ['u>', oe, os]], ['sys-void', madvise, os, ['-', oe, os], 15]]
                            ]
                        ]
                    ]
                ],
                [portable, [ret]]
            ]
        ],
        [
            routine,
            "rt_acr_ensure_main",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[mp, i64, ['sym-addr', "acr_main_act"]], [cur, i64, ['load-acq', i64, ['i64->ptr', mp], 0]]],
                ['if', ['!=', cur, 0], [ret, cur]],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_main_lock"]]],
                    ['call-void', "rt_spin_lock", lk],
                    ['set!', cur, ['load-acq', i64, ['i64->ptr', mp], 0]],
                    ['if', ['!=', cur, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, cur]]],
                    [
                        'let',
                        [[act, i64, [call, "rt_acr_desc_alloc"]]],
                        [
                            'if',
                            ['==', act, 0],
                            [progn, ['call-void', "rt_spin_unlock", lk], ['call-void', "rt_gc_oom"], [ret, 0]]
                        ],
                        [
                            'let',
                            [[ap, ptr, ['i64->ptr', act]]],
                            [store, i64, ap, 0, 1],
                            [store, i64, ap, 8, -1],
                            [store, i64, ap, 16, 7],
                            [store, i64, ap, 32, 0],
                            ['store-rel', i64, ap, 88, 1],
                            [store, val, ap, 104, [nil]]
                        ],
                        [
                            'let',
                            [[tk, i64, ['tc-load', 'thread-kind']]],
                            [
                                'if',
                                ['==', ['and', tk, 4294967295], 0],
                                [
                                    'let',
                                    [[nid, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_node_id"]], 0]]],
                                    ['tc-store', 'thread-kind', ['or', [shl, nid, 32], 1]]
                                ]
                            ]
                        ],
                        ['call-void', "rt_acr_tbl_insert", act],
                        ['store-rel', i64, ['i64->ptr', mp], 0, act],
                        ['call-void', "rt_spin_unlock", lk],
                        ['call-void', "rt_acr_no_thp_main"],
                        [
                            'if',
                            ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_msg_cap"]], 0], 0],
                            [
                                'let*',
                                [
                                    [mdef, i64, ['if', ['==', ['arch-id'], 1], 1024, 4096]],
                                    [
                                        mcap,
                                        i64,
                                        [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_msg_pool_cap"]], 23, mdef, 0, 65536]
                                    ]
                                ],
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_msg_cap"]], 0, ['+', mcap, 1]]
                            ]
                        ],
                        [
                            'if',
                            ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_cap"]], 0], 0],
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
                                ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_old_pool_cap"]], 0, ['+', ocap, 1]]
                            ]
                        ],
                        [ret, act]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_current_actor",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[tc, i64, ['tc-load', base]], [act, i64, [load, i64, ['i64->ptr', ['+', tc, 122888]], 0]]],
                ['if', ['!=', act, 0], [ret, act]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 122896]], 0], 0],
                        [
                            'and',
                            ['!=', ['tc-load', 'thread-kind'], 0],
                            ['!=', ['and', ['tc-load', 'thread-kind'], 4294967295], 1]
                        ]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_msg_not_actor"]], [ret, 0]]
                ],
                [tailcall, "rt_acr_ensure_main"]
            ]
        ]
    ].

%% Emit rt_acr_stpl_alloc with mmap outside acr_stpl_lock so 128..256 workers never convoy on first detach.
xa_acr_links_stpl_alloc() ->
    [
        [
            routine,
            "rt_acr_stpl_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_stpl_lock"]], [r, i64, 0], [drop_m, i64, 0]],
                ['call-void', "rt_acr_pool_lock", lk],
                [
                    'let',
                    [
                        [p, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_ptr"]], 0]],
                        [e, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_end"]], 0]]
                    ],
                    [
                        'if',
                        ['or', ['==', p, 0], ['u>', ['+', p, sz], e]],
                        [
                            'if',
                            ['<', [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_bytes"]], 0], 4194304],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                [
                                    'let',
                                    [[m, i64, [sys, mmap, 0, 65536, 3, 34, -1, 0]]],
                                    ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, 0]],
                                    ['call-void', "rt_acr_pool_lock", lk],
                                    ['set!', p, [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_ptr"]], 0]],
                                    ['set!', e, [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_end"]], 0]],
                                    [
                                        'if',
                                        ['and', ['!=', p, 0], ['u<=', ['+', p, sz], e]],
                                        ['set!', drop_m, m],
                                        [
                                            'if',
                                            ['<', [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_bytes"]], 0], 4194304],
                                            [
                                                progn,
                                                [impl, ['acr-lib', ['call-void', "rt_acr_lib_track", m, 65536]]],
                                                [
                                                    store,
                                                    i64,
                                                    ['i64->ptr', ['sym-addr', "acr_stpl_bytes"]],
                                                    0,
                                                    ['+', [load, i64, ['i64->ptr', ['sym-addr', "acr_stpl_bytes"]], 0], 65536]
                                                ],
                                                ['set!', p, m],
                                                [store, i64, ['i64->ptr', ['sym-addr', "acr_stpl_end"]], 0, ['+', m, 65536]]
                                            ],
                                            [progn, ['set!', drop_m, m], ['set!', p, 0]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', p, 0]
                        ]
                    ],
                    [
                        'if',
                        ['!=', p, 0],
                        [progn, [store, i64, ['i64->ptr', ['sym-addr', "acr_stpl_ptr"]], 0, ['+', p, sz]], ['set!', r, p]]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                ['if', ['!=', drop_m, 0], ['sys-void', munmap, drop_m, 65536]],
                [ret, r]
            ]
        ]
    ].

%% Emit static .data globals for the grown-nursery slab pool, chunk-grow serialization and idle-trim hysteresis.
xa_acr_links_data_ir(Acc) ->
    xa_asm(
        Acc,
        label("acr_slab_growing"),
        quad_data(0),
        label("acr_tcp_growing"),
        quad_data(0),
        label("acr_slab_act"),
        quad_data(0),
        label("acr_slab_trim_seen"),
        quad_data(0),
        label("acr_slab_trim_ns"),
        quad_data(0),
        label("acr_cap_act"),
        quad_data(0),
        label("acr_cap_trim_seen"),
        quad_data(0),
        label("acr_cap_trim_ns"),
        quad_data(0),
        label("acr_nur_pool_lock"),
        quad_data(0),
        label("acr_nur_pool_free"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cnt"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_pool_cap"),
        quad_data(0),
        label("acr_nur_pool_bytes"),
        quad_data(0),
        label("acr_nur_bkt_act"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_seen"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_nur_bkt_ns"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0)
    ).

%% Return the static .data labels emitted by xa-acr-links-data-ir.
xa_acr_links_data_labels() ->
    [
        "acr_slab_growing",
        "acr_tcp_growing",
        "acr_slab_act",
        "acr_slab_trim_seen",
        "acr_slab_trim_ns",
        "acr_cap_act",
        "acr_cap_trim_seen",
        "acr_cap_trim_ns",
        "acr_nur_pool_lock",
        "acr_nur_pool_free",
        "acr_nur_pool_cnt",
        "acr_nur_pool_cap",
        "acr_nur_pool_bytes",
        "acr_nur_bkt_act",
        "acr_nur_bkt_seen",
        "acr_nur_bkt_ns"
    ].

%% Emit grown-nursery pool allocation and release (32K, 64K, 128K, 256K; lock-free worker mags at TC+130176).
% local
xa_acr_links_nur_pool_core() ->
    [
        [
            routine,
            "rt_acr_nur_bucket",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', sz, 32768], [ret, 0]],
            ['if', ['==', sz, 65536], [ret, 1]],
            ['if', ['==', sz, 131072], [ret, 2]],
            ['if', ['==', sz, 262144], [ret, 3]],
            [ret, -1]
        ],
        [
            routine,
            "rt_acr_nur_pool_cap",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_pool_cap"]], 0], 0], [ret, 0]],
            ['if', ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 0], [ret, 0]],
            [
                'let',
                [[bud, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_budget"]], 0]]],
                [ret, ['if', ['<', bud, 33554432], 33554432, ['if', ['>', bud, 268435456], 268435456, bud]]]
            ]
        ],
        [
            routine,
            "rt_acr_nur_pool_reserve",
            [[sz, i64], [cap, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bp, ptr, ['i64->ptr', ['sym-addr', "acr_nur_pool_bytes"]]]],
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
            "rt_acr_nur_alloc",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [b, i64, [call, "rt_acr_nur_bucket", sz]],
                    [cap, i64, ['if', ['>=', b, 0], [call, "rt_acr_nur_pool_cap"], 0]]
                ],
                [
                    'if',
                    ['and', ['>=', b, 0], ['>', cap, 0]],
                    [
                        progn,
                        [
                            'let',
                            [[mslot, i64, [call, "rt_acr_mag_slot", ['+', 130176, [shl, b, 4]]]]],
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
                                            [ret, hd]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [lk, i64, ['sym-addr', "acr_nur_pool_lock"]],
                                [fp, i64, ['+', ['sym-addr', "acr_nur_pool_free"], [shl, b, 3]]],
                                [cp, i64, ['+', ['sym-addr', "acr_nur_pool_cnt"], [shl, b, 3]]]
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
                                                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_nur_pool_bytes"]], 0, ['-', 0, sz]],
                                                [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], [shl, b, 3]]], 0, 1],
                                                [ret, hd]
                                            ]
                                        ]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', lk], 0, 0]
                                ]
                            ]
                        ],
                        [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], [shl, b, 3]]], 0, 1]
                    ]
                ],
                [ret, [sys, mmap, 0, sz, 3, 34, -1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_nur_free",
            [[p, i64], [sz, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['==', p, 0], ['<=', sz, 0]], [ret]],
            [
                'let*',
                [
                    [b, i64, [call, "rt_acr_nur_bucket", sz]],
                    [cap, i64, ['if', ['>=', b, 0], [call, "rt_acr_nur_pool_cap"], 0]]
                ],
                [
                    'if',
                    ['and', ['>=', b, 0], ['>', cap, 0]],
                    [
                        'let',
                        [[mslot, i64, [call, "rt_acr_mag_slot", ['+', 130176, [shl, b, 4]]]], [wcap, i64, [shr, 8, b]]],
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
                                        [store, i64, ['i64->ptr', p], 0, [load, i64, ['i64->ptr', mslot], 0]],
                                        [store, i64, ['i64->ptr', mslot], 0, p],
                                        [store, i64, ['i64->ptr', mslot], 8, ['+', cnt, 1]],
                                        [
                                            'if',
                                            ['==', cnt, ['if', ['==', b, 0], 1, 0]],
                                            [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], [shl, b, 3]]], 0, 1]
                                        ],
                                        [ret]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', [call, "rt_acr_nur_pool_reserve", sz, cap], 0],
                            [
                                'let*',
                                [
                                    [lk, i64, ['sym-addr', "acr_nur_pool_lock"]],
                                    [fp, i64, ['+', ['sym-addr', "acr_nur_pool_free"], [shl, b, 3]]],
                                    [cp, i64, ['+', ['sym-addr', "acr_nur_pool_cnt"], [shl, b, 3]]]
                                ],
                                ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                [store, i64, ['i64->ptr', p], 0, [load, i64, ['i64->ptr', fp], 0]],
                                [store, i64, ['i64->ptr', fp], 0, p],
                                [store, i64, ['i64->ptr', cp], 0, ['+', [load, i64, ['i64->ptr', cp], 0], 1]],
                                ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], [shl, b, 3]]], 0, 1],
                                [ret]
                            ]
                        ]
                    ]
                ],
                ['sys-void', munmap, p, sz],
                [ret]
            ]
        ]
    ].

%% Emit grown-nursery pool idle trimming (250 ms hysteresis) and --lib no-TC drain.
% local
xa_acr_links_nur_pool_maint() ->
    [[
        routine,
        "rt_acr_nur_keep_floor",
        nil,
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]]],
            [ret, ['if', ['<=', pcap, 16], 0, 2097152]]
        ]
    ], [
        routine,
        "rt_acr_nur_bkt_idle",
        [[b, i64], [now, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [o, i64, [shl, b, 3]],
                [act, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], o]], 0]],
                [sp, i64, ['+', ['sym-addr', "acr_nur_bkt_seen"], o]],
                [tp, i64, ['+', ['sym-addr', "acr_nur_bkt_ns"], o]],
                [ts, i64, ['load-acq', i64, ['i64->ptr', tp], 0]]
            ],
            ['if', ['<=', now, 0], [ret, 1]],
            [
                'if',
                ['or', ['==', ts, 0], ['!=', act, ['load-acq', i64, ['i64->ptr', sp], 0]]],
                [
                    progn,
                    ['store-rel', i64, ['i64->ptr', sp], 0, act],
                    ['store-rel', i64, ['i64->ptr', tp], 0, now],
                    [ret, 0]
                ]
            ],
            [ret, ['if', ['>=', ['-', now, ts], 250000000], 1, 0]]
        ]
    ], [
        routine,
        "rt_acr_nur_trim_due",
        nil,
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [
                [keep_b, i64, [call, "rt_acr_nur_keep_floor"]],
                [bytes, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nur_pool_bytes"]], 0]]
            ],
            ['if', ['==', keep_b, 0], [ret, 0]],
            [
                'let',
                [[b, i64, 0], [ts, i64, 0]],
                [
                    while,
                    ['<', b, 4],
                    [
                        'let',
                        [
                            [bt, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_ns"], [shl, b, 3]]], 0]],
                            [ms, i64, [call, "rt_acr_mag_slot", ['+', 130176, [shl, b, 4]]]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['!=', bt, 0],
                                ['or', ['==', ts, 0], ['<', bt, ts]],
                                [
                                    'or',
                                    [
                                        'and',
                                        ['>', bytes, keep_b],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_pool_cnt"], [shl, b, 3]]], 0], 0]
                                    ],
                                    ['and', ['!=', ms, 0], ['>', [load, i64, ['i64->ptr', ms], 8], ['if', ['==', b, 0], 1, 0]]]
                                ]
                            ],
                            ['set!', ts, bt]
                        ]
                    ],
                    ['set!', b, ['+', b, 1]]
                ],
                ['if', ['==', ts, 0], [ret, 0]],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]], [due, i64, ['+', ts, 251000000]]],
                    ['if', ['<=', now, 0], [ret, 0]],
                    [ret, ['if', ['>', due, now], due, ['+', now, 10000000]]]
                ]
            ]
        ]
    ], [
        routine,
        "rt_acr_nur_pool_trim_idle",
        [[w, i64], [wseq_s, i64], [dl, i64], [epfd, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [keep_b, i64, [call, "rt_acr_nur_keep_floor"]],
                [ba, i64, ['sym-addr', "acr_nur_pool_bytes"]],
                [lk, i64, ['sym-addr', "acr_nur_pool_lock"]],
                [now, i64, 0]
            ],
            [
                'if',
                ['and', ['!=', keep_b, 0], ['<=', ['load-acq', i64, ['i64->ptr', ba], 0], keep_b]],
                [
                    progn,
                    [
                        'if',
                        ['!=', w, 0],
                        [
                            'let',
                            [[has_m, i64, 0], [bm, i64, 0]],
                            [
                                while,
                                ['<', bm, 4],
                                [
                                    'if',
                                    [
                                        '>',
                                        [load, i64, ['i64->ptr', ['+', [load, i64, ['i64->ptr', w], 48], ['+', 130176, [shl, bm, 4]]]], 8],
                                        ['if', ['==', bm, 0], 1, 0]
                                    ],
                                    ['set!', has_m, 1]
                                ],
                                ['set!', bm, ['+', bm, 1]]
                            ],
                            ['if', ['==', has_m, 0], [ret]]
                        ],
                        [ret]
                    ]
                ]
            ],
            ['if', ['!=', keep_b, 0], ['set!', now, [call, "rt_acr_now_ns"]]],
            [
                'if',
                ['and', ['!=', w, 0], ['or', ['==', keep_b, 0], ['!=', now, 0]]],
                [
                    'let',
                    [[b, i64, 0]],
                    [
                        while,
                        ['<', b, 4],
                        [
                            'let',
                            [
                                [mslot, i64, ['+', [load, i64, ['i64->ptr', w], 48], ['+', 130176, [shl, b, 4]]]],
                                [sz, i64, [shl, 32768, b]],
                                [mkeep, i64, ['if', ['or', ['==', keep_b, 0], ['>', b, 0]], 0, 1]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['>', [load, i64, ['i64->ptr', mslot], 8], mkeep],
                                    ['or', ['==', keep_b, 0], ['!=', [call, "rt_acr_nur_bkt_idle", b, now], 0]]
                                ],
                                [
                                    while,
                                    [
                                        'and',
                                        ['>', [load, i64, ['i64->ptr', mslot], 8], mkeep],
                                        ['!=', [load, i64, ['i64->ptr', mslot], 0], 0],
                                        ['==', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]
                                    ],
                                    [
                                        'let*',
                                        [[hd, i64, [load, i64, ['i64->ptr', mslot], 0]], [nx, i64, [load, i64, ['i64->ptr', hd], 0]]],
                                        [store, i64, ['i64->ptr', mslot], 0, nx],
                                        [store, i64, ['i64->ptr', mslot], 8, ['-', [load, i64, ['i64->ptr', mslot], 8], 1]],
                                        ['sys-void', munmap, hd, sz]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', b, ['+', b, 1]]
                    ]
                ]
            ],
            [
                while,
                ['>', ['load-acq', i64, ['i64->ptr', ba], 0], keep_b],
                [
                    'if',
                    ['and', ['!=', w, 0], ['!=', [call, "rt_acr_slab_reclaim_yield", w, wseq_s, dl, epfd], 0]],
                    [ret]
                ],
                [
                    'let',
                    [[b, i64, 3], [popped, i64, 0]],
                    [
                        while,
                        ['>=', b, 0],
                        [
                            'let*',
                            [
                                [sz, i64, [shl, 32768, b]],
                                [fp, i64, ['+', ['sym-addr', "acr_nur_pool_free"], [shl, b, 3]]],
                                [cp, i64, ['+', ['sym-addr', "acr_nur_pool_cnt"], [shl, b, 3]]],
                                [batch, i64, 0],
                                [n, i64, 0]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', ['load-acq', i64, ['i64->ptr', fp], 0], 0],
                                    ['or', ['==', keep_b, 0], ['!=', [call, "rt_acr_nur_bkt_idle", b, now], 0]]
                                ],
                                [
                                    progn,
                                    ['if', ['!=', [xchg, i64, ['i64->ptr', lk], 0, 1], 0], ['call-void', "rt_spin_lock", lk]],
                                    [
                                        'let',
                                        [
                                            [cur_b, i64, ['load-acq', i64, ['i64->ptr', ba], 0]],
                                            [cur, i64, [load, i64, ['i64->ptr', fp], 0]],
                                            [cnt, i64, [load, i64, ['i64->ptr', cp], 0]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['==', w, 0], ['==', ['load-acq', i64, ['i64->ptr', w], 32], wseq_s]],
                                            [
                                                while,
                                                ['and', ['>', cur_b, keep_b], ['!=', cur, 0], ['<', n, 8]],
                                                [
                                                    'let',
                                                    [[nx, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                                    [store, i64, ['i64->ptr', cur], 0, batch],
                                                    ['set!', batch, cur],
                                                    ['set!', cur, nx],
                                                    ['set!', cnt, ['-', cnt, 1]],
                                                    ['set!', cur_b, ['-', cur_b, sz]],
                                                    ['set!', n, ['+', n, 1]]
                                                ]
                                            ]
                                        ],
                                        [store, i64, ['i64->ptr', fp], 0, cur],
                                        [store, i64, ['i64->ptr', cp], 0, cnt]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', lk], 0, 0],
                                    [
                                        'if',
                                        ['>', n, 0],
                                        [
                                            progn,
                                            [xadd, i64, ['i64->ptr', ba], 0, ['-', 0, ['*', n, sz]]],
                                            ['set!', popped, ['+', popped, n]],
                                            [
                                                while,
                                                ['!=', batch, 0],
                                                [
                                                    'let',
                                                    [[nx, i64, [load, i64, ['i64->ptr', batch], 0]]],
                                                    ['sys-void', munmap, batch, sz],
                                                    ['set!', batch, nx]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', b, ['-', b, 1]]
                    ],
                    ['if', ['==', popped, 0], [ret]]
                ]
            ]
        ]
    ], [
        routine,
        "rt_acr_nur_pool_drain",
        nil,
        '->',
        nil,
        [attrs, noguard, 'no-tc'],
        [
            'let*',
            [
                [lp, ptr, ['i64->ptr', ['sym-addr', "acr_nur_pool_lock"]]],
                [fbase, i64, ['sym-addr', "acr_nur_pool_free"]],
                [cbase, i64, ['sym-addr', "acr_nur_pool_cnt"]],
                [hds, i64, ['ptr->i64', [alloca, 32]]],
                [b, i64, 0]
            ],
            [
                while,
                ['!=', [xchg, i64, lp, 0, 1], 0],
                [while, ['!=', ['load-acq', i64, lp, 0], 0], ['spin-hint']]
            ],
            [
                while,
                ['<', b, 4],
                [storex, i64, ['i64->ptr', hds], b, 8, 0, [load, i64, ['i64->ptr', ['+', fbase, [shl, b, 3]]], 0]],
                [store, i64, ['i64->ptr', ['+', fbase, [shl, b, 3]]], 0, 0],
                [store, i64, ['i64->ptr', ['+', cbase, [shl, b, 3]]], 0, 0],
                [
                    'store-rel',
                    i64,
                    ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_seen"], [shl, b, 3]]],
                    0,
                    ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_act"], [shl, b, 3]]], 0]
                ],
                ['store-rel', i64, ['i64->ptr', ['+', ['sym-addr', "acr_nur_bkt_ns"], [shl, b, 3]]], 0, 0],
                ['set!', b, ['+', b, 1]]
            ],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_nur_pool_bytes"]], 0, 0],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_nur_pool_cap"]], 0, -1],
            ['store-rel', i64, lp, 0, 0],
            ['set!', b, 0],
            [
                while,
                ['<', b, 4],
                [
                    'let',
                    [[cur, i64, [loadx, i64, ['i64->ptr', hds], b, 8, 0]], [sz, i64, [shl, 32768, b]]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'let',
                            [[nx, i64, [load, i64, ['i64->ptr', cur], 0]]],
                            ['call-void', "rt_pal_munmap_raw", cur, sz],
                            ['set!', cur, nx]
                        ]
                    ]
                ],
                ['set!', b, ['+', b, 1]]
            ],
            [ret]
        ]
    ]].

%% Emit idle-trim hysteresis for slab slots/TC batches (20 ms), capture blocks (250 ms), and combined trim deadline.
% local
xa_acr_links_slab_hyst() ->
    [
        [
            routine,
            "rt_acr_slab_trim_ready",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 16], [ret, 1]],
            [
                'let',
                [
                    [act, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_act"]], 0]],
                    [now, i64, [call, "rt_acr_now_ns"]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_ns"]], 0]]
                ],
                ['if', ['<=', now, 0], [ret, 1]],
                [
                    'if',
                    [
                        'or',
                        ['==', ts, 0],
                        ['!=', act, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_seen"]], 0]]
                    ],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_seen"]], 0, act],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_ns"]], 0, now],
                        [ret, 0]
                    ]
                ],
                [ret, ['if', ['>=', ['-', now, ts], 20000000], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_slab_trim_due",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                    [keep, i64, ['if', ['<=', pcap, 16], 0, ['if', ['>', nw, 16], [shl, nw, 2], 64]]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_trim_ns"]], 0]]
                ],
                ['if', ['or', ['==', ts, 0], ['<=', pcap, 16]], [ret, 0]],
                [
                    'if',
                    [
                        'and',
                        ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slab_warm_count"]], 0], keep],
                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_batches"]], 0], 0]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]], [due, i64, ['+', ts, 21000000]]],
                    ['if', ['<=', now, 0], [ret, 0]],
                    [ret, ['if', ['>', due, now], due, ['+', now, 10000000]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_cap_trim_ready",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0], 16], [ret, 1]],
            [
                'let',
                [
                    [act, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_act"]], 0]],
                    [now, i64, [call, "rt_acr_now_ns"]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_ns"]], 0]]
                ],
                ['if', ['<=', now, 0], [ret, 1]],
                [
                    'if',
                    [
                        'or',
                        ['==', ts, 0],
                        ['!=', act, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_seen"]], 0]]
                    ],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_seen"]], 0, act],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_ns"]], 0, now],
                        [ret, 0]
                    ]
                ],
                [ret, ['if', ['>=', ['-', now, ts], 250000000], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_cap_trim_due",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [pcap, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_pool_cap"]], 0]],
                    [ts, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_trim_ns"]], 0]],
                    [ms, i64, [call, "rt_acr_mag_slot", 127520]]
                ],
                ['if', ['or', ['==', ts, 0], ['<=', pcap, 16]], [ret, 0]],
                [
                    'if',
                    [
                        'and',
                        ['<=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_cap_cnt"]], 0], 4],
                        ['or', ['==', ms, 0], ['<=', [load, i64, ['i64->ptr', ms], 8], 4]]
                    ],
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
            "rt_acr_all_trim_due",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [best, i64, [call, "rt_acr_msg_trim_due"]],
                    [d1, i64, [call, "rt_acr_old_trim_due"]],
                    [d2, i64, [call, "rt_acr_nur_trim_due"]],
                    [d3, i64, [call, "rt_acr_slab_trim_due"]],
                    [d4, i64, [call, "rt_acr_cap_trim_due"]]
                ],
                ['if', ['and', ['>', d1, 0], ['or', ['==', best, 0], ['<', d1, best]]], ['set!', best, d1]],
                ['if', ['and', ['>', d2, 0], ['or', ['==', best, 0], ['<', d2, best]]], ['set!', best, d2]],
                ['if', ['and', ['>', d3, 0], ['or', ['==', best, 0], ['<', d3, best]]], ['set!', best, d3]],
                ['if', ['and', ['>', d4, 0], ['or', ['==', best, 0], ['<', d4, best]]], ['set!', best, d4]],
                [ret, best]
            ]
        ]
    ].

%% Return the shared lock-free Treiber MPSC inbox CAS push form (sets res_sym to 1 on 0->non-empty, 2 otherwise).
% local
xa_acr_links_inbox_push_form(StcSym, ActSym, LdSym, ResSym) ->
    [progn, ['if', ['!=', LdSym, 0], [xadd, i64, ['i64->ptr', ['+', StcSym, 130312]], 0, LdSym]], ['let*', [[hp, i64, ['+', StcSym, 130304]], [old, i64, ['load-acq', i64, ['i64->ptr', hp], 0]]], [while, ['==', 1, 1], [store, i64, ['i64->ptr', ActSym], 56, old], ['let-mv', [[seen, i64], [ok, b1]], [cas, i64, ['i64->ptr', hp], 0, old, ActSym], ['if', ok, [progn, ['set!', ResSym, ['if', ['==', old, 0], 1, 2]], [break]]], ['spin-hint'], ['set!', old, seen]]]]].

%% Emit lock-free intrusive MPSC remote inbox push, wake, owner drain, and work-stealing routines (sched TC +130304/+130312).
% local
xa_acr_links_inbox_core() ->
    [[routine, "rt_acr_inbox_push", [[w, i64], [act, i64], [ld, i64]], '->', [i64], [attrs, noguard], ['let', [[stc, i64, ['load-acq', i64, ['i64->ptr', w], 48]], [ires, i64, -1]], ['if', ['==', stc, 0], [ret, -1]], xa_acr_links_inbox_push_form(stc, act, ld, ires), [ret, ires]]], [routine, "rt_acr_inbox_wake", [[w, i64], [ires, i64]], '->', nil, [attrs, noguard], ['if', ['<=', ires, 0], [ret]], [fence], ['let', [[need, i64, 0]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', w], 176], 0], ['set!', need, [call, "rt_acr_claim_worker_wake_ex", w]]], ['if', ['!=', need, 0], [progn, ['call-void', "rt_acr_signal_worker", w, need], [ret]]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_signal_sleeping_peer", w]]]], [routine, "rt_acr_inbox_drain", [[w, i64], [tc, i64]], '->', [i64], [attrs, noguard], ['let', [[hp, i64, ['+', tc, 130304]]], ['if', ['==', ['load-acq', i64, ['i64->ptr', hp], 0], 0], [ret, 0]], ['let', [[raw, i64, [xchg, i64, ['i64->ptr', hp], 0, 0]]], ['if', ['==', raw, 0], [ret, 0]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['+', tc, 130312]], 0], 0], ['let', [[ld, i64, [xchg, i64, ['i64->ptr', ['+', tc, 130312]], 0, 0]]], [store, i64, ['i64->ptr', ['+', tc, 127576]], 0, ['+', [load, i64, ['i64->ptr', ['+', tc, 127576]], 0], ld]]]], ['let', [[prev, i64, 0], [p, i64, raw], [cnt, i64, 0]], [while, ['!=', p, 0], ['let', [[nx, i64, [load, i64, ['i64->ptr', p], 56]]], [store, i64, ['i64->ptr', p], 56, prev], ['set!', prev, p], ['set!', p, nx], ['set!', cnt, ['+', cnt, 1]]]], ['let*', [[first, i64, prev], [rest, i64, [load, i64, ['i64->ptr', first], 56]]], [store, i64, ['i64->ptr', first], 56, 0], [store, i64, ['i64->ptr', first], 16, 1], ['if', ['==', rest, 0], [progn, ['if', ['and', ['<=', [load, i64, ['i64->ptr', ['+', tc, 128064]], 0], [load, i64, ['i64->ptr', ['+', tc, 128072]], 0]], ['==', ['load-acq', i64, ['i64->ptr', w], 152], 0]], [xadd, i64, ['i64->ptr', w], 160, 1]], [ret, first]]], ['let*', [[cl_b, i64, [load, i64, ['i64->ptr', ['+', tc, 128064]], 0]], [cl_t, i64, [load, i64, ['i64->ptr', ['+', tc, 128072]], 0]]], ['if', ['<', ['-', 256, ['-', cl_b, cl_t]], ['-', cnt, 1]], [progn, ['set!', cl_t, ['load-acq', i64, ['i64->ptr', ['+', tc, 127936]], 0]], [store, i64, ['i64->ptr', ['+', tc, 128072]], 0, cl_t]]], ['let', [[room, i64, ['-', 256, ['-', cl_b, cl_t]]], [pushed, i64, 0]], [while, ['and', ['!=', rest, 0], ['<', pushed, room]], ['let', [[nx2, i64, [load, i64, ['i64->ptr', rest], 56]]], [store, i64, ['i64->ptr', rest], 56, 0], [storex, i64, ['i64->ptr', ['+', tc, 128128]], ['and', ['+', cl_b, pushed], 255], 8, 0, rest], ['set!', pushed, ['+', pushed, 1]], ['set!', rest, nx2]]], ['if', ['>', pushed, 0], ['let', [[nb, i64, ['+', cl_b, pushed]]], [store, i64, ['i64->ptr', ['+', tc, 128064]], 0, nb], ['store-rel', i64, ['i64->ptr', ['+', tc, 128000]], 0, nb]]]]], ['if', ['!=', rest, 0], ['let', [[rtail, i64, rest], [rcnt, i64, 1]], [while, ['!=', [load, i64, ['i64->ptr', rtail], 56], 0], ['set!', rtail, [load, i64, ['i64->ptr', rtail], 56]], ['set!', rcnt, ['+', rcnt, 1]]], ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], ['let', [[tl, i64, [load, i64, ['i64->ptr', w], 16]]], ['if', ['==', tl, 0], [store, i64, ['i64->ptr', w], 8, rest], [store, i64, ['i64->ptr', tl], 56, rest]], [store, i64, ['i64->ptr', w], 16, rtail], [store, i64, ['i64->ptr', w], 152, ['+', [load, i64, ['i64->ptr', w], 152], rcnt]]], ['store-rel', i64, ['i64->ptr', w], 0, 0]]], [fence], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_wake_sleeping_peer", w]], [ret, first]]]]]], [routine, "rt_acr_inbox_steal", [[w, i64], [wid, i64], [victim, i64], [v_stc, i64], [snap, i64]], '->', [i64], [attrs, noguard], ['let', [[raw, i64, [xchg, i64, ['i64->ptr', ['+', v_stc, 130304]], 0, 0]]], ['if', ['==', raw, 0], [ret, 0]], ['let', [[prev, i64, 0], [p, i64, raw], [got, i64, 0]], [while, ['!=', p, 0], ['let', [[nx, i64, [load, i64, ['i64->ptr', p], 56]]], ['store-rel', i64, ['i64->ptr', p], 8, wid], [store, i64, ['i64->ptr', p], 56, prev], ['set!', prev, p], ['set!', p, nx], ['set!', got, ['+', got, 1]]]], [xadd, i64, ['i64->ptr', ['+', v_stc, 127944]], 0, got], ['let', [[ldp, i64, ['+', [load, i64, ['i64->ptr', w], 48], 127576]]], [store, i64, ['i64->ptr', ldp], 0, ['+', [load, i64, ['i64->ptr', ldp], 0], got]]], [store, i64, ['i64->ptr', snap], 8, 0], ['let*', [[first, i64, prev], [rest, i64, [load, i64, ['i64->ptr', first], 56]]], [store, i64, ['i64->ptr', first], 56, 0], [store, i64, ['i64->ptr', first], 16, 1], [while, ['!=', rest, 0], ['let', [[nx2, i64, [load, i64, ['i64->ptr', rest], 56]]], [store, i64, ['i64->ptr', rest], 56, 0], xa_acr_cl_push_pub_form(w, rest, nil), ['set!', rest, nx2]]], ['if', ['>', got, 1], ['call-void', "rt_acr_wake_sleeping_peer", w]], [ret, first]]]]]].

%% Emit lock-free remote delivery wake and spawn enqueue helpers using the MPSC remote inbox.
% local
xa_acr_links_inbox_ops() ->
    [[routine, "rt_acr_deliver_remote_lf", [[act, i64], [mlk, i64], [w, i64], [cur_w, i64], [cur_act, i64], [can_direct, i64], [payload, i64], [offload, i64]], '->', [i64], [attrs, noguard], ['let', [[steal_en, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_steal_enabled"]], 0]], [tw, i64, w], [ld, i64, 0]], ['if', ['and', ['==', offload, 0], ['!=', cur_act, 0], ['!=', cur_w, 0], ['!=', steal_en, 0], ['==', [load, i64, ['i64->ptr', cur_w], 80], 0], ['==', ['load-acq', i64, ['i64->ptr', cur_w], 8], 0]], ['let', [[cl_em, i64, 0], [w_stc, i64, ['load-acq', i64, ['i64->ptr', w], 48]]], xa_acr_cl_owner_empty_form(cur_w, cl_em), ['if', ['and', ['!=', cl_em, 0], ['!=', w_stc, 0]], [progn, [store, i64, ['i64->ptr', act], 16, 0], [store, i64, ['i64->ptr', act], 128, 0], ['if', ['!=', can_direct, 0], ['let', [[btc, i64, [load, i64, ['i64->ptr', act], 32]]], ['if', ['and', ['!=', btc, 0], ['!=', [load, i64, ['i64->ptr', act], 24], 0], ['==', [load, i64, ['i64->ptr', act], 248], 0], ['==', [load, i64, ['i64->ptr', ['+', btc, 122960]], 0], 0]], [progn, [store, i64, ['i64->ptr', ['+', btc, 122960]], 0, ['xor', payload, 3]], [store, i64, ['i64->ptr', act], 200, 0], [store, i64, ['i64->ptr', act], 168, 0]]]]], ['store-rel', i64, ['i64->ptr', act], 8, [load, i64, ['i64->ptr', cur_w], 72]], ['let', [[ldp, i64, ['+', [load, i64, ['i64->ptr', cur_w], 48], 127576]]], [store, i64, ['i64->ptr', ldp], 0, ['+', [load, i64, ['i64->ptr', ldp], 0], 1]]], [xadd, i64, ['i64->ptr', ['+', w_stc, 127944]], 0, 1], [store, i64, ['i64->ptr', act], 56, 0], ['let', [[old_rn, i64, [xchg, i64, ['i64->ptr', cur_w], 80, act]]], ['if', ['!=', old_rn, 0], xa_acr_cl_push_pub_form(cur_w, old_rn, nil)], ['let', [[wake_i, i64, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_nappers"]], 0], 0], ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0]], 1, 0]]], ['store-rel', i64, ['i64->ptr', mlk], 0, 0], ['if', ['!=', old_rn, 0], ['call-void', "rt_acr_wake_sleeping_peer", cur_w], ['if', ['!=', wake_i, 0], ['call-void', "rt_acr_signal_sleeping_peer", cur_w]]], [ret, 1]]]]]]], ['let', [[tstc, i64, 0]], ['if', ['!=', offload, 0], ['let*', [[nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]], [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]]], ['if', ['<=', nw, 1], [ret, 0]], ['let*', [[cidx, i64, [load, i64, ['i64->ptr', cur_w], 72]], [aid, i64, [load, i64, ['i64->ptr', act], 0]], [nmask, i64, ['-', nw, 1]], [r, i64, ['and', aid, nmask]], [oidx, i64, ['if', ['==', ['and', nw, nmask], 0], ['if', ['==', r, cidx], ['and', ['+', r, 1], nmask], r], [urem, ['+', ['+', cidx, 1], [urem, aid, nmask]], nw]]]], ['set!', tw, ['+', warr, ['*', oidx, 192]]], ['set!', tstc, ['load-acq', i64, ['i64->ptr', tw], 48]], ['if', ['==', tstc, 0], [ret, 0]], ['store-rel', i64, ['i64->ptr', act], 8, oidx], ['let', [[ldp, i64, ['+', [load, i64, ['i64->ptr', cur_w], 48], 127576]]], [store, i64, ['i64->ptr', ldp], 0, ['-', [load, i64, ['i64->ptr', ldp], 0], 1]]], ['set!', ld, 1]]], [progn, ['set!', tstc, ['load-acq', i64, ['i64->ptr', tw], 48]], ['if', ['==', tstc, 0], [ret, 0]]]], [store, i64, ['i64->ptr', act], 16, 0], [store, i64, ['i64->ptr', act], 128, 0], ['if', ['!=', can_direct, 0], ['let', [[btc, i64, [load, i64, ['i64->ptr', act], 32]]], ['if', ['and', ['!=', btc, 0], ['!=', [load, i64, ['i64->ptr', act], 24], 0], ['==', [load, i64, ['i64->ptr', act], 248], 0], ['==', [load, i64, ['i64->ptr', ['+', btc, 122960]], 0], 0]], [progn, [store, i64, ['i64->ptr', ['+', btc, 122960]], 0, ['xor', payload, 3]], [store, i64, ['i64->ptr', act], 200, 0], [store, i64, ['i64->ptr', act], 168, 0]]]]], ['let', [[ir, i64, 0]], xa_acr_links_inbox_push_form(tstc, act, ld, ir), ['store-rel', i64, ['i64->ptr', mlk], 0, 0], [fence], ['let', [[need, i64, 0]], ['if', ['!=', ['load-acq', i64, ['i64->ptr', tw], 176], 0], ['set!', need, [call, "rt_acr_claim_worker_wake_ex", tw]]], ['if', ['!=', need, 0], ['call-void', "rt_acr_signal_worker", tw, need], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_signal_sleeping_peer", tw]]]], [ret, 1]]]]], [routine, "rt_acr_spawn_enqueue", [[w, i64], [cur_w, i64], [act, i64]], '->', nil, [attrs, noguard], ['if', ['and', ['!=', cur_w, 0], ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0]], ['if', ['==', w, cur_w], ['let', [[ldp, i64, ['+', [load, i64, ['i64->ptr', cur_w], 48], 127576]]], [store, i64, ['i64->ptr', ldp], 0, ['+', [load, i64, ['i64->ptr', ldp], 0], 1]], xa_acr_cl_push_pub_form(cur_w, act, nil), ['let', [[ql_s, i64, 0]], xa_acr_cl_len_set_form(cur_w, ql_s), ['if', ['or', ['==', ql_s, 1], ['==', ql_s, 2], ['and', ['>=', ql_s, 256], ['==', ['and', ql_s, 255], 0]]], [progn, [fence], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['call-void', "rt_acr_signal_sleeping_peer", cur_w]]]]], [ret]], ['let', [[ir, i64, [call, "rt_acr_inbox_push", w, act, 1]]], ['if', ['>', ir, 0], [progn, ['call-void', "rt_acr_inbox_wake", w, ir], [ret]]]]]], ['if', ['!=', [xchg, i64, ['i64->ptr', w], 0, 1], 0], ['call-void', "rt_spin_lock", w]], [store, i64, ['i64->ptr', w], 56, ['+', [load, i64, ['i64->ptr', w], 56], 1]], ['call-void', "rt_acr_runq_push_locked", w, act], ['let', [[sim_main, b1, ['and', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0], ['==', [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0], 0], ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_started"]], 0], 0]]], [ql, i64, [load, i64, ['i64->ptr', w], 152]]], ['let', [[wake, i64, ['if', ['or', sim_main, ['==', w, cur_w], ['==', ['load-acq', i64, ['i64->ptr', w], 176], 0]], 0, [call, "rt_acr_claim_worker_wake_ex", w]]]], ['store-rel', i64, ['i64->ptr', w], 0, 0], ['if', ['!=', wake, 0], ['call-void', "rt_acr_signal_worker", w, wake]], ['if', ['and', ['or', ['>', ql, 1], ['==', wake, 0]], ['or', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0], ['if', ['>', [load, i64, ['i64->ptr', ['sym-addr', "acr_live_actors"]], 0], 256], ['or', ['<=', ql, 2], ['==', ['and', ql, 255], 0]], ['or', ['<=', ql, 4], ['==', ['and', ql, 15], 0]]]]], ['call-void', "rt_acr_wake_sleeping_peer", w]]]]]].

%% Return the lock-free glane private-batch pop form (odd-tagged act+232 chain); mv_p selects (ret v 1) vs (ret v).
xa_acr_links_recv_pbatch_form(MvP) ->
    ['let', [[sp_r, i64, [load, i64, ['i64->ptr', act], 232]]], ['if', ['and', ['!=', sp_r, 0], ['!=', ['and', sp_r, 1], 0]], ['let*', [[c_r, i64, ['-', sp_r, 1]], [w_r, i64, [load, i64, ['i64->ptr', c_r], 8]], [nx_r, i64, [load, i64, ['i64->ptr', c_r], 0]]], ['if', ['!=', nx_r, 0], [progn, [store, i64, ['i64->ptr', act], 232, ['or', nx_r, 1]], ['store-rel', i64, ['i64->ptr', act], 224, ['-', [load, i64, ['i64->ptr', act], 224], 1]]], [progn, ['store-rel', i64, ['i64->ptr', act], 224, 0], [store, i64, ['i64->ptr', act], 232, 0]]], ['call-void', "rt_acr_mlane_ret_one", c_r], ['if', ['==', ['and', w_r, 7], 0], case al_truthy(MvP) of
    true -> [ret, ['i64->val', w_r], 1];
    false -> [ret, ['i64->val', w_r]]
end], ['if', ['==', ['and', w_r, 7], 2], case al_truthy(MvP) of
    true -> [ret, [call, "rt_acr_decode_local_down", w_r], 1];
    false -> [ret, [call, "rt_acr_decode_local_down", w_r]]
end], case al_truthy(MvP) of
    true -> [ret, ['if', ['==', w_r, 6], ['$alien:sym:true'], ['i64->val', w_r]], 1];
    false -> [ret, ['if', ['==', w_r, 6], ['$alien:sym:true'], ['i64->val', w_r]]]
end]]].

%% Return the shared inline w+8 direct actor->actor handoff form for I/O waiters (max_slm caps consecutive handoffs).
xa_acr_links_io_fast_handoff_form(MaxSlm) ->
    ['let', [[handed_io, i64, 0]], ['if', ['and', ['!=', ['load-acq', i64, ['i64->ptr', cw], 8], 0], ['==', [load, i64, ['i64->ptr', cw], 184], 0], ['==', [load, i64, ['i64->ptr', act], 144], 0], ['==', ['load-acq', i64, ['i64->ptr', act], 216], 0]], ['let*', [[stc_io, i64, [load, i64, ['i64->ptr', cw], 48]], [th_io, i64, ['load-acq', i64, ['i64->ptr', cw], 24]], [stk_io, i64, [load, i64, ['i64->ptr', cw], 120]], [slm_io, i64, ['if', ['or', ['!=', [load, i64, ['i64->ptr', ['+', stc_io, 126472]], 0], 0], ['and', ['!=', th_io, 0], ['!=', ['load-acq', i64, ['i64->ptr', th_io], 0], 0]]], 15, ['if', ['and', ['==', ['load-acq', i64, ['i64->ptr', cw], 80], 0], ['==', ['load-acq', i64, ['i64->ptr', ['+', stc_io, 130304]], 0], 0]], MaxSlm, 63]]]], ['if', ['<', stk_io, slm_io], [progn, ['if', ['!=', [xchg, i64, ['i64->ptr', cw], 0, 1], 0], ['call-void', "rt_spin_lock", cw]], ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 216], 0], ['let', [[nx_a, i64, [load, i64, ['i64->ptr', cw], 8]]], ['if', ['and', ['!=', nx_a, 0], ['!=', nx_a, act], ['!=', [load, i64, ['i64->ptr', nx_a], 24], 0], ['!=', [load, i64, ['i64->ptr', nx_a], 32], 0]], ['let*', [[nx2, i64, [load, i64, ['i64->ptr', nx_a], 56]], [ql_io, i64, ['-', [load, i64, ['i64->ptr', cw], 152], 1]], [ntc_io, i64, [load, i64, ['i64->ptr', nx_a], 32]]], [store, i64, ['i64->ptr', nx_a], 56, 0], [store, i64, ['i64->ptr', cw], 8, nx2], [store, i64, ['i64->ptr', cw], 152, ql_io], ['if', ['==', ql_io, 0], ['if', ['and', ['<=', ['load-acq', i64, ['i64->ptr', ['+', stc_io, 128064]], 0], ['load-acq', i64, ['i64->ptr', ['+', stc_io, 127936]], 0]], ['==', ['load-acq', i64, ['i64->ptr', ['+', stc_io, 130304]], 0], 0]], [xadd, i64, ['i64->ptr', cw], 160, 1]]], ['if', ['==', nx2, 0], [store, i64, ['i64->ptr', cw], 16, 0]], [store, i64, ['i64->ptr', act], 16, 5], [store, i64, ['i64->ptr', act], 120, ['+', [load, i64, ['i64->ptr', act], 120], 1]], [store, i64, ['i64->ptr', act], 128, 0], [store, i64, ['i64->ptr', ['+', ntc_io, 122896]], 0, cw], [store, i64, ['i64->ptr', nx_a], 16, 1], [store, i64, ['i64->ptr', ['+', ntc_io, 122912]], 0, 0], [store, i64, ['i64->ptr', ['+', ntc_io, 122928]], 0, 0], [store, i64, ['i64->ptr', ['+', ntc_io, 122880]], 0, ['if', ['==', ['load-acq', i64, ['i64->ptr', nx_a], 192], 2], 0, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_slice_budget"]], 0]]], [store, i64, ['i64->ptr', cw], 88, nx_a], [store, i64, ['i64->ptr', cw], 96, ['-', cw, 64]], ['store-rel', i64, ['i64->ptr', cw], 120, ['+', stk_io, 1]], ['set!', handed_io, 1], ['call-void', "rt_acr_ctx_switch", ['+', act, 24], [load, i64, ['i64->ptr', nx_a], 24], ntc_io], ['let', [[w2_io, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]], ['if', ['!=', w2_io, 0], ['let', [[pr_io, i64, [load, i64, ['i64->ptr', w2_io], 96]]], ['if', ['!=', pr_io, 0], [progn, [store, i64, ['i64->ptr', w2_io], 96, 0], ['store-rel', i64, ['i64->ptr', pr_io], 64, 0]]]]]], ['if', ['!=', [load, i64, ['i64->ptr', act], 128], 0], [store, i64, ['i64->ptr', act], 128, 0], ['if', ['!=', ['load-acq', i64, ['i64->ptr', act], 216], 0], [xchg, i64, ['i64->ptr', act], 216, 0]]], ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], [store, i64, ['i64->ptr', ['+', ['tc-load', base], 122880]], 0, 0]]], ['store-rel', i64, ['i64->ptr', cw], 0, 0]]], ['store-rel', i64, ['i64->ptr', cw], 0, 0]]]]]], ['if', ['==', handed_io, 0], ['call-void', "rt_acr_park_wait_io", act]]].

%% Return the adaptive post-run spin form (brief <=8w pre-spin + single-spinner acr_idle_spinner slot).
xa_acr_links_worker_spin() ->
    [
        'if',
        ['and', ['==', act, 0], ['!=', ran, 0], ['==', sim, 0]],
        [
            'let',
            [[spin_ok, i64, 1]],
            [
                impl,
                ['acr-no-reactor', [progn]],
                [
                    portable,
                    [
                        'if',
                        [
                            'or',
                            ['!=', [call, "rt_acr_reactor_shard_has_waiters", w], 0],
                            ['!=', [load, i64, ['i64->ptr', pdl_i], 0], 0]
                        ],
                        ['set!', spin_ok, 0]
                    ]
                ]
            ],
            [
                'if',
                ['!=', spin_ok, 0],
                [
                    'let',
                    [
                        [sp, i64, 0],
                        [nw_sp, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                        [spa, i64, ['sym-addr', "acr_idle_spinner"]]
                    ],
                    [
                        'if',
                        ['and', ['>', nw_sp, 1], ['<=', nw_sp, 8]],
                        [
                            'let',
                            [[ps, i64, 0]],
                            [
                                while,
                                ['<', ps, 512],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['+', tc, 130304]], 0], 0],
                                        [
                                            '>',
                                            [load, i64, ['i64->ptr', ['+', tc, 128064]], 0],
                                            ['load-acq', i64, ['i64->ptr', ['+', tc, 127936]], 0]
                                        ]
                                    ],
                                    [break]
                                ],
                                ['spin-hint'],
                                ['set!', ps, ['+', ps, 1]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', ['+', tc, 130304]], 0], 0],
                                    [
                                        '>',
                                        [load, i64, ['i64->ptr', ['+', tc, 128064]], 0],
                                        ['load-acq', i64, ['i64->ptr', ['+', tc, 127936]], 0]
                                    ]
                                ],
                                [continue]
                            ]
                        ]
                    ],
                    [xchg, i64, ['i64->ptr', spa], 0, w],
                    [
                        while,
                        ['<', sp, 4096],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0],
                                ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0],
                                ['!=', ['load-acq', i64, ['i64->ptr', ['+', tc, 130304]], 0], 0],
                                [
                                    '>',
                                    [load, i64, ['i64->ptr', ['+', tc, 128064]], 0],
                                    ['load-acq', i64, ['i64->ptr', ['+', tc, 127936]], 0]
                                ],
                                ['!=', ['load-acq', i64, ['i64->ptr', spa], 0], w]
                            ],
                            [break]
                        ],
                        ['spin-hint'],
                        [
                            'if',
                            ['==', ['and', sp, 255], 255],
                            [progn, ['set!', act, [call, "rt_acr_try_steal", w, 0]], ['if', ['!=', act, 0], [break]]]
                        ],
                        ['set!', sp, ['+', sp, 1]]
                    ],
                    [
                        'let-mv',
                        [['_sp_old', i64], ['_sp_ok', b1]],
                        [cas, i64, ['i64->ptr', spa], 0, w, 0],
                        [
                            'if',
                            [
                                'and',
                                ['==', act, 0],
                                [
                                    'or',
                                    ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', ['+', tc, 130304]], 0], 0],
                                    [
                                        '>',
                                        [load, i64, ['i64->ptr', ['+', tc, 128064]], 0],
                                        ['load-acq', i64, ['i64->ptr', ['+', tc, 127936]], 0]
                                    ]
                                ]
                            ],
                            [continue]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Return the ACR supervision and remote-monitor runtime routines in manifest order.
xa_acr_links_routines() ->
    xa_append_fast(
        xa_acr_links_link_nodes(),
        xa_append_fast(
            xa_acr_links_exit_delivery(),
            xa_append_fast(
                xa_acr_links_link_api(),
                xa_append_fast(
                    xa_acr_links_exit_propagation(),
                    xa_append_fast(
                        xa_acr_links_remote_monitor_nodes(),
                        xa_append_fast(
                            xa_acr_links_remote_monitor_delivery(),
                            xa_append_fast(
                                xa_acr_links_remote_monitor_cleanup(),
                                xa_append_fast(
                                    xa_acr_links_remote_watcher_registry(),
                                    xa_append_fast(
                                        xa_acr_links_remote_watch_exit(),
                                        xa_append_fast(
                                            xa_acr_links_glane_routines(),
                                            xa_append_fast(
                                                xa_acr_links_fast_helpers(),
                                                xa_append_fast(
                                                    xa_acr_links_park_direct(),
                                                    xa_append_fast(
                                                        xa_acr_links_fast_msg(),
                                                        xa_append_fast(
                                                            xa_acr_links_nur_pool_core(),
                                                            xa_append_fast(
                                                                xa_acr_links_nur_pool_maint(),
                                                                xa_append_fast(
                                                                    xa_acr_links_slab_hyst(),
                                                                    xa_append_fast(xa_acr_links_inbox_core(), xa_acr_links_inbox_ops())
                                                                )
                                                            )
                                                        )
                                                    )
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    ).

%% Return the exact signature allowlist matching every (routine ...) in xa-acr-links-routines.
xa_acr_links_expected_sigs() ->
    [
        ["rt_acr_otp_link_has_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_remove_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_remove_lid_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_mark_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_link_unmark_locked", ["i64", "i64"], ["i64"]],
        ["rt_acr_otp_force_exit", ["i64"], nil],
        ["rt_acr_otp_deliver_exit_sym", ["i64", "i64", "i64"], nil],
        ["rt_acr_link", ["val"], ["val"]],
        ["rt_acr_unlink", ["val"], ["val"]],
        ["rt_acr_pid_alive", ["val"], ["val"]],
        ["rt_acr_trap_exit", ["val"], ["val"]],
        ["rt_acr_exit_signal", ["val", "val"], ["val"]],
        ["rt_acr_propagate_links", ["i64", "i64"], nil],
        ["rt_acr_conn_alloc", nil, ["i64"]],
        ["rt_acr_conn_release", ["i64"], nil],
        ["rt_acr_conn_close", ["i64"], nil],
        ["rt_acr_rmon_alloc", nil, ["i64"]],
        ["rt_acr_rmon_free", ["i64"], nil],
        ["rt_acr_rmon_add", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rmon_take_node", ["i64", "i64"], ["i64"]],
        ["rt_acr_deliver_rmon_down", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_rmon_handle_down", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_rmon_flush_node_gen", ["i64", "i64"], nil],
        ["rt_acr_rmon_purge_watcher", ["i64"], nil],
        ["rt_acr_rwatch_alloc", nil, ["i64"]],
        ["rt_acr_rwatch_free", ["i64"], nil],
        ["rt_acr_rwatch_attach", ["i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_rwatch_remove", ["i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_rwatch_purge_conn", ["i64"], nil],
        ["rt_acr_rwatch_on_exit", ["i64", "i64"], nil],
        ["rt_acr_demonitor", ["val"], ["val"]],
        ["rt_acr_mlane_ret_one", ["i64"], nil],
        ["rt_acr_mlane_free_list", ["i64"], nil],
        ["rt_acr_glane_wake", ["i64"], nil],
        ["rt_acr_glane_push", ["i64", "i64"], ["i64"]],
        ["rt_acr_glane_spill_locked", ["i64"], ["i64"]],
        ["rt_acr_alloc_lid", nil, ["i64"]],
        ["rt_acr_wsc_set", ["i64", "i64", "i64"], nil],
        ["rt_acr_wsc_clear", ["i64"], nil],
        ["rt_acr_nursery_direct_p", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_park_evac_direct", ["i64", "i64"], ["i64"]],
        ["rt_acr_deliver_imm_wake", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_deliver_imm_fast", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_recv_stash_take", nil, ["val"]],
        ["rt_acr_recv_stash_put", ["val"], ["val"]],
        ["rt_acr_pool_lock", ["i64"], nil],
        ["rt_acr_nur_bucket", ["i64"], ["i64"]],
        ["rt_acr_nur_pool_cap", nil, ["i64"]],
        ["rt_acr_nur_pool_reserve", ["i64", "i64"], ["i64"]],
        ["rt_acr_nur_alloc", ["i64"], ["i64"]],
        ["rt_acr_nur_free", ["i64", "i64"], nil],
        ["rt_acr_nur_keep_floor", nil, ["i64"]],
        ["rt_acr_nur_bkt_idle", ["i64", "i64"], ["i64"]],
        ["rt_acr_nur_trim_due", nil, ["i64"]],
        ["rt_acr_nur_pool_trim_idle", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_nur_pool_drain", nil, nil],
        ["rt_acr_slab_trim_ready", nil, ["i64"]],
        ["rt_acr_slab_trim_due", nil, ["i64"]],
        ["rt_acr_cap_trim_ready", nil, ["i64"]],
        ["rt_acr_cap_trim_due", nil, ["i64"]],
        ["rt_acr_all_trim_due", nil, ["i64"]],
        ["rt_acr_inbox_push", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_inbox_wake", ["i64", "i64"], nil],
        ["rt_acr_inbox_drain", ["i64", "i64"], ["i64"]],
        ["rt_acr_inbox_steal", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_deliver_remote_lf", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_spawn_enqueue", ["i64", "i64", "i64"], nil]
    ].

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

