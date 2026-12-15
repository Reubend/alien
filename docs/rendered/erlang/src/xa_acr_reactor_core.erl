% [Alien pure view (erlang) | 22 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_reactor_core_routines/0, xa_acr_reactor_wait_routines/0, xa_acr_reactor_signal_routines/0]).

%% Emit the monotonic clock, shard and per-fd record lookups, home locking and re-homing.
% local
xa_acr_reactor_core_shard_routines() ->
    [
        [
            routine,
            "rt_acr_monotonic_ns",
            [[unused, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                [
                    'if',
                    ['and', ['>=', now, 0], ['==', [sar, [shl, now, 3], 3], now]],
                    [ret, ['fix-word', [shl, now, 3]]]
                ],
                [ret, ['call-rt', "rt_u64_to_val", ['if', ['<', now, 0], 0, now]]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_shard_ptr",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[hp, i64, [call, "rt_acr_reactor_fdsh_ptr", fd]]],
                [
                    'if',
                    ['!=', hp, 0],
                    [
                        'let',
                        [[h, i64, ['and', ['load-acq', i64, ['i64->ptr', hp], 0], 65535]]],
                        [
                            'if',
                            ['>', h, 0],
                            [
                                ret,
                                [
                                    '+',
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0],
                                    [shl, ['-', h, 1], 7]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [tailcall, "rt_acr_reactor_default_shard", fd]
        ],
        [
            routine,
            "rt_acr_reactor_default_shard",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ns, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0]],
                    [base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0]]
                ],
                ['if', ['or', ['<=', ns, 0], ['==', base, 0]], [ret, 0]],
                [
                    'let*',
                    [
                        [mask, i64, ['-', ns, 1]],
                        [nfd, i64, ['if', ['<', fd, 0], 0, fd]],
                        [idx, i64, ['if', ['==', ['and', ns, mask], 0], ['and', nfd, mask], [urem, nfd, ns]]]
                    ],
                    [ret, ['+', base, [shl, idx, 7]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_fdsh_ptr",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', fd, 0], ['>=', fd, 1048576]], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [ret, ['+', ['+', tbl, 16], [shl, fd, 6]]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_lock_home",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[hp, i64, [call, "rt_acr_reactor_fdsh_ptr", fd]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[sp, i64, [call, "rt_acr_reactor_shard_ptr", fd]]],
                        ['call-void', "rt_spin_lock", sp],
                        [
                            'if',
                            [
                                'and',
                                ['==', [call, "rt_acr_reactor_shard_ptr", fd], sp],
                                [
                                    'or',
                                    ['!=', [load, i64, ['i64->ptr', sp], 64], 0],
                                    ['!=', [call, "rt_acr_reactor_claim_fallback", hp], 0]
                                ]
                            ],
                            [ret, sp]
                        ],
                        ['call-void', "rt_spin_unlock", sp]
                    ]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_acr_reactor_claim_fallback",
            [[hp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', hp, 0], [ret, 1]],
            [
                'let',
                [[cell, i64, ['load-acq', i64, ['i64->ptr', hp], 0]]],
                ['if', ['!=', cell, 0], [ret, ['if', ['==', ['and', cell, 65535], 0], 1, 0]]]
            ],
            [
                'let-mv',
                [['_seen', i64], [ok, b1]],
                [cas, i64, ['i64->ptr', hp], 0, 0, 16777216],
                [ret, ['if', ok, 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_rehome",
            [[sp, i64], [fd, i64], [hp, i64], [cell, i64], [want, i64], [local_p, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]],
                [
                    'if',
                    [
                        'or',
                        ['==', base, 0],
                        ['>', want, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                    ],
                    [ret, 0]
                ],
                [
                    'if',
                    ['and', ['==', [load, i64, ['i64->ptr', sp], 64], 0], ['!=', [load, i64, ['i64->ptr', sp], 40], 0]],
                    [ret, 0]
                ],
                ['if', ['!=', [load, i64, ['i64->ptr', [call, "rt_acr_reactor_fdwt_ptr", fd]], 0], 0], [ret, 0]],
                ['if', ['!=', [call, "rt_acr_uring_handoff_locked", sp], 0], [ret, 0]],
                ['if', ['!=', [call, "rt_acr_upb_pinned", sp, fd], 0], [ret, 0]],
                [
                    'let*',
                    [
                        [stp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]],
                        [wt, i64, [load, i64, ['i64->ptr', stp], 24]],
                        [st, i64, [zext, i64, [load, i32, ['i64->ptr', stp], 0]]],
                        [r, i64, ['if', ['==', [load, i64, ['i64->ptr', sp], 64], 0], 0, [load, i64, ['i64->ptr', sp], 48]]],
                        [
                            nsb,
                            i64,
                            [
                                'if',
                                ['==', want, 0],
                                [call, "rt_acr_reactor_default_shard", fd],
                                ['+', base, [shl, ['-', want, 1], 7]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['!=', wt, 0], ['!=', want, 0]],
                        [
                            progn,
                            [
                                'if',
                                ['==', ['and', cell, 16711680], 0],
                                [progn, ['store-rel', i64, ['i64->ptr', hp], 0, ['+', cell, 65536]], [ret, 0]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', [load, i64, ['i64->ptr', sp], 64], 0],
                                    ['>', ['load-acq', i64, ['i64->ptr', nsb], 32], ['+', [load, i64, ['i64->ptr', sp], 32], 1]]
                                ],
                                [ret, 0]
                            ]
                        ]
                    ],
                    ['if', ['and', ['!=', wt, 0], ['!=', [call, "rt_acr_uring_forget_locked", sp, fd], 0]], [ret, 3]],
                    [
                        'if',
                        ['or', ['!=', wt, 0], ['and', ['!=', r, 0], ['==', ['and', st, 128], 0]]],
                        [
                            progn,
                            [
                                store,
                                i32,
                                ['i64->ptr', stp],
                                0,
                                [
                                    trunc,
                                    i32,
                                    [
                                        'or',
                                        ['and', st, -224],
                                        [
                                            'if',
                                            ['and', ['!=', r, 0], ['!=', [load, i64, ['i64->ptr', r], 296], [load, i64, ['i64->ptr', r], 288]]],
                                            32,
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'store-rel',
                                i32,
                                ['i64->ptr', stp],
                                4,
                                [trunc, i32, ['+', [zext, i64, [load, i32, ['i64->ptr', stp], 4]], 1]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', wt, 0],
                        [progn, ['store-rel', i64, ['i64->ptr', hp], 0, ['if', ['==', want, 0], 16777216, want]], [ret, 1]]
                    ],
                    [
                        'if',
                        ['==', ['and', st, 128], 0],
                        [
                            'let',
                            [[nws, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]],
                            [
                                'if',
                                ['or', ['==', want, 0], ['<=', nws, 1], ['!=', local_p, 0]],
                                [progn, ['store-rel', i64, ['i64->ptr', hp], 0, ['if', ['==', want, 0], 16777216, want]], [ret, 1]]
                            ],
                            ['if', ['!=', [load, i64, ['i64->ptr', sp], 64], 0], [ret, 0]],
                            [
                                'store-rel',
                                i64,
                                ['i64->ptr', hp],
                                0,
                                ['+', [urem, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_reactor_home_rr"]], 0, 1], nws], 1]
                            ],
                            [ret, 2]
                        ]
                    ],
                    [
                        'if',
                        ['!=', want, 0],
                        [
                            progn,
                            [
                                'if',
                                ['<', ['and', cell, 16711680], 196608],
                                [progn, ['store-rel', i64, ['i64->ptr', hp], 0, ['+', cell, 65536]], [ret, 0]]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', [load, i64, ['i64->ptr', sp], 64], 0],
                                    ['>', ['load-acq', i64, ['i64->ptr', nsb], 32], ['+', [load, i64, ['i64->ptr', sp], 32], 1]]
                                ],
                                [ret, 0]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[held, i64, 0]],
                        [
                            'if',
                            ['==', want, 0],
                            [progn, ['call-void', "rt_spin_lock", nsb], ['set!', held, 1]],
                            [
                                'let-mv',
                                [['_seen', i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', nsb], 0, 0, 1],
                                ['if', ok, ['set!', held, 1]]
                            ]
                        ],
                        ['if', ['==', held, 0], [ret, 0]],
                        [
                            'let*',
                            [
                                [ev, i64, ['ptr->i64', [alloca, 16]]],
                                [g1, i64, ['and', ['+', [shr, st, 8], 1], 16777215]],
                                [gen, i64, ['if', ['==', g1, 0], 1, g1]],
                                [epfd, i64, [load, i64, ['i64->ptr', nsb], 8]]
                            ],
                            ['call-void', "rt_acr_reactor_pack_ev", ev, 2147491847, ['or', [shl, gen, 32], ['+', fd, 1]]],
                            [
                                'let',
                                [[rc, i64, [call, "rt_acr_sys_epoll_ctl", epfd, 1, fd, ev]]],
                                ['if', ['==', rc, -17], ['set!', rc, [call, "rt_acr_sys_epoll_ctl", epfd, 3, fd, ev]]],
                                ['if', ['<', rc, 0], [progn, ['call-void', "rt_spin_unlock", nsb], [ret, 0]]]
                            ],
                            [call, "rt_acr_sys_epoll_ctl", [load, i64, ['i64->ptr', sp], 8], 2, fd, 0],
                            [store, i32, ['i64->ptr', stp], 0, [trunc, i32, ['or', [shl, gen, 8], ['and', st, 255]]]]
                        ],
                        ['store-rel', i64, ['i64->ptr', hp], 0, ['if', ['==', want, 0], 16777216, want]],
                        ['call-void', "rt_spin_unlock", nsb],
                        [ret, 1]
                    ]
                ]
            ]
        ]
    ].

%% Emit route locking for shard selection and re-homing.
% local
xa_acr_reactor_core_route_routines() ->
    [[
        routine,
        "rt_acr_reactor_lock_route",
        [[fd, i64], [persist, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [
                    fdst,
                    i64,
                    ['if', ['u<', fd, 1048576], ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0], 0]
                ],
                [hp, i64, ['if', ['!=', fdst, 0], ['+', ['+', fdst, 16], [shl, fd, 6]], 0]],
                [
                    cw,
                    i64,
                    ['if', ['!=', persist, 0], [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0], 0]
                ],
                [moves, i64, 0]
            ],
            [
                'if',
                ['and', ['!=', cw, 0], ['!=', hp, 0]],
                [
                    'let*',
                    [
                        [cell0, i64, ['load-acq', i64, ['i64->ptr', hp], 0]],
                        [want0, i64, ['+', [load, i64, ['i64->ptr', cw], 72], 1]],
                        [shs0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]
                    ],
                    [
                        'if',
                        ['and', ['==', cell0, want0], ['!=', shs0, 0]],
                        [
                            'let',
                            [[sp0, i64, ['+', shs0, [shl, ['-', want0, 1], 7]]]],
                            ['if', ['!=', [xchg, i64, ['i64->ptr', sp0], 0, 1], 0], ['call-void', "rt_spin_lock", sp0]],
                            ['if', ['==', ['load-acq', i64, ['i64->ptr', hp], 0], want0], [ret, sp0]],
                            ['store-rel', i64, ['i64->ptr', sp0], 0, 0]
                        ]
                    ],
                    [
                        'if',
                        ['==', cell0, 0],
                        [
                            'let*',
                            [
                                [nws, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]],
                                [
                                    want,
                                    i64,
                                    [
                                        'if',
                                        ['and', ['>', nws, 1], ['!=', persist, 2]],
                                        ['+', [urem, [xadd, i64, ['i64->ptr', ['sym-addr', "acr_reactor_home_rr"]], 0, 1], nws], 1],
                                        want0
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['!=', shs0, 0], ['<=', want, nws]],
                                [
                                    'let',
                                    [[sp, i64, ['+', shs0, [shl, ['-', want, 1], 7]]]],
                                    ['if', ['!=', [xchg, i64, ['i64->ptr', sp], 0, 1], 0], ['call-void', "rt_spin_lock", sp]],
                                    [
                                        'let-mv',
                                        [['_seen', i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', hp], 0, 0, want],
                                        ['if', ok, [ret, sp]]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', sp], 0, 0]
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
                    'let*',
                    [
                        [tag, i64, ['if', ['==', hp, 0], 0, ['and', ['load-acq', i64, ['i64->ptr', hp], 0], 65535]]],
                        [
                            shs,
                            i64,
                            ['if', ['==', tag, 0], 0, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]
                        ],
                        [
                            sp,
                            i64,
                            [
                                'if',
                                ['==', tag, 0],
                                [call, "rt_acr_reactor_default_shard", fd],
                                ['+', shs, [shl, ['-', tag, 1], 7]]
                            ]
                        ]
                    ],
                    ['if', ['!=', [xchg, i64, ['i64->ptr', sp], 0, 1], 0], ['call-void', "rt_spin_lock", sp]],
                    [
                        'if',
                        ['and', ['==', tag, 0], ['==', [call, "rt_acr_reactor_claim_fallback", hp], 0]],
                        [progn, ['call-void', "rt_spin_unlock", sp], [continue]]
                    ],
                    [
                        'let',
                        [[cell, i64, ['if', ['==', hp, 0], 0, ['load-acq', i64, ['i64->ptr', hp], 0]]]],
                        [
                            'if',
                            ['and', ['==', ['and', cell, 65535], tag], ['==', [load, i64, ['i64->ptr', sp], 64], tag]],
                            [
                                progn,
                                ['if', ['or', ['==', hp, 0], ['>=', moves, 2], ['==', persist, 0]], [ret, sp]],
                                [
                                    'if',
                                    ['==', cw, 0],
                                    [
                                        'let',
                                        [[workers, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]]],
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['==', tag, 1],
                                                ['!=', workers, 0],
                                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0], 1],
                                                ['==', ['load-acq', i64, ['i64->ptr', workers], 176], 0]
                                            ],
                                            [
                                                'let',
                                                [[rh, i64, [call, "rt_acr_reactor_rehome", sp, fd, hp, cell, 0, 0]]],
                                                [
                                                    'if',
                                                    ['!=', rh, 0],
                                                    [
                                                        progn,
                                                        ['call-void', "rt_spin_unlock", sp],
                                                        ['if', ['==', rh, 3], ['call-void', "rt_acr_uring_retire", sp], ['set!', moves, ['+', moves, 1]]],
                                                        [continue]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [ret, sp]
                                    ]
                                ],
                                [
                                    'let',
                                    [[want, i64, ['+', [load, i64, ['i64->ptr', cw], 72], 1]]],
                                    [
                                        'if',
                                        ['==', want, tag],
                                        [progn, ['if', ['!=', cell, tag], ['store-rel', i64, ['i64->ptr', hp], 0, tag]], [ret, sp]]
                                    ],
                                    [
                                        'let',
                                        [[rh, i64, [call, "rt_acr_reactor_rehome", sp, fd, hp, cell, want, ['if', ['==', persist, 2], 1, 0]]]],
                                        ['if', ['==', rh, 0], [ret, sp]],
                                        [
                                            'if',
                                            ['==', rh, 3],
                                            [progn, ['call-void', "rt_spin_unlock", sp], ['call-void', "rt_acr_uring_retire", sp], [continue]]
                                        ],
                                        ['set!', moves, ['if', ['==', rh, 2], 2, ['+', moves, 1]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", sp]
                ]
            ]
        ],
        [ret, 0]
    ]].

%% Emit epoll event packing and the indexed deadline min-heap.
% local
xa_acr_reactor_core_heap_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_pack_ev",
            [[ev_ptr, i64], [ev_mask, i64], [data_val, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i32, ['i64->ptr', ev_ptr], 0, [trunc, i32, ev_mask]],
            [
                'if',
                ['==', ['arch-id'], 0],
                [store, i64, ['i64->ptr', ev_ptr], 4, data_val],
                [
                    progn,
                    [store, i32, ['i64->ptr', ev_ptr], 4, [trunc, i32, 0]],
                    [store, i64, ['i64->ptr', ev_ptr], 8, data_val]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_fdwt_ptr",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', fd, 0], ['>=', fd, 1048576]], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [ret, ['+', ['+', tbl, 8], [shl, fd, 6]]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_heap_place",
            [[hp, i64], [i, i64], [dl, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[e, i64, ['+', hp, [shl, i, 4]]]],
                [store, i64, ['i64->ptr', e], 0, dl],
                [store, i64, ['i64->ptr', e], 8, w],
                [store, i64, ['i64->ptr', w], 88, ['+', i, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_heap_up",
            [[hp, i64], [i0, i64], [dl, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, i0]],
                [
                    while,
                    ['>', i, 0],
                    [
                        'let*',
                        [
                            [p, i64, [shr, ['-', i, 1], 1]],
                            [pe, i64, ['+', hp, [shl, p, 4]]],
                            [pdl, i64, [load, i64, ['i64->ptr', pe], 0]]
                        ],
                        ['if', ['<=', pdl, dl], [break]],
                        ['call-void', "rt_acr_reactor_heap_place", hp, i, pdl, [load, i64, ['i64->ptr', pe], 8]],
                        ['set!', i, p]
                    ]
                ],
                ['call-void', "rt_acr_reactor_heap_place", hp, i, dl, w]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_heap_down",
            [[hp, i64], [n, i64], [i0, i64], [dl, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, i0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[c, i64, ['+', [shl, i, 1], 1]]],
                        ['if', ['>=', c, n], [break]],
                        [
                            'let',
                            [[cdl, i64, [load, i64, ['i64->ptr', ['+', hp, [shl, c, 4]]], 0]]],
                            [
                                'if',
                                ['<', ['+', c, 1], n],
                                [
                                    'let',
                                    [[rdl, i64, [load, i64, ['i64->ptr', ['+', hp, [shl, ['+', c, 1], 4]]], 0]]],
                                    ['if', ['<', rdl, cdl], [progn, ['set!', c, ['+', c, 1]], ['set!', cdl, rdl]]]
                                ]
                            ],
                            ['if', ['<=', dl, cdl], [break]],
                            [
                                'call-void',
                                "rt_acr_reactor_heap_place",
                                hp,
                                i,
                                cdl,
                                [load, i64, ['i64->ptr', ['+', hp, [shl, c, 4]]], 8]
                            ],
                            ['set!', i, c]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_reactor_heap_place", hp, i, dl, w]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_heap_push",
            [[sb, i64], [w, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [n, i64, [load, i64, ['i64->ptr', sb], 104]],
                    [cap, i64, [load, i64, ['i64->ptr', sb], 112]],
                    [hp, i64, [load, i64, ['i64->ptr', sb], 96]]
                ],
                [
                    'if',
                    ['>=', n, cap],
                    [
                        'let',
                        [[ncap, i64, ['if', ['==', cap, 0], 256, [shl, cap, 1]]]],
                        ['if', ['>', ncap, 268435456], [ret, -12]],
                        [
                            'let',
                            [[nb, i64, [sys, mmap, 0, [shl, ncap, 4], 3, 34, -1, 0]]],
                            ['if', ['or', ['<=', nb, 0], ['u>', nb, -4096]], [ret, -12]],
                            ['if', ['>', n, 0], [memcpy, ['i64->ptr', nb], ['i64->ptr', hp], [shl, n, 4]]],
                            ['if', ['!=', hp, 0], ['sys-void', munmap, hp, [shl, cap, 4]]],
                            [store, i64, ['i64->ptr', sb], 96, nb],
                            [store, i64, ['i64->ptr', sb], 112, ncap],
                            ['set!', hp, nb]
                        ]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', sb], 104, ['+', n, 1]],
                ['call-void', "rt_acr_reactor_heap_up", hp, n, [load, i64, ['i64->ptr', w], 32], w],
                [ret, 0]
            ]
        ]
    ].

%% Emit heap removal, waiter link/unlink and one-shot rearm or delete.
% local
xa_acr_reactor_core_link_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_heap_remove",
            [[sb, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [hi, i64, [load, i64, ['i64->ptr', w], 88]],
                    [cnt, i64, [load, i64, ['i64->ptr', sb], 104]],
                    [hp, i64, [load, i64, ['i64->ptr', sb], 96]]
                ],
                [store, i64, ['i64->ptr', w], 88, 0],
                ['if', ['or', ['<=', hi, 0], ['>', hi, cnt]], [ret]],
                ['if', ['!=', [load, i64, ['i64->ptr', ['+', hp, [shl, ['-', hi, 1], 4]]], 8], w], [ret]],
                [
                    'let',
                    [[i, i64, ['-', hi, 1]], [n, i64, ['-', cnt, 1]]],
                    [store, i64, ['i64->ptr', sb], 104, n],
                    [
                        'if',
                        ['==', n, 0],
                        [
                            'let',
                            [[hint, i64, ['if', ['==', [load, i64, ['i64->ptr', sb], 64], 0], 32, 40]]],
                            ['store-rel', i64, ['i64->ptr', ['+', sb, hint]], 0, 0]
                        ]
                    ],
                    ['if', ['==', i, n], [ret]],
                    [
                        'let*',
                        [
                            [le, i64, ['+', hp, [shl, n, 4]]],
                            [ldl, i64, [load, i64, ['i64->ptr', le], 0]],
                            [lw, i64, [load, i64, ['i64->ptr', le], 8]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['>', i, 0],
                                ['<', ldl, [load, i64, ['i64->ptr', ['+', hp, [shl, [shr, ['-', i, 1], 1], 4]]], 0]]
                            ],
                            ['call-void', "rt_acr_reactor_heap_up", hp, i, ldl, lw],
                            ['call-void', "rt_acr_reactor_heap_down", hp, n, i, ldl, lw]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_link_locked",
            [[whd, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[old_hd, i64, [load, i64, ['i64->ptr', whd], 0]]],
                [store, i64, ['i64->ptr', w], 0, old_hd],
                [store, i64, ['i64->ptr', w], 8, 0],
                ['if', ['!=', old_hd, 0], [store, i64, ['i64->ptr', old_hd], 8, w]],
                [store, i64, ['i64->ptr', whd], 0, w],
                [store, i64, ['i64->ptr', w], 120, 0],
                [store, i64, ['i64->ptr', w], 128, 0],
                [
                    'let*',
                    [
                        [wfd, i64, [load, i64, ['i64->ptr', w], 16]],
                        [
                            fdst,
                            i64,
                            [
                                'if',
                                ['u<', wfd, 1048576],
                                ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0],
                                0
                            ]
                        ],
                        [wp, i64, ['if', ['!=', fdst, 0], ['+', ['+', fdst, 8], [shl, wfd, 6]], 0]]
                    ],
                    [
                        'if',
                        ['!=', wp, 0],
                        [
                            'let',
                            [[fh, i64, [load, i64, ['i64->ptr', wp], 0]]],
                            [store, i64, ['i64->ptr', w], 120, fh],
                            ['if', ['!=', fh, 0], [store, i64, ['i64->ptr', fh], 128, w]],
                            [store, i64, ['i64->ptr', wp], 0, w]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [[sb, i64, ['-', whd, 24]], [owner, i64, [load, i64, ['i64->ptr', sb], 64]]],
                [
                    'if',
                    ['!=', owner, 0],
                    [
                        'let',
                        [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                        [
                            'if',
                            ['and', ['!=', cw, 0], ['==', ['+', [load, i64, ['i64->ptr', cw], 72], 1], owner]],
                            ['store-rel', i64, ['i64->ptr', sb], 32, ['+', [load, i64, ['i64->ptr', sb], 32], 1]],
                            [xadd, i64, ['i64->ptr', sb], 32, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_unlink_locked",
            [[whd, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', w], 88], 0],
                ['call-void', "rt_acr_reactor_heap_remove", ['-', whd, 24], w]
            ],
            [
                'let*',
                [
                    [nxt, i64, [load, i64, ['i64->ptr', w], 0]],
                    [prv, i64, [load, i64, ['i64->ptr', w], 8]],
                    [wfd, i64, [load, i64, ['i64->ptr', w], 16]],
                    [
                        fdst,
                        i64,
                        [
                            'if',
                            ['u<', wfd, 1048576],
                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0],
                            0
                        ]
                    ],
                    [wp, i64, ['if', ['!=', fdst, 0], ['+', ['+', fdst, 8], [shl, wfd, 6]], 0]]
                ],
                [
                    'if',
                    ['!=', prv, 0],
                    [store, i64, ['i64->ptr', prv], 0, nxt],
                    [store, i64, ['i64->ptr', whd], 0, nxt]
                ],
                ['if', ['!=', nxt, 0], [store, i64, ['i64->ptr', nxt], 8, prv]],
                [
                    'if',
                    ['!=', wp, 0],
                    [
                        'let',
                        [[fn, i64, [load, i64, ['i64->ptr', w], 120]], [fp, i64, [load, i64, ['i64->ptr', w], 128]]],
                        [
                            'if',
                            ['!=', fp, 0],
                            [store, i64, ['i64->ptr', fp], 120, fn],
                            ['if', ['==', [load, i64, ['i64->ptr', wp], 0], w], [store, i64, ['i64->ptr', wp], 0, fn]]
                        ],
                        ['if', ['!=', fn, 0], [store, i64, ['i64->ptr', fn], 128, fp]]
                    ]
                ],
                [store, i64, ['i64->ptr', w], 0, 0],
                [store, i64, ['i64->ptr', w], 8, 0],
                [store, i64, ['i64->ptr', w], 120, 0],
                [store, i64, ['i64->ptr', w], 128, 0],
                [
                    'let',
                    [[sb, i64, ['-', whd, 24]]],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', sb], 64], 0],
                        [
                            'let',
                            [
                                [ring, i64, [load, i64, ['i64->ptr', sb], 48]],
                                [remaining, i64, ['-', [load, i64, ['i64->ptr', sb], 32], 1]]
                            ],
                            [
                                'if',
                                ['!=', ring, 0],
                                [
                                    progn,
                                    ['if', ['==', [load, i64, ['i64->ptr', ring], 280], w], [store, i64, ['i64->ptr', ring], 280, nxt]],
                                    [
                                        'if',
                                        ['==', [load, i64, ['i64->ptr', w], 112], 6],
                                        ['store-rel', i64, ['i64->ptr', ring], 4200, 1]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', remaining, 0],
                                [progn, ['store-rel', i64, ['i64->ptr', sb], 80, 0], ['store-rel', i64, ['i64->ptr', sb], 40, 0]]
                            ],
                            ['store-rel', i64, ['i64->ptr', sb], 32, remaining]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_fd_iter",
            [[whd, i64], [fd, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[wp, i64, [call, "rt_acr_reactor_fdwt_ptr", fd]]],
                ['if', ['==', wp, 0], [ret, [load, i64, ['i64->ptr', whd], 0], 0]],
                [ret, [load, i64, ['i64->ptr', wp], 0], 120]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_rearm_or_del_locked",
            [[whd, i64], [epfd, i64], [fd, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret]],
            [
                'let-mv',
                [[c0, i64], [noff, i64]],
                [call, "rt_acr_reactor_fd_iter", whd, fd],
                [
                    'let',
                    [[cur, i64, c0], [mask, i64, 0], [rep, i64, 0]],
                    [
                        while,
                        ['!=', cur, 0],
                        [
                            'if',
                            [
                                'and',
                                ['==', [load, i64, ['i64->ptr', cur], 16], fd],
                                ['==', [load, i64, ['i64->ptr', cur], 112], 0]
                            ],
                            [
                                progn,
                                ['set!', mask, ['or', mask, [load, i64, ['i64->ptr', cur], 24]]],
                                ['if', ['==', rep, 0], ['set!', rep, cur]]
                            ]
                        ],
                        ['set!', cur, [load, i64, ['i64->ptr', ['+', cur, noff]], 0]]
                    ],
                    [
                        'if',
                        ['==', rep, 0],
                        [call, "rt_acr_sys_epoll_ctl", epfd, 2, fd, 0],
                        [
                            'let',
                            [[ev_i, i64, ['ptr->i64', [alloca, 16]]]],
                            [
                                'call-void',
                                "rt_acr_reactor_pack_ev",
                                ev_i,
                                ['or', mask, 1073741824],
                                ['or', [shl, [load, i64, ['i64->ptr', rep], 136], 32], ['+', fd, 1]]
                            ],
                            [
                                'let',
                                [[rc, i64, [call, "rt_acr_sys_epoll_ctl", epfd, 3, fd, ev_i]]],
                                ['if', ['==', rc, -2], [call, "rt_acr_sys_epoll_ctl", epfd, 1, fd, ev_i]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit fd state/epoch pointers, edge-trigger checks, wake lists and the timed epoll wait.
% local
xa_acr_reactor_core_fdst_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_fdst_ptr",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', fd, 0], ['>=', fd, 1048576]], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [ret, ['+', tbl, [shl, fd, 6]]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_fdep_ptr",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', fd, 0], ['>=', fd, 1048576]], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [ret, ['+', ['+', tbl, 4], [shl, fd, 6]]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_fd_et_locked",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]]],
                ['if', ['==', sp, 0], [ret, 0]],
                [ret, ['if', ['!=', ['and', [zext, i64, [load, i32, ['i64->ptr', sp], 0]], 128], 0], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wake_list",
            [[wake_head, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[cur, i64, wake_head]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [act, i64, [load, i64, ['i64->ptr', cur], 40]]],
                        [xadd, i64, ['i64->ptr', act], 208, 1],
                        ['store-rel', i64, ['i64->ptr', cur], 56, 1],
                        ['call-void', "rt_acr_wake_from_io", act],
                        ['call-void', "rt_acr_desc_release", act],
                        ['set!', cur, nxt]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_timeout_ns",
            [[dl, i64], [now, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', dl, 0], [ret, -1]],
            ['if', ['or', ['<', now, 0], ['<=', dl, now]], [ret, 0]],
            ['let', [[d, i64, ['-', dl, now]]], [ret, ['if', ['>=', d, 1000000000], 1000000000, d]]]
        ],
        [
            routine,
            "rt_acr_reactor_epoll_wait",
            [[epfd, i64], [buf, i64], [ns, i64], [ts, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    android,
                    ['if', ['<=', ns, 0], [tailcall, "rt_acr_sys_epoll_pwait", epfd, buf, 64, ns, 0, 8]],
                    [tailcall, "rt_acr_sys_epoll_pwait", epfd, buf, 64, [sdiv, ['+', ns, 999999], 1000000], 0, 8]
                ],
                [
                    portable,
                    ['if', ['<=', ns, 0], [tailcall, "rt_acr_sys_epoll_pwait", epfd, buf, 64, ns, 0, 8]],
                    [
                        'if',
                        ['>=', ns, 10000000],
                        [tailcall, "rt_acr_sys_epoll_pwait", epfd, buf, 64, [sdiv, ['+', ns, 999999], 1000000], 0, 8]
                    ],
                    [
                        'let',
                        [[disabled, i64, ['sym-addr', "acr_reactor_no_pwait2"]]],
                        [
                            'if',
                            ['==', ['load-acq', i64, ['i64->ptr', disabled], 0], 0],
                            [
                                'let',
                                [[sec, i64, ['if', ['>=', ns, 1000000000], 1, 0]]],
                                [store, i64, ['i64->ptr', ts], 0, sec],
                                [store, i64, ['i64->ptr', ts], 8, ['-', ns, ['*', sec, 1000000000]]],
                                [
                                    'let',
                                    [[rc, i64, [call, "rt_acr_sys_epoll_pwait2", epfd, buf, 64, ts, 0, 8]]],
                                    ['if', ['and', ['!=', rc, -38], ['!=', rc, -1], ['!=', rc, -13]], [ret, rc]],
                                    ['store-rel', i64, ['i64->ptr', disabled], 0, 1]
                                ]
                            ]
                        ]
                    ],
                    [tailcall, "rt_acr_sys_epoll_pwait", epfd, buf, 64, [sdiv, ['+', ns, 999999], 1000000], 0, 8]
                ]
            ]
        ]
    ].

%% Emit bounded hit-adaptive active-worker epoll micro-recheck before OS sleep.
% local
xa_acr_reactor_core_repoll_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_epoll_repoll",
            [[w, i64], [epfd, i64], [ev_buf, i64], [self_act, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [stc, i64, [load, i64, ['i64->ptr', w], 48]],
                    [bud, i64, [load, i64, ['i64->ptr', ['+', stc, 128088]], 0]]
                ],
                [
                    'if',
                    ['<=', bud, 0],
                    [
                        'let',
                        [[pc, i64, ['+', [load, i64, ['i64->ptr', ['+', stc, 128096]], 0], 1]]],
                        [store, i64, ['i64->ptr', ['+', stc, 128096]], 0, pc],
                        ['if', ['!=', ['and', pc, 15], 0], [ret, 0]],
                        ['set!', bud, 1]
                    ]
                ],
                [
                    'let',
                    [[r, i64, 0]],
                    [
                        while,
                        ['<', r, bud],
                        [
                            impl,
                            [
                                'acr-lib',
                                ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0], 0], [ret, 0]]
                            ]
                        ],
                        [
                            'let',
                            [[s, i64, 0]],
                            [
                                while,
                                ['<', s, 24],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['load-acq', i64, ['i64->ptr', w], 8], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', w], 80], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['+', stc, 130304]], 0], 0],
                                        ['!=', ['load-acq', i64, ['i64->ptr', self_act], 216], 0],
                                        ['==', ['load-acq', i64, ['i64->ptr', self_act], 192], 2]
                                    ],
                                    [ret, 0]
                                ],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['set!', s, ['+', s, 4]]
                            ]
                        ],
                        [
                            'let',
                            [[n, i64, [call, "rt_acr_sys_epoll_pwait", epfd, ev_buf, 64, 0, 0, 8]]],
                            [
                                'if',
                                ['>', n, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, ['if', ['<', bud, 3], ['+', bud, 1], 3]],
                                    [ret, n]
                                ]
                            ],
                            ['if', ['<', n, 0], [ret, n]]
                        ],
                        ['set!', r, ['+', r, 1]]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, 0],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_arm_rel_idle",
            [[w, i64], [sh, i64], [stc, i64], [is_own, i64], [take_first, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[now2, i64, [call, "rt_acr_now_ns"]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', is_own, 0],
                        ['>', now2, 0],
                        ['>', now2, [load, i64, ['i64->ptr', ['+', stc, 126464]], 0]]
                    ],
                    [store, i64, ['i64->ptr', ['+', stc, 126464]], 0, now2]
                ],
                ['call-void', "rt_spin_lock", sh],
                [
                    'let-mv',
                    [['_nx', i64], [wake, i64]],
                    [call, "rt_acr_reactor_expire_locked", sh, ['if', ['<', now2, 0], 9223372036854775807, now2], 0],
                    ['call-void', "rt_spin_unlock", sh],
                    ['if', ['!=', is_own, 0], [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, 0]],
                    ['if', ['!=', wake, 0], [ret, [call, "rt_acr_wake_batch_on_worker", w, wake, take_first]]],
                    [ret, 0]
                ]
            ]
        ]
    ].

%% Emit shard polling and the stalled-peer probe.
% local
xa_acr_reactor_core_poll_routines() ->
    [[routine, "rt_acr_reactor_poll_shard_ex", [[w, i64], [sid, i64], [blocking, i64], [timer_dl, i64], [take_first, i64], [out_act, i64]], '->', nil, [attrs, noguard], ['let', [[shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]]], ['if', ['==', shs, 0], [ret]], ['let', [[nsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]], ['if', ['or', ['<', sid, 0], ['>=', sid, nsh]], [ret]], ['let', [[sh, i64, ['+', shs, [shl, sid, 7]]]], [
        'if',
        [
            'and',
            ['<=', ['load-acq', i64, ['i64->ptr', sh], 32], 0],
            ['==', ['load-acq', i64, ['i64->ptr', sh], 48], 0]
        ],
        [ret]
    ], [
        'let',
        [[held, i64, 0]],
        [
            while,
            ['==', held, 0],
            [
                'let-mv',
                [['_old', i64], [ok, b1]],
                [cas, i64, ['i64->ptr', sh], 88, 0, 1],
                ['if', ok, ['set!', held, 1], ['if', ['==', blocking, 0], [ret], ['spin-hint']]]
            ]
        ]
    ], [
        'let*',
        [
            [first_act, i64, 0],
            [ndl, i64, ['load-acq', i64, ['i64->ptr', sh], 40]],
            [is_own, i64, ['if', ['==', sid, [load, i64, ['i64->ptr', w], 72]], 1, 0]],
            [stc, i64, [load, i64, ['i64->ptr', w], 48]],
            [def_rel, i64, ['if', ['!=', ['and', ['load-acq', i64, ['i64->ptr', sh], 80], 2], 0], 1, 0]],
            [
                need_clk,
                i64,
                [
                    'if',
                    [
                        'or',
                        ['!=', ndl, 0],
                        ['and', ['!=', blocking, 0], ['or', ['>', timer_dl, 0], ['!=', def_rel, 0]]],
                        ['and', ['!=', def_rel, 0], ['==', is_own, 0]]
                    ],
                    1,
                    0
                ]
            ],
            [now, i64, 0],
            [arm_now, i64, 0],
            [ns, i64, 0],
            [do_wait, i64, 1]
        ],
        [
            'if',
            ['and', ['==', need_clk, 0], ['!=', def_rel, 0], ['!=', is_own, 0]],
            [
                'let',
                [[pc_d, i64, ['+', [load, i64, ['i64->ptr', ['+', stc, 128104]], 0], 1]]],
                [store, i64, ['i64->ptr', ['+', stc, 128104]], 0, pc_d],
                [
                    'if',
                    ['or', ['==', ['and', pc_d, 3], 0], ['<=', [load, i64, ['i64->ptr', ['+', stc, 127512]], 0], 1]],
                    ['set!', need_clk, 1]
                ]
            ]
        ],
        ['if', ['!=', need_clk, 0], ['set!', now, [call, "rt_acr_now_ns"]]],
        [
            'if',
            ['!=', is_own, 0],
            [
                progn,
                [
                    'if',
                    ['and', ['>', now, 0], ['>', now, [load, i64, ['i64->ptr', ['+', stc, 126464]], 0]]],
                    [store, i64, ['i64->ptr', ['+', stc, 126464]], 0, now]
                ],
                [
                    'if',
                    ['==', def_rel, 0],
                    [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, 0],
                    [
                        'if',
                        ['!=', need_clk, 0],
                        [
                            'let',
                            [[t0, i64, [load, i64, ['i64->ptr', ['+', stc, 127512]], 0]]],
                            [
                                'if',
                                ['<=', t0, 1],
                                ['if', ['>', now, 0], [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, now]],
                                ['if', ['or', ['<', now, t0], ['>=', ['-', now, t0], 12000000]], ['set!', arm_now, 1]]
                            ]
                        ]
                    ]
                ]
            ],
            ['if', ['and', ['!=', def_rel, 0], ['==', blocking, 0]], ['set!', arm_now, 1]]
        ],
        [
            while,
            ['or', ['!=', arm_now, 0], ['and', ['!=', ndl, 0], ['or', ['<', now, 0], ['>=', now, ndl]]]],
            ['set!', arm_now, 0],
            ['call-void', "rt_spin_lock", sh],
            [
                'let-mv',
                [[next, i64], [wake, i64]],
                [call, "rt_acr_reactor_expire_locked", sh, ['if', ['<', now, 0], 9223372036854775807, now], 0],
                ['call-void', "rt_spin_unlock", sh],
                ['set!', ndl, next],
                ['set!', def_rel, 0],
                ['if', ['!=', is_own, 0], [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, 0]],
                [
                    'if',
                    ['!=', wake, 0],
                    [
                        'let',
                        [
                            [
                                first,
                                i64,
                                [call, "rt_acr_wake_batch_on_worker", w, wake, ['if', ['==', first_act, 0], take_first, 0]]
                            ]
                        ],
                        ['if', ['!=', first, 0], ['set!', first_act, first]]
                    ]
                ]
            ]
        ],
        [
            'if',
            ['and', ['==', first_act, 0], ['!=', do_wait, 0], ['!=', blocking, 0]],
            [
                'let*',
                [
                    [cap_rel, i64, ['if', ['and', ['!=', def_rel, 0], ['>', now, 0]], ['+', now, 2000000], 0]],
                    [
                        eff_ndl,
                        i64,
                        ['if', ['and', ['!=', cap_rel, 0], ['or', ['==', ndl, 0], ['<', cap_rel, ndl]]], cap_rel, ndl]
                    ],
                    [
                        early,
                        i64,
                        [
                            'if',
                            ['and', ['>', timer_dl, 0], ['or', ['==', eff_ndl, 0], ['<', timer_dl, eff_ndl]]],
                            timer_dl,
                            eff_ndl
                        ]
                    ]
                ],
                ['set!', ns, [call, "rt_acr_reactor_timeout_ns", early, now]],
                [
                    xchg,
                    i64,
                    ['i64->ptr', sh],
                    72,
                    ['if', ['<', ns, 0], 0, ['+', now, ['*', [sdiv, ['+', ns, 999999], 1000000], 1000000]]]
                ],
                [
                    'let',
                    [[ndl2, i64, ['load-acq', i64, ['i64->ptr', sh], 40]]],
                    [
                        'if',
                        ['and', ['!=', ndl2, 0], ['or', ['==', early, 0], ['<', ndl2, early]]],
                        [
                            progn,
                            ['if', ['==', now, 0], ['set!', now, [call, "rt_acr_now_ns"]]],
                            ['set!', ns, [call, "rt_acr_reactor_timeout_ns", ndl2, now]],
                            [xchg, i64, ['i64->ptr', sh], 72, ['+', now, ['*', [sdiv, ['+', ns, 999999], 1000000], 1000000]]]
                        ]
                    ]
                ],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', w], 176], 2], ['set!', do_wait, 0]]
            ]
        ],
        [
            'let',
            [[ring, i64, [load, i64, ['i64->ptr', sh], 48]]],
            [
                'if',
                ['and', ['!=', ring, 0], ['==', first_act, 0], ['!=', do_wait, 0]],
                [
                    'let*',
                    [
                        [own, i64, ['if', ['==', sid, [load, i64, ['i64->ptr', w], 72]], 1, 0]],
                        [wake, i64, [call, "rt_acr_uring_inline_poll", sh, ring, ns, own]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', wake, 0],
                            ['==', blocking, 0],
                            ['!=', take_first, 0],
                            ['!=', own, 0],
                            ['==', ['load-acq', i64, ['i64->ptr', sh], 48], ring],
                            ['or', ['==', ndl, 0], ['>', ['-', ndl, now], 1000000]],
                            ['!=', ['load-acq', i64, ['i64->ptr', ring], 232], 0],
                            ['==', ['load-acq', i64, ['i64->ptr', ring], 216], 0],
                            ['==', [load, i64, ['i64->ptr', ring], 176], 1],
                            ['==', ['load-acq', i64, ['i64->ptr', ring], 392], 0]
                        ],
                        [
                            'let',
                            [[sa, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                            [
                                'if',
                                ['and', ['!=', sa, 0], ['!=', [call, "rt_acr_uring_repoll", w, ring, sa], 0]],
                                ['set!', wake, [call, "rt_acr_uring_inline_poll", sh, ring, 0, own]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['!=', wake, 0],
                        [
                            progn,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', blocking, 0],
                                    ['!=', own, 0],
                                    ['==', [load, i64, ['i64->ptr', ['+', stc, 128088]], 0], 0]
                                ],
                                [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, 2]
                            ],
                            ['set!', first_act, [call, "rt_acr_wake_batch_on_worker", w, wake, take_first]]
                        ],
                        [
                            'if',
                            ['and', ['!=', blocking, 0], ['!=', def_rel, 0]],
                            ['set!', first_act, [call, "rt_acr_reactor_arm_rel_idle", w, sh, stc, is_own, take_first]]
                        ]
                    ],
                    ['set!', do_wait, 0]
                ]
            ]
        ],
        [
            'if',
            ['and', ['==', first_act, 0], ['!=', do_wait, 0]],
            [
                'let*',
                [
                    [epfd_w, i64, [load, i64, ['i64->ptr', sh], 8]],
                    [ev_buf, i64, ['ptr->i64', [alloca, 1024]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]],
                    [
                        n,
                        i64,
                        [
                            'if',
                            ['==', blocking, 0],
                            [call, "rt_acr_sys_epoll_pwait", epfd_w, ev_buf, 64, 0, 0, 8],
                            [call, "rt_acr_reactor_epoll_wait", epfd_w, ev_buf, ns, ts]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', n, 0],
                        ['==', blocking, 0],
                        ['!=', take_first, 0],
                        ['!=', is_own, 0],
                        ['or', ['==', ndl, 0], ['>', ['-', ndl, now], 1000000]]
                    ],
                    [
                        'let',
                        [[sa, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                        ['if', ['!=', sa, 0], ['set!', n, [call, "rt_acr_reactor_epoll_repoll", w, epfd_w, ev_buf, sa]]]
                    ]
                ],
                [
                    'if',
                    ['>', n, 0],
                    [
                        progn,
                        [
                            'if',
                            ['and', ['!=', blocking, 0], ['!=', is_own, 0], ['>=', n, 2]],
                            [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, 1]
                        ],
                        ['if', ['!=', [xchg, i64, ['i64->ptr', sh], 0, 1], 0], ['call-void', "rt_spin_lock", sh]],
                        [
                            'let-mv',
                            [[wake, i64], [info, i64]],
                            [call, "rt_acr_reactor_dispatch_locked", sh, ev_buf, n, 0],
                            ['store-rel', i64, ['i64->ptr', sh], 0, 0],
                            [
                                'if',
                                ['and', ['!=', ['and', info, 1], 0], ['==', sid, [load, i64, ['i64->ptr', w], 72]]],
                                ['call-void', "rt_acr_reactor_evfd_drain", sh]
                            ],
                            [
                                'if',
                                ['!=', wake, 0],
                                ['set!', first_act, [call, "rt_acr_wake_batch_on_worker", w, wake, take_first]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['==', n, 0], ['!=', blocking, 0], ['!=', def_rel, 0]],
                        ['set!', first_act, [call, "rt_acr_reactor_arm_rel_idle", w, sh, stc, is_own, take_first]]
                    ]
                ]
            ]
        ],
        ['if', ['!=', blocking, 0], ['store-rel', i64, ['i64->ptr', sh], 72, 0]],
        ['store-rel', i64, ['i64->ptr', sh], 88, 0],
        [
            'if',
            ['!=', ['load-acq', i64, ['i64->ptr', sh], 56], 0],
            ['call-void', "rt_acr_upb_accept_release", sh]
        ],
        ['if', ['!=', out_act, 0], [store, i64, ['i64->ptr', out_act], 0, first_act]]
    ]]]]], [
        routine,
        "rt_acr_reactor_poll_shard",
        [[w, i64], [blocking, i64], [timer_dl, i64], [take_first, i64], [out_act, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            tailcall,
            "rt_acr_reactor_poll_shard_ex",
            w,
            [load, i64, ['i64->ptr', w], 72],
            blocking,
            timer_dl,
            take_first,
            out_act
        ]
    ]].

%% Emit the stalled-peer progress detector used by steal-polling.
% local
xa_acr_reactor_core_stalled_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_peer_stalled",
            [[w, i64], [sid, i64], [own, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [snap, i64, ['+', ['+', [load, i64, ['i64->ptr', w], 48], 118784], [shl, ['and', sid, 255], 4]]],
                    [
                        tk,
                        i64,
                        [
                            '+',
                            [shl, ['load-acq', i64, ['i64->ptr', own], 144], 7],
                            ['load-acq', i64, ['i64->ptr', own], 120]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', tk, [load, i64, ['i64->ptr', snap], 0]],
                    [progn, [store, i64, ['i64->ptr', snap], 0, tk], [store, i64, ['i64->ptr', snap], 8, 0], [ret, 0]]
                ],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]], [t0, i64, [load, i64, ['i64->ptr', snap], 8]]],
                    [
                        'if',
                        ['==', t0, 0],
                        [progn, [store, i64, ['i64->ptr', snap], 8, ['if', ['<=', now, 0], 1, now]], [ret, 0]]
                    ],
                    [ret, ['if', ['or', ['<', now, t0], ['>=', ['-', now, t0], 200000]], 1, 0]]
                ]
            ]
        ]
    ].

%% Emit peer-shard poll stealing and final-close fd deregistration.
% local
xa_acr_reactor_core_steal_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_steal_poll_peers",
            [[w, i64], [take_first, i64], [out_act, i64], [out_dl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [nsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]],
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]]
                ],
                ['if', ['or', ['==', shs, 0], ['<=', nsh, 1], ['==', warr, 0], ['<=', nw, 1]], [ret]],
                [
                    'let',
                    [
                        [wid, i64, [load, i64, ['i64->ptr', w], 72]],
                        [lim, i64, ['if', ['<', nsh, nw], nsh, nw]],
                        [now_p, i64, 0],
                        [sid, i64, 0]
                    ],
                    [
                        while,
                        ['<', sid, lim],
                        [
                            'if',
                            ['!=', sid, wid],
                            [
                                'let',
                                [[sh, i64, ['+', shs, [shl, sid, 7]]], [own, i64, ['+', warr, ['*', sid, 192]]]],
                                [
                                    'let',
                                    [
                                        [omode, i64, ['load-acq', i64, ['i64->ptr', own], 176]],
                                        [fw, i64, ['and', ['load-acq', i64, ['i64->ptr', sh], 80], 1]],
                                        [stalled, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['or', ['==', omode, 0], ['!=', fw, 0]],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['and', ['!=', omode, 2], ['!=', [call, "rt_acr_reactor_peer_stalled", w, sid, own], 0]],
                                                [
                                                    progn,
                                                    ['set!', stalled, 1],
                                                    [
                                                        'if',
                                                        ['>', ['load-acq', i64, ['i64->ptr', sh], 32], 0],
                                                        [
                                                            progn,
                                                            ['call-void', "rt_acr_reactor_poll_shard_ex", w, sid, 0, 0, take_first, out_act],
                                                            ['if', ['and', ['!=', out_act, 0], ['!=', [load, i64, ['i64->ptr', out_act], 0], 0]], [ret]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['!=', out_dl, 0],
                                                [
                                                    'if',
                                                    ['or', ['!=', stalled, 0], ['!=', fw, 0]],
                                                    [
                                                        'if',
                                                        ['>', ['load-acq', i64, ['i64->ptr', sh], 32], 0],
                                                        [
                                                            progn,
                                                            ['if', ['==', now_p, 0], ['set!', now_p, [call, "rt_acr_now_ns"]]],
                                                            [
                                                                'if',
                                                                ['>', now_p, 0],
                                                                [
                                                                    'let*',
                                                                    [[sdl, i64, ['load-acq', i64, ['i64->ptr', sh], 40]], [cap_dl, i64, ['+', now_p, 2000000]], [want, i64, ['if', ['and', ['>', sdl, now_p], ['<', sdl, cap_dl]], sdl, cap_dl]], [cur_d, i64, [load, i64, ['i64->ptr', out_dl], 0]]],
                                                                    ['if', ['or', ['==', cur_d, 0], ['<', want, cur_d]], [store, i64, ['i64->ptr', out_dl], 0, want]]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        progn,
                                                        ['if', ['==', now_p, 0], ['set!', now_p, [call, "rt_acr_now_ns"]]],
                                                        [
                                                            'if',
                                                            ['>', now_p, 0],
                                                            [
                                                                'let',
                                                                [[want, i64, ['+', now_p, 2000000]], [cur_d, i64, [load, i64, ['i64->ptr', out_dl], 0]]],
                                                                ['if', ['or', ['==', cur_d, 0], ['<', want, cur_d]], [store, i64, ['i64->ptr', out_dl], 0, want]]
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
                        ['set!', sid, ['+', sid, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_lock_delete",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[sb, i64, [call, "rt_acr_reactor_lock_home", fd]]],
                    ['if', ['==', [call, "rt_acr_uring_handoff_locked", sb], 0], [ret, sb]],
                    ['call-void', "rt_acr_uring_kick", sb],
                    ['call-void', "rt_spin_unlock", sb],
                    [while, ['!=', ['load-acq', i64, ['i64->ptr', sb], 88], 0], ['spin-hint']]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_acr_reactor_del_fd",
            [[fd, i64], [sync, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret]],
            [
                'let*',
                [
                    [sp, i64, [call, "rt_acr_reactor_lock_delete", fd]],
                    [epfd, i64, ['load-acq', i64, ['i64->ptr', sp], 8]]
                ],
                [
                    'let',
                    [
                        [whd, i64, ['+', sp, 24]],
                        [wake_head, i64, 0],
                        [moved, i64, 0],
                        [
                            ring,
                            i64,
                            ['if', ['==', [load, i64, ['i64->ptr', sp], 64], 0], 0, [load, i64, ['i64->ptr', sp], 48]]
                        ],
                        [
                            retire,
                            i64,
                            [
                                'if',
                                ['and', ['!=', [load, i64, ['i64->ptr', sp], 64], 0], ['!=', [load, i64, ['i64->ptr', sp], 48], 0]],
                                [call, "rt_acr_uring_forget_locked", sp, fd],
                                0
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', retire, 0],
                            ['!=', ring, 0],
                            ['!=', ['load-acq', i64, ['i64->ptr', ring], 392], 0],
                            ['!=', [load, i64, ['i64->ptr', ring], 232], 0],
                            ['!=', [call, "rt_acr_uring_local_p", sp], 0]
                        ],
                        ['if', ['==', [call, "rt_acr_uring_submit_locked", sp, ring], 0], ['set!', retire, 1]]
                    ],
                    [call, "rt_acr_sys_epoll_ctl", epfd, 2, fd, 0],
                    [
                        'let*',
                        [
                            [stp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]],
                            [st, i64, ['if', ['==', stp, 0], 0, [zext, i64, [load, i32, ['i64->ptr', stp], 0]]]]
                        ],
                        ['set!', moved, ['and', st, 32]],
                        ['if', ['!=', stp, 0], [store, i32, ['i64->ptr', stp], 0, [trunc, i32, ['and', st, -256]]]]
                    ],
                    [
                        'let-mv',
                        [[c0, i64], [noff, i64]],
                        [call, "rt_acr_reactor_fd_iter", whd, fd],
                        [
                            'let',
                            [[cur, i64, c0]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [[nxt, i64, [load, i64, ['i64->ptr', ['+', cur, noff]], 0]]],
                                    [
                                        'if',
                                        ['==', [load, i64, ['i64->ptr', cur], 16], fd],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_reactor_unlink_locked", whd, cur],
                                            [
                                                'if',
                                                ['!=', ['and', [load, i64, ['i64->ptr', cur], 112], 1], 0],
                                                ['call-void', "rt_acr_uring_cancel_locked", sp, cur, -9],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', cur], 48, -9],
                                                    [store, i64, ['i64->ptr', cur], 0, wake_head],
                                                    ['set!', wake_head, cur]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[hp, i64, [call, "rt_acr_reactor_fdsh_ptr", fd]]],
                        ['if', ['!=', hp, 0], ['store-rel', i64, ['i64->ptr', hp], 0, 0]]
                    ],
                    ['call-void', "rt_spin_unlock", sp],
                    ['if', ['!=', retire, 0], ['call-void', "rt_acr_uring_retire", sp]],
                    ['if', ['!=', wake_head, 0], ['call-void', "rt_acr_reactor_wake_list", wake_head]],
                    [
                        'if',
                        ['and', ['!=', sync, 0], ['or', ['!=', ring, 0], ['!=', moved, 0]]],
                        ['call-void', "rt_acr_uring_close_sync", sp, moved, 1]
                    ]
                ]
            ]
        ]
    ].

%% Emit waiter cancellation by predicate, close key and close key plus fd.
% local
xa_acr_reactor_core_cancel_routines() ->
    [[
        routine,
        "rt_acr_reactor_cancel_where",
        [[off, i64], [key, i64], [res, i64]],
        '->',
        nil,
        [attrs, noguard],
        ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret]],
        [
            'let',
            [
                [ns, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0]],
                [base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0]],
                [si, i64, 0]
            ],
            [
                'if',
                ['and', ['>', ns, 0], ['!=', base, 0]],
                [
                    while,
                    ['<', si, ns],
                    [
                        'let*',
                        [
                            [sb, i64, ['+', base, [shl, si, 7]]],
                            [rlk, i64, sb],
                            [epfd, i64, ['load-acq', i64, ['i64->ptr', sb], 8]],
                            [whd, i64, ['+', sb, 24]],
                            [wake_head, i64, 0]
                        ],
                        ['call-void', "rt_spin_lock", rlk],
                        [
                            'let',
                            [[cur, i64, [load, i64, ['i64->ptr', whd], 0]]],
                            [
                                while,
                                ['!=', cur, 0],
                                [
                                    'let',
                                    [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['==', [load, i64, ['i64->ptr', ['+', cur, off]], 0], key],
                                            ['and', ['==', off, 64], ['==', [load, i64, ['i64->ptr', cur], 80], key]]
                                        ],
                                        [
                                            'let',
                                            [[wfd, i64, [load, i64, ['i64->ptr', cur], 16]]],
                                            ['call-void', "rt_acr_reactor_unlink_locked", whd, cur],
                                            [
                                                'if',
                                                ['!=', [load, i64, ['i64->ptr', cur], 112], 0],
                                                ['call-void', "rt_acr_uring_cancel_locked", sb, cur, res],
                                                [
                                                    progn,
                                                    [
                                                        'if',
                                                        ['==', [call, "rt_acr_reactor_fd_et_locked", wfd], 0],
                                                        ['call-void', "rt_acr_reactor_rearm_or_del_locked", whd, epfd, wfd]
                                                    ],
                                                    [store, i64, ['i64->ptr', cur], 48, res],
                                                    [store, i64, ['i64->ptr', cur], 0, wake_head],
                                                    ['set!', wake_head, cur]
                                                ]
                                            ]
                                        ]
                                    ],
                                    ['set!', cur, nxt]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", rlk],
                        ['if', ['!=', wake_head, 0], ['call-void', "rt_acr_reactor_wake_list", wake_head]]
                    ],
                    ['set!', si, ['+', si, 1]]
                ]
            ]
        ],
        [
            'let',
            [
                [wshs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                [nwsh, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
            ],
            [
                'if',
                ['and', ['!=', wshs, 0], ['>', nwsh, 0]],
                [
                    'let',
                    [[ws, i64, 0]],
                    [
                        while,
                        ['<', ws, nwsh],
                        [
                            'let',
                            [[sh, i64, ['+', wshs, [shl, ws, 7]]], [wh2, i64, 0], [retire, i64, 0]],
                            ['call-void', "rt_spin_lock", sh],
                            [
                                'let*',
                                [[swhd, i64, ['+', sh, 24]], [cur, i64, [load, i64, ['i64->ptr', swhd], 0]]],
                                [
                                    while,
                                    ['!=', cur, 0],
                                    [
                                        'let',
                                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['==', [load, i64, ['i64->ptr', ['+', cur, off]], 0], key],
                                                ['and', ['==', off, 64], ['==', [load, i64, ['i64->ptr', cur], 80], key]]
                                            ],
                                            [
                                                progn,
                                                ['call-void', "rt_acr_reactor_unlink_locked", swhd, cur],
                                                [
                                                    'if',
                                                    ['==', [load, i64, ['i64->ptr', cur], 112], 2],
                                                    [
                                                        'let*',
                                                        [[fd, i64, [load, i64, ['i64->ptr', cur], 16]], [sp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]]],
                                                        [
                                                            'if',
                                                            [
                                                                'and',
                                                                ['==', off, 40],
                                                                ['==', [load, i64, ['i64->ptr', sp], 8], 0],
                                                                ['==', [call, "rt_acr_upb_pinned", sh, fd], 0]
                                                            ],
                                                            ['set!', retire, ['or', retire, [call, "rt_acr_uring_forget_locked", sh, fd]]],
                                                            ['call-void', "rt_acr_uring_writer_left_locked", sh, cur]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['==', [load, i64, ['i64->ptr', cur], 112], 8],
                                                    ['call-void', "rt_acr_udp_wait_cancelled", sh, [load, i64, ['i64->ptr', cur], 16]]
                                                ],
                                                [
                                                    'if',
                                                    ['==', [load, i64, ['i64->ptr', cur], 112], 3],
                                                    ['call-void', "rt_acr_upb_cancel_locked", sh, cur, res],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', cur], 48, res],
                                                        [store, i64, ['i64->ptr', cur], 0, wh2],
                                                        ['set!', wh2, cur]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        ['set!', cur, nxt]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_spin_unlock", sh],
                            ['if', ['!=', retire, 0], ['call-void', "rt_acr_uring_retire", sh]],
                            ['if', ['!=', wh2, 0], ['call-void', "rt_acr_reactor_wake_list", wh2]]
                        ],
                        ['set!', ws, ['+', ws, 1]]
                    ]
                ]
            ]
        ]
    ], [
        routine,
        "rt_acr_reactor_cancel_key",
        [[close_key, i64]],
        '->',
        nil,
        [attrs, noguard],
        ['if', ['!=', close_key, 0], ['call-void', "rt_acr_reactor_cancel_where", 64, close_key, -9]]
    ], [
        routine,
        "rt_acr_reactor_cancel_key_fd",
        [[close_key, i64], [fd, i64]],
        '->',
        nil,
        [attrs, noguard],
        ['if', ['==', close_key, 0], [ret]],
        ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret]],
        [
            'let',
            [[wp, i64, [call, "rt_acr_reactor_fdwt_ptr", fd]]],
            [
                'if',
                ['==', wp, 0],
                [progn, ['call-void', "rt_acr_reactor_cancel_where", 64, close_key, -9], [ret]]
            ],
            [
                'let*',
                [
                    [sp, i64, [call, "rt_acr_reactor_lock_home", fd]],
                    [rlk, i64, sp],
                    [epfd, i64, ['load-acq', i64, ['i64->ptr', sp], 8]],
                    [whd, i64, ['+', sp, 24]],
                    [wake_head, i64, 0],
                    [hit, i64, 0],
                    [cur, i64, 0]
                ],
                ['set!', cur, [load, i64, ['i64->ptr', wp], 0]],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 120]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', [load, i64, ['i64->ptr', cur], 64], close_key],
                                ['==', [load, i64, ['i64->ptr', cur], 80], close_key]
                            ],
                            [
                                progn,
                                ['call-void', "rt_acr_reactor_unlink_locked", whd, cur],
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', cur], 112], 2],
                                    ['call-void', "rt_acr_uring_writer_left_locked", sp, cur]
                                ],
                                [
                                    'if',
                                    ['!=', ['and', [load, i64, ['i64->ptr', cur], 112], 1], 0],
                                    ['call-void', "rt_acr_uring_cancel_locked", sp, cur, -9],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', cur], 48, -9],
                                        [store, i64, ['i64->ptr', cur], 0, wake_head],
                                        ['set!', wake_head, cur],
                                        ['if', ['==', [load, i64, ['i64->ptr', cur], 112], 0], ['set!', hit, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', cur, nxt]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', hit, 0], ['==', [call, "rt_acr_reactor_fd_et_locked", fd], 0]],
                    ['call-void', "rt_acr_reactor_rearm_or_del_locked", whd, epfd, fd]
                ],
                ['call-void', "rt_spin_unlock", rlk],
                ['if', ['!=', wake_head, 0], ['call-void', "rt_acr_reactor_wake_list", wake_head]],
                [fence],
                [
                    'if',
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_k2n"]], 0], 0],
                    ['call-void', "rt_acr_reactor_cancel_where", 64, close_key, -9]
                ]
            ]
        ]
    ]].

%% Emit actor cancellation, deadline expiry, edge caching and event dispatch.
% local
xa_acr_reactor_core_dispatch_routines() ->
    [[
        routine,
        "rt_acr_reactor_cancel_actor",
        [[act, i64]],
        '->',
        nil,
        [attrs, noguard],
        ['if', ['!=', act, 0], ['call-void', "rt_acr_reactor_cancel_where", 40, act, -4]]
    ], [
        routine,
        "rt_acr_reactor_expire",
        [[sb, i64], [now, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            while,
            ['==', 1, 1],
            ['call-void', "rt_spin_lock", sb],
            [
                'let-mv',
                [[next, i64], [wake, i64]],
                [call, "rt_acr_reactor_expire_locked", sb, now, 0],
                ['call-void', "rt_spin_unlock", sb],
                ['if', ['!=', wake, 0], ['call-void', "rt_acr_reactor_wake_list", wake]],
                ['if', ['or', ['==', next, 0], ['>', next, now]], [ret, next]]
            ]
        ],
        [ret, 0]
    ], [
        routine,
        "rt_acr_reactor_cache_edge_locked",
        [[sp, i64], [rev, i64], [taken, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'if',
            ['!=', ['and', rev, 8219], 0],
            [
                'let',
                [[e1, i64, [zext, i64, [load, i32, ['i64->ptr', sp], 4]]]],
                [
                    'store-rel',
                    i32,
                    ['i64->ptr', sp],
                    4,
                    [
                        trunc,
                        i32,
                        [
                            'or',
                            ['or', ['and', ['+', e1, 1], 2147483647], ['and', e1, 2147483648]],
                            ['if', ['!=', ['and', rev, 8218], 0], 2147483648, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            store,
            i32,
            ['i64->ptr', sp],
            0,
            [
                trunc,
                i32,
                [
                    'or',
                    ['or', [zext, i64, [load, i32, ['i64->ptr', sp], 0]], ['if', ['==', taken, 0], ['and', rev, 24], 0]],
                    ['and', ['and', rev, 5], ['xor', taken, -1]]
                ]
            ]
        ]
    ], [
        routine,
        "rt_acr_reactor_dispatch_locked",
        [[sb, i64], [ev_buf, i64], [n, i64], [wake0, i64]],
        '->',
        [i64, i64],
        [attrs, noguard],
        [
            'let*',
            [
                [epfd, i64, [load, i64, ['i64->ptr', sb], 8]],
                [whd, i64, ['+', sb, 24]],
                [tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]],
                [owner, i64, [load, i64, ['i64->ptr', sb], 64]],
                [
                    fast_sh,
                    i64,
                    ['if', ['and', ['!=', owner, 0], ['==', [load, i64, ['i64->ptr', sb], 48], 0]], 1, 0]
                ]
            ],
            [
                'let',
                [[w_ready, i64, wake0], [drain, i64, 0], [ep, i64, ev_buf], [i, i64, 0]],
                [
                    while,
                    ['<', i, n],
                    [
                        'let*',
                        [
                            [rev, i64, ['and', [zext, i64, [load, i32, ['i64->ptr', ep], 0]], 4294967295]],
                            [dat, i64, [load, i64, ['i64->ptr', ep], ['if', ['==', ['arch-id'], 0], 4, 8]]]
                        ],
                        [
                            'if',
                            ['==', dat, 0],
                            ['set!', drain, 1],
                            [
                                'let*',
                                [
                                    [wfd, i64, ['-', ['and', dat, 4294967295], 1]],
                                    [slot, i64, ['if', ['u<', wfd, 1048576], ['+', tbl, [shl, wfd, 6]], 0]],
                                    [tag, i64, ['if', ['==', slot, 0], 0, ['and', ['load-acq', i64, ['i64->ptr', slot], 16], 65535]]]
                                ],
                                [
                                    'if',
                                    ['and', ['>', dat, 0], ['>=', wfd, 0], ['==', tag, owner]],
                                    [
                                        'let*',
                                        [
                                            [egen, i64, [shr, dat, 32]],
                                            [sp, i64, slot],
                                            [st, i64, ['if', ['==', sp, 0], 0, [zext, i64, [load, i32, ['i64->ptr', sp], 0]]]],
                                            [et, i64, ['and', st, 128]],
                                            [taken, i64, 0]
                                        ],
                                        [
                                            'if',
                                            ['if', ['!=', et, 0], ['==', egen, [shr, st, 8]], ['>=', egen, 1073741824]],
                                            [
                                                'let',
                                                [
                                                    [
                                                        c2,
                                                        i64,
                                                        ['if', ['==', slot, 0], [load, i64, ['i64->ptr', whd], 0], [load, i64, ['i64->ptr', slot], 8]]
                                                    ],
                                                    [noff, i64, ['if', ['==', slot, 0], 0, 120]]
                                                ],
                                                [
                                                    'let',
                                                    [[matched, i64, 0]],
                                                    [
                                                        while,
                                                        ['!=', c2, 0],
                                                        [
                                                            'let',
                                                            [[n2, i64, [load, i64, ['i64->ptr', ['+', c2, noff]], 0]]],
                                                            [
                                                                'if',
                                                                ['and', ['==', [load, i64, ['i64->ptr', c2], 16], wfd], ['==', [load, i64, ['i64->ptr', c2], 112], 0], ['or', ['!=', et, 0], ['==', [load, i64, ['i64->ptr', c2], 136], egen]]],
                                                                ['let', [[em, i64, [load, i64, ['i64->ptr', c2], 24]]], ['set!', matched, 1], ['if', ['or', ['!=', ['and', em, rev], 0], ['!=', ['and', rev, 24], 0], ['and', ['!=', ['and', em, 1], 0], ['!=', ['and', rev, 8192], 0]]], [progn, ['set!', taken, ['or', taken, em]], ['if', ['and', ['!=', slot, 0], ['!=', et, 0], ['!=', fast_sh, 0], ['==', [load, i64, ['i64->ptr', c2], 88], 0]], ['let*', [[nxt, i64, [load, i64, ['i64->ptr', c2], 0]], [prv, i64, [load, i64, ['i64->ptr', c2], 8]], [fn, i64, [load, i64, ['i64->ptr', c2], 120]], [fp, i64, [load, i64, ['i64->ptr', c2], 128]], ['rem', i64, ['-', [load, i64, ['i64->ptr', sb], 32], 1]]], ['if', ['!=', prv, 0], [store, i64, ['i64->ptr', prv], 0, nxt], [store, i64, ['i64->ptr', whd], 0, nxt]], ['if', ['!=', nxt, 0], [store, i64, ['i64->ptr', nxt], 8, prv]], ['if', ['!=', fp, 0], [store, i64, ['i64->ptr', fp], 120, fn], ['if', ['==', [load, i64, ['i64->ptr', slot], 8], c2], [store, i64, ['i64->ptr', slot], 8, fn]]], ['if', ['!=', fn, 0], [store, i64, ['i64->ptr', fn], 128, fp]], [store, i64, ['i64->ptr', c2], 8, 0], [store, i64, ['i64->ptr', c2], 120, 0], [store, i64, ['i64->ptr', c2], 128, 0], ['if', ['==', 'rem', 0], [progn, ['store-rel', i64, ['i64->ptr', sb], 80, 0], ['store-rel', i64, ['i64->ptr', sb], 40, 0]]], ['store-rel', i64, ['i64->ptr', sb], 32, 'rem']], ['call-void', "rt_acr_reactor_unlink_locked", whd, c2]], [store, i64, ['i64->ptr', c2], 48, rev], [store, i64, ['i64->ptr', c2], 0, w_ready], ['set!', w_ready, c2]]]]
                                                            ],
                                                            ['set!', c2, n2]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['!=', et, 0], ['!=', ['and', rev, 8219], 0]],
                                                        [
                                                            'let*',
                                                            [[epp, i64, ['+', slot, 4]], [e1, i64, [zext, i64, [load, i32, ['i64->ptr', epp], 0]]]],
                                                            [
                                                                'store-rel',
                                                                i32,
                                                                ['i64->ptr', epp],
                                                                0,
                                                                [trunc, i32, ['or', ['or', ['and', ['+', e1, 1], 2147483647], ['and', e1, 2147483648]], ['if', ['!=', ['and', rev, 8218], 0], 2147483648, 0]]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['!=', et, 0],
                                                        [
                                                            store,
                                                            i32,
                                                            ['i64->ptr', sp],
                                                            0,
                                                            [
                                                                trunc,
                                                                i32,
                                                                ['or', ['or', st, ['if', ['==', taken, 0], ['and', rev, 24], 0]], ['and', ['and', rev, 5], ['xor', taken, -1]]]
                                                            ]
                                                        ],
                                                        ['if', ['!=', matched, 0], ['call-void', "rt_acr_reactor_rearm_or_del_locked", whd, epfd, wfd]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', ep, ['+', ep, ['if', ['==', ['arch-id'], 0], 12, 16]]],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, w_ready, drain]
            ]
        ]
    ], [
        routine,
        "rt_acr_reactor_dispatch",
        [[sb, i64], [ev_buf, i64], [n, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['call-void', "rt_spin_lock", sb],
        [
            'let-mv',
            [[wake, i64], [info, i64]],
            [call, "rt_acr_reactor_dispatch_locked", sb, ev_buf, n, 0],
            ['call-void', "rt_spin_unlock", sb],
            ['if', ['!=', wake, 0], ['call-void', "rt_acr_reactor_wake_list", wake]],
            [ret, info]
        ]
    ]].

%% Emit the ensure step that allocates worker-integrated shards and their optional inline rings.
% local
xa_acr_reactor_ensure_worker_forms() ->
    [
        [
            impl,
            [apple, [progn]],
            [
                portable,
                [
                    'if',
                    ['and', ['==', sim_on, 0], ['==', [load, i64, ['i64->ptr', shards], 40], 0]],
                    [
                        'let*',
                        [
                            [nw0, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_nworkers"]], 0]],
                            [ncpu_r, i64, ['if', ['>', nw0, 0], nw0, [call, "rt_w2p_count_online_cpus"]]],
                            [def_wr, i64, ['if', ['<=', ncpu_r, 0], 1, ['if', ['>', ncpu_r, 4], 4, ncpu_r]]],
                            [
                                nw_sh,
                                i64,
                                [
                                    'if',
                                    ['>', nw0, 0],
                                    nw0,
                                    [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_r_env_workers"]], 18, def_wr, 1, 256]
                                ]
                            ],
                            [wbytes, i64, ['and', ['+', [shl, nw_sh, 7], 4095], -4096]],
                            [wshs, i64, [sys, mmap, 0, wbytes, 3, 34, -1, 0]]
                        ],
                        [
                            'if',
                            ['and', ['>', wshs, 0], ['u<=', wshs, -4096]],
                            [
                                'let',
                                [[wi, i64, 0], [ok_w, i64, 1]],
                                [
                                    while,
                                    ['<', wi, nw_sh],
                                    [
                                        'let*',
                                        [
                                            [wsh, i64, ['+', wshs, [shl, wi, 7]]],
                                            [wep, i64, [call, "rt_acr_sys_epoll_create1", 524288]],
                                            [wev, i64, ['if', ['>=', wep, 0], [call, "rt_acr_sys_eventfd2", 0, 526336], -1]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['<', wep, 0], ['<', wev, 0]],
                                            [progn, ['if', ['>=', wep, 0], ['sys-void', close, wep]], ['set!', ok_w, 0], [break]]
                                        ],
                                        ['call-void', "rt_acr_reactor_pack_ev", ev_i, 1, 0],
                                        [
                                            'if',
                                            ['<', [call, "rt_acr_sys_epoll_ctl", wep, 1, wev, ev_i], 0],
                                            [progn, ['sys-void', close, wev], ['sys-void', close, wep], ['set!', ok_w, 0], [break]]
                                        ],
                                        [store, i64, ['i64->ptr', wsh], 8, wep],
                                        [store, i64, ['i64->ptr', wsh], 16, wev],
                                        [store, i64, ['i64->ptr', wsh], 64, ['+', wi, 1]]
                                    ],
                                    ['set!', wi, ['+', wi, 1]]
                                ],
                                [
                                    'if',
                                    ['!=', ok_w, 0],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['!=', inline_ring, 0],
                                            [
                                                'let',
                                                [[ri, i64, 0]],
                                                [
                                                    while,
                                                    ['<', ri, nw_sh],
                                                    [
                                                        'let',
                                                        [[ring, i64, [call, "rt_acr_uring_open", 1, ['-', inline_ring, 1]]]],
                                                        [store, i64, ['i64->ptr', ['+', wshs, [shl, ri, 7]]], 48, ring]
                                                    ],
                                                    ['set!', ri, ['+', ri, 1]]
                                                ]
                                            ]
                                        ],
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0, nw_sh],
                                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0, wshs]
                                    ],
                                    [
                                        'let',
                                        [[ci, i64, 0]],
                                        [
                                            while,
                                            ['<', ci, wi],
                                            [
                                                'let',
                                                [[wsh, i64, ['+', wshs, [shl, ci, 7]]]],
                                                ['sys-void', close, [load, i64, ['i64->ptr', wsh], 16]],
                                                ['sys-void', close, [load, i64, ['i64->ptr', wsh], 8]]
                                            ],
                                            ['set!', ci, ['+', ci, 1]]
                                        ],
                                        ['sys-void', munmap, wshs, wbytes]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the ensure steps that create each fallback shard's epoll and eventfd, then spawn its reactor thread.
% local
xa_acr_reactor_ensure_thread_forms() ->
    [
        [
            while,
            ['<', si, nshards],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [[sb, i64, ['+', shards, [shl, si, 7]]], [epfd, i64, [call, "rt_acr_sys_epoll_create1", 524288]]],
                        [
                            'if',
                            ['<', epfd, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [store, i64, ['i64->ptr', sb], 8, epfd],
                        [store, i64, ['i64->ptr', sb], 16, -1]
                    ]
                ],
                [
                    portable,
                    [
                        'let*',
                        [[sb, i64, ['+', shards, [shl, si, 7]]], [epfd, i64, [call, "rt_acr_sys_epoll_create1", 524288]]],
                        [
                            'if',
                            ['<', epfd, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [
                            'let',
                            [[evfd, i64, [call, "rt_acr_sys_eventfd2", 0, 526336]]],
                            [
                                'if',
                                ['<', evfd, 0],
                                [
                                    progn,
                                    ['sys-void', close, epfd],
                                    ['call-void', "rt_spin_unlock", lk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                    [ret]
                                ]
                            ],
                            ['call-void', "rt_acr_reactor_pack_ev", ev_i, 1, 0],
                            [
                                'if',
                                ['<', [call, "rt_acr_sys_epoll_ctl", epfd, 1, evfd, ev_i], 0],
                                [
                                    progn,
                                    ['sys-void', close, evfd],
                                    ['sys-void', close, epfd],
                                    ['call-void', "rt_spin_unlock", lk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                    [ret]
                                ]
                            ],
                            [store, i64, ['i64->ptr', sb], 8, epfd],
                            [store, i64, ['i64->ptr', sb], 16, evfd]
                        ]
                    ]
                ]
            ],
            ['set!', si, ['+', si, 1]]
        ],
        [
            impl,
            [apple, [progn]],
            [android, [progn]],
            [
                portable,
                [
                    'if',
                    ['and', ['!=', uring_req, 0], ['==', inline_ring, 0]],
                    ['call-void', "rt_acr_uring_init_shards", shards, nshards]
                ]
            ]
        ],
        ['set!', si, 0],
        [
            while,
            ['<', si, nshards],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [
                            [sb, i64, ['+', shards, [shl, si, 7]]],
                            [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [tid_out, i64, ['ptr->i64', [alloca, 8]]]
                        ],
                        [
                            'if',
                            ['==', tc, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['<', [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_acr_reactor_entry"], sb, tc, tid_out], 0],
                            [
                                progn,
                                ['sys-void', munmap, tc, 131072],
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    android,
                    [
                        'let',
                        [
                            [sb, i64, ['+', shards, [shl, si, 7]]],
                            [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [tid_out, i64, ['ptr->i64', [alloca, 8]]]
                        ],
                        [
                            'if',
                            ['==', tc, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['<', [call, "rt_pal_thread_spawn_tc", ['sym-addr', "rt_acr_reactor_entry"], sb, tc, tid_out], 0],
                            [
                                progn,
                                ['sys-void', munmap, tc, 131072],
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[sb, i64, ['+', shards, [shl, si, 7]]], [stk, i64, [sys, mmap, 0, 524288, 3, 34, -1, 0]]],
                        [
                            'if',
                            ['or', ['<=', stk, 0], ['u>', stk, -4096]],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['<', [sys, mprotect, stk, 4096, 0], 0],
                            [
                                progn,
                                ['sys-void', munmap, stk, 524288],
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                [ret]
                            ]
                        ],
                        [
                            'let',
                            [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, ['+', stk, 65536], 0, 0, 0]]],
                            [
                                'if',
                                ['==', tc, 0],
                                [
                                    progn,
                                    ['sys-void', munmap, stk, 524288],
                                    ['call-void', "rt_spin_unlock", lk],
                                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                    [ret]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [ring, i64, [load, i64, ['i64->ptr', sb], 40]],
                                    [
                                        entry,
                                        i64,
                                        ['if', ['==', ring, 0], ['sym-addr', "rt_acr_reactor_entry"], ['sym-addr', "rt_acr_uring_entry"]]
                                    ],
                                    [tid, i64, [call, "rt_clone_thread", entry, sb, ['+', stk, 524272], tc]]
                                ],
                                [
                                    'if',
                                    ['<', tid, 0],
                                    [
                                        progn,
                                        ['if', ['!=', ring, 0], ['call-void', "rt_acr_uring_dispose", ring]],
                                        ['sys-void', munmap, tc, 131072],
                                        ['sys-void', munmap, stk, 524288],
                                        ['call-void', "rt_spin_unlock", lk],
                                        ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]],
                                        [ret]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            ['set!', si, ['+', si, 1]]
        ]
    ].

%% Emit the dedicated reactor thread loop and lazy reactor initialization.
% local
xa_acr_reactor_core_ensure_routines() ->
    [[routine, "rt_acr_reactor_entry", [[sb, i64]], '->', nil, [attrs, noguard], ['let', [[epfd, i64, [load, i64, ['i64->ptr', sb], 8]], [ev_buf, i64, ['ptr->i64', [alloca, 1024]]], [ts, i64, ['ptr->i64', [alloca, 16]]], [need_drain, i64, 0], [spin, i64, 0], [rspin, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_rspin"]], 0]]], [while, ['==', 1, 1], [impl, ['acr-lib', ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0], 0], [break]]]], ['if', ['!=', need_drain, 0], [progn, ['call-void', "rt_acr_reactor_evfd_drain", sb], ['set!', need_drain, 0]]], ['let*', [[next, i64, ['load-acq', i64, ['i64->ptr', sb], 32]], [now, i64, ['if', ['==', next, 0], 0, [call, "rt_acr_now_ns"]]]], ['if', ['and', ['!=', next, 0], ['or', ['<', now, 0], ['<=', next, now]]], ['set!', next, [call, "rt_acr_reactor_expire", sb, ['if', ['<', now, 0], 9223372036854775807, now]]]], ['let*', [[ns, i64, ['if', ['>', spin, 0], 0, [call, "rt_acr_reactor_timeout_ns", next, now]]], [n, i64, [call, "rt_acr_reactor_epoll_wait", epfd, ev_buf, ns, ts]]], ['if', ['and', ['<', n, 0], ['!=', n, -4]], [progn, [store, i64, ['i64->ptr', ts], 0, 0], [store, i64, ['i64->ptr', ts], 8, 1000000], ['sys-void', nanosleep, ts, 0]]], ['if', ['>', n, 0], [progn, ['set!', need_drain, ['and', [call, "rt_acr_reactor_dispatch", sb, ev_buf, n], 1]], ['set!', spin, rspin]], ['if', ['>', spin, 0], ['set!', spin, ['-', spin, 1]]]]]]]]], [routine, "rt_acr_reactor_ensure", nil, '->', nil, [attrs, noguard], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret]], ['call-void', "rt_w2p_enter_multicore"], ['let', [[lk, i64, ['sym-addr', "acr_reactor_init_lock"]]], ['call-void', "rt_spin_lock", lk], ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret]]], ['let*', [[uring_req, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_uring"]], 19, 0, 0, 1]], [explicit_n, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_reactors"]], 19, 0, 1, 16]], [sim_on, i64, ['if', ['or', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_sim_seed"]], 0], 0], ['!=', [call, "rt_acr_parse_sim_seed"], 0]], 1, 0]], [inline_ring, i64, ['if', ['and', ['!=', uring_req, 0], ['==', explicit_n, 0], ['==', sim_on, 0]], [call, "rt_acr_uring_choose_mode"], 0]], [nshards, i64, ['if', ['!=', explicit_n, 0], explicit_n, ['if', ['and', ['!=', uring_req, 0], ['==', inline_ring, 0]], 4, 1]]]], ['if', ['==', inline_ring, 12801], [call, "rt_acr_upb_choose"]], ['let', [[shards, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]], ['if', ['or', ['<=', shards, 0], ['u>', shards, -4096]], [progn, ['call-void', "rt_spin_unlock", lk], ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]], [ret]]], ['let', [[fst, i64, [sys, mmap, 0, 67108864, 3, 16418, -1, 0]]], ['if', ['or', ['<=', fst, 0], ['u>', fst, -4096]], [progn, ['sys-void', munmap, shards, 4096], ['call-void', "rt_spin_unlock", lk], ['call-void', "rt_fatal_str", [data, "acr_d_msg_reactor_init_err"]], [ret]]], [impl, ['linux-kernel', [call, "rt_acr_madvise", fst, 67108864, 15]], [portable, [progn]]], ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0, fst], ['let', [[rspin_n, i64, [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_rspin"]], 23, 0, 0, 4096]]], ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_rspin"]], 0, rspin_n]], (['let'] ++ [[[si, i64, 0], [ev_i, i64, ['ptr->i64', [alloca, 16]]]]] ++ xa_acr_reactor_ensure_thread_forms() ++ xa_acr_reactor_ensure_worker_forms() ++ [['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0, nshards]] ++ [['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0, shards]] ++ [['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0, 1]] ++ [['call-void', "rt_spin_unlock", lk]])]]]]]].

%% Emit ring test counters, shard selection and the wait-fd entry points.
% local
xa_acr_reactor_core_wait_fd_routines() ->
    [
        [
            routine,
            "rt_acr_uring_test_stat",
            [[which, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', which, 5], [tailcall, "rt_acr_uring_probe_multi"]],
            [
                'if',
                ['==', which, 8],
                [ret, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_eexist"]], 0]]
            ],
            [
                'if',
                [
                    'or',
                    ['u>', which, 13],
                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0]
                ],
                [ret, 0]
            ],
            [
                'let',
                [
                    [ws, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]],
                    [i, i64, 0],
                    [n, i64, 0]
                ],
                [
                    while,
                    ['and', ['!=', ws, 0], ['<', i, nw]],
                    [
                        'let',
                        [[sb, i64, ['+', ws, [shl, i, 7]]]],
                        ['call-void', "rt_spin_lock", sb],
                        [
                            'let',
                            [[r, i64, [load, i64, ['i64->ptr', sb], 48]]],
                            [
                                'if',
                                ['!=', r, 0],
                                [
                                    'if',
                                    ['or', ['==', which, 7], ['==', which, 11]],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', ['and', [load, i64, ['i64->ptr', r], 240], 8192], 0],
                                            ['or', ['==', which, 7], ['!=', [load, i64, ['i64->ptr', r], 232], 0]]
                                        ],
                                        ['set!', n, ['+', n, 1]]
                                    ],
                                    [
                                        'if',
                                        ['>=', which, 9],
                                        [
                                            'set!',
                                            n,
                                            [
                                                '+',
                                                n,
                                                [
                                                    load,
                                                    i64,
                                                    ['i64->ptr', r],
                                                    [
                                                        'if',
                                                        ['==', which, 12],
                                                        264,
                                                        ['if', ['==', which, 13], 312, ['+', 248, [shl, ['-', which, 9], 3]]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['>=', which, 4],
                                            [
                                                'let',
                                                [[sp, i64, [load, i64, ['i64->ptr', r], 184]]],
                                                [
                                                    while,
                                                    ['!=', sp, 0],
                                                    [
                                                        'if',
                                                        ['or', ['==', which, 4], ['!=', [load, i64, ['i64->ptr', sp], 56], 0]],
                                                        ['set!', n, ['+', n, 1]]
                                                    ],
                                                    ['set!', sp, [load, i64, ['i64->ptr', sp], 40]]
                                                ]
                                            ],
                                            [
                                                'set!',
                                                n,
                                                ['+', n, ['if', ['==', which, 0], 1, [load, i64, ['i64->ptr', r], ['+', 184, [shl, which, 3]]]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", sb]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_uring_shards",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0], [ret, 0]],
            [
                'let',
                [
                    [base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_shard_base"]], 0]],
                    [ns, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nshards"]], 0]],
                    [i, i64, 0],
                    [n, i64, 0]
                ],
                [
                    while,
                    ['<', i, ns],
                    [
                        'if',
                        ['!=', ['load-acq', i64, ['i64->ptr', ['+', base, [shl, i, 7]]], 40], 0],
                        ['set!', n, ['+', n, 1]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let',
                    [
                        [ws, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                        [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                    ],
                    ['set!', i, 0],
                    [
                        while,
                        ['and', ['!=', ws, 0], ['<', i, nw]],
                        [
                            'if',
                            ['!=', ['load-acq', i64, ['i64->ptr', ['+', ws, [shl, i, 7]]], 48], 0],
                            ['set!', n, ['+', n, 1]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_fd_key",
            [[fd, i64], [events_mask, i64], [timeout_ms, i64], [close_key, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret, -9]],
            [
                'if',
                ['==', timeout_ms, 0],
                [
                    'let',
                    [[pfd, ptr, [alloca, 8]], [ts, ptr, [alloca, 16]]],
                    [store, i32, pfd, 0, [trunc, i32, fd]],
                    [store, i16, pfd, 4, [trunc, i16, events_mask]],
                    [store, i16, pfd, 6, [trunc, i16, 0]],
                    [store, i64, ts, 0, 0],
                    [store, i64, ts, 8, 0],
                    [
                        'let',
                        [[prc, i64, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]],
                        ['if', ['>', prc, 0], [ret, ['and', [zext, i64, [load, i16, pfd, 6]], 65535]], [ret, prc]]
                    ]
                ]
            ],
            [
                'let',
                [[dl, i64, 0]],
                [
                    'if',
                    ['>', timeout_ms, 0],
                    [
                        'let',
                        [[now, i64, [call, "rt_acr_now_ns"]]],
                        ['if', ['<', now, 0], [ret, now]],
                        [
                            'let',
                            [[tc, i64, ['if', ['>', timeout_ms, 86400000], 86400000, timeout_ms]]],
                            ['set!', dl, ['+', now, ['*', tc, 1000000]]]
                        ]
                    ]
                ],
                [tailcall, "rt_acr_reactor_wait_impl", fd, events_mask, dl, close_key, 0, 0]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_fd_dl",
            [[fd, i64], [events_mask, i64], [dl_ns, i64], [close_key, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret, -9]],
            [
                tailcall,
                "rt_acr_reactor_wait_impl",
                fd,
                events_mask,
                ['if', ['<', dl_ns, 0], 0, dl_ns],
                close_key,
                0,
                1
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_fd_tok",
            [[fd, i64], [events_mask, i64], [dl_ns, i64], [close_key, i64], [dtok, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret, -9]],
            [
                tailcall,
                "rt_acr_reactor_wait_impl",
                fd,
                events_mask,
                ['if', ['<', dl_ns, 0], 0, dl_ns],
                close_key,
                0,
                ['or', 1, [shl, dtok, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_fd_rel",
            [[fd, i64], [events_mask, i64], [rel_p, i64], [close_key, i64], [dtok, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret, -9]],
            [
                tailcall,
                "rt_acr_reactor_wait_impl",
                fd,
                events_mask,
                ['-', 0, rel_p],
                close_key,
                0,
                ['or', 1, [shl, dtok, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_op",
            [[fd, i64], [events_mask, i64], [deadline, i64], [tmo_ms, i64], [close_key, i64], [key2, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            ['if', ['<', fd, 0], [ret, -9, deadline]],
            [
                'if',
                ['<', tmo_ms, 0],
                [
                    'let',
                    [[r0, i64, [call, "rt_acr_reactor_wait_impl", fd, events_mask, 0, close_key, key2, 1]]],
                    [ret, r0, deadline]
                ]
            ],
            [
                'let-mv',
                [[d2, i64], [w2, i64]],
                [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                ['if', ['<', w2, 0], [ret, 0, deadline]],
                [
                    'let',
                    [[r2, i64, [call, "rt_acr_reactor_wait_impl", fd, events_mask, w2, close_key, key2, 1]]],
                    [ret, r2, d2]
                ]
            ]
        ]
    ].

%% Emit epoll waiter linking, the wait core and waiter publication.
% local
xa_acr_reactor_core_publish_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_epoll_link_locked",
            [[sb, i64], [w, i64], [persist, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['<', [load, i64, ['i64->ptr', w], 16], 0],
                [progn, ['call-void', "rt_acr_reactor_link_locked", ['+', sb, 24], w], [ret, 0]]
            ],
            [
                'let*',
                [
                    [epfd, i64, [load, i64, ['i64->ptr', sb], 8]],
                    [whd, i64, ['+', sb, 24]],
                    [fd, i64, [load, i64, ['i64->ptr', w], 16]],
                    [events, i64, [load, i64, ['i64->ptr', w], 24]],
                    [ev, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [
                    'if',
                    ['or', ['!=', persist, 0], ['!=', [call, "rt_acr_reactor_fd_et_locked", fd], 0]],
                    [
                        'let*',
                        [
                            [
                                fdst,
                                i64,
                                ['if', ['u<', fd, 1048576], ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0], 0]
                            ],
                            [sp, i64, ['if', ['!=', fdst, 0], ['+', fdst, [shl, fd, 6]], 0]],
                            [st, i64, ['if', ['==', sp, 0], 0, [zext, i64, [load, i32, ['i64->ptr', sp], 0]]]]
                        ],
                        ['if', ['==', sp, 0], [ret, -9]],
                        [
                            'if',
                            ['==', ['and', st, 128], 0],
                            [
                                'let*',
                                [[g1, i64, ['and', ['+', [shr, st, 8], 1], 16777215]], [gen, i64, ['if', ['==', g1, 0], 1, g1]]],
                                ['call-void', "rt_acr_reactor_pack_ev", ev, 2147491847, ['or', [shl, gen, 32], ['+', fd, 1]]],
                                [
                                    'let',
                                    [[rc, i64, [call, "rt_acr_sys_epoll_ctl", epfd, 1, fd, ev]]],
                                    ['if', ['==', rc, -17], ['set!', rc, [call, "rt_acr_sys_epoll_ctl", epfd, 3, fd, ev]]],
                                    ['if', ['<', rc, 0], [ret, rc]]
                                ],
                                [
                                    'store-rel',
                                    i32,
                                    ['i64->ptr', sp],
                                    4,
                                    [trunc, i32, ['and', ['+', [zext, i64, [load, i32, ['i64->ptr', sp], 4]], 1], 2147483647]]
                                ],
                                ['set!', st, ['or', [shl, gen, 8], ['or', 128, ['and', st, 32]]]],
                                [store, i32, ['i64->ptr', sp], 0, [trunc, i32, st]]
                            ]
                        ],
                        [
                            'let*',
                            [[mask, i64, ['or', ['and', events, 5], 24]], [ready, i64, ['and', st, mask]]],
                            [
                                'if',
                                ['!=', ready, 0],
                                [
                                    progn,
                                    [store, i32, ['i64->ptr', sp], 0, [trunc, i32, ['and', st, ['xor', mask, -1]]]],
                                    [ret, ready]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [
                                [old_hd, i64, [load, i64, ['i64->ptr', whd], 0]],
                                [fh, i64, [load, i64, ['i64->ptr', sp], 8]],
                                [owner, i64, [load, i64, ['i64->ptr', sb], 64]]
                            ],
                            [store, i64, ['i64->ptr', w], 0, old_hd],
                            [store, i64, ['i64->ptr', w], 8, 0],
                            ['if', ['!=', old_hd, 0], [store, i64, ['i64->ptr', old_hd], 8, w]],
                            [store, i64, ['i64->ptr', whd], 0, w],
                            [store, i64, ['i64->ptr', w], 120, fh],
                            [store, i64, ['i64->ptr', w], 128, 0],
                            ['if', ['!=', fh, 0], [store, i64, ['i64->ptr', fh], 128, w]],
                            [store, i64, ['i64->ptr', sp], 8, w],
                            [
                                'if',
                                ['!=', owner, 0],
                                [
                                    'let',
                                    [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                                    [
                                        'if',
                                        ['and', ['!=', cw, 0], ['==', ['+', [load, i64, ['i64->ptr', cw], 72], 1], owner]],
                                        ['store-rel', i64, ['i64->ptr', sb], 32, ['+', [load, i64, ['i64->ptr', sb], 32], 1]],
                                        [xadd, i64, ['i64->ptr', sb], 32, 1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[comb, i64, events], [gen, i64, 0]],
                        [
                            'let-mv',
                            [[s0, i64], [noff, i64]],
                            [call, "rt_acr_reactor_fd_iter", whd, fd],
                            [
                                'let',
                                [[scan, i64, s0]],
                                [
                                    while,
                                    ['!=', scan, 0],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', [load, i64, ['i64->ptr', scan], 16], fd],
                                            ['==', [load, i64, ['i64->ptr', scan], 112], 0]
                                        ],
                                        [
                                            progn,
                                            ['set!', comb, ['or', comb, [load, i64, ['i64->ptr', scan], 24]]],
                                            ['set!', gen, [load, i64, ['i64->ptr', scan], 136]]
                                        ]
                                    ],
                                    ['set!', scan, [load, i64, ['i64->ptr', ['+', scan, noff]], 0]]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', gen, 0],
                            [
                                progn,
                                ['set!', gen, ['or', ['and', ['+', [load, i64, ['i64->ptr', sb], 120], 1], 1073741823], 1073741824]],
                                [store, i64, ['i64->ptr', sb], 120, gen]
                            ]
                        ],
                        [store, i64, ['i64->ptr', w], 136, gen],
                        [
                            'call-void',
                            "rt_acr_reactor_pack_ev",
                            ev,
                            ['or', comb, 1073741824],
                            ['or', [shl, gen, 32], ['+', fd, 1]]
                        ],
                        [
                            'let',
                            [[rc, i64, [call, "rt_acr_sys_epoll_ctl", epfd, 1, fd, ev]]],
                            ['if', ['==', rc, -17], ['set!', rc, [call, "rt_acr_sys_epoll_ctl", epfd, 3, fd, ev]]],
                            ['if', ['<', rc, 0], [ret, rc]]
                        ],
                        ['call-void', "rt_acr_reactor_link_locked", whd, w]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_wait_impl",
            [[fd, i64], [events_mask, i64], [dl0, i64], [close_key, i64], [key2, i64], [persist, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', key2, 0],
                [tailcall, "rt_acr_reactor_wait_park", fd, events_mask, dl0, close_key, 0, persist]
            ],
            [xadd, i64, ['i64->ptr', ['sym-addr', "acr_reactor_k2n"]], 0, 1],
            [fence],
            [
                'let',
                [[r, i64, [call, "rt_acr_reactor_wait_park", fd, events_mask, dl0, close_key, key2, persist]]],
                [xadd, i64, ['i64->ptr', ['sym-addr', "acr_reactor_k2n"]], 0, -1],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_publish_wait",
            [[sb, i64], [owner, i64], [dl, i64], [on_ring, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[earlier, i64, 0], [kick, i64, 0], [target, i64, 0], [mode, i64, 0], [wake_peer, i64, 0]],
                [
                    'let*',
                    [
                        [
                            cw,
                            i64,
                            ['if', ['==', owner, 0], 0, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]
                        ],
                        [
                            local,
                            i64,
                            ['if', ['and', ['!=', cw, 0], ['==', ['+', [load, i64, ['i64->ptr', cw], 72], 1], owner]], 1, 0]
                        ]
                    ],
                    [
                        'if',
                        ['!=', dl, 0],
                        [
                            'let*',
                            [
                                [hint, ptr, ['i64->ptr', ['+', sb, ['if', ['==', owner, 0], 32, 40]]]],
                                [old, i64, [load, i64, hint, 0]]
                            ],
                            [
                                'if',
                                ['or', ['==', old, 0], ['<', dl, old]],
                                [
                                    progn,
                                    ['set!', earlier, 1],
                                    [
                                        'if',
                                        ['or', ['==', owner, 0], ['!=', local, 0]],
                                        ['store-rel', i64, hint, 0, dl],
                                        [xchg, i64, hint, 0, dl]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['==', owner, 0],
                        ['set!', kick, ['if', ['==', on_ring, 0], earlier, 0]],
                        [
                            'if',
                            ['==', local, 0],
                            [
                                'let',
                                [[warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]]],
                                [
                                    'if',
                                    ['!=', warr, 0],
                                    [
                                        progn,
                                        ['set!', target, ['+', warr, ['*', ['-', owner, 1], 192]]],
                                        ['store-rel', i64, ['i64->ptr', sb], 80, ['or', [load, i64, ['i64->ptr', sb], 80], 1]],
                                        ['set!', wake_peer, 1],
                                        [
                                            'let',
                                            [[sleep_mode, i64, ['load-acq', i64, ['i64->ptr', target], 176]]],
                                            [
                                                'if',
                                                ['==', sleep_mode, 1],
                                                ['set!', mode, [call, "rt_acr_claim_worker_wake_ex", target]],
                                                ['if', ['==', sleep_mode, 2], ['set!', kick, ['or', earlier, ['if', ['==', on_ring, 3], 1, 0]]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", sb],
                ['if', ['!=', mode, 0], ['call-void', "rt_acr_signal_worker", target, mode]],
                [
                    'if',
                    ['!=', wake_peer, 0],
                    [
                        progn,
                        [fence],
                        [
                            'if',
                            [
                                'or',
                                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_steal_enabled"]], 0], 0],
                                ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_idle_sleepers"]], 0], 0]
                            ],
                            ['call-void', "rt_acr_signal_sleeping_peer", target]
                        ]
                    ]
                ],
                [
                    impl,
                    [
                        apple,
                        ['if', ['!=', kick, 0], ['call-void', "rt_acr_kqueue_wake", [load, i64, ['i64->ptr', sb], 8]]]
                    ],
                    [portable, ['if', ['!=', kick, 0], ['call-void', "rt_acr_uring_kick", sb]]]
                ]
            ]
        ]
    ].

%% Return Alien-S v2 routines shared by the sharded reactor threads.
xa_acr_reactor_core_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_core_shard_routines(),
            xa_acr_reactor_core_route_routines(),
            xa_acr_reactor_core_heap_routines(),
            xa_acr_reactor_core_link_routines(),
            xa_acr_reactor_core_fdst_routines(),
            xa_acr_reactor_core_repoll_routines(),
            xa_acr_reactor_core_poll_routines(),
            xa_acr_reactor_core_stalled_routines(),
            xa_acr_reactor_core_steal_routines(),
            xa_acr_reactor_core_cancel_routines(),
            xa_acr_reactor_core_dispatch_routines(),
            xa_acr_reactor_core_ensure_routines(),
            xa_acr_reactor_core_wait_fd_routines(),
            xa_acr_reactor_core_publish_routines()
        ]
    ).

%% Return the stack-pinned reactor wait_park routine (kept under the 150 LOC function cap).
% local
xa_acr_reactor_wait_park_routines() ->
    [[routine, "rt_acr_reactor_wait_park", [[fd, i64], [events_mask, i64], [dl0, i64], [close_key, i64], [key2, i64], [persist0, i64]], '->', [i64], [attrs, noguard], [
        'if',
        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0],
        ['call-void', "rt_acr_reactor_ensure"]
    ], [
        'let*',
        [
            [persist, i64, ['and', persist0, 1]],
            [dtok, i64, [shr, persist0, 1]],
            [rel_p, i64, ['if', ['<', dl0, 0], ['-', 0, dl0], 0]],
            [tns, i64, ['if', ['!=', rel_p, 0], [load, i64, ['i64->ptr', rel_p], 0], 0]],
            [act0, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]],
            [act, i64, ['if', ['!=', act0, 0], act0, [call, "rt_acr_current_actor"]]],
            [dl, i64, ['if', ['<=', dl0, 0], 0, dl0]],
            [sb, i64, [call, "rt_acr_reactor_lock_route", fd, persist]],
            [owner, i64, [load, i64, ['i64->ptr', sb], 64]],
            [whd, i64, ['+', sb, 24]],
            [w, i64, ['ptr->i64', [alloca, 152]]]
        ],
        ['if', ['!=', rel_p, 0], [store, i64, ['i64->ptr', rel_p], 0, 0]],
        [
            'if',
            ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2],
            [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, -4]]
        ],
        [
            'if',
            ['!=', close_key, 0],
            [
                'let',
                [[ux_bit, i64, [shl, 1, 62]]],
                [
                    'if',
                    ['==', ['and', close_key, ux_bit], 0],
                    [
                        'if',
                        [
                            'or',
                            ['<', close_key, 1048577],
                            ['u>', close_key, 1152921504606846976],
                            ['==', [call, "rt_acr_tcp_fd_live_p", ['-', close_key, 1]], 0]
                        ],
                        [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, -9]]
                    ],
                    [
                        'let',
                        [[uh, i64, ['-', ['and', close_key, ['-', ux_bit, 1]], 1]]],
                        [
                            'if',
                            [
                                'or',
                                ['<', uh, 4096],
                                [
                                    '!=',
                                    [
                                        'load-acq',
                                        i64,
                                        ['i64->ptr', ['+', ['sym-addr', "rt_unix_fd_tab"], [shl, ['and', uh, 4095], 3]]],
                                        0
                                    ],
                                    uh
                                ]
                            ],
                            [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, -9]]
                        ]
                    ]
                ]
            ]
        ],
        [
            'if',
            [
                'and',
                ['!=', key2, 0],
                [
                    'or',
                    ['<', key2, 1048577],
                    ['u>', key2, 1152921504606846976],
                    ['==', [call, "rt_acr_tcp_fd_live_p", ['-', key2, 1]], 0]
                ]
            ],
            [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, -9]]
        ],
        [
            'if',
            ['!=', dtok, 0],
            [
                'let*',
                [
                    [
                        fdst_d,
                        i64,
                        ['if', ['u<', fd, 1048576], ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0], 0]
                    ],
                    [epp, i64, ['if', ['!=', fdst_d, 0], ['+', ['+', fdst_d, 4], [shl, fd, 6]], 0]]
                ],
                [
                    'if',
                    ['or', ['==', epp, 0], ['!=', [zext, i64, [load, i32, ['i64->ptr', epp], 0]], ['-', dtok, 1]]],
                    [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, 1]]
                ]
            ]
        ],
        [store, i64, ['i64->ptr', w], 144, 0],
        [
            'let',
            [[defer_rel, i64, 0]],
            [
                'if',
                ['!=', rel_p, 0],
                [
                    'let',
                    [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                    [
                        'if',
                        ['and', ['!=', owner, 0], ['!=', cw, 0], ['==', ['+', [load, i64, ['i64->ptr', cw], 72], 1], owner]],
                        [
                            progn,
                            ['set!', dl, 1],
                            [store, i64, ['i64->ptr', w], 144, tns],
                            [
                                'if',
                                [
                                    'and',
                                    ['or', ['==', [load, i64, ['i64->ptr', sb], 48], 0], ['==', events_mask, 1]],
                                    ['>=', tns, 50000000]
                                ],
                                [
                                    'let',
                                    [[stc, i64, [load, i64, ['i64->ptr', cw], 48]]],
                                    ['set!', defer_rel, 1],
                                    [
                                        'if',
                                        ['==', [load, i64, ['i64->ptr', ['+', stc, 127512]], 0], 0],
                                        [
                                            'let',
                                            [[ln, i64, [load, i64, ['i64->ptr', ['+', stc, 126464]], 0]]],
                                            [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, ['if', ['>', ln, 0], ln, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[now, i64, [call, "rt_acr_now_ns"]]],
                            [
                                'if',
                                ['<', now, 0],
                                [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, 0]]
                            ],
                            ['set!', dl, ['+', now, tns]]
                        ]
                    ]
                ]
            ],
            [store, i64, ['i64->ptr', w], 16, fd],
            [store, i64, ['i64->ptr', w], 24, events_mask],
            [store, i64, ['i64->ptr', w], 32, ['if', ['!=', defer_rel, 0], 0, dl]],
            [store, i64, ['i64->ptr', w], 40, act],
            [store, i64, ['i64->ptr', w], 48, 0],
            [store, i64, ['i64->ptr', w], 56, 0],
            [store, i64, ['i64->ptr', w], 64, close_key],
            [store, i64, ['i64->ptr', w], 72, 0],
            [store, i64, ['i64->ptr', w], 80, key2],
            [store, i64, ['i64->ptr', w], 88, 0],
            [store, i64, ['i64->ptr', w], 104, 0],
            ['store-rel', i64, ['i64->ptr', act], 216, 0],
            [
                'if',
                ['and', ['!=', dl, 0], ['==', defer_rel, 0], ['<', [call, "rt_acr_reactor_heap_push", sb, w], 0]],
                [progn, ['call-void', "rt_spin_unlock", sb], ['call-void', "rt_acr_tcp_fd_unpin_cur"], [ret, -12]]
            ],
            [
                'let*',
                [
                    [
                        ring,
                        i64,
                        ['if', ['and', ['!=', owner, 0], ['!=', persist, 0]], [load, i64, ['i64->ptr', sb], 48], 0]
                    ],
                    [
                        sp,
                        i64,
                        ['if', ['and', ['!=', ring, 0], ['u<', fd, 65536]], [call, "rt_acr_reactor_fdst_ptr", fd], 0]
                    ],
                    [
                        on_ring,
                        i64,
                        [
                            'if',
                            ['and', ['==', owner, 0], ['!=', persist, 0], ['!=', [load, i64, ['i64->ptr', sb], 40], 0]],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', sp, 0],
                    [
                        'let*',
                        [
                            [st, i64, [zext, i64, [load, i32, ['i64->ptr', sp], 0]]],
                            [mask, i64, ['or', ['and', events_mask, 5], 24]],
                            [ready, i64, ['and', st, mask]]
                        ],
                        [
                            'if',
                            ['==', ['and', st, 128], 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['!=', ready, 0],
                                    [
                                        progn,
                                        [store, i32, ['i64->ptr', sp], 0, [trunc, i32, ['and', st, ['xor', mask, -1]]]],
                                        ['call-void', "rt_acr_reactor_heap_remove", sb, w],
                                        ['call-void', "rt_spin_unlock", sb],
                                        ['call-void', "rt_acr_tcp_fd_unpin_cur"],
                                        [ret, ready]
                                    ]
                                ],
                                [
                                    'let',
                                    [[out, i64, ['and', events_mask, 4]]],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', [load, i64, ['i64->ptr', sp], 24], 0],
                                            ['or', ['==', out, 0], ['!=', [load, i64, ['i64->ptr', sp], 56], 0]]
                                        ],
                                        ['set!', on_ring, 2],
                                        [progn, [call, "rt_acr_uring_watch_locked", ring, sp, fd, out], ['set!', on_ring, 3]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [store, i64, ['i64->ptr', w], 112, ['if', ['==', on_ring, 3], 2, on_ring]],
                [
                    'if',
                    ['!=', on_ring, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_reactor_link_locked", whd, w],
                        ['if', ['==', on_ring, 1], ['call-void', "rt_acr_uring_queue_locked", sb, w]]
                    ],
                    [
                        'let',
                        [[rc, i64, [call, "rt_acr_reactor_epoll_link_locked", sb, w, persist]]],
                        [
                            'if',
                            ['!=', rc, 0],
                            [
                                progn,
                                ['if', ['==', defer_rel, 0], ['call-void', "rt_acr_reactor_heap_remove", sb, w]],
                                ['call-void', "rt_spin_unlock", sb],
                                ['call-void', "rt_acr_tcp_fd_unpin_cur"],
                                [ret, rc]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', defer_rel, 0],
                    [
                        progn,
                        [
                            'if',
                            ['==', ['and', [load, i64, ['i64->ptr', sb], 80], 2], 0],
                            ['store-rel', i64, ['i64->ptr', sb], 80, ['or', [load, i64, ['i64->ptr', sb], 80], 2]]
                        ],
                        ['store-rel', i64, ['i64->ptr', sb], 0, 0]
                    ],
                    ['call-void', "rt_acr_reactor_publish_wait", sb, owner, dl, on_ring]
                ]
            ],
            [
                'let',
                [[pins_u, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0]]],
                [
                    'if',
                    ['!=', pins_u, 0],
                    [
                        'let',
                        [[cw_u, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                        [
                            'if',
                            ['!=', cw_u, 0],
                            ['store-rel', i64, ['i64->ptr', ['+', pins_u, [shl, [load, i64, ['i64->ptr', cw_u], 72], 6]]], 0, 0]
                        ]
                    ]
                ]
            ],
            ['call-void', "rt_acr_park_wait_io", act],
            [
                while,
                ['==', ['load-acq', i64, ['i64->ptr', w], 56], 0],
                ['call-void', "rt_acr_park_wait_io", act]
            ],
            [
                'if',
                ['!=', rel_p, 0],
                [
                    store,
                    i64,
                    ['i64->ptr', rel_p],
                    0,
                    ['if', ['==', [load, i64, ['i64->ptr', w], 144], 0], [load, i64, ['i64->ptr', w], 32], 0]
                ]
            ],
            [ret, [load, i64, ['i64->ptr', w], 48]]
        ]
    ]]].

%% Return the dedicated worker-local ET deferred EPOLLIN fast path for rt_acr_tcp_read_pinned.
% local
xa_acr_reactor_wait_park_fast_routines() ->
    [[routine, "rt_acr_reactor_wait_park_fast", [[fd, i64], [th, i64], [tslot, i64], [relp, i64], [cw, i64], [dtok, i64]], '->', [i64], [attrs, noguard], ['let*', [[fdst, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]], [shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]], [wid, i64, [load, i64, ['i64->ptr', cw], 72]], [want, i64, ['+', wid, 1]], [sp, i64, ['if', ['!=', fdst, 0], ['+', fdst, [shl, fd, 6]], 0]]], ['if', ['or', ['==', sp, 0], ['==', shs, 0], ['!=', ['load-acq', i64, ['i64->ptr', sp], 16], want]], [tailcall, "rt_acr_reactor_wait_park", fd, 1, ['-', 0, relp], ['+', th, 1], 0, ['or', 1, [shl, dtok, 1]]]], ['let', [[sb, i64, ['+', shs, [shl, wid, 7]]], [w, i64, ['ptr->i64', [alloca, 152]]], [tns, i64, [load, i64, ['i64->ptr', relp], 0]], [act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]], [pins_u, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0]]], ['let', [[wp0, ptr, ['i64->ptr', w]]], [store, i64, wp0, 8, 0], [store, i64, wp0, 16, fd], [store, i64, wp0, 24, 1], [store, i64, wp0, 32, 0], [store, i64, wp0, 40, act], [store, i64, wp0, 48, 0], [store, i64, wp0, 56, 0], [store, i64, wp0, 64, ['+', th, 1]], [store, i64, wp0, 72, 0], [store, i64, wp0, 80, 0], [store, i64, wp0, 88, 0], [store, i64, wp0, 104, 0], [store, i64, wp0, 112, 0], [store, i64, wp0, 128, 0], [store, i64, wp0, 144, tns]], ['if', ['!=', [xchg, i64, ['i64->ptr', sb], 0, 1], 0], ['call-void', "rt_spin_lock", sb]], ['let', [[st, i64, [zext, i64, [load, i32, ['i64->ptr', sp], 0]]]], ['if', ['or', ['!=', ['load-acq', i64, ['i64->ptr', sp], 16], want], ['!=', [load, i64, ['i64->ptr', sb], 48], 0], ['==', ['and', st, 128], 0]], [progn, ['store-rel', i64, ['i64->ptr', sb], 0, 0], [tailcall, "rt_acr_reactor_wait_park", fd, 1, ['-', 0, relp], ['+', th, 1], 0, ['or', 1, [shl, dtok, 1]]]]], ['let', [[ps_u, i64, ['if', ['!=', pins_u, 0], ['+', pins_u, [shl, wid, 6]], 0]]], [store, i64, ['i64->ptr', relp], 0, 0], ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], [progn, ['store-rel', i64, ['i64->ptr', sb], 0, 0], ['if', ['!=', ps_u, 0], ['store-rel', i64, ['i64->ptr', ps_u], 0, 0]], [ret, -4]]], ['let', [[sth, i64, ['load-acq', i64, ['i64->ptr', tslot], 8]], [genh, i64, ['load-acq', i64, ['i64->ptr', tslot], 0]]], ['if', ['or', ['==', ['and', sth, 2097151], 0], ['!=', ['and', sth, 2097152], 0], ['!=', genh, [shr, th, 20]]], [progn, ['store-rel', i64, ['i64->ptr', sb], 0, 0], ['if', ['!=', ps_u, 0], ['store-rel', i64, ['i64->ptr', ps_u], 0, 0]], [ret, -9]]]], ['if', ['and', ['!=', dtok, 0], ['!=', [zext, i64, [load, i32, ['i64->ptr', sp], 4]], ['-', dtok, 1]]], [progn, ['store-rel', i64, ['i64->ptr', sb], 0, 0], ['if', ['!=', ps_u, 0], ['store-rel', i64, ['i64->ptr', ps_u], 0, 0]], [ret, 1]]], ['let', [[ready, i64, ['and', st, 25]]], ['if', ['!=', ready, 0], [progn, [store, i32, ['i64->ptr', sp], 0, [trunc, i32, ['and', st, -26]]], ['store-rel', i64, ['i64->ptr', sb], 0, 0], ['if', ['!=', ps_u, 0], ['store-rel', i64, ['i64->ptr', ps_u], 0, 0]], [ret, ready]]]], ['let', [[wp, ptr, ['i64->ptr', w]], [old_hd, i64, [load, i64, ['i64->ptr', sb], 24]], [fh, i64, [load, i64, ['i64->ptr', sp], 8]]], [store, i64, wp, 0, old_hd], [store, i64, wp, 120, fh], ['store-rel', i64, ['i64->ptr', act], 216, 0], ['if', ['!=', old_hd, 0], [store, i64, ['i64->ptr', old_hd], 8, w]], [store, i64, ['i64->ptr', sb], 24, w], ['if', ['!=', fh, 0], [store, i64, ['i64->ptr', fh], 128, w]], [store, i64, ['i64->ptr', sp], 8, w], ['store-rel', i64, ['i64->ptr', sb], 32, ['+', [load, i64, ['i64->ptr', sb], 32], 1]]], ['let', [[sbf, i64, [load, i64, ['i64->ptr', sb], 80]]], ['if', ['==', ['and', sbf, 2], 0], ['let', [[stc, i64, [load, i64, ['i64->ptr', cw], 48]]], ['if', ['==', [load, i64, ['i64->ptr', ['+', stc, 127512]], 0], 0], ['let', [[ln, i64, [load, i64, ['i64->ptr', ['+', stc, 126464]], 0]]], [store, i64, ['i64->ptr', ['+', stc, 127512]], 0, ['if', ['>', ln, 0], ln, 1]]]], ['store-rel', i64, ['i64->ptr', sb], 80, ['or', sbf, 2]]]]], ['store-rel', i64, ['i64->ptr', sb], 0, 0], ['if', ['!=', ps_u, 0], ['store-rel', i64, ['i64->ptr', ps_u], 0, 0]], xa_acr_links_io_fast_handoff_form(127), [while, ['==', ['load-acq', i64, ['i64->ptr', w], 56], 0], ['call-void', "rt_acr_park_wait_io", act]], [store, i64, ['i64->ptr', relp], 0, ['if', ['==', [load, i64, ['i64->ptr', w], 144], 0], [load, i64, ['i64->ptr', w], 32], 0]], [ret, [load, i64, ['i64->ptr', w], 48]]]]]]]].

%% Return the public wait-fd wrapper routines (placed right after rt_acr_reactor_wait_park in forms order).
% local
xa_acr_reactor_wait_entry_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_wait_fd",
            [[fd, i64], [events_mask, i64], [timeout_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_acr_reactor_wait_fd_key", fd, events_mask, timeout_ms, 0]
        ],
        [
            routine,
            "rt_acr_epoll_wait_fd",
            [[fd, i64], [events, i64], [timeout_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_acr_reactor_wait_fd", fd, events, timeout_ms]
        ]
    ].

%% Return the reactor park and wait-fd routines in exact signature order.
xa_acr_reactor_wait_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_wait_park_routines(),
            xa_acr_reactor_wait_park_fast_routines(),
            xa_acr_reactor_wait_entry_routines()
        ]
    ).

%% Install opt-in shutdown signal handlers and consume their bits from a cooperative timer wait.
xa_acr_reactor_signal_routines() ->
    [
        [
            routine,
            "rt_acr_signal_record",
            [[raw_sig, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [sig, i64, [zext, i64, [trunc, i32, raw_sig]]],
                    [p, ptr, ['i64->ptr', ['sym-addr', "acr_shutdown_pending"]]],
                    [bit, i64, ['if', ['==', sig, 2], 1, 2]]
                ],
                ['if', ['and', ['!=', sig, 2], ['!=', sig, 15]], [ret]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[old, i64, ['load-acq', i64, p, 0]]],
                        ['let-mv', [['_seen', i64], [ok, b1]], [cas, i64, p, 0, old, ['or', old, bit]], ['if', ok, [ret]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_signal_arm",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [impl, ['acr-lib', [ret, [nil]]], [portable, [progn]]],
            [
                'let*',
                [[lk, i64, ['sym-addr', "acr_shutdown_lock"]], [armed, i64, ['sym-addr', "acr_shutdown_armed"]]],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', armed], 0], 0], [ret, ['$alien:sym:true']]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'if',
                    ['==', ['load-acq', i64, ['i64->ptr', armed], 0], 0],
                    [
                        'let',
                        [[sa, ptr, [alloca, 32]], [old, ptr, [alloca, 32]]],
                        [store, i64, sa, 0, ['sym-addr', "rt_acr_signal_record"]],
                        [store, i64, sa, 8, 268435456],
                        [store, i64, sa, 16, 0],
                        [store, i64, sa, 24, 16386],
                        [
                            impl,
                            [apple, [progn]],
                            [
                                'x86-64',
                                [store, i64, sa, 8, 335544320],
                                [store, i64, sa, 16, ['sym-addr', "rt_acr_signal_return"]]
                            ],
                            [portable, [progn]]
                        ],
                        [
                            'if',
                            ['>=', [sys, rt_sigaction, 15, ['ptr->i64', sa], ['ptr->i64', old], 8], 0],
                            [
                                'if',
                                ['>=', [sys, rt_sigaction, 2, ['ptr->i64', sa], 0, 8], 0],
                                ['store-rel', i64, ['i64->ptr', armed], 0, 1],
                                ['sys-void', rt_sigaction, 15, ['ptr->i64', old], 0, 8]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [ret, ['if', ['!=', ['load-acq', i64, ['i64->ptr', armed], 0], 0], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_acr_signal_take",
            nil,
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['sym-addr', "acr_shutdown_pending"]]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [[old, i64, ['load-acq', i64, p, 0]], [bit, i64, ['if', ['!=', ['and', old, 1], 0], 1, 2]]],
                        ['if', ['==', old, 0], [ret, [nil]]],
                        [
                            'let-mv',
                            [['_seen', i64], [ok, b1]],
                            [cas, i64, p, 0, old, ['xor', old, bit]],
                            ['if', ok, [ret, ['fix-word', ['if', ['==', bit, 1], 16, 120]]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_signal_wait",
            [[ms, val]],
            '->',
            [val],
            [
                'let',
                [[timeout, i64, [call, "rt_val_to_raw_i64", ms]]],
                ['if', ['==', ['val->i64', [call, "rt_acr_signal_arm"]], ['val->i64', [nil]]], [ret, [nil]]],
                [
                    'let',
                    [[first, val, [call, "rt_acr_signal_take"]]],
                    ['if', ['or', ['!=', ['val->i64', first], ['val->i64', [nil]]], ['==', timeout, 0]], [ret, first]]
                ],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]], [cap, i64, 9223372036854775807]],
                    ['if', ['<', now, 0], [ret, [nil]]],
                    [
                        'let*',
                        [
                            [
                                ns,
                                i64,
                                ['if', ['or', ['<', timeout, 0], ['>', timeout, 9223372036854]], cap, ['*', timeout, 1000000]]
                            ],
                            [dl, i64, ['if', ['>', ns, ['-', cap, now]], cap, ['+', now, ns]]]
                        ],
                        [
                            while,
                            ['and', ['>=', now, 0], ['<', now, dl]],
                            [
                                'let*',
                                [
                                    [left, i64, ['-', dl, now]],
                                    [slice, i64, ['+', now, ['if', ['<', left, 10000000], left, 10000000]]],
                                    [rc, i64, [call, "rt_acr_reactor_wait_park", -1, 0, slice, 0, 0, 0]]
                                ],
                                ['if', ['==', rc, -4], ['call-void', "rt_acr_poll_slow"]],
                                ['if', ['<', rc, 0], [ret, [nil]]]
                            ],
                            [
                                'let',
                                [[sig, val, [call, "rt_acr_signal_take"]]],
                                ['if', ['!=', ['val->i64', sig], ['val->i64', [nil]]], [ret, sig]]
                            ],
                            ['set!', now, [call, "rt_acr_now_ns"]]
                        ],
                        [ret, [nil]]
                    ]
                ]
            ]
        ]
    ].

