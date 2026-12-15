% [Alien pure view (erlang) | 18 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_p3_probe_routines/0, xa_acr_udp_ring_routines/0, xa_acr_udp_probe_routines/0, xa_acr_p3_retire_routines/0, xa_acr_reactor_uring_routines/0, xa_acr_reactor_close_routines/0]).

%% Emit the Phase 3 feature probe and counters. Masks 2 and 4 are active capabilities.
xa_acr_p3_probe_routines() ->
    [
        [
            routine,
            "rt_acr_p3_stat",
            [[r, i64], [which, i64], [delta, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, ptr, ['i64->ptr', ['+', ['+', r, 4352], [shl, ['-', which, 43], 3]]]]],
                [store, i64, p, 0, ['+', [load, i64, p, 0], delta]]
            ]
        ],
        [
            routine,
            "rt_acr_p3_stat_retire",
            [[r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0], [base, i64, ['sym-addr', "acr_uring_p3_stats"]]],
                [
                    while,
                    ['<', i, 14],
                    [
                        'let',
                        [[n, i64, [load, i64, ['i64->ptr', ['+', r, 4352]], [shl, i, 3]]]],
                        ['if', ['!=', n, 0], [xadd, i64, ['i64->ptr', base], [shl, i, 3], n]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_p3_stat_read",
            [[which, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_p3_ok"]], 0], 0], [ret, 0]],
            [
                'let*',
                [
                    [off, i64, [shl, ['-', which, 43], 3]],
                    [p, i64, ['+', ['sym-addr', "acr_uring_p3_stats"], off]],
                    [ws, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [[retired, i64, ['load-acq', i64, ['i64->ptr', p], 0]], [n, i64, retired], [i, i64, 0]],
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
                                    ['if', ['!=', r, 0], ['set!', n, ['+', n, [load, i64, ['i64->ptr', ['+', r, 4352]], off]]]]
                                ],
                                ['call-void', "rt_spin_unlock", sb]
                            ],
                            ['set!', i, ['+', i, 1]]
                        ],
                        ['if', ['==', retired, ['load-acq', i64, ['i64->ptr', p], 0]], [ret, n]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_p3_probe",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 0]],
                [android, [ret, 0]],
                ['acr-lib', [ret, 0]],
                [
                    portable,
                    [
                        'let*',
                        [
                            [
                                zc,
                                i64,
                                [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_uring_send_zc"]], 24, 0, 0, 1]
                            ],
                            [
                                udp,
                                i64,
                                [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_uring_udp_mshot"]], 26, 0, 0, 1]
                            ]
                        ],
                        ['if', ['==', ['or', zc, udp], 0], [ret, 0]],
                        [tailcall, "rt_acr_p3_probe_requested", zc, udp]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_p3_probe_requested",
            [[zc, i64], [udp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [r, i64, [call, "rt_acr_uring_open", 1, 12800]],
                    [probe, i64, ['ptr->i64', [alloca, 400]]],
                    [bits, i64, 0]
                ],
                ['if', ['==', r, 0], [ret, 0]],
                [memset, ['i64->ptr', probe], 0, 400],
                [
                    'if',
                    ['>=', [call, "rt_acr_sys_io_uring_register", [load, i64, ['i64->ptr', r], 0], 8, probe, 48], 0],
                    [
                        progn,
                        [
                            'if',
                            ['and', ['!=', zc, 0], ['!=', ['and', [zext, i64, [load, i16, ['i64->ptr', probe], 394]], 1], 0]],
                            ['set!', bits, 4]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['!=', udp, 0],
                                ['!=', ['and', [zext, i64, [load, i16, ['i64->ptr', probe], 98]], 1], 0],
                                ['!=', [call, "rt_acr_uring_enable_locked", r], 0],
                                ['!=', [call, "rt_acr_udp_probe", r], 0]
                            ],
                            ['set!', bits, ['or', bits, 2]]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_uring_dispose", r],
                [ret, bits]
            ]
        ]
    ].

%% Emit the UDP provided-buffer group, separate from the TCP group's 4 KiB buffers.
xa_acr_udp_ring_routines() ->
    [
        [
            routine,
            "rt_acr_udp_ring_setup",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[old, i64, [load, i64, ['i64->ptr', r], 4280]]],
                ['if', ['!=', old, 0], [ret, ['if', ['<', old, 0], 0, 1]]]
            ],
            [store, i64, ['i64->ptr', r], 4280, -1],
            [
                'let',
                [[br, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]],
                ['if', ['<=', br, 0], [ret, 0]],
                [
                    'let',
                    [[base, i64, [sys, mmap, 0, 17825792, 3, 34, -1, 0]], [reg, ptr, [alloca, 40]], [i, i64, 0]],
                    ['if', ['<=', base, 0], [progn, ['sys-void', munmap, br, 4096], [ret, 0]]],
                    [
                        while,
                        ['<', i, 256],
                        [
                            'let',
                            [[p, ptr, ['i64->ptr', ['+', br, [shl, i, 4]]]]],
                            [store, i64, p, 0, ['+', base, ['*', i, 69632]]],
                            [store, i32, p, 8, [trunc, i32, 69632]],
                            [store, i16, p, 12, [trunc, i16, i]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['store-rel', i16, ['i64->ptr', br], 14, [trunc, i16, 256]],
                    [memset, reg, 0, 40],
                    [store, i64, reg, 0, br],
                    [store, i32, reg, 8, [trunc, i32, 256]],
                    [store, i16, reg, 12, [trunc, i16, 2]],
                    [
                        'if',
                        [
                            '<',
                            [call, "rt_acr_sys_io_uring_register", [load, i64, ['i64->ptr', r], 0], 22, ['ptr->i64', reg], 1],
                            0
                        ],
                        [progn, ['sys-void', munmap, base, 17825792], ['sys-void', munmap, br, 4096], [ret, 0]]
                    ],
                    [store, i64, ['i64->ptr', r], 4288, base],
                    [store, i64, ['i64->ptr', r], 4296, 256],
                    [store, i64, ['i64->ptr', r], 4280, br],
                    [ret, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_recycle",
            [[r, i64], [bid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [br, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 4280]]],
                    [tail, i64, [load, i64, ['i64->ptr', r], 4296]],
                    [p, ptr, ['i64->ptr', ['+', ['ptr->i64', br], [shl, ['and', tail, 255], 4]]]]
                ],
                [store, i64, p, 0, ['+', [load, i64, ['i64->ptr', r], 4288], ['*', bid, 69632]]],
                [store, i32, p, 8, [trunc, i32, 69632]],
                [store, i16, p, 12, [trunc, i16, bid]],
                [store, i64, ['i64->ptr', r], 4296, ['and', ['+', tail, 1], 65535]],
                ['store-rel', i16, br, 14, [trunc, i16, ['+', tail, 1]]]
            ]
        ],
        [
            routine,
            "rt_acr_udp_sqe",
            [[r, i64], [fd, i64], [msg, i64], [id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['>=', [call, "rt_acr_uring_pending", r], [call, "rt_acr_uring_batch_limit", r]],
                    ['==', [call, "rt_acr_uring_flush_locked", r], 0]
                ],
                [ret, 0]
            ],
            [
                'let*',
                [
                    [st, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]]],
                    [seq, i64, [zext, i64, [load, i32, st, 0]]],
                    [slot, i64, ['and', seq, [load, i64, ['i64->ptr', r], 80]]],
                    [p, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', r], 24], [shl, slot, 6]]]]
                ],
                [memset, p, 0, 64],
                [store, i64, p, 0, ['or', 139274, [shl, fd, 32]]],
                [store, i64, p, 16, msg],
                [store, i32, p, 24, [trunc, i32, 1]],
                [store, i64, p, 32, id],
                [store, i16, p, 40, [trunc, i16, 2]],
                [
                    store,
                    i32,
                    ['i64->ptr', ['+', [load, i64, ['i64->ptr', r], 72], [shl, slot, 2]]],
                    0,
                    [trunc, i32, slot]
                ],
                ['store-rel', i32, st, 0, [trunc, i32, ['+', seq, 1]]],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_udp_ring_dispose",
            [[r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [a, i64, [load, i64, ['i64->ptr', r], 4256]],
                    [br, i64, [load, i64, ['i64->ptr', r], 4280]],
                    [idx, i64, [load, i64, ['i64->ptr', r], 4272]]
                ],
                [
                    while,
                    ['!=', a, 0],
                    [
                        'let',
                        [[next, i64, [load, i64, ['i64->ptr', a], 0]]],
                        ['call-void', "rt_acr_udp_release_msg", a],
                        ['call-void', "rt_acr_udp_free_fifo", a],
                        ['set!', a, next]
                    ]
                ],
                ['if', ['!=', idx, 0], ['sys-void', munmap, idx, 524288]],
                [
                    'if',
                    ['and', ['>', br, 0], ['==', [load, i64, ['i64->ptr', r], 4264], 0]],
                    [
                        progn,
                        ['sys-void', munmap, [load, i64, ['i64->ptr', r], 4288], 17825792],
                        ['sys-void', munmap, br, 4096]
                    ]
                ]
            ]
        ]
    ].

%% Emit a live loopback probe so kernels with only single-shot RECVMSG retain readiness I/O.
xa_acr_udp_probe_routines() ->
    [
        [
            routine,
            "rt_acr_udp_probe",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fd, i64, [sys, socket, 2, 526338, 0]]],
                ['if', ['<', fd, 0], [ret, 0]],
                ['let', [[ok, i64, [call, "rt_acr_udp_probe_fd", r, fd]]], ['sys-void', close, fd], [ret, ok]]
            ]
        ],
        [
            routine,
            "rt_acr_udp_probe_fd",
            [[r, i64], [fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[sa, i64, ['ptr->i64', [alloca, 16]]], [alen, i64, ['ptr->i64', [alloca, 8]]]],
                [store, i64, ['i64->ptr', sa], 0, ['or', 2, [shl, 16777343, 32]]],
                [store, i64, ['i64->ptr', sa], 8, 0],
                [store, i32, ['i64->ptr', alen], 0, [trunc, i32, 16]],
                [
                    'if',
                    [
                        'or',
                        ['<', [sys, bind, fd, sa, 16], 0],
                        ['<', [call, "rt_acr_sys_getsockname", fd, sa, alen], 0],
                        ['!=', [sys, sendto, fd, sa, 1, 16448, sa, 16], 1],
                        ['==', [call, "rt_acr_udp_ring_setup", r], 0]
                    ],
                    [ret, 0]
                ],
                [
                    'let',
                    [[m, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]],
                    ['if', ['<=', m, 0], [ret, 0]],
                    [store, i32, ['i64->ptr', m], 8, [trunc, i32, 28]],
                    [
                        'let',
                        [[bits, i64, 0], [i, i64, 0]],
                        [
                            'if',
                            ['!=', [call, "rt_acr_udp_sqe", r, fd, m, 1], 0],
                            [
                                progn,
                                ['call-void', "rt_acr_uring_submit_wait", r, 1, 100000000],
                                ['set!', bits, [call, "rt_acr_udp_probe_cq", r, 0]],
                                [
                                    'if',
                                    ['==', ['and', bits, 2], 0],
                                    [
                                        'if',
                                        ['!=', [call, "rt_acr_uring_put_locked", r, 14, -1, 1, 2], 0],
                                        [
                                            while,
                                            ['and', ['<', i, 3], ['==', ['and', bits, 2], 0]],
                                            ['call-void', "rt_acr_uring_submit_wait", r, [call, "rt_acr_uring_pending", r], 10000000],
                                            ['set!', bits, [call, "rt_acr_udp_probe_cq", r, bits]],
                                            ['set!', i, ['+', i, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['and', bits, 2], 0],
                            ['sys-void', munmap, m, 4096],
                            [store, i64, ['i64->ptr', r], 4264, 1]
                        ],
                        [ret, ['if', ['==', bits, 3], 1, 0]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_probe_cq",
            [[r, i64], [bits0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ch, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 96]]],
                    [h, i64, [zext, i64, [load, i32, ch, 0]]],
                    ['end', i64, [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]], 0]]],
                    [cq, i64, [load, i64, ['i64->ptr', r], 112]],
                    [bits, i64, bits0]
                ],
                [
                    while,
                    ['!=', h, 'end'],
                    [
                        'let',
                        [[p, ptr, ['i64->ptr', ['+', cq, [shl, ['and', h, [load, i64, ['i64->ptr', r], 120]], 4]]]]],
                        [
                            'if',
                            ['==', [load, i64, p, 0], 1],
                            [
                                'let',
                                [[flags, i64, [zext, i64, [load, i32, p, 12]]]],
                                ['if', ['==', ['and', flags, 2], 0], ['set!', bits, ['or', bits, 2]]],
                                [
                                    'if',
                                    ['and', ['==', ['and', flags, 3], 3], ['>=', [sext, i64, [load, i32, p, 8]], 45]],
                                    ['set!', bits, ['or', bits, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', h, ['and', ['+', h, 1], 4294967295]]
                ],
                ['store-rel', i32, ch, 0, [trunc, i32, h]],
                [ret, bits]
            ]
        ]
    ].

%% Emit the issuer's bounded drain before it destroys a Phase 3 ring.
xa_acr_p3_retire_routines() ->
    [
        [
            routine,
            "rt_acr_p3_discard_sq",
            [[r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', r], 4240], 0],
                    ['==', [load, i64, ['i64->ptr', r], 4256], 0]
                ],
                [ret]
            ],
            [
                'let*',
                [
                    [head, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 56]]],
                    [tail, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]]],
                    [i, i64, [zext, i64, ['load-acq', i32, head, 0]]],
                    ['end', i64, [zext, i64, [load, i32, tail, 0]]]
                ],
                [
                    while,
                    ['!=', i, 'end'],
                    [
                        'let*',
                        [
                            [slot, i64, ['and', i, [load, i64, ['i64->ptr', r], 80]]],
                            [p, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', r], 24], [shl, slot, 6]]]],
                            [op, i64, [zext, i64, [load, i8, p, 0]]],
                            [id, i64, [load, i64, p, 32]]
                        ],
                        ['if', ['==', op, 47], [call, "rt_acr_zc_cqe", r, id, -125, 0]],
                        [
                            'if',
                            ['==', op, 10],
                            [
                                'let',
                                [[a, i64, [call, "rt_acr_udp_cqe_record", r, ['-', ['and', id, 131071], 1], id]]],
                                [
                                    'if',
                                    ['!=', a, 0],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', a], 32, ['and', [load, i64, ['i64->ptr', a], 32], 12]],
                                        [store, i64, ['i64->ptr', a], 24, 0],
                                        [store, i64, ['i64->ptr', r], 4264, ['-', [load, i64, ['i64->ptr', r], 4264], 1]],
                                        ['call-void', "rt_acr_p3_stat", r, 46, -1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['and', ['+', i, 1], 4294967295]]
                ],
                ['store-rel', i32, tail, 0, ['load-acq', i32, head, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_p3_cancel",
            [[sb, i64], [r, i64], [id, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [head, i64, [load, i64, ['i64->ptr', r], 56]],
                    [tail, i64, [load, i64, ['i64->ptr', r], 64]],
                    [seq, i64, [zext, i64, ['load-acq', i32, ['i64->ptr', head], 0]]],
                    [wake, i64, wake0],
                    [retry, i64, 0]
                ],
                ['call-void', "rt_acr_uring_sqe", r, seq, 14, -1, id, ['xor', id, -1]],
                [store, i64, ['i64->ptr', r], 256, ['+', [load, i64, ['i64->ptr', r], 256], 1]],
                ['store-rel', i32, ['i64->ptr', tail], 0, [trunc, i32, ['+', seq, 1]]],
                [
                    while,
                    ['and', ['<', retry, 4], ['!=', [call, "rt_acr_uring_pending", r], 0]],
                    [call, "rt_acr_uring_enter", r, 1, 0, 1, 0, 0],
                    ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]],
                    ['set!', retry, ['+', retry, 1]]
                ],
                ['store-rel', i32, ['i64->ptr', tail], 0, ['load-acq', i32, ['i64->ptr', head], 0]],
                [ret, wake]
            ]
        ],
        [
            routine,
            "rt_acr_p3_cancel_writes",
            [[sb, i64], [r, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, [load, i64, ['i64->ptr', r], 4240]], [wake, i64, wake0]],
                [
                    while,
                    ['!=', p, 0],
                    [
                        'if',
                        [
                            'and',
                            ['!=', ['and', [load, i64, ['i64->ptr', p], 16], 1], 0],
                            ['==', [load, i64, ['i64->ptr', p], 24], 0]
                        ],
                        [
                            progn,
                            [store, i64, ['i64->ptr', p], 24, 1],
                            ['set!', wake, [call, "rt_acr_p3_cancel", sb, r, [load, i64, ['i64->ptr', p], 8], wake]],
                            ['set!', p, [load, i64, ['i64->ptr', r], 4240]]
                        ],
                        ['set!', p, [load, i64, ['i64->ptr', p], 0]]
                    ]
                ],
                [ret, wake]
            ]
        ],
        [
            routine,
            "rt_acr_p3_retire",
            [[sb, i64], [r, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', r], 4240], 0],
                    ['==', [load, i64, ['i64->ptr', r], 4264], 0]
                ],
                [progn, ['call-void', "rt_acr_udp_spill_all", r], [ret, wake0]]
            ],
            [store, i64, ['i64->ptr', r], 4304, 1],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', r], 4312], 0],
                [progn, ['call-void', "rt_acr_udp_spill_all", r], [ret, wake0]]
            ],
            [
                'let',
                [[a, i64, [load, i64, ['i64->ptr', r], 4256]], [wake, i64, wake0], [i, i64, 0]],
                [
                    'if',
                    ['!=', [call, "rt_acr_uring_cq_ready", r], 0],
                    ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]]
                ],
                ['set!', wake, [call, "rt_acr_p3_cancel_writes", sb, r, wake]],
                [
                    while,
                    ['!=', a, 0],
                    [
                        'if',
                        ['!=', ['and', [load, i64, ['i64->ptr', a], 32], 1], 0],
                        ['set!', wake, [call, "rt_acr_p3_cancel", sb, r, [load, i64, ['i64->ptr', a], 24], wake]]
                    ],
                    ['set!', a, [load, i64, ['i64->ptr', a], 0]]
                ],
                [
                    while,
                    ['<', i, 8],
                    [
                        'if',
                        ['!=', [call, "rt_acr_uring_cq_ready", r], 0],
                        ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', [load, i64, ['i64->ptr', r], 4240], 0],
                            ['==', [load, i64, ['i64->ptr', r], 4264], 0]
                        ],
                        [break]
                    ],
                    ['call-void', "rt_acr_uring_wait", r, 10000000],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['!=', [call, "rt_acr_uring_cq_ready", r], 0],
                    ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]]
                ],
                ['call-void', "rt_acr_udp_spill_all", r],
                [ret, wake]
            ]
        ]
    ].

%% Emit ring creation, per-shard ring setup, queue reset and deferred ring enable.
% local
xa_acr_reactor_uring_setup_routines() ->
    [[
        routine,
        "rt_acr_uring_open",
        [[multi, i64], [mode, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [
                    test_gen,
                    i64,
                    [
                        call,
                        "rt_acr_parse_env_u64",
                        ['val->i64', [data, "acr_d_env_uring_test_gen"]],
                        25,
                        0,
                        0,
                        2147483646
                    ]
                ],
                [
                    test_fail,
                    i64,
                    [
                        call,
                        "rt_acr_parse_env_u64",
                        ['val->i64', [data, "acr_d_env_uring_test_fail"]],
                        32,
                        0,
                        0,
                        2147483646
                    ]
                ],
                [p, i64, ['ptr->i64', [alloca, 120]]],
                [probe, i64, ['ptr->i64', [alloca, 136]]],
                [ops, i64, ['if', ['!=', multi, 0], 15, 8]],
                [i, i64, 0]
            ],
            [while, ['<', i, 120], [store, i64, ['i64->ptr', p], i, 0], ['set!', i, ['+', i, 8]]],
            ['if', ['!=', mode, 0], [store, i32, ['i64->ptr', p], 8, [trunc, i32, ['or', mode, 64]]]],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_acr_sys_io_uring_setup", 256, p]],
                    [feat, i64, [zext, i64, [load, i32, ['i64->ptr', p], 20]]]
                ],
                ['if', ['<', fd, 0], [ret, 0]],
                ['set!', i, 0],
                [
                    while,
                    ['<', i, ['+', 16, [shl, ops, 3]]],
                    [store, i64, ['i64->ptr', probe], i, 0],
                    ['set!', i, ['+', i, 8]]
                ],
                [
                    'let*',
                    [[cancel, i64, ['-', ops, 1]], [off, i64, ['+', 16, [shl, cancel, 3]]]],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['and', feat, 258], 258],
                            ['<', [call, "rt_acr_sys_io_uring_register", fd, 8, probe, ops], 0],
                            ['<', [zext, i64, [load, i8, ['i64->ptr', probe], 1]], ops],
                            ['!=', [zext, i64, [load, i8, ['i64->ptr', probe], 64]], 6],
                            ['!=', [zext, i64, [load, i8, ['i64->ptr', probe], off]], cancel],
                            ['==', ['and', [zext, i64, [load, i16, ['i64->ptr', probe], 66]], 1], 0],
                            ['==', ['and', [zext, i64, [load, i16, ['i64->ptr', probe], ['+', off, 2]]], 1], 0],
                            ['and', ['==', mode, 0], ['<', [call, "rt_acr_sys_io_uring_enter", fd, 0, 0, 0, 0, 0], 0]]
                        ],
                        [progn, ['sys-void', close, fd], [ret, 0]]
                    ]
                ],
                [
                    'let*',
                    [
                        [ne, i64, [zext, i64, [load, i32, ['i64->ptr', p], 0]]],
                        [nc, i64, [zext, i64, [load, i32, ['i64->ptr', p], 4]]],
                        [arr, i64, [zext, i64, [load, i32, ['i64->ptr', p], 64]]],
                        [cqe, i64, [zext, i64, [load, i32, ['i64->ptr', p], 100]]],
                        [sl, i64, ['+', arr, ['*', ne, 4]]],
                        [cl, i64, ['+', cqe, ['*', nc, 16]]],
                        [one, i64, ['and', feat, 1]],
                        [slen, i64, ['if', ['and', ['!=', one, 0], ['>', cl, sl]], cl, sl]],
                        [elen, i64, ['*', ne, 64]],
                        [r, i64, 0]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<=', ne, 0],
                            ['>', ne, 256],
                            ['!=', ['and', ne, ['-', ne, 1]], 0],
                            ['<', nc, ne],
                            ['!=', ['and', nc, ['-', nc, 1]], 0]
                        ],
                        [progn, ['sys-void', close, fd], [ret, 0]]
                    ],
                    ['set!', r, [sys, mmap, 0, 8192, 3, 34, -1, 0]],
                    ['if', ['<=', r, 0], [progn, ['sys-void', close, fd], [ret, 0]]],
                    [store, i64, ['i64->ptr', r], 0, fd],
                    [store, i64, ['i64->ptr', r], 32, slen],
                    [store, i64, ['i64->ptr', r], 40, cl],
                    [store, i64, ['i64->ptr', r], 48, elen],
                    [store, i64, ['i64->ptr', r], 224, ['+', r, 384]],
                    [store, i64, ['i64->ptr', r], 232, ['if', ['==', mode, 0], 1, 0]],
                    [store, i64, ['i64->ptr', r], 240, mode],
                    [
                        'if',
                        ['!=', ['and', mode, 8192], 0],
                        [
                            store,
                            i64,
                            ['i64->ptr', r],
                            4184,
                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_batch_on"]], 0]
                        ]
                    ],
                    [
                        'let',
                        [[sq, i64, [sys, mmap, 0, slen, 3, 1, fd, 0]]],
                        ['if', ['<=', sq, 0], [progn, ['call-void', "rt_acr_uring_dispose", r], [ret, 0]]],
                        [store, i64, ['i64->ptr', r], 8, sq],
                        [
                            'let',
                            [[cq, i64, ['if', ['!=', one, 0], sq, [sys, mmap, 0, cl, 3, 1, fd, 134217728]]]],
                            ['if', ['<=', cq, 0], [progn, ['call-void', "rt_acr_uring_dispose", r], [ret, 0]]],
                            [store, i64, ['i64->ptr', r], 16, cq],
                            [
                                'let',
                                [[es, i64, [sys, mmap, 0, elen, 3, 1, fd, 268435456]]],
                                ['if', ['<=', es, 0], [progn, ['call-void', "rt_acr_uring_dispose", r], [ret, 0]]],
                                [store, i64, ['i64->ptr', r], 24, es]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [cq, i64, [load, i64, ['i64->ptr', r], 16]],
                                [
                                    sm,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', sq, [zext, i64, [load, i32, ['i64->ptr', p], 48]]]], 0]]
                                ],
                                [
                                    cm,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', cq, [zext, i64, [load, i32, ['i64->ptr', p], 88]]]], 0]]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['!=', sm, ['-', ne, 1]],
                                    ['!=', cm, ['-', nc, 1]],
                                    [
                                        '!=',
                                        [zext, i64, [load, i32, ['i64->ptr', ['+', sq, [zext, i64, [load, i32, ['i64->ptr', p], 52]]]], 0]],
                                        ne
                                    ],
                                    [
                                        '!=',
                                        [zext, i64, [load, i32, ['i64->ptr', ['+', cq, [zext, i64, [load, i32, ['i64->ptr', p], 92]]]], 0]],
                                        nc
                                    ]
                                ],
                                [progn, ['call-void', "rt_acr_uring_dispose", r], [ret, 0]]
                            ],
                            [store, i64, ['i64->ptr', r], 56, ['+', sq, [zext, i64, [load, i32, ['i64->ptr', p], 40]]]],
                            [store, i64, ['i64->ptr', r], 64, ['+', sq, [zext, i64, [load, i32, ['i64->ptr', p], 44]]]],
                            [store, i64, ['i64->ptr', r], 168, ['+', sq, [zext, i64, [load, i32, ['i64->ptr', p], 56]]]],
                            [store, i64, ['i64->ptr', r], 72, ['+', sq, arr]],
                            [store, i64, ['i64->ptr', r], 80, sm],
                            [store, i64, ['i64->ptr', r], 88, ne],
                            [store, i64, ['i64->ptr', r], 96, ['+', cq, [zext, i64, [load, i32, ['i64->ptr', p], 80]]]],
                            [store, i64, ['i64->ptr', r], 104, ['+', cq, [zext, i64, [load, i32, ['i64->ptr', p], 84]]]],
                            [store, i64, ['i64->ptr', r], 112, ['+', cq, cqe]],
                            [store, i64, ['i64->ptr', r], 120, cm],
                            [store, i64, ['i64->ptr', r], 136, ['+', cq, [zext, i64, [load, i32, ['i64->ptr', p], 96]]]]
                        ],
                        [store, i64, ['i64->ptr', r], 128, test_gen],
                        [store, i64, ['i64->ptr', r], 160, test_fail],
                        [ret, r]
                    ]
                ]
            ]
        ]
    ], [
        routine,
        "rt_acr_uring_init_shards",
        [[shards, i64], [ns, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[i, i64, 0]],
            [
                while,
                ['<', i, ns],
                [
                    'let',
                    [[ring, i64, [call, "rt_acr_uring_open", 0, 0]]],
                    [
                        'if',
                        ['==', ring, 0],
                        [
                            progn,
                            [
                                while,
                                ['>', i, 0],
                                ['set!', i, ['-', i, 1]],
                                [
                                    'let',
                                    [[sb, i64, ['+', shards, [shl, i, 7]]]],
                                    ['call-void', "rt_acr_uring_dispose", [load, i64, ['i64->ptr', sb], 40]],
                                    [store, i64, ['i64->ptr', sb], 40, 0]
                                ]
                            ],
                            [ret]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', shards, [shl, i, 7]]], 40, ring]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ]
    ], [
        routine,
        "rt_acr_uring_queue_locked",
        [[sb, i64], [w, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [[last, i64, [load, i64, ['i64->ptr', sb], 56]]],
            [store, i64, ['i64->ptr', w], 96, 0],
            [store, i64, ['i64->ptr', sb], 56, w],
            [
                'if',
                ['==', last, 0],
                [progn, [store, i64, ['i64->ptr', sb], 48, w], ['call-void', "rt_acr_uring_kick", sb]],
                [store, i64, ['i64->ptr', last], 96, w]
            ]
        ]
    ], [
        routine,
        "rt_acr_uring_enable_locked",
        [[r, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['!=', [load, i64, ['i64->ptr', r], 232], 0], [ret, 1]],
        [
            'let',
            [[rc, i64, [call, "rt_acr_sys_io_uring_register", [load, i64, ['i64->ptr', r], 0], 12, 0, 0]]],
            ['if', ['<', rc, 0], [progn, ['store-rel', i64, ['i64->ptr', r], 216, 1], [ret, 0]]]
        ],
        ['store-rel', i64, ['i64->ptr', r], 232, 1],
        [ret, 1]
    ]].

%% Emit ring mode probing, SQE reservation, flushing and the overflow SQ queue.
% local
xa_acr_reactor_uring_queue_routines() ->
    [
        [
            routine,
            "rt_acr_uring_probe_mode",
            [[mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, 0]],
                [android, [ret, 0]],
                [
                    portable,
                    [
                        'let',
                        [[r, i64, [call, "rt_acr_uring_open", 1, mode]], [ok, i64, 0]],
                        ['if', ['==', r, 0], [ret, 0]],
                        [
                            'let',
                            [
                                [
                                    ev,
                                    i64,
                                    [
                                        'if',
                                        ['!=', [call, "rt_acr_uring_enable_locked", r], 0],
                                        [call, "rt_acr_sys_eventfd2", 1, 526336],
                                        -1
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['>=', ev, 0],
                                [
                                    'let',
                                    [[ts, ptr, [alloca, 16]], [arg, ptr, [alloca, 24]]],
                                    ['call-void', "rt_acr_uring_sqe", r, 0, 6, ev, 4294967297, 1],
                                    ['store-rel', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]], 0, [trunc, i32, 1]],
                                    [store, i64, ts, 0, 0],
                                    [store, i64, ts, 8, 100000000],
                                    [store, i64, arg, 0, 0],
                                    [store, i64, arg, 8, 0],
                                    [store, i64, arg, 16, ['ptr->i64', ts]],
                                    [
                                        'if',
                                        [
                                            'and',
                                            [
                                                '>=',
                                                [call, "rt_acr_sys_io_uring_enter", [load, i64, ['i64->ptr', r], 0], 1, 1, 9, ['ptr->i64', arg], 24],
                                                0
                                            ],
                                            ['!=', ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]], 0], [trunc, i32, 0]]
                                        ],
                                        [
                                            'let',
                                            [[c, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 112]]]],
                                            [
                                                'if',
                                                ['and', ['==', [load, i64, c, 0], 1], ['!=', ['and', [zext, i64, [load, i32, c, 12]], 2], 0]],
                                                ['set!', ok, 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_acr_uring_dispose", r],
                            ['if', ['>=', ev, 0], ['sys-void', close, ev]]
                        ],
                        [ret, ok]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_choose_mode",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    [
                        '!=',
                        [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_uring_defer"]], 25, 1, 0, 1],
                        0
                    ],
                    ['!=', [call, "rt_acr_uring_probe_mode", 12800], 0]
                ],
                [ret, 12801]
            ],
            ['if', ['!=', [call, "rt_acr_uring_probe_mode", 768], 0], [ret, 769]],
            [ret, [call, "rt_acr_uring_probe_mode", 0]]
        ],
        [
            routine,
            "rt_acr_uring_probe_multi",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['if', ['!=', [call, "rt_acr_uring_choose_mode"], 0], 1, 0]]
        ],
        [
            routine,
            "rt_acr_uring_put_locked",
            [[r, i64], [op, i64], [fd, i64], [arg, i64], [id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0], [ret, 0]],
            [
                'if',
                [
                    'and',
                    ['>=', [call, "rt_acr_uring_pending", r], [call, "rt_acr_uring_batch_limit", r]],
                    ['==', [call, "rt_acr_uring_flush_locked", r], 0]
                ],
                [ret, 0]
            ],
            [
                'let*',
                [
                    [st, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]]],
                    [tail, i64, [zext, i64, [load, i32, st, 0]]]
                ],
                ['call-void', "rt_acr_uring_sqe", r, tail, op, fd, arg, id],
                ['store-rel', i32, st, 0, [trunc, i32, ['+', tail, 1]]],
                [ret, ['+', tail, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_pending",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    'and',
                    [
                        '-',
                        [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]], 0]],
                        [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 56]], 0]]
                    ],
                    4294967295
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_batch_limit",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [load, i64, ['i64->ptr', r], 88]]
        ],
        [
            routine,
            "rt_acr_uring_enter",
            [[r, i64], [n, i64], [minc, i64], [flags, i64], [arg, i64], [len, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [
                        rc,
                        i64,
                        [call, "rt_acr_sys_io_uring_enter", [load, i64, ['i64->ptr', r], 0], n, minc, flags, arg, len]
                    ]
                ],
                ['if', ['==', rc, -17], [xadd, i64, ['i64->ptr', ['sym-addr', "acr_uring_eexist"]], 0, 1]],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_acr_uring_flush_locked",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0], [ret, 0]],
            [
                'let',
                [[n, i64, [call, "rt_acr_uring_pending", r]]],
                [
                    while,
                    ['!=', n, 0],
                    [
                        'let',
                        [
                            [
                                rc,
                                i64,
                                [
                                    call,
                                    "rt_acr_uring_enter",
                                    r,
                                    n,
                                    0,
                                    ['if', ['>', [load, i64, ['i64->ptr', r], 256], 0], 1, 0],
                                    0,
                                    0
                                ]
                            ]
                        ],
                        ['if', ['==', rc, -16], ['set!', rc, [call, "rt_acr_uring_enter", r, n, 0, 1, 0, 0]]],
                        [
                            'if',
                            ['and', ['<', rc, 0], ['!=', rc, -4]],
                            [progn, ['store-rel', i64, ['i64->ptr', r], 216, 1], [ret, 0]]
                        ]
                    ],
                    ['set!', n, [call, "rt_acr_uring_pending", r]]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_uring_clear_queue",
            [[r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[first, ptr, ['i64->ptr', ['+', r, 384]]], [b, i64, [load, i64, first, 0]]],
                [
                    while,
                    ['!=', b, 0],
                    [
                        'let',
                        [[next, i64, [load, i64, ['i64->ptr', b], 0]]],
                        ['sys-void', munmap, b, 4096],
                        ['set!', b, next]
                    ]
                ],
                [store, i64, first, 0, 0],
                ['store-rel', i64, first, 8, 0],
                [store, i64, ['i64->ptr', r], 224, ['+', r, 384]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_enqueue_locked",
            [[r, i64], [id, i64], [out, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0], [ret, 0]],
            [
                'let*',
                [[b, i64, [load, i64, ['i64->ptr', r], 224]], [n, i64, [load, i64, ['i64->ptr', b], 8]]],
                [
                    'if',
                    ['==', n, ['if', ['==', b, ['+', r, 384]], 229, 255]],
                    [
                        'let',
                        [[next, i64, [sys, mmap, 0, 4096, 3, 34, -1, 0]]],
                        ['if', ['<=', next, 0], [progn, ['store-rel', i64, ['i64->ptr', r], 216, 1], [ret, 0]]],
                        [store, i64, ['i64->ptr', b], 0, next],
                        [store, i64, ['i64->ptr', r], 224, next],
                        ['set!', b, next],
                        ['set!', n, 0]
                    ]
                ],
                [
                    'let',
                    [[entry, ptr, ['i64->ptr', ['+', ['+', b, 16], [shl, n, 4]]]]],
                    [store, i64, entry, 0, id],
                    [store, i64, entry, 8, out]
                ],
                ['store-rel', i64, ['i64->ptr', b], 8, ['+', n, 1]],
                [
                    'if',
                    ['<', id, 0],
                    [store, i64, ['i64->ptr', r], 256, ['+', [load, i64, ['i64->ptr', r], 256], 1]]
                ],
                [
                    'if',
                    ['<', id, 0],
                    ['store-rel', i64, ['i64->ptr', r], 288, ['+', [load, i64, ['i64->ptr', r], 288], 1]]
                ],
                [ret, 1]
            ]
        ]
    ].

%% Emit submission, cross-thread kicks, eventfd draining and fd unwatch/forget.
% local
xa_acr_reactor_uring_submit_routines() ->
    [
        [
            routine,
            "rt_acr_uring_stage_batch_locked",
            [[sb, i64], [r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0], [ret, 0]],
            [
                'let',
                [
                    [b, i64, ['+', r, 384]],
                    [owner, i64, [load, i64, ['i64->ptr', sb], 64]],
                    [tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]]
                ],
                [
                    while,
                    ['!=', b, 0],
                    [
                        'let',
                        [[i, i64, 0], [n, i64, [load, i64, ['i64->ptr', b], 8]]],
                        [
                            while,
                            ['<', i, n],
                            [
                                'let*',
                                [[entry, ptr, ['i64->ptr', ['+', ['+', b, 16], [shl, i, 4]]]], [id, i64, [load, i64, entry, 0]]],
                                [
                                    'if',
                                    ['<', id, 0],
                                    ['if', ['==', [call, "rt_acr_uring_put_locked", r, 14, -1, ['xor', id, -1], id], 0], [ret, 0]],
                                    [
                                        'if',
                                        ['!=', ['and', id, 4611686018427387904], 0],
                                        ['if', ['==', [call, "rt_acr_upb_sqe_locked", r, id, [load, i64, entry, 8]], 0], [ret, 0]],
                                        [
                                            'let*',
                                            [[fd, i64, ['-', ['and', id, 131071], 1]], [sp, i64, ['+', tbl, [shl, fd, 6]]]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['==', ['and', ['load-acq', i64, ['i64->ptr', sp], 16], 65535], owner],
                                                    ['==', [load, i64, ['i64->ptr', sp], 24], id]
                                                ],
                                                [
                                                    'let',
                                                    [[arg, i64, ['or', [shl, ['or', 8219, [load, i64, entry, 8]], 32], 1]]],
                                                    ['if', ['==', [call, "rt_acr_uring_put_locked", r, 6, fd, arg, id], 0], [ret, 0]],
                                                    [store, i64, ['i64->ptr', sp], 48, 1],
                                                    [store, i64, ['i64->ptr', r], 264, ['+', [load, i64, ['i64->ptr', r], 264], 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ],
                    ['set!', b, [load, i64, ['i64->ptr', b], 0]]
                ],
                ['call-void', "rt_acr_uring_clear_queue", r],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_uring_submit_locked",
            [[sb, i64], [r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[tk, i64, [load, i64, ['i64->ptr', r], 288]]],
                [
                    'if',
                    [
                        'or',
                        ['==', [call, "rt_acr_uring_stage_batch_locked", sb, r], 0],
                        ['==', [call, "rt_acr_uring_flush_locked", r], 0]
                    ],
                    [ret, 0]
                ],
                [tailcall, "rt_acr_uring_drain_locked", r, tk]
            ]
        ],
        [
            routine,
            "rt_acr_uring_poll_submit_locked",
            [[sb, i64], [r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'or',
                    ['==', [load, i64, ['i64->ptr', r], 4184], 0],
                    ['!=', [load, i64, ['i64->ptr', r], 256], 0],
                    ['!=', [load, i64, ['i64->ptr', r], 312], 0]
                ],
                [tailcall, "rt_acr_uring_submit_locked", sb, r]
            ],
            [tailcall, "rt_acr_uring_stage_batch_locked", sb, r]
        ],
        [
            routine,
            "rt_acr_uring_local_p",
            [[sb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                [
                    ret,
                    [
                        'if',
                        [
                            'and',
                            ['!=', cw, 0],
                            ['==', ['+', [load, i64, ['i64->ptr', cw], 72], 1], [load, i64, ['i64->ptr', sb], 64]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_kick",
            [[sb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[owner, i64, [load, i64, ['i64->ptr', sb], 64]]],
                [
                    'if',
                    ['!=', owner, 0],
                    [
                        'let',
                        [[warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]]],
                        [
                            'if',
                            ['!=', warr, 0],
                            [
                                'let',
                                [[target, i64, ['+', warr, ['*', ['-', owner, 1], 192]]]],
                                [fence],
                                [
                                    'if',
                                    ['==', ['load-acq', i64, ['i64->ptr', target], 176], 1],
                                    [
                                        'let',
                                        [[mode, i64, [call, "rt_acr_claim_worker_wake_ex", target]]],
                                        ['if', ['!=', mode, 0], ['call-void', "rt_acr_signal_worker", target, mode]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                'let',
                [[one, ptr, [alloca, 8]], [fd, i64, [load, i64, ['i64->ptr', sb], 16]]],
                [store, i64, one, 0, 1],
                [
                    'let',
                    [[rc, i64, [sys, write, fd, ['ptr->i64', one], 8]]],
                    [while, ['==', rc, -4], ['set!', rc, [sys, write, fd, ['ptr->i64', one], 8]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_evfd_drain",
            [[sb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [buf, i64, ['ptr->i64', [alloca, 8]]],
                    [fd, i64, [load, i64, ['i64->ptr', sb], 16]],
                    [rc, i64, [sys, read, fd, buf, 8]]
                ],
                [while, ['==', rc, -4], ['set!', rc, [sys, read, fd, buf, 8]]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_unwatch_locked",
            [[r, i64], [sp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[p, i64, [load, i64, ['i64->ptr', sp], 32]], [n, i64, [load, i64, ['i64->ptr', sp], 40]]],
                ['if', ['!=', p, 0], [store, i64, ['i64->ptr', p], 40, n], [store, i64, ['i64->ptr', r], 184, n]],
                ['if', ['!=', n, 0], [store, i64, ['i64->ptr', n], 32, p]],
                [store, i64, ['i64->ptr', sp], 24, 0],
                [store, i64, ['i64->ptr', sp], 48, 0],
                [store, i64, ['i64->ptr', sp], 56, 0]
            ]
        ],
        [
            routine,
            "rt_acr_uring_cancel_token_locked",
            [[r, i64], [id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_acr_uring_enqueue_locked", r, ['xor', id, -1], 0]
        ],
        [
            routine,
            "rt_acr_uring_forget_locked",
            [[sb, i64], [fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [owner, i64, [load, i64, ['i64->ptr', sb], 64]],
                    [r, i64, ['if', ['==', owner, 0], 0, [load, i64, ['i64->ptr', sb], 48]]],
                    [sp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]]
                ],
                ['if', ['or', ['==', r, 0], ['==', sp, 0], ['u>=', fd, 65536]], [ret, 0]],
                [
                    'let',
                    [
                        [id, i64, [load, i64, ['i64->ptr', sp], 24]],
                        [armed, i64, [load, i64, ['i64->ptr', sp], 48]],
                        [q, i64, [call, "rt_acr_upb_forget_locked", sb, r, fd]]
                    ],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', r], 4272], 0],
                        ['set!', q, ['or', q, [call, "rt_acr_udp_forget", sb, r, fd]]]
                    ],
                    ['if', ['!=', ['and', q, 2], 0], [ret, 1]],
                    [
                        'if',
                        ['==', id, 0],
                        [
                            progn,
                            ['if', ['and', ['==', q, 1], ['==', [call, "rt_acr_uring_submit_locked", sb, r], 0]], [ret, 1]],
                            [ret, ['load-acq', i64, ['i64->ptr', r], 216]]
                        ]
                    ],
                    ['call-void', "rt_acr_uring_unwatch_locked", r, sp],
                    [store, i64, ['i64->ptr', r], 208, ['+', [load, i64, ['i64->ptr', r], 208], 1]],
                    [
                        'if',
                        ['!=', armed, 0],
                        [
                            progn,
                            ['if', ['==', [call, "rt_acr_uring_cancel_token_locked", r, id], 0], [ret, 1]],
                            [
                                'if',
                                ['!=', [call, "rt_acr_uring_local_p", sb], 0],
                                ['if', ['==', [call, "rt_acr_uring_submit_locked", sb, r], 0], [ret, 1]],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', r], 248, ['+', [load, i64, ['i64->ptr', r], 248], 1]],
                                    ['call-void', "rt_acr_uring_kick", sb]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['==', q, 1], ['==', armed, 0], ['==', [call, "rt_acr_uring_submit_locked", sb, r], 0]],
                        [ret, 1]
                    ],
                    [ret, ['load-acq', i64, ['i64->ptr', r], 216]]
                ]
            ]
        ]
    ].

%% Emit multishot watch arming, refresh, writer release and ring migration.
% local
xa_acr_reactor_uring_watch_routines() ->
    [
        [
            routine,
            "rt_acr_uring_watch_locked",
            [[r, i64], [sp, i64], [fd, i64], [out, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['u>=', fd, 65536], [ret, 0]],
            [
                'let',
                [[old_id, i64, [load, i64, ['i64->ptr', sp], 24]]],
                [
                    'if',
                    ['!=', old_id, 0],
                    [
                        progn,
                        ['if', ['==', out, [load, i64, ['i64->ptr', sp], 56]], [ret, 1]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', [load, i64, ['i64->ptr', sp], 48], 0],
                                ['==', [call, "rt_acr_uring_cancel_token_locked", r, old_id], 0]
                            ],
                            [ret, 0]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [gen, i64, ['+', [load, i64, ['i64->ptr', r], 128], 1]],
                    [id, i64, ['or', [shl, gen, 17], ['+', fd, 1]]]
                ],
                ['if', ['>=', gen, 8796093022208], [progn, ['store-rel', i64, ['i64->ptr', r], 216, 1], [ret, 0]]],
                ['if', ['==', [call, "rt_acr_uring_enqueue_locked", r, id, out], 0], [ret, 0]],
                [
                    'let',
                    [[st, i64, [zext, i64, [load, i32, ['i64->ptr', sp], 0]]]],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', sp], 24], 0],
                        [
                            'let',
                            [[old, i64, [load, i64, ['i64->ptr', r], 184]]],
                            [store, i64, ['i64->ptr', sp], 32, 0],
                            [store, i64, ['i64->ptr', sp], 40, old],
                            ['if', ['!=', old, 0], [store, i64, ['i64->ptr', old], 32, sp]],
                            [store, i64, ['i64->ptr', r], 184, sp]
                        ]
                    ],
                    [
                        'if',
                        ['==', ['and', st, 64], 0],
                        [
                            progn,
                            [
                                'store-rel',
                                i32,
                                ['i64->ptr', sp],
                                4,
                                [trunc, i32, ['and', ['+', [zext, i64, [load, i32, ['i64->ptr', sp], 4]], 1], 2147483647]]
                            ],
                            [store, i32, ['i64->ptr', sp], 0, [trunc, i32, ['or', st, 64]]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', sp], 24, id],
                    [store, i64, ['i64->ptr', sp], 48, 0],
                    [store, i64, ['i64->ptr', sp], 56, out]
                ],
                [store, i64, ['i64->ptr', r], 128, gen],
                [store, i64, ['i64->ptr', r], 192, ['+', [load, i64, ['i64->ptr', r], 192], 1]],
                [
                    'let',
                    [[inject, i64, [load, i64, ['i64->ptr', r], 160]]],
                    [
                        'if',
                        ['>', inject, 0],
                        [store, i64, ['i64->ptr', r], 160, ['if', ['==', inject, 1], -1, ['-', inject, 1]]]
                    ]
                ],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_uring_refresh_locked",
            [[r, i64], [sp, i64], [fd, i64], [more, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, [load, i64, ['i64->ptr', sp], 8]], [active, i64, 0], [out, i64, 0]],
                [
                    while,
                    ['!=', w, 0],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', w], 112], 2],
                        [
                            progn,
                            ['set!', active, 1],
                            ['set!', out, ['and', [load, i64, ['i64->ptr', w], 24], 4]],
                            ['if', ['!=', out, 0], [break]]
                        ]
                    ],
                    ['set!', w, [load, i64, ['i64->ptr', w], 120]]
                ],
                ['if', ['==', more, 0], ['call-void', "rt_acr_uring_unwatch_locked", r, sp]],
                [
                    'if',
                    ['or', ['!=', more, 0], ['!=', active, 0]],
                    [call, "rt_acr_uring_watch_locked", r, sp, fd, out]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_writer_left_locked",
            [[sb, i64], [w, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    ['==', [load, i64, ['i64->ptr', w], 112], 2],
                    ['!=', ['and', [load, i64, ['i64->ptr', w], 24], 4], 0]
                ],
                [
                    'let*',
                    [
                        [r, i64, [load, i64, ['i64->ptr', sb], 48]],
                        [fd, i64, [load, i64, ['i64->ptr', w], 16]],
                        [sp, i64, [call, "rt_acr_reactor_fdst_ptr", fd]]
                    ],
                    [
                        'if',
                        ['and', ['!=', r, 0], ['!=', [load, i64, ['i64->ptr', sp], 56], 0]],
                        [
                            progn,
                            ['call-void', "rt_acr_uring_refresh_locked", r, sp, fd, 2],
                            ['if', ['==', [call, "rt_acr_uring_local_p", sb], 0], ['call-void', "rt_acr_uring_kick", sb]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_migrate_locked",
            [[sb, i64], [r, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                [
                    'and',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', r], 4104], 0],
                        ['!=', [load, i64, ['i64->ptr', r], 4240], 0],
                        ['!=', [load, i64, ['i64->ptr', r], 4256], 0]
                    ],
                    ['==', [call, "rt_acr_uring_local_p", sb], 0]
                ],
                [progn, ['call-void', "rt_acr_uring_kick", sb], [ret, wake0]]
            ],
            [
                'let',
                [[wake, i64, wake0], [whd, i64, ['+', sb, 24]], [sp, i64, [load, i64, ['i64->ptr', r], 184]]],
                [
                    while,
                    ['!=', sp, 0],
                    [store, i64, ['i64->ptr', sp], 24, 0],
                    [
                        store,
                        i32,
                        ['i64->ptr', sp],
                        0,
                        [trunc, i32, ['and', [zext, i64, [load, i32, ['i64->ptr', sp], 0]], -224]]
                    ],
                    ['set!', sp, [load, i64, ['i64->ptr', sp], 40]]
                ],
                ['set!', wake, [call, "rt_acr_upb_retire_locked", sb, r, wake]],
                ['call-void', "rt_acr_uring_dispose", r],
                ['store-rel', i64, ['i64->ptr', sb], 48, 0],
                [
                    'let',
                    [[w, i64, [load, i64, ['i64->ptr', whd], 0]]],
                    [
                        while,
                        ['!=', w, 0],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', w], 0]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', w], 112], 2],
                                [
                                    progn,
                                    ['call-void', "rt_acr_reactor_unlink_locked", whd, w],
                                    [store, i64, ['i64->ptr', w], 112, 0],
                                    [
                                        'let',
                                        [[rc, i64, [call, "rt_acr_reactor_epoll_link_locked", sb, w, 1]]],
                                        [
                                            'if',
                                            ['!=', rc, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', w], 48, rc],
                                                [store, i64, ['i64->ptr', w], 0, wake],
                                                ['set!', wake, w]
                                            ],
                                            ['if', ['!=', [load, i64, ['i64->ptr', w], 32], 0], [call, "rt_acr_reactor_heap_push", sb, w]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', w, n]
                        ]
                    ]
                ],
                [
                    'store-rel',
                    i64,
                    ['i64->ptr', sb],
                    40,
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', sb], 104], 0],
                        0,
                        [load, i64, ['i64->ptr', [load, i64, ['i64->ptr', sb], 96]], 0]
                    ]
                ],
                [ret, wake]
            ]
        ]
    ].

%% Emit CQE harvesting, ring retirement, the bridge poll and completion readiness probes.
% local
xa_acr_reactor_uring_harvest_routines() ->
    [
        [
            routine,
            "rt_acr_uring_harvest_locked",
            [[sb, i64], [r, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [ch, i64, [load, i64, ['i64->ptr', r], 96]],
                    [h, i64, [zext, i64, [load, i32, ['i64->ptr', ch], 0]]],
                    ['end', i64, [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]], 0]]],
                    [cq, i64, [load, i64, ['i64->ptr', r], 112]],
                    [cm, i64, [load, i64, ['i64->ptr', r], 120]],
                    [whd, i64, ['+', sb, 24]],
                    [owner, i64, [load, i64, ['i64->ptr', sb], 64]],
                    [tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0]],
                    [more_count, i64, 0],
                    [wake, i64, wake0]
                ],
                [
                    while,
                    ['!=', h, 'end'],
                    [
                        'let*',
                        [
                            [p, ptr, ['i64->ptr', ['+', cq, [shl, ['and', h, cm], 4]]]],
                            [id, i64, [load, i64, p, 0]],
                            [rev, i64, [sext, i64, [load, i32, p, 8]]],
                            [more, i64, ['and', [zext, i64, [load, i32, p, 12]], 2]]
                        ],
                        ['set!', h, ['and', ['+', h, 1], 4294967295]],
                        [
                            'if',
                            ['==', id, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', r], 176, 2],
                                ['if', ['<', rev, 0], ['store-rel', i64, ['i64->ptr', r], 216, 1]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['<', id, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', r], 256, ['-', [load, i64, ['i64->ptr', r], 256], 1]],
                                [
                                    'if',
                                    ['==', rev, -114],
                                    [call, "rt_acr_uring_cancel_token_locked", r, ['xor', id, -1]],
                                    ['if', ['and', ['<', rev, 0], ['!=', rev, -2]], ['store-rel', i64, ['i64->ptr', r], 216, 1]]
                                ],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['!=', ['and', id, 4611686018427387904], 0],
                            [
                                progn,
                                [
                                    'set!',
                                    wake,
                                    [call, "rt_acr_upb_cqe_locked", sb, r, id, rev, [zext, i64, [load, i32, p, 12]], wake]
                                ],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['==', more, 0],
                            [store, i64, ['i64->ptr', r], 264, ['-', [load, i64, ['i64->ptr', r], 264], 1]]
                        ],
                        [
                            'let*',
                            [
                                [fd, i64, ['-', ['and', id, 131071], 1]],
                                [sp, i64, ['if', ['u<', fd, 65536], ['+', tbl, [shl, fd, 6]], 0]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', sp, 0],
                                    ['!=', ['and', ['load-acq', i64, ['i64->ptr', sp], 16], 65535], owner],
                                    ['!=', [load, i64, ['i64->ptr', sp], 24], id]
                                ],
                                [continue]
                            ],
                            ['if', ['<', rev, 0], [progn, ['store-rel', i64, ['i64->ptr', r], 216, 1], [break]]],
                            ['if', ['!=', more, 0], ['set!', more_count, ['+', more_count, 1]]],
                            [
                                'let',
                                [[w, i64, [load, i64, ['i64->ptr', sp], 8]], [taken, i64, 0]],
                                [
                                    while,
                                    ['!=', w, 0],
                                    [
                                        'let',
                                        [[n, i64, [load, i64, ['i64->ptr', w], 120]], [em, i64, [load, i64, ['i64->ptr', w], 24]]],
                                        [
                                            'if',
                                            ['==', [load, i64, ['i64->ptr', w], 112], 2],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['!=', ['and', em, rev], 0],
                                                    ['!=', ['and', rev, 24], 0],
                                                    ['and', ['!=', ['and', em, 1], 0], ['!=', ['and', rev, 8192], 0]]
                                                ],
                                                [
                                                    progn,
                                                    ['set!', taken, ['or', taken, em]],
                                                    ['call-void', "rt_acr_reactor_unlink_locked", whd, w],
                                                    [store, i64, ['i64->ptr', w], 48, rev],
                                                    [store, i64, ['i64->ptr', w], 0, wake],
                                                    ['set!', wake, w]
                                                ]
                                            ]
                                        ],
                                        ['set!', w, n]
                                    ]
                                ],
                                ['call-void', "rt_acr_reactor_cache_edge_locked", sp, ['and', rev, -5], taken],
                                [
                                    'if',
                                    ['or', ['==', more, 0], ['!=', [load, i64, ['i64->ptr', sp], 56], 0]],
                                    ['call-void', "rt_acr_uring_refresh_locked", r, sp, fd, more]
                                ]
                            ]
                        ]
                    ]
                ],
                ['set!', wake, [call, "rt_acr_upb_flush_dirty_locked", sb, r, wake]],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', r], 4328], 0],
                    ['set!', wake, [call, "rt_acr_udp_flush", sb, r, wake]]
                ],
                [
                    'if',
                    ['!=', more_count, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', r], 200, ['+', [load, i64, ['i64->ptr', r], 200], more_count]],
                        [store, i64, ['i64->ptr', r], 272, 1]
                    ]
                ],
                ['store-rel', i32, ['i64->ptr', ch], 0, [trunc, i32, h]],
                [ret, wake]
            ]
        ],
        [
            routine,
            "rt_acr_uring_retire",
            [[sb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[held, i64, 0], [wake, i64, 0]],
                ['call-void', "rt_acr_uring_kick", sb],
                [
                    while,
                    ['==', held, 0],
                    ['if', ['==', ['load-acq', i64, ['i64->ptr', sb], 48], 0], [ret]],
                    [
                        'let-mv',
                        [['_old', i64], [ok, b1]],
                        [cas, i64, ['i64->ptr', sb], 88, 0, 1],
                        ['if', ok, ['set!', held, 1], ['spin-hint']]
                    ]
                ],
                ['call-void', "rt_spin_lock", sb],
                [
                    'let',
                    [[r, i64, [load, i64, ['i64->ptr', sb], 48]]],
                    [
                        'if',
                        ['and', ['!=', r, 0], ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0]],
                        ['set!', wake, [call, "rt_acr_uring_migrate_locked", sb, r, 0]]
                    ]
                ],
                ['call-void', "rt_spin_unlock", sb],
                ['store-rel', i64, ['i64->ptr', sb], 88, 0],
                ['call-void', "rt_acr_upb_accept_release", sb],
                ['call-void', "rt_acr_reactor_wake_list", wake]
            ]
        ],
        [
            routine,
            "rt_acr_uring_bridge_locked",
            [[sb, i64], [r, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bridge, i64, [load, i64, ['i64->ptr', r], 176]]],
                ['if', ['==', bridge, 1], [ret, wake0]],
                [
                    'let*',
                    [
                        [epfd, i64, [load, i64, ['i64->ptr', sb], 8]],
                        [buf, i64, ['ptr->i64', [alloca, 1024]]],
                        [wake, i64, wake0],
                        [n, i64, ['if', ['==', bridge, 0], 0, [call, "rt_acr_sys_epoll_pwait", epfd, buf, 64, 0, 0, 8]]]
                    ],
                    [
                        'if',
                        ['>', n, 0],
                        [
                            'let-mv',
                            [[ready, i64], [info, i64]],
                            [call, "rt_acr_reactor_dispatch_locked", sb, buf, n, wake],
                            ['set!', wake, ready],
                            ['if', ['!=', ['and', info, 1], 0], ['call-void', "rt_acr_reactor_evfd_drain", sb]]
                        ]
                    ],
                    [
                        'if',
                        ['!=', [call, "rt_acr_uring_put_locked", r, 6, epfd, [shl, 1, 32], 0], 0],
                        [store, i64, ['i64->ptr', r], 176, 1]
                    ],
                    [ret, wake]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_cq_ready",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    'if',
                    [
                        '!=',
                        [load, i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 96]], 0],
                        ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]], 0]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_needs_enter",
            [[r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                ['and', [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 168]], 0]], 6]
            ]
        ]
    ].

%% Emit the GETEVENTS wait, the bounded spin and peer ring polling.
% local
xa_acr_reactor_uring_wait_routines() ->
    [
        [
            routine,
            "rt_acr_uring_wait",
            [[r, i64], [ns, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_acr_uring_submit_wait", r, 0, ns]
        ],
        [
            routine,
            "rt_acr_uring_submit_wait",
            [[r, i64], [n, i64], [ns, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[rc, i64, 0]],
                [
                    'if',
                    ['>', ns, 0],
                    [
                        'let',
                        [[ts, ptr, [alloca, 16]], [arg, ptr, [alloca, 24]]],
                        [store, i64, ts, 0, [sdiv, ns, 1000000000]],
                        [store, i64, ts, 8, [urem, ns, 1000000000]],
                        [store, i64, arg, 0, 0],
                        [store, i64, arg, 8, 0],
                        [store, i64, arg, 16, ['ptr->i64', ts]],
                        ['set!', rc, [call, "rt_acr_uring_enter", r, n, 1, 9, ['ptr->i64', arg], 24]]
                    ],
                    ['set!', rc, [call, "rt_acr_uring_enter", r, n, ['if', ['==', ns, 0], 0, 1], 1, 0, 0]]
                ],
                [
                    'if',
                    ['and', ['<', rc, 0], ['!=', rc, -4], ['!=', rc, -62], ['!=', rc, -11], ['!=', rc, -16]],
                    ['store-rel', i64, ['i64->ptr', r], 216, 1]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_handoff_locked",
            [[sb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', [load, i64, ['i64->ptr', sb], 64], 0], [ret, 0]],
            [
                'let',
                [[r, i64, [load, i64, ['i64->ptr', sb], 48]]],
                [ret, ['if', ['==', r, 0], 0, [load, i64, ['i64->ptr', r], 4112]]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_batch_wait_locked",
            [[sb, i64], [r, i64], [n, i64], [ns, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', r], 4160, ['+', [load, i64, ['i64->ptr', r], 4160], 1]],
            [store, i64, ['i64->ptr', r], 4168, ['+', [load, i64, ['i64->ptr', r], 4168], n]],
            [store, i64, ['i64->ptr', r], 4112, 1],
            ['call-void', "rt_spin_unlock", sb],
            [
                'call-void',
                "rt_acr_uring_submit_wait",
                r,
                n,
                ['if', ['or', ['<', ns, 0], ['>', ns, 1000000]], 1000000, ns]
            ],
            [
                'let',
                [[left, i64, [call, "rt_acr_uring_pending", r]]],
                [
                    'if',
                    ['and', ['!=', left, 0], ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0]],
                    ['call-void', "rt_acr_uring_submit_wait", r, left, 0]
                ]
            ],
            ['call-void', "rt_spin_lock", sb],
            [
                'if',
                ['!=', [call, "rt_acr_uring_pending", r], 0],
                [
                    progn,
                    ['store-rel', i64, ['i64->ptr', r], 216, 1],
                    ['call-void', "rt_acr_p3_discard_sq", r],
                    [
                        'store-rel',
                        i32,
                        ['i64->ptr', [load, i64, ['i64->ptr', r], 64]],
                        0,
                        ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 56]], 0]
                    ]
                ]
            ],
            [store, i64, ['i64->ptr', r], 4112, 0]
        ],
        [
            routine,
            "rt_acr_uring_spin",
            [[r, i64], [ns, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['or', ['==', [load, i64, ['i64->ptr', r], 272], 0], ['and', ['>=', ns, 0], ['<', ns, 50000]]],
                [ret]
            ],
            [store, i64, ['i64->ptr', r], 272, 0],
            [
                'let',
                [
                    [ch, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 96]]],
                    [ct, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]]],
                    [sqf, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 168]]],
                    [i, i64, 0]
                ],
                [
                    while,
                    [
                        'and',
                        ['<', i, 8],
                        ['==', [load, i32, ch, 0], ['load-acq', i32, ct, 0]],
                        ['==', ['and', [zext, i64, ['load-acq', i32, sqf, 0]], 6], 0]
                    ],
                    ['spin-hint'],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_peer_locked",
            [[sb, i64], [r, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wake, i64, 0], [raw, i64, ['if', ['==', [load, i64, ['i64->ptr', r], 176], 1], 0, 1]]],
                [
                    'let*',
                    [
                        [whd, i64, ['+', sb, 24]],
                        [cursor, i64, [load, i64, ['i64->ptr', r], 280]],
                        [w, i64, ['if', ['==', cursor, 0], [load, i64, ['i64->ptr', whd], 0], cursor]],
                        [pfds, i64, ['ptr->i64', [alloca, 512]]],
                        [waiters, i64, ['ptr->i64', [alloca, 512]]],
                        [ts, i64, ['ptr->i64', [alloca, 16]]],
                        [n, i64, 0],
                        [visited, i64, 0]
                    ],
                    [
                        while,
                        ['and', ['!=', w, 0], ['<', visited, 64]],
                        [
                            'let',
                            [[kind, i64, [load, i64, ['i64->ptr', w], 112]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', kind, 2],
                                    ['==', kind, 6],
                                    [
                                        'and',
                                        ['==', kind, 8],
                                        ['!=', [call, "rt_acr_udp_peer_p", r, [load, i64, ['i64->ptr', w], 16]], 0]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [off, i64, [shl, n, 3]],
                                        [em, i64, ['if', ['==', kind, 2], ['and', [load, i64, ['i64->ptr', w], 24], 65535], 1]]
                                    ],
                                    [store, i64, ['i64->ptr', waiters], off, w],
                                    [
                                        store,
                                        i64,
                                        ['i64->ptr', pfds],
                                        off,
                                        [
                                            'or',
                                            [load, i64, ['i64->ptr', w], 16],
                                            [shl, ['or', em, ['if', ['and', ['==', kind, 2], ['!=', ['and', em, 1], 0]], 8192, 0]], 32]
                                        ]
                                    ],
                                    ['set!', n, ['+', n, 1]]
                                ],
                                ['set!', raw, 1]
                            ]
                        ],
                        ['set!', w, [load, i64, ['i64->ptr', w], 0]],
                        ['set!', visited, ['+', visited, 1]]
                    ],
                    [store, i64, ['i64->ptr', r], 280, w],
                    [store, i64, ['i64->ptr', ts], 0, 0],
                    [store, i64, ['i64->ptr', ts], 8, 0],
                    [
                        'if',
                        ['and', ['!=', n, 0], ['>', [sys, ppoll, pfds, n, ts, 0, 8], 0]],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['<', i, n],
                                [
                                    'let',
                                    [[rev, i64, [zext, i64, [load, i16, ['i64->ptr', pfds], ['+', [shl, i, 3], 6]]]]],
                                    [
                                        'if',
                                        ['!=', rev, 0],
                                        [
                                            'let',
                                            [[ready, i64, [load, i64, ['i64->ptr', waiters], [shl, i, 3]]]],
                                            ['call-void', "rt_acr_reactor_unlink_locked", whd, ready],
                                            ['call-void', "rt_acr_uring_writer_left_locked", sb, ready],
                                            [
                                                'if',
                                                ['==', [load, i64, ['i64->ptr', ready], 112], 8],
                                                [
                                                    'call-void',
                                                    "rt_acr_udp_peer_fallback",
                                                    sb,
                                                    r,
                                                    [load, i64, ['i64->ptr', ready], 16],
                                                    ['-', [load, i64, ['i64->ptr', ready], 64], 1]
                                                ]
                                            ],
                                            [
                                                store,
                                                i64,
                                                ['i64->ptr', ready],
                                                48,
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['==', [load, i64, ['i64->ptr', ready], 112], 6],
                                                        ['==', [load, i64, ['i64->ptr', ready], 112], 8]
                                                    ],
                                                    ['if', ['!=', ['and', rev, 1], 0], -1000, -9],
                                                    ['if', ['!=', ['and', rev, 32], 0], -9, rev]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', ready], 0, wake],
                                            ['set!', wake, ready]
                                        ]
                                    ]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', raw, 0],
                    [
                        'let*',
                        [
                            [buf, i64, ['ptr->i64', [alloca, 1024]]],
                            [n, i64, [call, "rt_acr_sys_epoll_pwait", [load, i64, ['i64->ptr', sb], 8], buf, 64, 0, 0, 8]]
                        ],
                        [
                            'if',
                            ['>', n, 0],
                            [
                                'let-mv',
                                [[ready, i64], ['_info', i64]],
                                [call, "rt_acr_reactor_dispatch_locked", sb, buf, n, wake],
                                ['set!', wake, ready]
                            ]
                        ]
                    ]
                ],
                [ret, wake]
            ]
        ]
    ].

%% Emit hit-adaptive zero-syscall micro-recheck for active green actors parking on an inline io_uring shard.
% local
xa_acr_reactor_uring_repoll_routines() ->
    [
        [
            routine,
            "rt_acr_uring_repoll",
            [[w, i64], [r, i64], [self_act, i64]],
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
                        ['set!', bud, 2]
                    ]
                ],
                [
                    'let',
                    [
                        [ch, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 96]]],
                        [ct, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 104]]],
                        [sqf, ptr, ['i64->ptr', [load, i64, ['i64->ptr', r], 168]]],
                        [round, i64, 0]
                    ],
                    [
                        while,
                        ['<', round, bud],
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
                                        [
                                            '>',
                                            [load, i64, ['i64->ptr', ['+', stc, 128064]], 0],
                                            [load, i64, ['i64->ptr', ['+', stc, 128072]], 0]
                                        ],
                                        ['!=', ['load-acq', i64, ['i64->ptr', self_act], 216], 0],
                                        ['==', ['load-acq', i64, ['i64->ptr', self_act], 192], 2]
                                    ],
                                    [ret, 0]
                                ],
                                [
                                    'let',
                                    [
                                        [cqr, i64, ['if', ['!=', [load, i32, ch, 0], ['load-acq', i32, ct, 0]], 1, 0]],
                                        [ne, i64, ['and', [zext, i64, ['load-acq', i32, sqf, 0]], 6]]
                                    ],
                                    [
                                        'if',
                                        ['or', ['!=', cqr, 0], ['!=', ne, 0]],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, ['if', ['<', bud, 3], ['+', bud, 1], 3]],
                                            ['if', ['==', cqr, 0], ['call-void', "rt_acr_uring_wait", r, 0]],
                                            [ret, 1]
                                        ]
                                    ]
                                ],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['spin-hint'],
                                ['set!', s, ['+', s, 1]]
                            ]
                        ],
                        ['set!', round, ['+', round, 1]]
                    ]
                ],
                [store, i64, ['i64->ptr', ['+', stc, 128088]], 0, 0],
                [ret, 0]
            ]
        ]
    ].

%% Emit the worker inline poll, cancel slots, SQE fill and waiter token lookup.
% local
xa_acr_reactor_uring_inline_routines() ->
    [
        [
            routine,
            "rt_acr_uring_inline_poll",
            [[sb, i64], [r, i64], [ns, i64], [own, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wake, i64, 0], [may_wait, i64, ns], [pass, i64, 0]],
                [
                    'if',
                    [
                        'and',
                        ['!=', own, 0],
                        ['==', [load, i64, ['i64->ptr', r], 176], 1],
                        ['==', ['load-acq', i64, ['i64->ptr', r], 392], 0],
                        ['==', ['load-acq', i64, ['i64->ptr', r], 312], 0],
                        ['or', ['==', ns, 0], ['==', ['load-acq', i64, ['i64->ptr', r], 4200], 0]],
                        ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0],
                        ['==', ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 136]], 0], [trunc, i32, 0]],
                        ['==', [call, "rt_acr_uring_cq_ready", r], 0]
                    ],
                    [
                        progn,
                        ['if', ['!=', ns, 0], ['call-void', "rt_acr_uring_spin", r, ns]],
                        [
                            'if',
                            [
                                'and',
                                ['==', [call, "rt_acr_uring_cq_ready", r], 0],
                                ['!=', [call, "rt_acr_uring_needs_enter", r], 0]
                            ],
                            ['call-void', "rt_acr_uring_wait", r, 0]
                        ],
                        [
                            'if',
                            ['==', [call, "rt_acr_uring_cq_ready", r], 0],
                            ['if', ['!=', ns, 0], ['call-void', "rt_acr_uring_wait", r, ns], [ret, 0]]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['==', [call, "rt_acr_uring_cq_ready", r], 0],
                                ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0],
                                ['==', ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 136]], 0], [trunc, i32, 0]]
                            ],
                            [ret, 0]
                        ],
                        ['set!', may_wait, 0]
                    ]
                ],
                [
                    while,
                    ['<', pass, 2],
                    ['call-void', "rt_spin_lock", sb],
                    [
                        'if',
                        ['!=', [call, "rt_acr_uring_cq_ready", r], 0],
                        ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]]
                    ],
                    [
                        'if',
                        ['and', ['!=', own, 0], ['!=', may_wait, 0], ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0]],
                        ['call-void', "rt_acr_upb_accept_idle_locked", sb, r]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', own, 0],
                            ['!=', pass, 0],
                            ['!=', [load, i64, ['i64->ptr', r], 4184], 0],
                            ['!=', [load, i64, ['i64->ptr', r], 392], 0]
                        ],
                        [call, "rt_acr_uring_submit_locked", sb, r]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', own, 0],
                            ['==', pass, 0],
                            ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0],
                            ['>=', [load, i64, ['i64->ptr', r], 160], 0],
                            ['!=', [call, "rt_acr_uring_enable_locked", r], 0]
                        ],
                        [
                            'let*',
                            [[bridge, i64, [load, i64, ['i64->ptr', r], 176]], [queued, i64, [load, i64, ['i64->ptr', r], 392]]],
                            ['if', ['==', bridge, 2], ['set!', may_wait, 0]],
                            ['if', ['!=', bridge, 1], ['set!', wake, [call, "rt_acr_uring_bridge_locked", sb, r, wake]]],
                            [
                                'if',
                                ['or', ['!=', queued, 0], ['!=', bridge, 1], ['!=', [load, i64, ['i64->ptr', r], 312], 0]],
                                [call, "rt_acr_uring_poll_submit_locked", sb, r]
                            ],
                            [
                                'let',
                                [[n, i64, [call, "rt_acr_uring_pending", r]]],
                                [
                                    'if',
                                    ['and', ['!=', n, 0], ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0]],
                                    [
                                        progn,
                                        ['call-void', "rt_acr_uring_batch_wait_locked", sb, r, n, ['if', ['==', wake, 0], may_wait, 0]],
                                        ['set!', may_wait, 0],
                                        ['set!', pass, 1]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', [call, "rt_acr_uring_cq_ready", r], 0],
                                    ['==', ['load-acq', i64, ['i64->ptr', r], 216], 0]
                                ],
                                [
                                    progn,
                                    ['set!', wake, [call, "rt_acr_uring_harvest_locked", sb, r, wake]],
                                    ['if', ['==', [load, i64, ['i64->ptr', r], 176], 2], ['set!', may_wait, 0]],
                                    [
                                        'if',
                                        ['!=', ['load-acq', i64, ['i64->ptr', r], 392], 0],
                                        [call, "rt_acr_uring_submit_locked", sb, r]
                                    ],
                                    ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 392], 0], ['set!', may_wait, 0]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0],
                            ['<', [load, i64, ['i64->ptr', r], 160], 0],
                            ['!=', ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 136]], 0], [trunc, i32, 0]]
                        ],
                        [
                            progn,
                            ['set!', wake, [call, "rt_acr_uring_migrate_locked", sb, r, wake]],
                            ['call-void', "rt_spin_unlock", sb],
                            [ret, wake]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['==', own, 0], ['==', wake, 0], ['>', [load, i64, ['i64->ptr', sb], 32], 0]],
                        ['set!', wake, [call, "rt_acr_uring_peer_locked", sb, r]]
                    ],
                    ['call-void', "rt_spin_unlock", sb],
                    [
                        'if',
                        [
                            'or',
                            ['==', own, 0],
                            ['!=', pass, 0],
                            ['and', ['!=', wake, 0], ['==', [call, "rt_acr_uring_needs_enter", r], 0]]
                        ],
                        [ret, wake]
                    ],
                    ['if', ['!=', wake, 0], ['set!', may_wait, 0]],
                    [
                        'if',
                        [
                            'and',
                            ['==', [call, "rt_acr_uring_cq_ready", r], 0],
                            ['!=', [call, "rt_acr_uring_needs_enter", r], 0]
                        ],
                        ['call-void', "rt_acr_uring_wait", r, 0]
                    ],
                    [
                        'if',
                        ['==', [call, "rt_acr_uring_cq_ready", r], 0],
                        ['if', ['!=', may_wait, 0], ['call-void', "rt_acr_uring_wait", r, may_wait], [ret, wake]]
                    ],
                    ['set!', pass, 1]
                ],
                [ret, wake]
            ]
        ]
    ].

%% Emit cancel slot lookup, SQE encoding and waiter token allocation.
% local
xa_acr_reactor_uring_token_routines() ->
    [
        [
            routine,
            "rt_acr_uring_cancel_slot",
            [[r, i64], [id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[slot, i64, ['+', r, 144]]],
                [
                    while,
                    ['!=', [load, i64, ['i64->ptr', slot], 0], 0],
                    [
                        'let',
                        [[w, i64, [load, i64, ['i64->ptr', slot], 0]]],
                        ['if', ['==', [load, i64, ['i64->ptr', w], 104], id], [ret, slot]],
                        ['set!', slot, w]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_uring_cancel_done",
            [[slot, i64], [clear, i64], [wake, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [w, i64, [load, i64, ['i64->ptr', slot], 0]],
                    [state, i64, ['and', [load, i64, ['i64->ptr', w], 72], ['xor', clear, -1]]]
                ],
                [store, i64, ['i64->ptr', w], 72, state],
                ['if', ['!=', state, 0], [ret, wake]],
                [store, i64, ['i64->ptr', slot], 0, [load, i64, ['i64->ptr', w], 0]],
                [store, i64, ['i64->ptr', w], 0, wake],
                [ret, w]
            ]
        ],
        [
            routine,
            "rt_acr_uring_sqe",
            [[r, i64], [tail, i64], [op, i64], [fd, i64], [arg, i64], [id, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [slot, i64, ['and', tail, [load, i64, ['i64->ptr', r], 80]]],
                    [p, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', r], 24], [shl, slot, 6]]]],
                    [arr, ptr, ['i64->ptr', ['+', [load, i64, ['i64->ptr', r], 72], [shl, slot, 2]]]]
                ],
                [store, i64, p, 0, ['or', ['if', ['==', op, 13], ['or', op, [shl, arg, 16]], op], [shl, fd, 32]]],
                [store, i64, p, 8, 0],
                [store, i64, p, 16, ['if', ['or', ['==', op, 7], ['==', op, 14]], arg, 0]],
                [store, i64, p, 24, ['if', ['==', op, 13], [shl, 526336, 32], ['if', ['==', op, 6], arg, 0]]],
                [store, i64, p, 32, id],
                [store, i64, p, 40, 0],
                [store, i64, p, 48, 0],
                [store, i64, p, 56, 0],
                [store, i32, arr, 0, [trunc, i32, slot]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_find_locked",
            [[whd, i64], [id, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[fd, i64, ['-', ['and', id, 4294967295], 1]]],
                ['if', ['!=', [call, "rt_acr_reactor_shard_ptr", fd], ['-', whd, 24]], [ret, 0]],
                [
                    'let-mv',
                    [[c0, i64], [noff, i64]],
                    [call, "rt_acr_reactor_fd_iter", whd, fd],
                    [
                        'let',
                        [[w, i64, c0]],
                        [
                            while,
                            ['!=', w, 0],
                            ['if', ['==', [load, i64, ['i64->ptr', w], 104], id], [ret, w]],
                            ['set!', w, [load, i64, ['i64->ptr', ['+', w, noff]], 0]]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_uring_token_locked",
            [[sb, i64], [r, i64], [fd, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[gen, i64, [load, i64, ['i64->ptr', r], 128]]],
                [
                    while,
                    ['==', 1, 1],
                    ['set!', gen, ['+', gen, 1]],
                    ['if', ['>', gen, 2147483646], [progn, ['set!', gen, 1], [store, i64, ['i64->ptr', r], 152, 1]]],
                    [
                        'let',
                        [[token, i64, ['or', [shl, gen, 32], ['+', fd, 1]]]],
                        [
                            'if',
                            [
                                'or',
                                ['==', [load, i64, ['i64->ptr', r], 152], 0],
                                [
                                    'and',
                                    ['==', [call, "rt_acr_uring_find_locked", ['+', sb, 24], token], 0],
                                    ['==', [call, "rt_acr_uring_cancel_slot", r, ['xor', token, -1]], 0]
                                ]
                            ],
                            [progn, [store, i64, ['i64->ptr', r], 128, gen], [ret, token]]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Emit deferred relative-timeout arming and shard deadline expiry under the shard lock.
% local
xa_acr_reactor_expire_routines() ->
    [
        [
            routine,
            "rt_acr_reactor_arm_rel_locked",
            [[sb, i64], [now, i64], [wake0, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['store-rel', i64, ['i64->ptr', sb], 80, ['and', [load, i64, ['i64->ptr', sb], 80], -3]],
            [
                'let',
                [
                    [whd, i64, ['+', sb, 24]],
                    [cur, i64, [load, i64, ['i64->ptr', ['+', sb, 24]], 0]],
                    [wake, i64, wake0]
                ],
                [
                    while,
                    ['!=', cur, 0],
                    [
                        'let',
                        [[nxt, i64, [load, i64, ['i64->ptr', cur], 0]], [tns, i64, [load, i64, ['i64->ptr', cur], 144]]],
                        [
                            'if',
                            ['and', ['!=', tns, 0], ['==', [load, i64, ['i64->ptr', cur], 88], 0]],
                            [
                                'if',
                                ['<', now, 4611686018427387904],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', cur], 32, ['+', now, tns]],
                                    [store, i64, ['i64->ptr', cur], 144, 0],
                                    [
                                        'if',
                                        ['<', [call, "rt_acr_reactor_heap_push", sb, cur], 0],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_reactor_unlink_locked", whd, cur],
                                            [
                                                'if',
                                                ['==', [load, i64, ['i64->ptr', cur], 112], 2],
                                                ['call-void', "rt_acr_uring_writer_left_locked", sb, cur]
                                            ],
                                            [store, i64, ['i64->ptr', cur], 48, 0],
                                            [store, i64, ['i64->ptr', cur], 0, wake],
                                            ['set!', wake, cur]
                                        ]
                                    ]
                                ],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', cur], 144, 0],
                                    ['call-void', "rt_acr_reactor_unlink_locked", whd, cur],
                                    [
                                        'if',
                                        ['==', [load, i64, ['i64->ptr', cur], 112], 2],
                                        ['call-void', "rt_acr_uring_writer_left_locked", sb, cur]
                                    ],
                                    [store, i64, ['i64->ptr', cur], 48, 0],
                                    [store, i64, ['i64->ptr', cur], 0, wake],
                                    ['set!', wake, cur]
                                ]
                            ]
                        ],
                        ['set!', cur, nxt]
                    ]
                ],
                [ret, wake]
            ]
        ],
        [
            routine,
            "rt_acr_reactor_expire_locked",
            [[sb, i64], [now, i64], [wake0, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [hint, i64, ['if', ['==', [load, i64, ['i64->ptr', sb], 64], 0], 32, 40]],
                    [whd, i64, ['+', sb, 24]],
                    [
                        wake,
                        i64,
                        [
                            'if',
                            [
                                'and',
                                ['!=', [load, i64, ['i64->ptr', sb], 64], 0],
                                ['!=', ['and', [load, i64, ['i64->ptr', sb], 80], 2], 0]
                            ],
                            [call, "rt_acr_reactor_arm_rel_locked", sb, now, wake0],
                            wake0
                        ]
                    ],
                    [hp, i64, [load, i64, ['i64->ptr', sb], 96]],
                    [cnt, i64, 0]
                ],
                [
                    while,
                    ['>', [load, i64, ['i64->ptr', sb], 104], 0],
                    ['if', ['or', ['>=', cnt, 256], ['>', [load, i64, ['i64->ptr', hp], 0], now]], [break]],
                    [
                        'let',
                        [[w, i64, [load, i64, ['i64->ptr', hp], 8]]],
                        [
                            'if',
                            ['and', ['!=', [load, i64, ['i64->ptr', w], 144], 0], ['<', now, 4611686018427387904]],
                            [
                                'let',
                                [[adl, i64, ['+', now, [load, i64, ['i64->ptr', w], 144]]]],
                                [store, i64, ['i64->ptr', w], 32, adl],
                                [store, i64, ['i64->ptr', w], 144, 0],
                                ['call-void', "rt_acr_reactor_heap_down", hp, [load, i64, ['i64->ptr', sb], 104], 0, adl, w],
                                ['set!', cnt, ['+', cnt, 1]],
                                [continue]
                            ]
                        ],
                        ['call-void', "rt_acr_reactor_unlink_locked", whd, w],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', w], 112], 2],
                            ['call-void', "rt_acr_uring_writer_left_locked", sb, w]
                        ],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', w], 112], 8],
                            ['call-void', "rt_acr_udp_wait_cancelled", sb, [load, i64, ['i64->ptr', w], 16]]
                        ],
                        [
                            'if',
                            ['!=', ['and', [load, i64, ['i64->ptr', w], 112], 1], 0],
                            ['call-void', "rt_acr_uring_cancel_locked", sb, w, 0],
                            [
                                'let',
                                [[fd, i64, [load, i64, ['i64->ptr', w], 16]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', [load, i64, ['i64->ptr', w], 112], 0],
                                        ['==', [call, "rt_acr_reactor_fd_et_locked", fd], 0]
                                    ],
                                    ['call-void', "rt_acr_reactor_rearm_or_del_locked", whd, [load, i64, ['i64->ptr', sb], 8], fd]
                                ],
                                [store, i64, ['i64->ptr', w], 48, 0],
                                [store, i64, ['i64->ptr', w], 0, wake],
                                ['set!', wake, w]
                            ]
                        ]
                    ],
                    ['set!', cnt, ['+', cnt, 1]]
                ],
                [
                    'let',
                    [
                        [
                            next,
                            i64,
                            ['if', ['>', [load, i64, ['i64->ptr', sb], 104], 0], [load, i64, ['i64->ptr', hp], 0], 0]
                        ]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['+', sb, hint]], 0, next],
                    [ret, next, wake]
                ]
            ]
        ]
    ].

%% Emit SQ staging of parked waiters and ring failure fallback under the shard lock.
% local
xa_acr_reactor_uring_stage_routines() ->
    [
        [
            routine,
            "rt_acr_uring_stage_locked",
            [[sb, i64], [r, i64], [tail0, i64], [arm, i64], [wake0, i64]],
            '->',
            [i64, i64, i64],
            [attrs, noguard],
            [
                'let',
                [[tail, i64, tail0], [wake, i64, wake0], [left, i64, [load, i64, ['i64->ptr', r], 88]]],
                [
                    'if',
                    ['!=', arm, 0],
                    [
                        progn,
                        ['call-void', "rt_acr_uring_sqe", r, tail, 6, [load, i64, ['i64->ptr', sb], 8], [shl, 1, 32], 0],
                        ['set!', tail, ['+', tail, 1]],
                        ['set!', left, ['-', left, 1]]
                    ]
                ],
                [
                    while,
                    ['>', left, 0],
                    [
                        'let',
                        [[w, i64, [load, i64, ['i64->ptr', sb], 48]]],
                        ['if', ['==', w, 0], [break]],
                        [
                            'let*',
                            [[n, i64, [load, i64, ['i64->ptr', w], 96]], [id, i64, [load, i64, ['i64->ptr', w], 104]]],
                            [store, i64, ['i64->ptr', sb], 48, n],
                            ['if', ['==', n, 0], [store, i64, ['i64->ptr', sb], 56, 0]],
                            [
                                'if',
                                ['<', id, 0],
                                [
                                    'if',
                                    ['==', id, -1],
                                    [progn, [store, i64, ['i64->ptr', w], 0, wake], ['set!', wake, w]],
                                    [
                                        'let',
                                        [[slot, i64, [call, "rt_acr_uring_cancel_slot", r, id]]],
                                        [
                                            'if',
                                            ['==', ['and', [load, i64, ['i64->ptr', w], 72], 1], 0],
                                            ['set!', wake, [call, "rt_acr_uring_cancel_done", slot, 6, wake]],
                                            [
                                                progn,
                                                ['call-void', "rt_acr_uring_sqe", r, tail, 7, -1, ['xor', id, -1], id],
                                                ['set!', tail, ['+', tail, 1]],
                                                ['set!', left, ['-', left, 1]],
                                                ['set!', wake, [call, "rt_acr_uring_cancel_done", slot, 4, wake]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [fd, i64, [load, i64, ['i64->ptr', w], 16]],
                                        [token, i64, [call, "rt_acr_uring_token_locked", sb, r, fd]],
                                        [inject, i64, [load, i64, ['i64->ptr', r], 160]]
                                    ],
                                    [store, i64, ['i64->ptr', w], 104, token],
                                    [
                                        'call-void',
                                        "rt_acr_uring_sqe",
                                        r,
                                        tail,
                                        6,
                                        fd,
                                        [shl, ['and', [load, i64, ['i64->ptr', w], 24], 65535], 32],
                                        token
                                    ],
                                    [
                                        'if',
                                        ['>', inject, 0],
                                        [store, i64, ['i64->ptr', r], 160, ['if', ['==', inject, 1], -1, ['-', inject, 1]]]
                                    ],
                                    ['set!', tail, ['+', tail, 1]],
                                    ['set!', left, ['-', left, 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                ['store-rel', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 64]], 0, [trunc, i32, tail]],
                [ret, ['-', tail, tail0], wake, ['if', ['==', [load, i64, ['i64->ptr', sb], 48], 0], 0, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_fail",
            [[sb, i64], [r, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[whd, i64, ['+', sb, 24]], [wake, i64, 0]],
                ['call-void', "rt_spin_lock", sb],
                [
                    'let',
                    [[w, i64, [load, i64, ['i64->ptr', sb], 48]]],
                    [
                        while,
                        ['!=', w, 0],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', w], 96]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', w], 104], -1],
                                [progn, [store, i64, ['i64->ptr', w], 0, wake], ['set!', wake, w]]
                            ],
                            ['set!', w, n]
                        ]
                    ]
                ],
                [
                    'let',
                    [[w, i64, [load, i64, ['i64->ptr', r], 144]]],
                    [
                        while,
                        ['!=', w, 0],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', w], 0]]],
                            [store, i64, ['i64->ptr', w], 0, wake],
                            ['set!', wake, w],
                            ['set!', w, n]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_uring_dispose", r],
                [store, i64, ['i64->ptr', sb], 48, 0],
                [store, i64, ['i64->ptr', sb], 56, 0],
                [
                    'let',
                    [[w, i64, [load, i64, ['i64->ptr', whd], 0]]],
                    [
                        while,
                        ['!=', w, 0],
                        [
                            'let',
                            [[n, i64, [load, i64, ['i64->ptr', w], 0]]],
                            [
                                'if',
                                ['!=', [load, i64, ['i64->ptr', w], 112], 0],
                                [
                                    progn,
                                    ['call-void', "rt_acr_reactor_unlink_locked", whd, w],
                                    [store, i64, ['i64->ptr', w], 112, 0],
                                    [
                                        'let',
                                        [[rc, i64, [call, "rt_acr_reactor_epoll_link_locked", sb, w, 1]]],
                                        [
                                            'if',
                                            ['!=', rc, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', w], 48, rc],
                                                [store, i64, ['i64->ptr', w], 0, wake],
                                                ['set!', wake, w]
                                            ],
                                            ['if', ['!=', [load, i64, ['i64->ptr', w], 32], 0], [call, "rt_acr_reactor_heap_push", sb, w]]
                                        ]
                                    ]
                                ]
                            ],
                            ['set!', w, n]
                        ]
                    ]
                ],
                [
                    'store-rel',
                    i64,
                    ['i64->ptr', sb],
                    32,
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', sb], 104], 0],
                        0,
                        [load, i64, ['i64->ptr', [load, i64, ['i64->ptr', sb], 96]], 0]
                    ]
                ],
                ['store-rel', i64, ['i64->ptr', sb], 40, 0],
                ['call-void', "rt_spin_unlock", sb],
                ['call-void', "rt_acr_reactor_wake_list", wake]
            ]
        ]
    ].

%% Emit the dedicated oneshot ring reactor thread loop.
% local
xa_acr_reactor_uring_entry_routines() ->
    [[routine, "rt_acr_uring_entry", [[sb, i64]], '->', nil, [attrs, noguard], ['let*', [
        [r, i64, [load, i64, ['i64->ptr', sb], 40]],
        [fd, i64, [load, i64, ['i64->ptr', r], 0]],
        [epfd, i64, [load, i64, ['i64->ptr', sb], 8]],
        [whd, i64, ['+', sb, 24]],
        [sh, i64, [load, i64, ['i64->ptr', r], 56]],
        [st, i64, [load, i64, ['i64->ptr', r], 64]],
        [ch, i64, [load, i64, ['i64->ptr', r], 96]],
        [ct, i64, [load, i64, ['i64->ptr', r], 104]],
        [cq, i64, [load, i64, ['i64->ptr', r], 112]],
        [cm, i64, [load, i64, ['i64->ptr', r], 120]],
        [overflow, i64, [load, i64, ['i64->ptr', r], 136]],
        [evbuf, i64, ['ptr->i64', [alloca, 1024]]],
        [arg, i64, ['ptr->i64', [alloca, 24]]],
        [ts, i64, ['ptr->i64', [alloca, 16]]],
        [retry_ts, i64, ['ptr->i64', [alloca, 16]]],
        [arm, i64, 1],
        [retries, i64, 0],
        [failed, i64, 0]
    ], [store, i64, ['i64->ptr', retry_ts], 0, 0], [store, i64, ['i64->ptr', retry_ts], 8, 1000000], [store, i64, ['i64->ptr', arg], 0, 0], [store, i64, ['i64->ptr', arg], 8, 0], [store, i64, ['i64->ptr', arg], 16, ts], [while, ['==', failed, 0], [
        'let',
        [[wake, i64, 0], [submit, i64, 0], [more, i64, 0], [next, i64, 0]],
        ['call-void', "rt_spin_lock", sb],
        ['if', ['!=', ['load-acq', i32, ['i64->ptr', overflow], 0], [trunc, i32, 0]], ['set!', failed, 1]],
        [
            'let',
            [
                [h, i64, [zext, i64, [load, i32, ['i64->ptr', ch], 0]]],
                [t0, i64, [zext, i64, ['load-acq', i32, ['i64->ptr', ct], 0]]]
            ],
            ['if', ['!=', h, t0], ['set!', retries, 0]],
            [
                while,
                ['and', ['==', failed, 0], ['!=', h, t0]],
                [
                    'let*',
                    [
                        [p, ptr, ['i64->ptr', ['+', cq, [shl, ['and', h, cm], 4]]]],
                        [id, i64, [load, i64, p, 0]],
                        [res, i64, [sext, i64, [load, i32, p, 8]]]
                    ],
                    [
                        'if',
                        ['==', id, 0],
                        [
                            'if',
                            ['<', res, 0],
                            ['set!', failed, 1],
                            [
                                'let',
                                [[n, i64, [call, "rt_acr_sys_epoll_pwait", epfd, evbuf, 64, 0, 0, 8]]],
                                [
                                    'if',
                                    ['>', n, 0],
                                    [
                                        'let-mv',
                                        [[ready, i64], [info, i64]],
                                        [call, "rt_acr_reactor_dispatch_locked", sb, evbuf, n, wake],
                                        ['set!', wake, ready],
                                        ['if', ['!=', ['and', info, 1], 0], ['call-void', "rt_acr_reactor_evfd_drain", sb]]
                                    ],
                                    ['if', ['and', ['<', n, 0], ['!=', n, -4]], ['set!', failed, 1]]
                                ],
                                ['set!', arm, 1]
                            ]
                        ],
                        [
                            'if',
                            ['<', id, 0],
                            [
                                'if',
                                ['and', ['<', res, 0], ['!=', res, -2], ['!=', res, -114]],
                                ['set!', failed, 1],
                                [
                                    'let',
                                    [[slot, i64, [call, "rt_acr_uring_cancel_slot", r, id]]],
                                    ['if', ['!=', slot, 0], ['set!', wake, [call, "rt_acr_uring_cancel_done", slot, 2, wake]]]
                                ]
                            ],
                            [
                                'let',
                                [[w, i64, [call, "rt_acr_uring_find_locked", whd, id]]],
                                [
                                    'if',
                                    ['!=', w, 0],
                                    [
                                        'if',
                                        ['<', res, 0],
                                        ['set!', failed, 1],
                                        [
                                            progn,
                                            ['call-void', "rt_acr_reactor_unlink_locked", whd, w],
                                            [store, i64, ['i64->ptr', w], 48, res],
                                            [store, i64, ['i64->ptr', w], 0, wake],
                                            ['set!', wake, w]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[slot, i64, [call, "rt_acr_uring_cancel_slot", r, ['xor', id, -1]]]],
                                        ['if', ['!=', slot, 0], ['set!', wake, [call, "rt_acr_uring_cancel_done", slot, 1, wake]]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                ['set!', h, ['and', ['+', h, 1], 4294967295]]
            ],
            ['store-rel', i32, ['i64->ptr', ch], 0, [trunc, i32, h]]
        ],
        [
            'if',
            ['==', failed, 0],
            [
                progn,
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', sb], 32], 0],
                    [
                        'let*',
                        [
                            [now, i64, [call, "rt_acr_now_ns"]],
                            [sample, i64, ['if', ['<', now, 0], 9223372036854775807, now]]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let-mv',
                                [[deadline, i64], [ready, i64]],
                                [call, "rt_acr_reactor_expire_locked", sb, sample, wake],
                                ['set!', next, deadline],
                                ['set!', wake, ready]
                            ],
                            ['if', ['or', ['==', next, 0], ['>', next, sample]], [break]],
                            ['call-void', "rt_spin_unlock", sb],
                            ['call-void', "rt_acr_reactor_wake_list", wake],
                            ['set!', wake, 0],
                            ['call-void', "rt_spin_lock", sb]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [tail, i64, [zext, i64, [load, i32, ['i64->ptr', st], 0]]],
                        [head, i64, [zext, i64, ['load-acq', i32, ['i64->ptr', sh], 0]]]
                    ],
                    [
                        'if',
                        ['==', head, tail],
                        [
                            'if',
                            ['<', [load, i64, ['i64->ptr', r], 160], 0],
                            ['set!', failed, 1],
                            [
                                'let-mv',
                                [[count, i64], [ready, i64], [backlog, i64]],
                                [call, "rt_acr_uring_stage_locked", sb, r, tail, arm, wake],
                                ['set!', submit, count],
                                ['set!', wake, ready],
                                ['set!', more, ['if', ['<', [load, i64, ['i64->ptr', r], 160], 0], 1, backlog]],
                                ['set!', arm, 0]
                            ]
                        ],
                        [progn, ['set!', submit, ['and', ['-', tail, head], 4294967295]], ['set!', more, 1]]
                    ]
                ]
            ]
        ],
        ['call-void', "rt_spin_unlock", sb],
        ['call-void', "rt_acr_reactor_wake_list", wake],
        [
            'if',
            ['==', failed, 0],
            [
                'let',
                [[flags, i64, 1], [ap, i64, 0], [alen, i64, 0], [minc, i64, ['if', ['==', more, 0], 1, 0]]],
                [
                    'if',
                    ['and', ['!=', minc, 0], ['!=', next, 0]],
                    [
                        'let',
                        [[ns, i64, ['-', next, [call, "rt_acr_now_ns"]]]],
                        [
                            'if',
                            ['<=', ns, 0],
                            ['set!', minc, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ts], 0, [sdiv, ns, 1000000000]],
                                [store, i64, ['i64->ptr', ts], 8, [urem, ns, 1000000000]],
                                ['set!', flags, 9],
                                ['set!', ap, arg],
                                ['set!', alen, 24]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    [
                        'and',
                        ['==', minc, 0],
                        ['==', submit, 0],
                        [
                            '==',
                            ['and', [zext, i64, ['load-acq', i32, ['i64->ptr', [load, i64, ['i64->ptr', r], 168]], 0]], 6],
                            0
                        ]
                    ],
                    [continue]
                ],
                [
                    'let',
                    [[rc, i64, [call, "rt_acr_sys_io_uring_enter", fd, submit, minc, flags, ap, alen]]],
                    [
                        'if',
                        ['or', ['==', rc, -11], ['==', rc, -16]],
                        [
                            progn,
                            ['set!', retries, ['+', retries, 1]],
                            ['if', ['>=', retries, 64], ['set!', failed, 1], ['sys-void', nanosleep, retry_ts, 0]]
                        ],
                        [
                            progn,
                            ['set!', retries, 0],
                            ['if', ['and', ['<', rc, 0], ['!=', rc, -4], ['!=', rc, -62]], ['set!', failed, 1]]
                        ]
                    ]
                ]
            ]
        ]
    ]], ['call-void', "rt_acr_uring_fail", sb, r], [tailcall, "rt_acr_reactor_entry", sb]]]].

%% Return the optional ring backends: dedicated oneshot or worker-integrated multishot.
%% Inline ring metadata: +168 SQ flags pointer, +176 bridge (0 new, 1 armed, 2 ready), +184 watch list,
%% +192/+200/+208 ADD/MORE/forget counters, +216 retirement requested, +224 queue tail block,
%% +232 enabled, +240 setup flags, +248 foreign forgets, +256 undrained cancels, +264 live kernel polls,
%% +272 spin credit, +288/+296 cancel tickets taken/drained, +304 stalled-owner mark (drained ticket + 1),
%% +312 close drain requested, +320..+376 and +4064..+4088 completion I/O (src/xa_acr_uring_pbuf.aln),
%% +384 first queue block (229 entries, ending at +4064).
xa_acr_reactor_uring_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_uring_setup_routines(),
            xa_acr_reactor_uring_queue_routines(),
            xa_acr_reactor_uring_submit_routines(),
            xa_acr_reactor_uring_watch_routines(),
            xa_acr_reactor_uring_harvest_routines(),
            xa_acr_reactor_uring_wait_routines(),
            xa_acr_reactor_uring_repoll_routines(),
            xa_acr_reactor_uring_inline_routines(),
            xa_acr_reactor_uring_token_routines(),
            xa_acr_reactor_expire_routines(),
            xa_acr_reactor_uring_stage_routines(),
            xa_acr_reactor_uring_entry_routines()
        ]
    ).

%% Return the close-release routines: a ring owner's multishot poll pins its socket until that owner runs the cancel.
xa_acr_reactor_close_routines() ->
    [
        [
            routine,
            "rt_acr_uring_drain_locked",
            [[r, i64], [tk, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [live, i64, [load, i64, ['i64->ptr', r], 264]],
                    [
                        left,
                        i64,
                        [
                            'if',
                            ['==', ['and', [load, i64, ['i64->ptr', r], 240], 8192], 0],
                            0,
                            ['+', [shr, ['if', ['<', live, 0], 0, live], 3], 4]
                        ]
                    ]
                ],
                ['if', ['and', ['>', left, 0], ['==', [load, i64, ['i64->ptr', r], 312], 0]], [ret, 1]],
                [
                    while,
                    ['and', ['>', left, 0], ['!=', ['and', [call, "rt_acr_uring_needs_enter", r], 4], 0]],
                    ['call-void', "rt_acr_uring_wait", r, 0],
                    ['set!', left, ['-', left, 1]]
                ],
                ['if', ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0], [ret, 0]],
                [store, i64, ['i64->ptr', r], 312, 0],
                ['store-rel', i64, ['i64->ptr', r], 296, tk],
                [ret, 1]
            ]
        ],
        [
            routine,
            "rt_acr_uring_close_sync",
            [[sp, i64], [moved, i64], [req, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [shs, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0]],
                    [
                        n,
                        i64,
                        [
                            'if',
                            ['==', moved, 0],
                            1,
                            ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]
                        ]
                    ],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['<', i, n],
                    [
                        'let',
                        [
                            [sb, i64, ['if', ['==', moved, 0], sp, ['+', shs, [shl, i, 7]]]],
                            [r, i64, 0],
                            [tk, i64, 0],
                            [own, i64, 0],
                            [bad, i64, 0]
                        ],
                        ['call-void', "rt_spin_lock", sb],
                        [
                            'set!',
                            r,
                            ['if', ['==', [load, i64, ['i64->ptr', sb], 64], 0], 0, [load, i64, ['i64->ptr', sb], 48]]
                        ],
                        [
                            'set!',
                            bad,
                            ['if', ['and', ['!=', r, 0], ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0]], 1, 0]
                        ],
                        [
                            'if',
                            ['and', ['==', bad, 0], ['!=', r, 0], ['!=', [load, i64, ['i64->ptr', r], 232], 0]],
                            [
                                progn,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', req, 0],
                                        ['!=', [load, i64, ['i64->ptr', r], 296], [load, i64, ['i64->ptr', r], 288]]
                                    ],
                                    [
                                        progn,
                                        ['store-rel', i64, ['i64->ptr', r], 312, 1],
                                        ['set!', tk, [load, i64, ['i64->ptr', r], 288]]
                                    ]
                                ],
                                ['set!', own, [call, "rt_acr_uring_local_p", sb]],
                                ['if', ['and', ['==', own, 0], ['!=', tk, 0]], ['call-void', "rt_acr_uring_kick", sb]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', own, 0],
                                        ['or', ['!=', [load, i64, ['i64->ptr', r], 392], 0], ['!=', [load, i64, ['i64->ptr', r], 312], 0]]
                                    ],
                                    ['set!', bad, ['if', ['==', [call, "rt_acr_uring_submit_locked", sb, r], 0], 1, 0]]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", sb],
                        ['if', ['!=', bad, 0], ['call-void', "rt_acr_uring_retire", sb]],
                        ['if', ['and', ['!=', tk, 0], ['==', own, 0]], ['call-void', "rt_acr_uring_await_ack", sb, r, tk]]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_uring_await_ack",
            [[sb, i64], [r, i64], [tk, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [ts, i64, ['ptr->i64', [alloca, 16]]],
                    [warr, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_workers_ptr"]], 0]],
                    [
                        w,
                        i64,
                        ['if', ['==', warr, 0], 0, ['+', warr, ['*', ['-', [load, i64, ['i64->ptr', sb], 64], 1], 192]]]
                    ],
                    [cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                    [wid, i64, ['if', ['==', cw, 0], -1, [load, i64, ['i64->ptr', cw], 72]]],
                    [
                        me,
                        i64,
                        [
                            'if',
                            [
                                'or',
                                ['<', wid, 0],
                                ['>=', wid, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_nwshards"]], 0]]
                            ],
                            0,
                            ['+', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_wshards"]], 0], [shl, wid, 7]]
                        ]
                    ],
                    [i, i64, 0],
                    [t0, i64, 0],
                    [tp, i64, 0],
                    [tick, i64, -1],
                    [now, i64, 0],
                    [bad, i64, 0],
                    [done, i64, 0]
                ],
                [store, i64, ['i64->ptr', ts], 0, 0],
                [store, i64, ['i64->ptr', ts], 8, 20000],
                [
                    while,
                    ['==', done, 0],
                    [
                        'if',
                        ['>=', i, 64],
                        [progn, ['set!', now, [call, "rt_acr_now_ns"]], ['if', ['==', t0, 0], ['set!', t0, now]]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['>=', i, 64],
                            [
                                'or',
                                ['==', w, 0],
                                ['==', ['load-acq', i64, ['i64->ptr', w], 176], 2],
                                ['!=', ['load-acq', i64, ['i64->ptr', w], 144], tick]
                            ]
                        ],
                        [
                            progn,
                            ['set!', tp, now],
                            ['if', ['!=', w, 0], ['set!', tick, ['load-acq', i64, ['i64->ptr', w], 144]]]
                        ]
                    ],
                    ['call-void', "rt_spin_lock", sb],
                    [
                        'let*',
                        [
                            [on, i64, ['if', ['==', [load, i64, ['i64->ptr', sb], 48], r], 1, 0]],
                            [ack, i64, ['if', ['!=', on, 0], ['load-acq', i64, ['i64->ptr', r], 296], 0]]
                        ],
                        [
                            'set!',
                            bad,
                            ['if', ['and', ['!=', on, 0], ['!=', ['load-acq', i64, ['i64->ptr', r], 216], 0]], 1, 0]
                        ],
                        [
                            'set!',
                            done,
                            [
                                'if',
                                [
                                    'or',
                                    ['==', on, 0],
                                    ['!=', bad, 0],
                                    ['>=', ['-', ack, tk], 0],
                                    ['==', [load, i64, ['i64->ptr', r], 304], ['+', ack, 1]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            'if',
                            [
                                'and',
                                ['==', done, 0],
                                ['!=', t0, 0],
                                ['or', ['<', now, t0], ['>', ['-', now, t0], 1000000000], ['>', ['-', now, tp], 50000000]]
                            ],
                            [progn, [store, i64, ['i64->ptr', r], 304, ['+', ack, 1]], ['set!', done, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", sb],
                    ['if', ['!=', bad, 0], ['call-void', "rt_acr_uring_retire", sb]],
                    ['if', ['and', ['==', done, 0], ['!=', me, 0]], ['call-void', "rt_acr_uring_close_sync", me, 0, 0]],
                    ['if', ['and', ['==', done, 0], ['<', i, 64]], ['spin-hint']],
                    [
                        'if',
                        ['and', ['==', done, 0], ['>=', i, 64], ['==', ['and', i, 255], 0]],
                        ['call-void', "rt_acr_uring_kick", sb]
                    ],
                    ['if', ['and', ['==', done, 0], ['>=', i, 64]], ['sys-void', nanosleep, ts, 0]],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ]
    ].

