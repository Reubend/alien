% [Alien pure view (erlang) | 33 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_dio_pool_routines/0]).

%% Emit off-heap copy, detach, and free helpers.
% local
xa_acr_dio_pool_buffers() ->
    [
        [
            routine,
            "rt_acr_dio_memcpy",
            [[dst, i64], [src, i64], [n, i64]],
            '->',
            nil,
            [attrs, noguard],
            [memcpy, ['i64->ptr', dst], ['i64->ptr', src], n]
        ],
        [
            routine,
            "rt_acr_dio_detach_cstr",
            [[src, i64], [slen, i64], [stack_buf, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[k, i64, 0]],
                [
                    while,
                    ['<', k, slen],
                    ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', src], k]], 0], [ret, 0, 0]],
                    ['set!', k, ['+', k, 1]]
                ]
            ],
            [
                'if',
                ['<', slen, 4096],
                [
                    progn,
                    ['call-void', "rt_acr_dio_memcpy", stack_buf, src, slen],
                    [store, i8, ['i64->ptr', stack_buf], slen, [trunc, i8, 0]],
                    [ret, stack_buf, 0]
                ],
                [
                    'let*',
                    [
                        [cap, i64, ['and', ['+', ['+', slen, 1], 4095], -4096]],
                        [buf, i64, [sys, mmap, 0, cap, 3, 34, -1, 0]]
                    ],
                    ['if', ['or', ['<=', buf, 0], ['u>', buf, -4096]], [ret, 0, 0]],
                    ['call-void', "rt_acr_dio_memcpy", buf, src, slen],
                    [store, i8, ['i64->ptr', buf], slen, [trunc, i8, 0]],
                    [ret, buf, cap]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_detach_bytes",
            [[src, i64], [dlen, i64], [stack_buf, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'if',
                ['<=', dlen, 4096],
                [progn, ['call-void', "rt_acr_dio_memcpy", stack_buf, src, dlen], [ret, stack_buf, 0]],
                [
                    'let*',
                    [[cap, i64, ['and', ['+', dlen, 4095], -4096]], [buf, i64, [sys, mmap, 0, cap, 3, 34, -1, 0]]],
                    ['if', ['or', ['<=', buf, 0], ['u>', buf, -4096]], [ret, 0, 0]],
                    ['call-void', "rt_acr_dio_memcpy", buf, src, dlen],
                    [ret, buf, cap]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_free_buf",
            [[buf, i64], [cap, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['and', ['!=', buf, 0], ['>', cap, 0]], ['sys-void', munmap, buf, cap]]
        ]
    ].

%% Emit the fast and slow stream readers.
% local
xa_acr_dio_pool_streams() ->
    [
        [
            routine,
            "rt_acr_dio_read_stream",
            [[fd, i64], [scratch, i64]],
            '->',
            [i64, i64, i64, i64],
            [attrs, noguard],
            [
                'let',
                [[cap, i64, 4096], [buf, i64, scratch], [is_mmap, i64, 0], [off, i64, 0]],
                [
                    'if',
                    ['==', buf, 0],
                    [
                        progn,
                        ['set!', buf, [sys, mmap, 0, cap, 3, 34, -1, 0]],
                        ['if', ['or', ['<=', buf, 0], ['u>', buf, -4096]], [ret, 0, 0, 0, 1]],
                        ['set!', is_mmap, 1]
                    ]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['==', off, cap],
                        [
                            'let*',
                            [[ncap, i64, ['*', cap, 2]]],
                            [
                                'if',
                                ['u>', ncap, 268435456],
                                [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                            ],
                            [
                                'let',
                                [[nbuf, i64, [sys, mmap, 0, ncap, 3, 34, -1, 0]]],
                                [
                                    'if',
                                    ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]],
                                    [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                                ],
                                ['call-void', "rt_acr_dio_memcpy", nbuf, buf, off],
                                ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]],
                                ['set!', buf, nbuf],
                                ['set!', cap, ncap],
                                ['set!', is_mmap, 1]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[rc, i64, [sys, read, fd, ['+', buf, off], ['-', cap, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['<', rc, 0],
                            [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                        ],
                        ['if', ['==', rc, 0], [break]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, buf, off, ['if', ['!=', is_mmap, 0], cap, 0], 0]
            ]
        ],
        [
            routine,
            "rt_acr_dio_read_stream_slow",
            [[fd, i64], [scratch, i64], [job, i64]],
            '->',
            [i64, i64, i64, i64],
            [attrs, noguard],
            ['if', ['==', [call, "rt_acr_dio_wait_fd", fd, 1, job], 0], [ret, 0, 0, 0, 1]],
            [
                'let',
                [[cap, i64, 4096], [buf, i64, scratch], [is_mmap, i64, 0], [off, i64, 0]],
                [
                    'if',
                    ['==', buf, 0],
                    [
                        progn,
                        ['set!', buf, [sys, mmap, 0, cap, 3, 34, -1, 0]],
                        ['if', ['or', ['<=', buf, 0], ['u>', buf, -4096]], [ret, 0, 0, 0, 1]],
                        ['set!', is_mmap, 1]
                    ]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                        [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                    ],
                    [
                        'if',
                        ['==', off, cap],
                        [
                            'let*',
                            [[ncap, i64, ['*', cap, 2]]],
                            [
                                'if',
                                ['u>', ncap, 268435456],
                                [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                            ],
                            [
                                'let',
                                [[nbuf, i64, [sys, mmap, 0, ncap, 3, 34, -1, 0]]],
                                [
                                    'if',
                                    ['or', ['<=', nbuf, 0], ['u>', nbuf, -4096]],
                                    [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                                ],
                                ['call-void', "rt_acr_dio_memcpy", nbuf, buf, off],
                                ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]],
                                ['set!', buf, nbuf],
                                ['set!', cap, ncap],
                                ['set!', is_mmap, 1]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[rc, i64, [sys, read, fd, ['+', buf, off], ['-', cap, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', [call, "rt_acr_dio_wait_fd", fd, 1, job], 0],
                                    [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                                ],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['<', rc, 0],
                            [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, buf, cap]], [ret, 0, 0, 0, 1]]
                        ],
                        ['if', ['==', rc, 0], [break]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, buf, off, ['if', ['!=', is_mmap, 0], cap, 0], 0]
            ]
        ]
    ].

%% Emit the normalized stat helpers and remaining sandbox budget lookup.
% local
xa_acr_dio_pool_stat() ->
    [
        [
            routine,
            "rt_acr_dio_stat_at",
            [[dirfd, i64], [cpath, i64], [stx_flags, i64], [fstat_flags, i64], [out_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    android,
                    [
                        'let',
                        [[buf, ptr, [alloca, 256]]],
                        [memset, buf, 0, 256],
                        [
                            'let',
                            [[rc, i64, [sys, newfstatat, dirfd, cpath, ['ptr->i64', buf], fstat_flags]]],
                            ['if', ['!=', rc, 0], [ret, rc]],
                            [
                                'let',
                                [
                                    [
                                        mode,
                                        i64,
                                        [
                                            'if',
                                            ['==', ['arch-id'], 0],
                                            ['and', [zext, i64, [load, i32, buf, 24]], 4294967295],
                                            ['and', [zext, i64, [load, i32, buf, 16]], 4294967295]
                                        ]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', out_i], 0, mode],
                                [store, i64, ['i64->ptr', out_i], 8, [load, i64, buf, 48]],
                                [store, i64, ['i64->ptr', out_i], 16, [load, i64, buf, 88]],
                                [ret, 0]
                            ]
                        ]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[buf, ptr, [alloca, 256]]],
                        [memset, buf, 0, 256],
                        [
                            'let',
                            [[rc, i64, [sys, statx, dirfd, cpath, stx_flags, 2047, ['ptr->i64', buf]]]],
                            [
                                'if',
                                ['==', rc, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', out_i], 0, ['and', [zext, i64, [load, i16, buf, 28]], 65535]],
                                    [store, i64, ['i64->ptr', out_i], 8, [load, i64, buf, 40]],
                                    [store, i64, ['i64->ptr', out_i], 16, [load, i64, buf, 112]],
                                    [ret, 0]
                                ]
                            ],
                            [
                                'if',
                                ['or', ['==', rc, -38], ['==', rc, -1]],
                                [
                                    progn,
                                    [memset, buf, 0, 256],
                                    ['set!', rc, [sys, newfstatat, dirfd, cpath, ['ptr->i64', buf], fstat_flags]],
                                    [
                                        'if',
                                        ['==', rc, 0],
                                        [
                                            'let',
                                            [
                                                [
                                                    mode,
                                                    i64,
                                                    [
                                                        'if',
                                                        ['==', ['arch-id'], 0],
                                                        ['and', [zext, i64, [load, i32, buf, 24]], 4294967295],
                                                        ['and', [zext, i64, [load, i32, buf, 16]], 4294967295]
                                                    ]
                                                ]
                                            ],
                                            [store, i64, ['i64->ptr', out_i], 0, mode],
                                            [store, i64, ['i64->ptr', out_i], 8, [load, i64, buf, 48]],
                                            [store, i64, ['i64->ptr', out_i], 16, [load, i64, buf, 88]],
                                            [ret, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, rc]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_stat_fd",
            [[fd, i64], [out_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[emp_c, i64, ['+', ['-', ['val->i64', [data, "acr_d_dio_empty"]], 2], 16]]],
                [tailcall, "rt_acr_dio_stat_at", fd, emp_c, 4096, 4096, out_i]
            ]
        ],
        [
            routine,
            "rt_acr_dio_stat_path",
            [[cpath, i64], [out_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_acr_dio_stat_at", -100, cpath, 2048, 0, out_i]
        ],
        [
            routine,
            "rt_acr_dio_sb_rem",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', sandbox], 2], [ret, -1]],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                ],
                ['if', ['u>', used_sb, mlft], [ret, 0]],
                [ret, ['-', mlft, used_sb]]
            ]
        ]
    ].

%% Emit argv detachment and buffer growth for sys-exec.
% local
xa_acr_dio_pool_exec_buffers() ->
    [
        [
            routine,
            "rt_acr_dio_detach_argv",
            [[argv, val], [stack_buf, i64]],
            '->',
            [i64, i64],
            [
                'if',
                ['!=', ['and', ['val->i64', argv], 7], 1],
                [progn, ['call-void', "rt_err_pair"], [ret, 0, 0]]
            ],
            [
                'let',
                [[cur, val, argv], [argc, i64, 0], [str_tot, i64, 0]],
                [
                    while,
                    ['==', ['and', ['val->i64', cur], 7], 1],
                    [
                        'if',
                        ['>=', argc, 1048576],
                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_argv_big"]], [ret, 0, 0]]
                    ],
                    [
                        'let',
                        [[elem, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                        ['call-void', "rt_w1s_str_check_no_nul", elem],
                        [
                            'let',
                            [[slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', elem], 2]], 8]]],
                            [
                                'if',
                                ['and', ['==', argc, 0], ['>=', slen, 480]],
                                [progn, ['call-void', "rt_prim_oob"], [ret, 0, 0]]
                            ],
                            ['set!', str_tot, ['+', ['+', str_tot, slen], 1]],
                            [
                                'if',
                                ['>', str_tot, 16777216],
                                [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_argv_bytes"]], [ret, 0, 0]]
                            ],
                            ['set!', argc, ['+', argc, 1]],
                            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
                        ]
                    ]
                ],
                ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, 0, 0]]],
                [
                    'let*',
                    [
                        [hdr_bytes, i64, [shl, ['+', argc, 1], 3]],
                        [need, i64, ['+', hdr_bytes, str_tot]],
                        [buf, i64, 0],
                        [cap, i64, 0]
                    ],
                    [
                        'if',
                        ['<=', need, 4096],
                        ['set!', buf, stack_buf],
                        [
                            progn,
                            ['set!', cap, ['and', ['+', need, 4095], -4096]],
                            ['set!', buf, [sys, mmap, 0, cap, 3, 34, -1, 0]],
                            ['if', ['or', ['<=', buf, 0], ['u>', buf, -4096]], [ret, 0, 0]]
                        ]
                    ],
                    [
                        'let',
                        [[c2, val, argv], [idx, i64, 0], [off, i64, hdr_bytes]],
                        [
                            while,
                            ['<', idx, argc],
                            [
                                'let*',
                                [
                                    [el, val, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]],
                                    [eo, i64, ['-', ['val->i64', el], 2]],
                                    [slen, i64, [load, i64, ['i64->ptr', eo], 8]],
                                    [dst, i64, ['+', buf, off]]
                                ],
                                ['call-void', "rt_acr_dio_memcpy", dst, ['+', eo, 16], slen],
                                [store, i8, ['i64->ptr', dst], slen, [trunc, i8, 0]],
                                [storex, i64, ['i64->ptr', buf], idx, 8, 0, dst],
                                ['set!', off, ['+', ['+', off, slen], 1]],
                                ['set!', idx, ['+', idx, 1]],
                                ['set!', c2, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]]
                            ]
                        ],
                        [storex, i64, ['i64->ptr', buf], argc, 8, 0, 0],
                        [ret, buf, cap]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_grow_buf",
            [[old_p, i64], [used, i64], [cap, i64], [other_cap, i64], [sb_rem, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ncap, i64, [shl, cap, 1]]],
                ['if', ['or', ['<=', ncap, 0], ['u>', ncap, 536870880]], [ret, -1]],
                [
                    'if',
                    ['>=', sb_rem, 0],
                    [
                        'if',
                        ['or', ['u>', ncap, sb_rem], ['u>', other_cap, sb_rem], ['u>', ['+', ncap, other_cap], sb_rem]],
                        [ret, -2]
                    ]
                ],
                [
                    'let',
                    [[nbuf, i64, [call, "rt_w1s_mmap_anon", ncap, 0]]],
                    ['if', ['<=', nbuf, 0], [ret, -1]],
                    ['if', ['>', used, 0], ['call-void', "rt_acr_dio_memcpy", nbuf, old_p, used]],
                    ['sys-void', munmap, old_p, cap],
                    [ret, nbuf]
                ]
            ]
        ]
    ].

%% Emit readiness waits, lookahead, and stdin mode probing.
% local
xa_acr_dio_pool_line_readiness() ->
    [
        [
            routine,
            "rt_acr_dio_wait_fd",
            [[fd, i64], [events, i64], [job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]],
                    [scnt, i64, ['sym-addr', "acr_dio_slow"]],
                    [blocked, i64, 0],
                    [rc, i64, 1]
                ],
                [
                    while,
                    ['==', 1, 1],
                    ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [progn, ['set!', rc, 0], [break]]],
                    [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, fd]],
                    [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, events]],
                    [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                    [store, i64, ['i64->ptr', ts], 0, 0],
                    [store, i64, ['i64->ptr', ts], 8, 20000000],
                    [
                        'let',
                        [[prc, i64, [sys, ppoll, pfd, 1, ts, 0, 8]]],
                        ['if', ['>', prc, 0], [break]],
                        ['if', ['and', ['<', prc, 0], ['!=', prc, -4]], [break]],
                        [
                            'if',
                            ['==', prc, 0],
                            [
                                progn,
                                ['if', ['==', blocked, 0], [progn, ['set!', blocked, 1], [xadd, i64, ['i64->ptr', scnt], 0, 1]]],
                                ['call-void', "rt_acr_dio_blocked_maybe_grow"]
                            ]
                        ]
                    ]
                ],
                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_acr_dio_rl_lookahead",
            [[fd, i64], [job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[bp, i64, ['ptr->i64', [alloca, 8]]], [seen_cr, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[rc, i64, ['if', ['==', fd, 0], [call, "rt_acr_dio_stdin_read1", bp, job], [sys, read, fd, bp, 1]]]],
                        ['if', ['==', rc, -2], [ret, 4]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [progn, ['if', ['==', [call, "rt_acr_dio_wait_fd", fd, 1, job], 0], [ret, 4]], [continue]]
                        ],
                        ['if', ['==', rc, 0], [ret, ['if', ['!=', seen_cr, 0], 2, 1]]],
                        ['if', ['<', rc, 0], [ret, 4]],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', bp], 0]]]],
                            ['if', ['==', b, 10], [ret, ['if', ['!=', seen_cr, 0], 2, 1]]],
                            ['if', ['or', ['!=', b, 13], ['!=', seen_cr, 0]], [ret, 3]],
                            ['set!', seen_cr, 1]
                        ]
                    ]
                ],
                [ret, 3]
            ]
        ],
        [
            routine,
            "rt_acr_dio_stdin_mode",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [cell, i64, ['sym-addr', "acr_dio_stdin_mode"]],
                    [lk, i64, ['sym-addr', "acr_dio_init_lock"]],
                    [m, i64, 0]
                ],
                ['set!', m, ['load-acq', i64, ['i64->ptr', cell], 0]],
                ['if', ['!=', m, 0], [ret, m]],
                ['call-void', "rt_spin_lock", lk],
                ['set!', m, ['load-acq', i64, ['i64->ptr', cell], 0]],
                [
                    'if',
                    ['==', m, 0],
                    [
                        'let*',
                        [
                            [st_i, i64, ['ptr->i64', [alloca, 48]]],
                            [src, i64, [call, "rt_acr_dio_stat_fd", 0, st_i]],
                            [fmt, i64, ['if', ['<', src, 0], -1, ['and', [load, i64, ['i64->ptr', st_i], 0], 61440]]]
                        ],
                        ['set!', m, 4],
                        ['if', ['==', fmt, 49152], ['set!', m, 3]],
                        [
                            'if',
                            ['or', ['==', fmt, 4096], ['==', fmt, 8192]],
                            [
                                'let',
                                [[fl, i64, [sys, fcntl, 0, 3, 0]]],
                                [
                                    'if',
                                    ['and', ['>=', fl, 0], ['!=', ['and', fl, 2048], 0]],
                                    ['set!', m, 2],
                                    [
                                        'let',
                                        [[nfd, i64, [sys, openat, -100, ['val->i64', [data, "acr_d_dio_stdin_path"]], 526592, 0]]],
                                        ['if', ['>', nfd, 0], ['set!', m, ['or', [shl, nfd, 8], 2]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['>=', fmt, 0], ['!=', fmt, 49152], ['!=', fmt, 4096], ['!=', fmt, 8192]],
                            ['set!', m, 1]
                        ],
                        ['store-rel', i64, ['i64->ptr', cell], 0, m]
                    ]
                ],
                ['call-void', "rt_spin_unlock", lk],
                [ret, m]
            ]
        ]
    ].

%% Emit byte reads, poisoning, and line extraction.
% local
xa_acr_dio_pool_lines() ->
    [
        [
            routine,
            "rt_acr_dio_stdin_read1",
            [[bp, i64], [job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[m, i64, [call, "rt_acr_dio_stdin_mode"]], [kind, i64, ['and', m, 255]], [fd, i64, [shr, m, 8]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['==', kind, 4],
                        [progn, ['if', ['==', [call, "rt_acr_dio_wait_fd", 0, 1, job], 0], [ret, -2]]]
                    ],
                    [
                        'let',
                        [[rc, i64, ['if', ['==', kind, 3], [sys, recvfrom, fd, bp, 1, 64, 0, 0], [sys, read, fd, bp, 1]]]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [progn, ['if', ['==', [call, "rt_acr_dio_wait_fd", fd, 1, job], 0], [ret, -2]], [continue]]
                        ],
                        ['if', ['>', rc, 0], [ret, 1]],
                        ['if', ['==', rc, 0], [ret, 0]],
                        [ret, -1]
                    ]
                ],
                [ret, -1]
            ]
        ],
        [
            routine,
            "rt_acr_dio_rl_poison",
            [[ctx, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1s_proc_lock"],
            [
                'if',
                ['==', ctx, 0],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_rl_stdin_poison"]], 0, 1],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_proc_tab"], [shl, ['and', ctx, 63], 5]]]]],
                    [
                        'if',
                        ['==', [load, i64, sp, 0], ctx],
                        [
                            'let',
                            [[ofd, i64, [load, i64, sp, 24]]],
                            ['if', ['>=', ofd, 0], [store, i64, sp, 24, ['or', ofd, 4294967296]]]
                        ]
                    ]
                ]
            ],
            ['call-void', "rt_w1s_proc_unlock"]
        ],
        [
            routine,
            "rt_acr_dio_fd_read_line",
            [[fd, i64], [ctx, i64], [sb_rem, i64], [job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['and', ['>=', sb_rem, 0], ['u>', 65536, sb_rem]],
                [progn, [store, i64, ['i64->ptr', job], 88, 2], [ret]]
            ],
            [
                'let',
                [[buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]]],
                ['if', ['<=', buf, 0], [progn, [store, i64, ['i64->ptr', job], 88, 1], [ret]]],
                [
                    'let',
                    [[cap, i64, 65536], [n, i64, 0], [got, i64, 0], [lim, i64, 0]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'if',
                            ['==', n, cap],
                            [
                                progn,
                                [
                                    'if',
                                    ['u>=', cap, 16777216],
                                    [progn, ['set!', lim, [call, "rt_acr_dio_rl_lookahead", fd, job]], [break]]
                                ],
                                [
                                    'let',
                                    [[ncap, i64, [shl, cap, 1]]],
                                    [
                                        'if',
                                        ['and', ['>=', sb_rem, 0], ['u>', ['+', cap, ncap], sb_rem]],
                                        [progn, ['sys-void', munmap, buf, cap], [store, i64, ['i64->ptr', job], 88, 2], [ret]]
                                    ],
                                    [
                                        'let',
                                        [[nbuf, i64, [call, "rt_w1s_mmap_anon", ncap, 0]]],
                                        [
                                            'if',
                                            ['<=', nbuf, 0],
                                            [progn, ['sys-void', munmap, buf, cap], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                                        ],
                                        ['call-void', "rt_acr_dio_memcpy", nbuf, buf, n],
                                        ['sys-void', munmap, buf, cap],
                                        ['set!', buf, nbuf],
                                        ['set!', cap, ncap]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', ['and', n, 4095], 0], ['!=', [call, "rt_acr_dio_cancelled", job], 0]],
                            [progn, ['set!', got, 0], [break]]
                        ],
                        [
                            'let',
                            [
                                [
                                    rc,
                                    i64,
                                    [
                                        'if',
                                        ['==', ctx, 0],
                                        [call, "rt_acr_dio_stdin_read1", ['+', buf, n], job],
                                        [sys, read, fd, ['+', buf, n], 1]
                                    ]
                                ]
                            ],
                            ['if', ['==', rc, -2], [progn, ['set!', got, 0], [break]]],
                            ['if', ['==', rc, -4], [continue]],
                            [
                                'if',
                                ['==', rc, -11],
                                [
                                    progn,
                                    ['if', ['==', [call, "rt_acr_dio_wait_fd", fd, 1, job], 0], [progn, ['set!', got, 0], [break]]],
                                    [continue]
                                ]
                            ],
                            ['if', ['==', rc, 0], [break]],
                            ['if', ['<', rc, 0], [progn, ['set!', got, 0], [break]]],
                            ['set!', got, 1],
                            ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', buf], n]], 10], [break]],
                            ['set!', n, ['+', n, 1]]
                        ]
                    ],
                    [
                        'if',
                        ['==', lim, 3],
                        [
                            progn,
                            ['sys-void', munmap, buf, cap],
                            ['call-void', "rt_acr_dio_rl_poison", ctx],
                            [store, i64, ['i64->ptr', job], 88, 3],
                            [ret]
                        ]
                    ],
                    ['if', ['==', lim, 4], ['set!', got, 0]],
                    [
                        'if',
                        ['==', got, 0],
                        [
                            progn,
                            ['sys-void', munmap, buf, cap],
                            [store, i64, ['i64->ptr', job], 56, 0],
                            [store, i64, ['i64->ptr', job], 64, 0],
                            [store, i64, ['i64->ptr', job], 72, 0],
                            [store, i64, ['i64->ptr', job], 80, 0],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            [ret]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', lim, 2],
                            ['and', ['>', n, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', buf], ['-', n, 1]]], 13]]
                        ],
                        ['set!', n, ['-', n, 1]]
                    ],
                    [store, i64, ['i64->ptr', job], 56, buf],
                    [store, i64, ['i64->ptr', job], 64, n],
                    [store, i64, ['i64->ptr', job], 72, cap],
                    [store, i64, ['i64->ptr', job], 80, 1],
                    [store, i64, ['i64->ptr', job], 88, 0]
                ]
            ]
        ]
    ].

%% Emit the Darwin directory scan, which uses libSystem rather than getdents64.
% local
xa_acr_dio_readdir_apple() ->
    [
        apple,
        [
            'let',
            [[dirp, i64, ['call-ext-raw', "opendir", 0, cpath]]],
            [
                'if',
                ['==', dirp, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', job], 56, 0],
                    [store, i64, ['i64->ptr', job], 64, 0],
                    [store, i64, ['i64->ptr', job], 72, 0],
                    [store, i64, ['i64->ptr', job], 88, 1],
                    [ret]
                ]
            ],
            [
                'let',
                [[cap, i64, 4096], [out, i64, scratch], [is_mmap, i64, 0], [used, i64, 0]],
                [
                    'if',
                    ['==', out, 0],
                    [
                        progn,
                        ['set!', out, [sys, mmap, 0, cap, 3, 34, -1, 0]],
                        [
                            'if',
                            ['or', ['<=', out, 0], ['u>', out, -4096]],
                            [
                                progn,
                                ['call-ext-raw-void', "closedir", 0, dirp],
                                [store, i64, ['i64->ptr', job], 56, 0],
                                [store, i64, ['i64->ptr', job], 64, 0],
                                [store, i64, ['i64->ptr', job], 72, 0],
                                [store, i64, ['i64->ptr', job], 88, 1],
                                [ret]
                            ]
                        ],
                        ['set!', is_mmap, 1]
                    ]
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
                                [nlen, i64, [zext, i64, [load, i16, ['i64->ptr', ent], 18]]],
                                [name_p, i64, ['+', ent, 21]],
                                [skip, i64, 0]
                            ],
                            [
                                'if',
                                ['and', ['==', nlen, 1], ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 0]], 46]],
                                ['set!', skip, 1]
                            ],
                            [
                                'if',
                                [
                                    'and',
                                    ['==', nlen, 2],
                                    ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 0]], 46],
                                    ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 1]], 46]
                                ],
                                ['set!', skip, 1]
                            ],
                            [
                                'if',
                                ['==', skip, 0],
                                [
                                    'let',
                                    [[need, i64, ['+', ['+', used, nlen], 1]]],
                                    [
                                        'if',
                                        ['u>', need, cap],
                                        [
                                            'let',
                                            [[ncap, i64, [shl, cap, 1]]],
                                            [while, ['u<', ncap, need], ['set!', ncap, [shl, ncap, 1]]],
                                            [
                                                'if',
                                                ['u>', ncap, 268435456],
                                                [
                                                    progn,
                                                    ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]],
                                                    ['call-ext-raw-void', "closedir", 0, dirp],
                                                    [store, i64, ['i64->ptr', job], 56, 0],
                                                    [store, i64, ['i64->ptr', job], 64, 0],
                                                    [store, i64, ['i64->ptr', job], 72, 0],
                                                    [store, i64, ['i64->ptr', job], 88, 1],
                                                    [ret]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[nout, i64, [sys, mmap, 0, ncap, 3, 34, -1, 0]]],
                                                [
                                                    'if',
                                                    ['or', ['<=', nout, 0], ['u>', nout, -4096]],
                                                    [
                                                        progn,
                                                        ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]],
                                                        ['call-ext-raw-void', "closedir", 0, dirp],
                                                        [store, i64, ['i64->ptr', job], 56, 0],
                                                        [store, i64, ['i64->ptr', job], 64, 0],
                                                        [store, i64, ['i64->ptr', job], 72, 0],
                                                        [store, i64, ['i64->ptr', job], 88, 1],
                                                        [ret]
                                                    ]
                                                ],
                                                ['call-void', "rt_acr_dio_memcpy", nout, out, used],
                                                ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]],
                                                ['set!', out, nout],
                                                ['set!', cap, ncap],
                                                ['set!', is_mmap, 1]
                                            ]
                                        ]
                                    ],
                                    ['if', ['>', nlen, 0], ['call-void', "rt_acr_dio_memcpy", ['+', out, used], name_p, nlen]],
                                    [store, i8, ['i64->ptr', ['+', out, ['+', used, nlen]]], 0, [trunc, i8, 0]],
                                    ['set!', used, need]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-ext-raw-void', "closedir", 0, dirp],
                [store, i64, ['i64->ptr', job], 56, out],
                [store, i64, ['i64->ptr', job], 64, used],
                [store, i64, ['i64->ptr', job], 72, ['if', ['!=', is_mmap, 0], cap, 0]],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ]
    ].

%% Emit the getdents64 directory scan for the portable branch.
% local
xa_acr_dio_readdir_portable() ->
    [portable, [
        'let*',
        [
            [oflags, i64, ['if', ['==', ['arch-id'], 1], 540672, 589824]],
            [fd, i64, [sys, openat, -100, cpath, oflags, 0]]
        ],
        [
            'if',
            ['<', fd, 0],
            [
                progn,
                [store, i64, ['i64->ptr', job], 56, 0],
                [store, i64, ['i64->ptr', job], 64, 0],
                [store, i64, ['i64->ptr', job], 72, 0],
                [store, i64, ['i64->ptr', job], 88, 1],
                [ret]
            ]
        ],
        [
            'let',
            [
                [dbuf, i64, ['ptr->i64', [alloca, 4096]]],
                [cap, i64, 4096],
                [out, i64, scratch],
                [is_mmap, i64, 0],
                [used, i64, 0]
            ],
            [
                'if',
                ['==', out, 0],
                [
                    progn,
                    ['set!', out, [sys, mmap, 0, cap, 3, 34, -1, 0]],
                    [
                        'if',
                        ['or', ['<=', out, 0], ['u>', out, -4096]],
                        [
                            progn,
                            ['sys-void', close, fd],
                            [store, i64, ['i64->ptr', job], 56, 0],
                            [store, i64, ['i64->ptr', job], 64, 0],
                            [store, i64, ['i64->ptr', job], 72, 0],
                            [store, i64, ['i64->ptr', job], 88, 1],
                            [ret]
                        ]
                    ],
                    ['set!', is_mmap, 1]
                ]
            ],
            [
                while,
                ['==', 1, 1],
                [
                    'let',
                    [[nread, i64, [sys, getdents64, fd, dbuf, 4096]]],
                    ['if', ['==', nread, -4], [continue]],
                    ['if', ['<=', nread, 0], [break]],
                    [
                        'let',
                        [[pos, i64, 0]],
                        [
                            while,
                            ['<', pos, nread],
                            [
                                'let*',
                                [
                                    [ent, i64, ['+', dbuf, pos]],
                                    [b0, i64, [zext, i64, [load, i8, ['i64->ptr', ent], 16]]],
                                    [b1, i64, [zext, i64, [load, i8, ['i64->ptr', ent], 17]]],
                                    [reclen, i64, ['or', b0, [shl, b1, 8]]]
                                ],
                                ['if', ['<=', reclen, 0], [break]],
                                ['set!', pos, ['+', pos, reclen]],
                                [
                                    'let*',
                                    [
                                        [name_p, i64, ['+', ent, 19]],
                                        [c0, i64, [zext, i64, [load, i8, ['i64->ptr', name_p], 0]]],
                                        [skip, i64, 0]
                                    ],
                                    [
                                        'if',
                                        ['==', c0, 46],
                                        [
                                            'let',
                                            [[c1, i64, [zext, i64, [load, i8, ['i64->ptr', name_p], 1]]]],
                                            [
                                                'if',
                                                ['==', c1, 0],
                                                ['set!', skip, 1],
                                                [
                                                    'if',
                                                    ['and', ['==', c1, 46], ['==', [zext, i64, [load, i8, ['i64->ptr', name_p], 2]], 0]],
                                                    ['set!', skip, 1]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', skip, 0],
                                        [
                                            'let',
                                            [[nlen, i64, 0]],
                                            [
                                                while,
                                                ['!=', [zext, i64, [load, i8, ['i64->ptr', name_p], nlen]], 0],
                                                ['set!', nlen, ['+', nlen, 1]]
                                            ],
                                            [
                                                'let',
                                                [[need, i64, ['+', ['+', used, nlen], 1]]],
                                                [
                                                    'if',
                                                    ['u>', need, cap],
                                                    [
                                                        'let',
                                                        [[ncap, i64, [shl, cap, 1]]],
                                                        [while, ['u<', ncap, need], ['set!', ncap, [shl, ncap, 1]]],
                                                        [
                                                            'if',
                                                            ['u>', ncap, 268435456],
                                                            [
                                                                progn,
                                                                ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]],
                                                                ['sys-void', close, fd],
                                                                [store, i64, ['i64->ptr', job], 56, 0],
                                                                [store, i64, ['i64->ptr', job], 64, 0],
                                                                [store, i64, ['i64->ptr', job], 72, 0],
                                                                [store, i64, ['i64->ptr', job], 88, 1],
                                                                [ret]
                                                            ]
                                                        ],
                                                        [
                                                            'let',
                                                            [[nout, i64, [sys, mmap, 0, ncap, 3, 34, -1, 0]]],
                                                            [
                                                                'if',
                                                                ['or', ['<=', nout, 0], ['u>', nout, -4096]],
                                                                [progn, ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]], ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 56, 0], [store, i64, ['i64->ptr', job], 64, 0], [store, i64, ['i64->ptr', job], 72, 0], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                                                            ],
                                                            ['call-void', "rt_acr_dio_memcpy", nout, out, used],
                                                            ['if', ['!=', is_mmap, 0], ['sys-void', munmap, out, cap]],
                                                            ['set!', out, nout],
                                                            ['set!', cap, ncap],
                                                            ['set!', is_mmap, 1]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            ['call-void', "rt_acr_dio_memcpy", ['+', out, used], name_p, ['+', nlen, 1]],
                                            ['set!', used, ['+', ['+', used, nlen], 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            ['sys-void', close, fd],
            [store, i64, ['i64->ptr', job], 56, out],
            [store, i64, ['i64->ptr', job], 64, used],
            [store, i64, ['i64->ptr', job], 72, ['if', ['!=', is_mmap, 0], cap, 0]],
            [store, i64, ['i64->ptr', job], 88, 0]
        ]
    ]].

%% Emit the directory job with both target branches in the original impl.
% local
xa_acr_dio_pool_readdir() ->
    [[routine, "rt_acr_dio_exec_readdir", [[cpath, i64], [scratch, i64], [job, i64]], '->', nil, [attrs, noguard], [impl, xa_acr_dio_readdir_apple(), xa_acr_dio_readdir_portable()]]].

%% Emit cleanup for macOS image-activation failure.
% local
xa_acr_dio_pool_exec_failure() ->
    [
        [
            routine,
            "rt_acr_dio_exec_fail_job",
            [
                [job, i64],
                [cmd0, i64],
                [in_rd, i64],
                [in_wr, i64],
                [out_rd, i64],
                [out_wr, i64],
                [err_rd, i64],
                [err_wr, i64]
            ],
            '->',
            nil,
            [attrs, noguard],
            ['sys-void', close, in_rd],
            ['sys-void', close, in_wr],
            ['sys-void', close, out_rd],
            ['sys-void', close, out_wr],
            ['sys-void', close, err_rd],
            ['sys-void', close, err_wr],
            [
                'let',
                [[ob, i64, [call, "rt_w1s_mmap_anon", 65536, 0]], [eb, i64, [call, "rt_w1s_mmap_anon", 65536, 0]]],
                [
                    'if',
                    ['or', ['<=', ob, 0], ['<=', eb, 0]],
                    [
                        progn,
                        ['if', ['>', ob, 0], ['sys-void', munmap, ob, 65536]],
                        ['if', ['>', eb, 0], ['sys-void', munmap, eb, 65536]],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ],
                [
                    'let',
                    [[el, i64, [call, "rt_w1s_exec_fail_text", eb, 65536, cmd0]], [jp, ptr, ['i64->ptr', job]]],
                    [store, i64, jp, 56, 127],
                    [store, i64, jp, 64, ob],
                    [store, i64, jp, 72, 0],
                    [store, i64, jp, 80, 65536],
                    [store, i64, jp, 96, eb],
                    [store, i64, jp, 104, el],
                    [store, i64, jp, 112, 65536],
                    [store, i64, jp, 88, 0]
                ]
            ]
        ]
    ].

%% Emit the parent-side pipe polling, result collection, and child reaping.
% local
xa_acr_dio_exec_capture() ->
    [
        'let',
        [
            [sin_off, i64, 0],
            [in_open, i64, 0],
            [out_open, i64, 1],
            [err_open, i64, 1],
            [out_buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]],
            [out_used, i64, 0],
            [out_cap, i64, 65536],
            [err_buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]],
            [err_used, i64, 0],
            [err_cap, i64, 65536],
            [grow_rc, i64, 0],
            [blocked, i64, 0],
            [scnt, i64, ['sym-addr', "acr_dio_slow"]],
            [pfd, i64, ['ptr->i64', [alloca, 24]]],
            [ts, i64, ['ptr->i64', [alloca, 16]]],
            [wst, i64, ['ptr->i64', [alloca, 8]]]
        ],
        [
            'if',
            ['>', sin_len, 0],
            [progn, ['sys-void', fcntl, in_wr, 4, 2048], ['set!', in_open, 1]],
            ['sys-void', close, in_wr]
        ],
        [
            'if',
            ['or', ['<=', out_buf, 0], ['<=', err_buf, 0]],
            ['set!', grow_rc, -1],
            [
                while,
                ['!=', ['or', ['or', out_open, err_open], in_open], 0],
                ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [break]],
                [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, ['if', ['!=', out_open, 0], out_rd, -1]]],
                [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, ['if', ['!=', out_open, 0], 1, 0]]],
                [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                [store, i32, ['i64->ptr', pfd], 8, [trunc, i32, ['if', ['!=', err_open, 0], err_rd, -1]]],
                [store, i16, ['i64->ptr', pfd], 12, [trunc, i16, ['if', ['!=', err_open, 0], 1, 0]]],
                [store, i16, ['i64->ptr', pfd], 14, [trunc, i16, 0]],
                [store, i32, ['i64->ptr', pfd], 16, [trunc, i32, ['if', ['!=', in_open, 0], in_wr, -1]]],
                [store, i16, ['i64->ptr', pfd], 20, [trunc, i16, ['if', ['!=', in_open, 0], 4, 0]]],
                [store, i16, ['i64->ptr', pfd], 22, [trunc, i16, 0]],
                [store, i64, ['i64->ptr', ts], 0, 0],
                [store, i64, ['i64->ptr', ts], 8, 20000000],
                [
                    'let',
                    [[prc, i64, [sys, ppoll, pfd, 3, ts, 0, 8]]],
                    ['if', ['==', prc, -4], [continue]],
                    ['if', ['<', prc, 0], [break]],
                    [
                        'if',
                        ['==', prc, 0],
                        [
                            progn,
                            ['if', ['==', blocked, 0], [progn, ['set!', blocked, 1], [xadd, i64, ['i64->ptr', scnt], 0, 1]]],
                            ['call-void', "rt_acr_dio_blocked_maybe_grow"],
                            [continue]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', in_open, 0],
                            ['!=', ['and', [zext, i64, [load, i16, ['i64->ptr', pfd], 22]], 65535], 0]
                        ],
                        [
                            'let',
                            [[rem_in, i64, ['-', sin_len, sin_off]]],
                            [
                                'if',
                                ['<=', rem_in, 0],
                                [progn, ['sys-void', close, in_wr], ['set!', in_open, 0]],
                                [
                                    'let',
                                    [[wrc, i64, [sys, write, in_wr, ['+', in_buf, sin_off], rem_in]]],
                                    [
                                        'if',
                                        ['and', ['!=', wrc, -4], ['!=', wrc, -11]],
                                        [
                                            'if',
                                            ['<=', wrc, 0],
                                            [progn, ['sys-void', close, in_wr], ['set!', in_open, 0]],
                                            [
                                                progn,
                                                ['set!', sin_off, ['+', sin_off, wrc]],
                                                ['if', ['u>=', sin_off, sin_len], [progn, ['sys-void', close, in_wr], ['set!', in_open, 0]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', out_open, 0],
                            ['!=', ['and', [zext, i64, [load, i16, ['i64->ptr', pfd], 6]], 65535], 0]
                        ],
                        [
                            progn,
                            [
                                'if',
                                ['u>', ['+', out_used, 4096], out_cap],
                                [
                                    'let',
                                    [[nb, i64, [call, "rt_acr_dio_grow_buf", out_buf, out_used, out_cap, err_cap, sb_rem]]],
                                    ['if', ['<=', nb, 0], [progn, ['set!', grow_rc, nb], [break]]],
                                    ['set!', out_buf, nb],
                                    ['set!', out_cap, [shl, out_cap, 1]]
                                ]
                            ],
                            [
                                'let',
                                [[rrc, i64, [sys, read, out_rd, ['+', out_buf, out_used], 4096]]],
                                [
                                    'if',
                                    ['!=', rrc, -4],
                                    [
                                        'if',
                                        ['<=', rrc, 0],
                                        [progn, ['sys-void', close, out_rd], ['set!', out_open, 0]],
                                        ['set!', out_used, ['+', out_used, rrc]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', err_open, 0],
                            ['!=', ['and', [zext, i64, [load, i16, ['i64->ptr', pfd], 14]], 65535], 0]
                        ],
                        [
                            progn,
                            [
                                'if',
                                ['u>', ['+', err_used, 4096], err_cap],
                                [
                                    'let',
                                    [[nb, i64, [call, "rt_acr_dio_grow_buf", err_buf, err_used, err_cap, out_cap, sb_rem]]],
                                    ['if', ['<=', nb, 0], [progn, ['set!', grow_rc, nb], [break]]],
                                    ['set!', err_buf, nb],
                                    ['set!', err_cap, [shl, err_cap, 1]]
                                ]
                            ],
                            [
                                'let',
                                [[rrc, i64, [sys, read, err_rd, ['+', err_buf, err_used], 4096]]],
                                [
                                    'if',
                                    ['!=', rrc, -4],
                                    [
                                        'if',
                                        ['<=', rrc, 0],
                                        [progn, ['sys-void', close, err_rd], ['set!', err_open, 0]],
                                        ['set!', err_used, ['+', err_used, rrc]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
        ['if', ['!=', in_open, 0], ['sys-void', close, in_wr]],
        ['if', ['!=', out_open, 0], ['sys-void', close, out_rd]],
        ['if', ['!=', err_open, 0], ['sys-void', close, err_rd]],
        [
            'if',
            ['<', grow_rc, 0],
            [
                progn,
                ['sys-void', kill, pid, 9],
                [call, "rt_acr_dio_reap_child", job, pid, wst, -1],
                ['if', ['>', out_buf, 0], ['sys-void', munmap, out_buf, out_cap]],
                ['if', ['>', err_buf, 0], ['sys-void', munmap, err_buf, err_cap]],
                [store, i64, ['i64->ptr', job], 88, ['if', ['==', grow_rc, -2], 2, 1]],
                [ret]
            ]
        ],
        [store, i64, ['i64->ptr', wst], 0, 0],
        [call, "rt_acr_dio_reap_child", job, pid, wst, -1],
        [
            'let*',
            [
                [status, i64, ['and', [sext, i64, [load, i32, ['i64->ptr', wst], 0]], 65535]],
                [sig, i64, ['and', status, 127]],
                [code, i64, ['if', ['==', sig, 0], ['and', [shr, status, 8], 255], ['-', 0, sig]]]
            ],
            [store, i64, ['i64->ptr', job], 56, code],
            [store, i64, ['i64->ptr', job], 64, out_buf],
            [store, i64, ['i64->ptr', job], 72, out_used],
            [store, i64, ['i64->ptr', job], 80, out_cap],
            [store, i64, ['i64->ptr', job], 88, 0],
            [store, i64, ['i64->ptr', job], 96, err_buf],
            [store, i64, ['i64->ptr', job], 104, err_used],
            [store, i64, ['i64->ptr', job], 112, err_cap]
        ]
    ].

%% Emit the sys-exec worker path with capture in the original parent scope.
% local
xa_acr_dio_pool_exec() ->
    [[routine, "rt_acr_dio_exec_sys_exec", [[job, i64]], '->', nil, [attrs, noguard], ['let*', [[av_buf, i64, [load, i64, ['i64->ptr', job], 24]], [in_buf, i64, [load, i64, ['i64->ptr', job], 32]], [sin_len, i64, [load, i64, ['i64->ptr', job], 40]], [sb_rem, i64, [load, i64, ['i64->ptr', job], 48]], [p1, i64, ['ptr->i64', [alloca, 8]]], [p2, i64, ['ptr->i64', [alloca, 8]]], [p3, i64, ['ptr->i64', [alloca, 8]]], [r1, i64, [sys, pipe2, p1, 524288]]], ['if', ['<', r1, 0], [progn, [store, i64, ['i64->ptr', job], 88, 1], [ret]]], ['let', [[r2, i64, [sys, pipe2, p2, 524288]]], ['if', ['<', r2, 0], [progn, ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]], ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]], [store, i64, ['i64->ptr', job], 88, 1], [ret]]]], ['let', [[r3, i64, [sys, pipe2, p3, 524288]]], ['if', ['<', r3, 0], [progn, ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]], ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]], ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p2], 0]]], ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p2], 4]]], [store, i64, ['i64->ptr', job], 88, 1], [ret]]]], ['let*', [[in_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]], [in_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]], [out_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p2], 0]]], [out_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p2], 4]]], [err_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p3], 0]]], [err_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p3], 4]]], [pid, i64, [sys, clone, 17, 0, 0, 0, 0]]], [impl, [darwin, ['let', [[cmd0, i64, [load, i64, ['i64->ptr', av_buf], 0]]], ['set!', pid, [call, "rt_pal_spawn_exec_search", cmd0, av_buf, 0, in_rd, out_wr, err_wr]], ['if', ['!=', [call, "rt_w1s_exec_fail_p", pid], 0], [progn, ['call-void', "rt_acr_dio_exec_fail_job", job, cmd0, in_rd, in_wr, out_rd, out_wr, err_rd, err_wr], [ret]]]]], [portable]], ['if', ['<', pid, 0], [progn, ['sys-void', close, in_rd], ['sys-void', close, in_wr], ['sys-void', close, out_rd], ['sys-void', close, out_wr], ['sys-void', close, err_rd], ['sys-void', close, err_wr], [store, i64, ['i64->ptr', job], 88, 1], [ret]]], ['if', ['==', pid, 0], ['let', [[cmd0, i64, [load, i64, ['i64->ptr', av_buf], 0]], [envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]], [pbuf, i64, ['ptr->i64', [alloca, 512]]]], ['call-void', "rt_w1s_sig_dfl_child"], ['if', ['!=', in_rd, 0], ['sys-void', dup3, in_rd, 0, 0], ['sys-void', fcntl, 0, 2, 0]], ['if', ['!=', out_wr, 1], ['sys-void', dup3, out_wr, 1, 0], ['sys-void', fcntl, 1, 2, 0]], ['if', ['!=', err_wr, 2], ['sys-void', dup3, err_wr, 2, 0], ['sys-void', fcntl, 2, 2, 0]], ['call-void', "rt_w1s_close_gt2", in_rd], ['call-void', "rt_w1s_close_gt2", in_wr], ['call-void', "rt_w1s_close_gt2", out_rd], ['call-void', "rt_w1s_close_gt2", out_wr], ['call-void', "rt_w1s_close_gt2", err_rd], ['call-void', "rt_w1s_close_gt2", err_wr], ['let', [[has_slash, i64, 0], [clen, i64, 0]], [while, ['and', ['<', clen, 480], ['!=', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 0]], ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 47], ['set!', has_slash, 1]], ['set!', clen, ['+', clen, 1]]], ['if', ['!=', has_slash, 0], ['sys-void', execve, cmd0, av_buf, envp], ['if', ['>', clen, 0], [progn, ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_usrbin"], cmd0, pbuf, av_buf, envp], ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_bin"], cmd0, pbuf, av_buf, envp], ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_usrlocbin"], cmd0, pbuf, av_buf, envp]]]], ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_sexec_pre"]], ['call-void', "rt_write_all", 2, cmd0, clen], ['if', ['!=', has_slash, 0], ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_sexec_post2"]], ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_sexec_post"]]], ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_nl"]], ['sys-void', exit_group, 127]]]], [call, "rt_acr_dio_publish_child", job, pid], ['sys-void', close, in_rd], ['sys-void', close, out_wr], ['sys-void', close, err_wr], xa_acr_dio_exec_capture()]]]].

%% Emit child PID publication, cancellation checks, and reaping.
% local
xa_acr_dio_pool_child_state() ->
    [
        [
            routine,
            "rt_acr_dio_publish_child",
            [[job, i64], [pid, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[act, i64, [load, i64, ['i64->ptr', job], 8]], [mlk, i64, ['+', act, 64]], [marked, i64, 0]],
                ['call-void', "rt_spin_lock", mlk],
                ['store-rel', i64, ['i64->ptr', job], 120, pid],
                ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], ['set!', marked, 1]],
                ['call-void', "rt_spin_unlock", mlk],
                ['if', ['!=', marked, 0], ['sys-void', kill, pid, 9]],
                [ret, marked]
            ]
        ],
        [
            routine,
            "rt_acr_dio_cancelled",
            [[job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[act, i64, [load, i64, ['i64->ptr', job], 8]]],
                ['if', ['==', act, 0], [ret, 0]],
                [ret, ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], 1, 0]]
            ]
        ],
        [
            routine,
            "rt_acr_dio_unpublish_child",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['store-rel', i64, ['i64->ptr', job], 120, -1],
            [
                'let',
                [[act, i64, [load, i64, ['i64->ptr', job], 8]]],
                [
                    'if',
                    ['!=', act, 0],
                    [
                        'let',
                        [[mlk, i64, ['+', act, 64]]],
                        ['call-void', "rt_spin_lock", mlk],
                        ['call-void', "rt_spin_unlock", mlk]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_reap_child",
            [[job, i64], [pid, i64], [wst, i64], [slot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[si, i64, ['ptr->i64', [alloca, 128]]], [wrc, i64, 0]],
                [
                    impl,
                    [
                        apple,
                        [store, i32, ['i64->ptr', si], 0, [trunc, i32, 0]],
                        [store, i32, ['i64->ptr', si], 12, [trunc, i32, 0]],
                        [
                            'let',
                            [[nh, i64, [call, "rt_pal_waitid_exited_nowait_nohang", pid, si]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', nh, -4],
                                    ['and', ['==', nh, 0], ['==', [load, i32, ['i64->ptr', si], 12], [trunc, i32, 0]]]
                                ],
                                [
                                    'let',
                                    [[scnt, i64, ['sym-addr', "acr_dio_slow"]]],
                                    [xadd, i64, ['i64->ptr', scnt], 0, 1],
                                    ['call-void', "rt_acr_dio_blocked_maybe_grow"],
                                    [while, ['==', [call, "rt_pal_waitid_exited_nowait", pid, si], -4], ['set!', pid, pid]],
                                    [xadd, i64, ['i64->ptr', scnt], 0, -1]
                                ]
                            ]
                        ]
                    ],
                    [
                        portable,
                        [store, i32, ['i64->ptr', si], 0, [trunc, i32, 0]],
                        [
                            'let',
                            [[nh, i64, [sys, waitid, 1, pid, si, 16777221, 0]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', nh, -4],
                                    ['and', ['==', nh, 0], ['==', [load, i32, ['i64->ptr', si], 0], [trunc, i32, 0]]]
                                ],
                                [
                                    'let',
                                    [[scnt, i64, ['sym-addr', "acr_dio_slow"]]],
                                    [xadd, i64, ['i64->ptr', scnt], 0, 1],
                                    ['call-void', "rt_acr_dio_blocked_maybe_grow"],
                                    [while, ['==', [sys, waitid, 1, pid, si, 16777220, 0], -4], ['set!', pid, pid]],
                                    [xadd, i64, ['i64->ptr', scnt], 0, -1]
                                ]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_dio_unpublish_child", job],
                [
                    'if',
                    ['>=', slot, 0],
                    [
                        'let',
                        [
                            [ref_addr, i64, ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot, 3]]],
                            [ts, i64, ['ptr->i64', [alloca, 16]]]
                        ],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 1000000],
                        [while, ['>', ['load-acq', i64, ['i64->ptr', ref_addr], 0], 0], ['sys-void', nanosleep, ts, 0]]
                    ]
                ],
                [while, ['==', 1, 1], ['set!', wrc, [sys, wait4, pid, wst, 0, 0]], ['if', ['!=', wrc, -4], [break]]],
                [ret, wrc]
            ]
        ]
    ].

%% Emit the worker-side proc-spawn operation.
% local
xa_acr_dio_pool_proc_spawn() ->
    [[routine, "rt_acr_dio_exec_proc_spawn", [[job, i64]], '->', nil, [attrs, noguard], [
        'let',
        [
            [av_buf, i64, [load, i64, ['i64->ptr', job], 24]],
            [slot_idx, i64, -1],
            [handle_i, i64, 0],
            [tab, i64, ['sym-addr', "rt_proc_tab"]]
        ],
        ['call-void', "rt_w1s_proc_lock"],
        [
            'let',
            [[i, i64, 0]],
            [
                while,
                ['<', i, 64],
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['+', tab, [shl, i, 5]]], 0], 0],
                    [progn, ['set!', slot_idx, i], [break]]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ],
        [
            'if',
            ['<', slot_idx, 0],
            [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 4], [ret]]
        ],
        [
            'let*',
            [[gp, ptr, ['i64->ptr', ['sym-addr', "rt_proc_generation"]]], [gen, i64, [load, i64, gp, 0]]],
            [
                'if',
                ['u>=', gen, 281474976710655],
                [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 4], [ret]]
            ],
            ['set!', gen, ['+', gen, 1]],
            [store, i64, gp, 0, gen],
            ['set!', handle_i, ['or', [shl, gen, 6], slot_idx]],
            [
                'let',
                [[sp, ptr, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]]]],
                [store, i64, sp, 0, -1],
                [store, i64, sp, 8, 0],
                [store, i64, sp, 16, -1],
                [store, i64, sp, 24, -1]
            ]
        ],
        ['call-void', "rt_w1s_proc_unlock"],
        [
            'let*',
            [
                [p_in, i64, ['ptr->i64', [alloca, 8]]],
                [p_out, i64, ['ptr->i64', [alloca, 8]]],
                [r1, i64, [sys, pipe2, p_in, 524288]]
            ],
            [
                'if',
                ['<', r1, 0],
                [
                    progn,
                    ['call-void', "rt_w1s_proc_lock"],
                    [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                    ['call-void', "rt_w1s_proc_unlock"],
                    [store, i64, ['i64->ptr', job], 88, 1],
                    [ret]
                ]
            ],
            [
                'let',
                [[r2, i64, [sys, pipe2, p_out, 524288]]],
                [
                    'if',
                    ['<', r2, 0],
                    [
                        progn,
                        ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p_in], 0]]],
                        ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p_in], 4]]],
                        ['call-void', "rt_w1s_proc_lock"],
                        [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                        ['call-void', "rt_w1s_proc_unlock"],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [in_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p_in], 0]]],
                    [in_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p_in], 4]]],
                    [out_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p_out], 0]]],
                    [out_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p_out], 4]]],
                    [pid, i64, [sys, clone, 17, 0, 0, 0, 0]]
                ],
                [
                    impl,
                    [
                        darwin,
                        [
                            'set!',
                            pid,
                            [
                                call,
                                "rt_pal_spawn_exec_search",
                                [load, i64, ['i64->ptr', av_buf], 0],
                                av_buf,
                                0,
                                in_rd,
                                out_wr,
                                -1
                            ]
                        ]
                    ],
                    [portable]
                ],
                [
                    'if',
                    ['<', pid, 0],
                    [
                        progn,
                        ['sys-void', close, in_rd],
                        ['sys-void', close, in_wr],
                        ['sys-void', close, out_rd],
                        ['sys-void', close, out_wr],
                        ['call-void', "rt_w1s_proc_lock"],
                        [store, i64, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]], 0, 0],
                        ['call-void', "rt_w1s_proc_unlock"],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', pid, 0],
                    [
                        'let',
                        [
                            [cmd0, i64, [load, i64, ['i64->ptr', av_buf], 0]],
                            [envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]],
                            [pbuf, i64, ['ptr->i64', [alloca, 512]]]
                        ],
                        ['call-void', "rt_w1s_sig_dfl_child"],
                        ['if', ['==', in_rd, 0], ['sys-void', fcntl, 0, 2, 0], ['sys-void', dup3, in_rd, 0, 0]],
                        ['if', ['==', out_wr, 1], ['sys-void', fcntl, 1, 2, 0], ['sys-void', dup3, out_wr, 1, 0]],
                        ['call-void', "rt_w1s_close_gt2", in_rd],
                        ['call-void', "rt_w1s_close_gt2", in_wr],
                        ['call-void', "rt_w1s_close_gt2", out_rd],
                        ['call-void', "rt_w1s_close_gt2", out_wr],
                        [
                            'let',
                            [[has_slash, i64, 0], [clen, i64, 0]],
                            [
                                while,
                                ['and', ['<', clen, 480], ['!=', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 0]],
                                ['if', ['==', [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]], 47], ['set!', has_slash, 1]],
                                ['set!', clen, ['+', clen, 1]]
                            ],
                            [
                                'if',
                                ['!=', has_slash, 0],
                                ['sys-void', execve, cmd0, av_buf, envp],
                                [
                                    'if',
                                    ['>', clen, 0],
                                    [
                                        progn,
                                        ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_usrbin"], cmd0, pbuf, av_buf, envp],
                                        ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_bin"], cmd0, pbuf, av_buf, envp],
                                        ['call-void', "rt_w1s_exec_try_pfx", [data, "acr_d_dio_usrlocbin"], cmd0, pbuf, av_buf, envp]
                                    ]
                                ]
                            ],
                            ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_pspawn_pre"]],
                            ['call-void', "rt_write_all", 2, cmd0, clen],
                            [
                                'if',
                                ['!=', has_slash, 0],
                                ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_sexec_post2"]],
                                ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_sexec_post"]]
                            ],
                            ['call-void', "rt_write_cstr", 2, [data, "acr_d_dio_nl"]],
                            ['sys-void', exit_group, 127]
                        ]
                    ]
                ],
                ['sys-void', close, in_rd],
                ['sys-void', close, out_wr],
                ['sys-void', fcntl, in_wr, 4, 2048],
                ['sys-void', fcntl, out_rd, 4, 2048],
                ['call-void', "rt_w1s_proc_lock"],
                [
                    'let',
                    [[sp, ptr, ['i64->ptr', ['+', tab, [shl, slot_idx, 5]]]]],
                    [store, i64, sp, 8, pid],
                    [store, i64, sp, 16, in_wr],
                    [store, i64, sp, 24, out_rd],
                    [store, i64, sp, 0, handle_i],
                    [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot_idx, 3]]], 0, 1]
                ],
                ['call-void', "rt_w1s_proc_unlock"],
                [call, "rt_acr_dio_publish_child", job, pid],
                ['call-void', "rt_acr_dio_unpublish_child", job],
                [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot_idx, 3]]], 0, -1],
                [store, i64, ['i64->ptr', job], 56, handle_i],
                [store, i64, ['i64->ptr', job], 88, 0],
                [
                    'if',
                    ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                    [
                        progn,
                        ['call-void', "rt_acr_dio_cancel_proc", job, handle_i],
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 88, 6]
                    ]
                ]
            ]
        ]
    ]]].

%% Emit worker operations that read and write subprocess pipes.
% local
xa_acr_dio_pool_proc_pipes() ->
    [
        [
            routine,
            "rt_acr_dio_exec_proc_write",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [hi, i64, [load, i64, ['i64->ptr', job], 24]],
                    [dbuf, i64, [load, i64, ['i64->ptr', job], 32]],
                    [dlen, i64, [load, i64, ['i64->ptr', job], 40]],
                    [slot, i64, ['and', hi, 63]],
                    [sp_i, i64, ['+', ['sym-addr', "rt_proc_tab"], [shl, slot, 5]]]
                ],
                [
                    'if',
                    ['<', dlen, 0],
                    [
                        progn,
                        ['call-void', "rt_w1s_proc_lock"],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', sp_i], 0], hi],
                            [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 5], [ret]]
                        ],
                        [
                            'let',
                            [[old_fd, i64, [load, i64, ['i64->ptr', sp_i], 16]]],
                            [store, i64, ['i64->ptr', sp_i], 16, -1],
                            ['call-void', "rt_w1s_proc_unlock"],
                            ['if', ['>=', old_fd, 0], ['sys-void', close, old_fd]],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            [ret]
                        ]
                    ]
                ],
                ['call-void', "rt_w1s_proc_lock"],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', sp_i], 0], hi],
                    [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 5], [ret]]
                ],
                [
                    'let',
                    [[fd, i64, [load, i64, ['i64->ptr', sp_i], 16]], [pid, i64, [load, i64, ['i64->ptr', sp_i], 8]]],
                    [
                        'if',
                        ['<', fd, 0],
                        [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                    ],
                    [
                        'let',
                        [[dupfd, i64, [sys, fcntl, fd, 1030, 0]]],
                        [
                            'if',
                            ['<', dupfd, 0],
                            [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                        ],
                        [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot, 3]]], 0, 1],
                        ['call-void', "rt_w1s_proc_unlock"],
                        [call, "rt_acr_dio_publish_child", job, pid],
                        [
                            'let',
                            [[rc, i64, [call, "rt_acr_dio_write_all", dupfd, dbuf, dlen, job]]],
                            ['sys-void', close, dupfd],
                            ['call-void', "rt_acr_dio_unpublish_child", job],
                            [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot, 3]]], 0, -1],
                            [store, i64, ['i64->ptr', job], 88, ['if', ['<', rc, 0], 1, 0]],
                            [
                                'if',
                                ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                                [
                                    progn,
                                    ['call-void', "rt_acr_dio_cancel_proc", job, hi],
                                    [store, i64, ['i64->ptr', job], 56, 0],
                                    [store, i64, ['i64->ptr', job], 88, 6]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_exec_proc_read_line",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [hi, i64, [load, i64, ['i64->ptr', job], 24]],
                    [sb_rem, i64, [load, i64, ['i64->ptr', job], 32]],
                    [slot, i64, ['and', hi, 63]],
                    [sp_i, i64, ['+', ['sym-addr', "rt_proc_tab"], [shl, slot, 5]]]
                ],
                ['call-void', "rt_w1s_proc_lock"],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', sp_i], 0], hi],
                    [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 5], [ret]]
                ],
                [
                    'let',
                    [[fd, i64, [load, i64, ['i64->ptr', sp_i], 24]], [pid, i64, [load, i64, ['i64->ptr', sp_i], 8]]],
                    [
                        'if',
                        ['<', fd, 0],
                        [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                    ],
                    [
                        'if',
                        ['!=', [shr, fd, 32], 0],
                        [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 3], [ret]]
                    ],
                    [
                        'let',
                        [[dupfd, i64, [sys, fcntl, fd, 1030, 0]]],
                        [
                            'if',
                            ['<', dupfd, 0],
                            [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                        ],
                        [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot, 3]]], 0, 1],
                        ['call-void', "rt_w1s_proc_unlock"],
                        [call, "rt_acr_dio_publish_child", job, pid],
                        ['call-void', "rt_acr_dio_fd_read_line", dupfd, hi, sb_rem, job],
                        ['sys-void', close, dupfd],
                        ['call-void', "rt_acr_dio_unpublish_child", job],
                        [xadd, i64, ['i64->ptr', ['+', ['sym-addr', "acr_dio_proc_refs"], [shl, slot, 3]]], 0, -1],
                        [
                            'if',
                            ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', job], 88], 0],
                                    [
                                        'let',
                                        [[rbuf, i64, [load, i64, ['i64->ptr', job], 56]], [rcap, i64, [load, i64, ['i64->ptr', job], 72]]],
                                        ['if', ['and', ['!=', rbuf, 0], ['>', rcap, 0]], ['sys-void', munmap, rbuf, rcap]]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', job], 56, 0],
                                [store, i64, ['i64->ptr', job], 64, 0],
                                [store, i64, ['i64->ptr', job], 72, 0],
                                [store, i64, ['i64->ptr', job], 80, 0],
                                ['call-void', "rt_acr_dio_cancel_proc", job, hi],
                                [store, i64, ['i64->ptr', job], 88, 6]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit shared write helpers, termination, and the proc-wait operation.
% local
xa_acr_dio_pool_proc_wait() ->
    [
        [
            routine,
            "rt_acr_dio_write_nonblock",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[off, i64, 0]],
                [
                    while,
                    ['<', off, n],
                    [
                        'let',
                        [[rc, i64, [sys, write, fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['==', rc, -11], [ret, 1, off]],
                        ['if', ['<=', rc, 0], [ret, -1, off]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, 0, off]
            ]
        ],
        [
            routine,
            "rt_acr_dio_write_all",
            [[fd, i64], [buf, i64], [n, i64], [job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[off, i64, 0]],
                [
                    while,
                    ['<', off, n],
                    ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [ret, -1]],
                    [
                        'let',
                        [[rc, i64, [sys, write, fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [progn, ['if', ['==', [call, "rt_acr_dio_wait_fd", fd, 4, job], 0], [ret, -1]], [continue]]
                        ],
                        ['if', ['<=', rc, 0], [ret, -1]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_dio_cancel_proc",
            [[job, i64], [hi, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [a0, i64, [load, i64, ['i64->ptr', job], 24]],
                    [r0, i64, [load, i64, ['i64->ptr', job], 56]],
                    [e0, i64, [load, i64, ['i64->ptr', job], 88]]
                ],
                [store, i64, ['i64->ptr', job], 24, hi],
                ['call-void', "rt_acr_dio_exec_proc_wait", job],
                [store, i64, ['i64->ptr', job], 24, a0],
                [store, i64, ['i64->ptr', job], 56, r0],
                [store, i64, ['i64->ptr', job], 88, e0]
            ]
        ],
        [
            routine,
            "rt_acr_dio_exec_proc_wait",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [hi, i64, [load, i64, ['i64->ptr', job], 24]],
                    [slot, i64, ['and', hi, 63]],
                    [sp_i, i64, ['+', ['sym-addr', "rt_proc_tab"], [shl, slot, 5]]]
                ],
                ['call-void', "rt_w1s_proc_lock"],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', sp_i], 0], hi],
                    [progn, ['call-void', "rt_w1s_proc_unlock"], [store, i64, ['i64->ptr', job], 88, 5], [ret]]
                ],
                [
                    'let*',
                    [
                        [pid, i64, [load, i64, ['i64->ptr', sp_i], 8]],
                        [in_w, i64, [load, i64, ['i64->ptr', sp_i], 16]],
                        [out_raw, i64, [load, i64, ['i64->ptr', sp_i], 24]],
                        [out_r, i64, ['if', ['<', out_raw, 0], -1, ['and', out_raw, 2147483647]]]
                    ],
                    [store, i64, ['i64->ptr', sp_i], 0, -1],
                    [store, i64, ['i64->ptr', sp_i], 8, 0],
                    [store, i64, ['i64->ptr', sp_i], 16, -1],
                    [store, i64, ['i64->ptr', sp_i], 24, -1],
                    ['call-void', "rt_w1s_proc_unlock"],
                    [call, "rt_acr_dio_publish_child", job, pid],
                    ['if', ['>=', in_w, 0], ['sys-void', close, in_w]],
                    [
                        'if',
                        ['>=', out_r, 0],
                        [
                            'let',
                            [[dbuf, i64, ['ptr->i64', [alloca, 2048]]]],
                            [
                                while,
                                ['==', 1, 1],
                                ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [break]],
                                [
                                    'let',
                                    [[rc, i64, [sys, read, out_r, dbuf, 2048]]],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['==', rc, -11],
                                        [progn, ['if', ['==', [call, "rt_acr_dio_wait_fd", out_r, 1, job], 0], [break]], [continue]]
                                    ],
                                    ['if', ['<=', rc, 0], [break]]
                                ]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[wst, i64, ['ptr->i64', [alloca, 8]]], [wrc, i64, 0]],
                        [store, i64, ['i64->ptr', wst], 0, 0],
                        ['set!', wrc, [call, "rt_acr_dio_reap_child", job, pid, wst, slot]],
                        ['if', ['>=', out_r, 0], ['sys-void', close, out_r]],
                        ['call-void', "rt_w1s_proc_lock"],
                        [store, i64, ['i64->ptr', sp_i], 0, 0],
                        ['call-void', "rt_w1s_proc_unlock"],
                        ['if', ['<', wrc, 0], [progn, [store, i64, ['i64->ptr', job], 88, 1], [ret]]],
                        [
                            'let*',
                            [
                                [status, i64, ['and', [sext, i64, [load, i32, ['i64->ptr', wst], 0]], 65535]],
                                [sig, i64, ['and', status, 127]],
                                [code, i64, ['if', ['==', sig, 0], ['and', [shr, status, 8], 255], ['+', 128, sig]]]
                            ],
                            [store, i64, ['i64->ptr', job], 56, code],
                            [store, i64, ['i64->ptr', job], 88, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit slow-lane stream writes and cooperative queue yielding.
% local
xa_acr_dio_pool_write_slow() ->
    [
        [
            routine,
            "rt_acr_dio_exec_write_slow",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [fd, i64, [load, i64, ['i64->ptr', job], 24]],
                    [buf, i64, [load, i64, ['i64->ptr', job], 32]],
                    [n, i64, [load, i64, ['i64->ptr', job], 40]],
                    [mflags, i64, [load, i64, ['i64->ptr', job], 48]],
                    [cpath, i64, [load, i64, ['i64->ptr', job], 96]],
                    [oflags, i64, [load, i64, ['i64->ptr', job], 104]],
                    [mode, i64, ['and', mflags, 4095]],
                    [scnt, i64, ['sym-addr', "acr_dio_slow"]],
                    [qcnt, i64, ['sym-addr', "acr_dio_queued"]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]],
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [blocked, i64, 0],
                    [off, i64, 0]
                ],
                [
                    while,
                    ['<', fd, 0],
                    [
                        'if',
                        ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                        [
                            progn,
                            ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                            [store, i64, ['i64->ptr', job], 88, 1],
                            [ret]
                        ]
                    ],
                    [
                        'let',
                        [[ofd, i64, [sys, openat, -100, cpath, oflags, mode]]],
                        ['if', ['>=', ofd, 0], [progn, ['set!', fd, ofd], [break]]],
                        ['if', ['==', ofd, -4], [continue]],
                        [
                            'if',
                            ['!=', ofd, -6],
                            [
                                progn,
                                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                [store, i64, ['i64->ptr', job], 88, 1],
                                [ret]
                            ]
                        ],
                        ['if', ['==', blocked, 0], [progn, ['set!', blocked, 1], [xadd, i64, ['i64->ptr', scnt], 0, 1]]],
                        ['call-void', "rt_acr_dio_blocked_maybe_grow"],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 20000000],
                        ['sys-void', nanosleep, ts, 0],
                        [
                            'if',
                            ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                            [
                                progn,
                                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                [store, i64, ['i64->ptr', job], 88, 1],
                                [ret]
                            ]
                        ],
                        [
                            'if',
                            ['>', ['load-acq', i64, ['i64->ptr', qcnt], 0], 0],
                            [
                                'let',
                                [[ofd2, i64, [sys, openat, -100, cpath, oflags, mode]]],
                                ['if', ['>=', ofd2, 0], [progn, ['set!', fd, ofd2], [break]]],
                                [
                                    'if',
                                    ['and', ['!=', ofd2, -6], ['!=', ofd2, -4]],
                                    [
                                        progn,
                                        ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                        [store, i64, ['i64->ptr', job], 88, 1],
                                        [ret]
                                    ]
                                ],
                                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                [store, i64, ['i64->ptr', job], 56, -1],
                                [store, i64, ['i64->ptr', job], 64, 0],
                                [store, i64, ['i64->ptr', job], 88, 8],
                                [ret]
                            ]
                        ]
                    ]
                ],
                [
                    while,
                    ['<', off, n],
                    [
                        'if',
                        ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                        [
                            progn,
                            ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                            ['sys-void', close, fd],
                            [store, i64, ['i64->ptr', job], 88, 1],
                            [ret]
                        ]
                    ],
                    [
                        'let',
                        [[rc, i64, [sys, write, fd, ['+', buf, off], ['-', n, off]]]],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [
                                progn,
                                [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, fd]],
                                [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, 4]],
                                [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                                [store, i64, ['i64->ptr', ts], 0, 0],
                                [store, i64, ['i64->ptr', ts], 8, 20000000],
                                [
                                    'let',
                                    [[prc, i64, [sys, ppoll, pfd, 1, ts, 0, 8]]],
                                    ['if', ['>', prc, 0], [continue]],
                                    [
                                        'if',
                                        ['==', prc, 0],
                                        [
                                            progn,
                                            ['if', ['==', blocked, 0], [progn, ['set!', blocked, 1], [xadd, i64, ['i64->ptr', scnt], 0, 1]]],
                                            ['call-void', "rt_acr_dio_blocked_maybe_grow"],
                                            [
                                                'if',
                                                ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                                                [
                                                    progn,
                                                    ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                                    ['sys-void', close, fd],
                                                    [store, i64, ['i64->ptr', job], 88, 1],
                                                    [ret]
                                                ]
                                            ],
                                            [
                                                'if',
                                                ['>', ['load-acq', i64, ['i64->ptr', qcnt], 0], 0],
                                                [
                                                    progn,
                                                    ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                                    [store, i64, ['i64->ptr', job], 56, fd],
                                                    [store, i64, ['i64->ptr', job], 64, off],
                                                    [store, i64, ['i64->ptr', job], 88, 8],
                                                    [ret]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [continue]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<=', rc, 0],
                            [
                                progn,
                                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                                ['sys-void', close, fd],
                                [store, i64, ['i64->ptr', job], 88, 1],
                                [ret]
                            ]
                        ],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                [
                    'if',
                    ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                    [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                ],
                ['if', ['!=', ['and', mflags, 65536], 0], ['sys-void', fchmod, fd, mode]],
                ['sys-void', close, fd],
                [store, i64, ['i64->ptr', job], 88, 0]
            ]
        ]
    ].

%% Emit dispatch for regular-file reads and their stream handoff.
% local
xa_acr_dio_dispatch_read() ->
    [
        [
            'if',
            ['==', op, 1],
            [
                'let*',
                [
                    [sb, i64, arg3],
                    [oflags, i64, ['or', 526336, ['if', ['==', sb, 2], nofollow, 0]]],
                    [fd, i64, [sys, openat, -100, arg0, oflags, 0]]
                ],
                ['if', ['<', fd, 0], [progn, [store, i64, ['i64->ptr', job], 88, 1], [ret]]],
                [
                    'let*',
                    [
                        [st_i, i64, ['ptr->i64', [alloca, 48]]],
                        [src, i64, [call, "rt_acr_dio_stat_fd", fd, st_i]],
                        [mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]],
                        [fsize, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 8]]]
                    ],
                    [
                        'if',
                        ['or', ['<', src, 0], ['==', ['and', mode, 61440], 16384]],
                        [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                    ],
                    [
                        'if',
                        ['!=', ['and', mode, 61440], 32768],
                        [
                            progn,
                            [
                                'if',
                                ['or', ['==', sb, 2], ['!=', [call, "rt_acr_dio_cancelled", job], 0]],
                                [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                            ],
                            [store, i64, ['i64->ptr', job], 56, fd],
                            [store, i64, ['i64->ptr', job], 64, 0],
                            [store, i64, ['i64->ptr', job], 72, 0],
                            [store, i64, ['i64->ptr', job], 88, 7],
                            [ret]
                        ]
                    ],
                    [
                        'if',
                        ['==', fsize, 0],
                        [
                            progn,
                            [
                                'if',
                                ['==', sb, 2],
                                [
                                    progn,
                                    ['sys-void', close, fd],
                                    [store, i64, ['i64->ptr', job], 56, 0],
                                    [store, i64, ['i64->ptr', job], 64, 0],
                                    [store, i64, ['i64->ptr', job], 72, 0],
                                    [store, i64, ['i64->ptr', job], 88, 0],
                                    [ret]
                                ]
                            ],
                            [
                                'let-mv',
                                [[b, i64], [n, i64], [c, i64], [e, i64]],
                                [call, "rt_acr_dio_read_stream", fd, arg1],
                                ['sys-void', close, fd],
                                [store, i64, ['i64->ptr', job], 56, b],
                                [store, i64, ['i64->ptr', job], 64, n],
                                [store, i64, ['i64->ptr', job], 72, c],
                                [store, i64, ['i64->ptr', job], 88, e],
                                [ret]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['u>', fsize, 268435456],
                        [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                    ],
                    [
                        'if',
                        ['and', ['<=', fsize, 4096], ['!=', arg1, 0]],
                        [
                            'let',
                            [[off, i64, 0]],
                            [
                                while,
                                ['<', off, fsize],
                                [
                                    'let',
                                    [[rc, i64, [sys, read, fd, ['+', arg1, off], ['-', fsize, off]]]],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['<', rc, 0],
                                        [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                                    ],
                                    ['if', ['==', rc, 0], [break]],
                                    ['set!', off, ['+', off, rc]]
                                ]
                            ],
                            ['sys-void', close, fd],
                            [store, i64, ['i64->ptr', job], 56, arg1],
                            [store, i64, ['i64->ptr', job], 64, off],
                            [store, i64, ['i64->ptr', job], 72, 0],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            [ret]
                        ]
                    ],
                    [
                        'let*',
                        [[cap, i64, ['and', ['+', fsize, 4095], -4096]], [buf, i64, [sys, mmap, 0, cap, 3, 34, -1, 0]]],
                        [
                            'if',
                            ['or', ['<=', buf, 0], ['u>', buf, -4096]],
                            [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                        ],
                        [
                            'let',
                            [[off, i64, 0]],
                            [
                                while,
                                ['<', off, fsize],
                                [
                                    'let',
                                    [[rc, i64, [sys, read, fd, ['+', buf, off], ['-', fsize, off]]]],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['<', rc, 0],
                                        [
                                            progn,
                                            ['sys-void', munmap, buf, cap],
                                            ['sys-void', close, fd],
                                            [store, i64, ['i64->ptr', job], 88, 1],
                                            [ret]
                                        ]
                                    ],
                                    ['if', ['==', rc, 0], [break]],
                                    ['set!', off, ['+', off, rc]]
                                ]
                            ],
                            ['sys-void', close, fd],
                            [store, i64, ['i64->ptr', job], 56, buf],
                            [store, i64, ['i64->ptr', job], 64, off],
                            [store, i64, ['i64->ptr', job], 72, cap],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            [ret]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit dispatch for writes, appends, and bytes-write-file.
% local
xa_acr_dio_dispatch_write() ->
    [
        [
            'if',
            ['or', ['==', op, 2], ['==', op, 3]],
            [
                'let*',
                [
                    [sb, i64, arg3],
                    [base_fl, i64, ['if', ['==', op, 2], 526913, 527425]],
                    [oflags, i64, ['or', base_fl, ['if', ['or', ['==', op, 3], ['==', sb, 2]], nofollow, 0]]],
                    [fd, i64, [sys, openat, -100, arg0, oflags, 420]]
                ],
                [
                    'if',
                    ['<', fd, 0],
                    [
                        progn,
                        [
                            'if',
                            ['and', ['==', fd, -6], ['!=', sb, 2], ['==', [call, "rt_acr_dio_cancelled", job], 0]],
                            [
                                'let*',
                                [
                                    [st_i, i64, ['ptr->i64', [alloca, 48]]],
                                    [src, i64, [call, "rt_acr_dio_stat_path", arg0, st_i]],
                                    [mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]]
                                ],
                                [
                                    'if',
                                    ['and', ['>=', src, 0], ['==', ['and', mode, 61440], 4096]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', job], 56, -1],
                                        [store, i64, ['i64->ptr', job], 64, 0],
                                        [store, i64, ['i64->ptr', job], 104, ['and', oflags, -65]],
                                        [store, i64, ['i64->ptr', job], 88, 7],
                                        [ret]
                                    ]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [st_i, i64, ['ptr->i64', [alloca, 48]]],
                            [src, i64, [call, "rt_acr_dio_stat_fd", fd, st_i]],
                            [mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<', src, 0], ['!=', ['and', mode, 61440], 32768]],
                            [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                        ]
                    ]
                ],
                [
                    'let-mv',
                    [[wst, i64], [woff, i64]],
                    [call, "rt_acr_dio_write_nonblock", fd, arg1, arg2],
                    [
                        'if',
                        ['==', wst, 1],
                        [
                            progn,
                            [
                                'if',
                                ['or', ['==', sb, 2], ['!=', [call, "rt_acr_dio_cancelled", job], 0]],
                                [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                            ],
                            [store, i64, ['i64->ptr', job], 56, fd],
                            [store, i64, ['i64->ptr', job], 64, woff],
                            [store, i64, ['i64->ptr', job], 104, ['and', oflags, -65]],
                            [store, i64, ['i64->ptr', job], 88, 7],
                            [ret]
                        ]
                    ],
                    ['sys-void', close, fd],
                    [store, i64, ['i64->ptr', job], 88, ['if', ['<', wst, 0], 1, 0]],
                    [ret]
                ]
            ]
        ],
        [
            'if',
            ['==', op, 4],
            [
                'let*',
                [
                    [m, i64, ['and', arg3, 4095]],
                    [sb, i64, [sar, arg3, 16]],
                    [oflags, i64, ['or', 526913, ['if', ['==', sb, 2], nofollow, 0]]],
                    [fd, i64, [sys, openat, -100, arg0, oflags, m]]
                ],
                [
                    'if',
                    ['<', fd, 0],
                    [
                        progn,
                        [
                            'if',
                            ['and', ['==', fd, -6], ['!=', sb, 2], ['==', [call, "rt_acr_dio_cancelled", job], 0]],
                            [
                                'let*',
                                [
                                    [st_i, i64, ['ptr->i64', [alloca, 48]]],
                                    [src, i64, [call, "rt_acr_dio_stat_path", arg0, st_i]],
                                    [st_mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]]
                                ],
                                [
                                    'if',
                                    ['and', ['>=', src, 0], ['==', ['and', st_mode, 61440], 4096]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', job], 56, -1],
                                        [store, i64, ['i64->ptr', job], 64, 0],
                                        [store, i64, ['i64->ptr', job], 104, ['and', oflags, -65]],
                                        [store, i64, ['i64->ptr', job], 88, 7],
                                        [ret]
                                    ]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [st_i, i64, ['ptr->i64', [alloca, 48]]],
                            [src, i64, [call, "rt_acr_dio_stat_fd", fd, st_i]],
                            [st_mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<', src, 0], ['!=', ['and', st_mode, 61440], 32768]],
                            [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                        ]
                    ]
                ],
                [
                    'let-mv',
                    [[wst, i64], [woff, i64]],
                    [call, "rt_acr_dio_write_nonblock", fd, arg1, arg2],
                    [
                        'if',
                        ['==', wst, 1],
                        [
                            progn,
                            [
                                'if',
                                ['or', ['==', sb, 2], ['!=', [call, "rt_acr_dio_cancelled", job], 0]],
                                [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                            ],
                            [store, i64, ['i64->ptr', job], 56, fd],
                            [store, i64, ['i64->ptr', job], 64, woff],
                            [store, i64, ['i64->ptr', job], 104, ['and', oflags, -65]],
                            [store, i64, ['i64->ptr', job], 88, 7],
                            [ret]
                        ]
                    ],
                    [
                        'if',
                        ['<', wst, 0],
                        [progn, ['sys-void', close, fd], [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                    ],
                    ['sys-void', fchmod, fd, m],
                    ['sys-void', close, fd],
                    [store, i64, ['i64->ptr', job], 88, 0],
                    [ret]
                ]
            ]
        ]
    ].

%% Emit dispatch for stat, mkdir, rename, and unlink jobs.
% local
xa_acr_dio_dispatch_stat() ->
    [
        [
            'if',
            ['==', op, 5],
            [
                'let*',
                [[st_i, i64, ['ptr->i64', [alloca, 48]]], [rc, i64, [call, "rt_acr_dio_stat_path", arg0, st_i]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [
                    'if',
                    ['>=', rc, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', job], 64, [load, i64, ['i64->ptr', st_i], 0]],
                        [store, i64, ['i64->ptr', job], 72, [load, i64, ['i64->ptr', st_i], 8]],
                        [store, i64, ['i64->ptr', job], 80, [load, i64, ['i64->ptr', st_i], 16]]
                    ]
                ],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 6],
            [
                'let',
                [[rc, i64, [sys, mkdirat, -100, arg0, 493]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 7],
            [
                'let',
                [[rc, i64, [sys, renameat, -100, arg0, -100, arg1]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 8],
            [
                'let',
                [[rc, i64, [sys, unlinkat, -100, arg0, 0]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ]
    ].

%% Emit dispatch for the remaining path operations, stdin, and subprocess jobs.
% local
xa_acr_dio_dispatch_paths_and_proc() ->
    [
        [
            'if',
            ['==', op, 10],
            [
                'let*',
                [
                    [st_i, i64, ['ptr->i64', [alloca, 48]]],
                    [rc, i64, [call, "rt_acr_dio_stat_at", -100, arg0, 2304, 256, st_i]]
                ],
                [store, i64, ['i64->ptr', job], 56, rc],
                [
                    'if',
                    ['>=', rc, 0],
                    [
                        progn,
                        [store, i64, ['i64->ptr', job], 64, [load, i64, ['i64->ptr', st_i], 0]],
                        [store, i64, ['i64->ptr', job], 72, [load, i64, ['i64->ptr', st_i], 8]],
                        [store, i64, ['i64->ptr', job], 80, [load, i64, ['i64->ptr', st_i], 16]]
                    ]
                ],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 11],
            [
                'let',
                [[rc, i64, [sys, readlinkat, -100, arg0, arg1, 4096]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 12],
            [
                'let',
                [[rc, i64, [sys, getcwd, arg0, 4096]]],
                [store, i64, ['i64->ptr', job], 56, rc],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        ['if', ['==', op, 13], [progn, ['call-void', "rt_acr_dio_exec_readdir", arg0, arg1, job], [ret]]],
        ['if', ['==', op, 14], [progn, ['call-void', "rt_acr_dio_fd_read_line", 0, 0, arg0, job], [ret]]],
        [
            impl,
            [
                android,
                [
                    'if',
                    ['or', ['==', op, 15], ['==', op, 16]],
                    [progn, [store, i64, ['i64->ptr', job], 88, 1], [ret]]
                ]
            ],
            [
                portable,
                ['if', ['==', op, 15], [progn, ['call-void', "rt_acr_dio_exec_sys_exec", job], [ret]]],
                ['if', ['==', op, 16], [progn, ['call-void', "rt_acr_dio_exec_proc_spawn", job], [ret]]]
            ]
        ],
        ['if', ['==', op, 17], [progn, ['call-void', "rt_acr_dio_exec_proc_write", job], [ret]]],
        ['if', ['==', op, 18], [progn, ['call-void', "rt_acr_dio_exec_proc_read_line", job], [ret]]],
        ['if', ['==', op, 19], [progn, ['call-void', "rt_acr_dio_exec_proc_wait", job], [ret]]]
    ].

%% Emit dispatch for SHM waits and both slow-lane stream handoffs.
% local
xa_acr_dio_dispatch_ring_and_streams() ->
    [
        [
            'if',
            ['==', op, 20],
            [
                'let',
                [
                    [wst, i64, 0],
                    [spin, i64, 4000],
                    [scnt, i64, ['sym-addr', "acr_dio_fast_slow"]],
                    [blocked, i64, 0]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [now, i64, [call, "rt_acr_now_ns"]],
                            [
                                slice_dl,
                                i64,
                                ['if', ['or', ['<', now, 0], ['<', ['-', arg1, now], 100000000]], arg1, ['+', now, 100000000]]
                            ]
                        ],
                        ['set!', wst, [call, "rt_w1s_shm_call_wait", arg0, spin, slice_dl]],
                        ['set!', spin, 0],
                        ['if', ['!=', wst, 0], [break]],
                        [
                            'let',
                            [[now2, i64, [call, "rt_acr_now_ns"]]],
                            ['if', ['or', ['<', now2, 0], ['>=', now2, arg1]], [break]]
                        ],
                        ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [break]],
                        ['if', ['==', blocked, 0], [progn, ['set!', blocked, 1], [xadd, i64, ['i64->ptr', scnt], 0, 1]]],
                        ['call-void', "rt_acr_dio_fast_maybe_grow"]
                    ]
                ],
                ['if', ['!=', blocked, 0], [xadd, i64, ['i64->ptr', scnt], 0, -1]],
                [store, i64, ['i64->ptr', job], 56, wst],
                [store, i64, ['i64->ptr', job], 88, 0],
                [ret]
            ]
        ],
        [
            'if',
            ['==', op, 21],
            [
                'let-mv',
                [[b, i64], [n, i64], [c, i64], [e, i64]],
                [call, "rt_acr_dio_read_stream_slow", arg0, arg1, job],
                ['sys-void', close, arg0],
                [store, i64, ['i64->ptr', job], 56, b],
                [store, i64, ['i64->ptr', job], 64, n],
                [store, i64, ['i64->ptr', job], 72, c],
                [store, i64, ['i64->ptr', job], 88, e],
                [ret]
            ]
        ],
        ['if', ['==', op, 22], [progn, ['call-void', "rt_acr_dio_exec_write_slow", job], [ret]]]
    ].

%% Emit the cancellable lock wait and filesystem sync operations for fd jobs.
% local
xa_acr_dio_pool_fd() ->
    [
        [
            routine,
            "rt_acr_dio_flock_identity",
            [[job, i64], [fd, i64], [capture, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [apple, [ret, -9]],
                [
                    portable,
                    [
                        'let',
                        [[st, ptr, [alloca, 144]]],
                        ['if', ['!=', [sys, fstat, fd, ['ptr->i64', st]], 0], [ret, -9]],
                        [
                            'let',
                            [[dev, i64, [load, i64, st, 0]], [ino, i64, [load, i64, st, 8]]],
                            [
                                'if',
                                ['!=', capture, 0],
                                [progn, [store, i64, ['i64->ptr', job], 40, dev], [store, i64, ['i64->ptr', job], 48, ino]],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', dev, [load, i64, ['i64->ptr', job], 40]],
                                        ['!=', ino, [load, i64, ['i64->ptr', job], 48]]
                                    ],
                                    [ret, -9]
                                ]
                            ],
                            [ret, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_flock_wait",
            [[job, i64], [fd, i64], [op, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[rc, i64, -4]],
                [
                    while,
                    ['==', rc, -4],
                    ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [ret, -125]],
                    [
                        impl,
                        [
                            'acr-lib',
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0], 0], [ret, -125]]
                        ]
                    ],
                    ['if', ['!=', [call, "rt_acr_dio_flock_identity", job, fd, 0], 0], [ret, -9]],
                    ['set!', rc, [sys, flock, fd, op]]
                ],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_acr_dio_sync_dir",
            [[cpath, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[flags, i64, ['if', ['==', ['arch-id'], 0], 589824, 540672]], [fd, i64, -4], [rc, i64, -4]],
                [while, ['==', fd, -4], ['set!', fd, [sys, openat, -100, cpath, flags, 0]]],
                ['if', ['<', fd, 0], [ret, fd]],
                [while, ['==', rc, -4], ['set!', rc, [sys, fsync, fd]]],
                ['sys-void', close, fd],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_acr_dio_exec_fd",
            [[job, i64], [op, i64], [arg0, i64], [arg1, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[rc, i64, -4]],
                [
                    'if',
                    ['==', op, 23],
                    ['set!', rc, [call, "rt_acr_dio_flock_wait", job, arg0, arg1]],
                    [
                        'if',
                        ['==', op, 24],
                        [while, ['==', rc, -4], ['set!', rc, [sys, fdatasync, arg0]]],
                        ['set!', rc, [call, "rt_acr_dio_sync_dir", arg0]]
                    ]
                ],
                [store, i64, ['i64->ptr', job], 56, rc]
            ]
        ]
    ].

%% Emit worker dispatch, splicing op fragments under the same job locals.
% local
xa_acr_dio_pool_dispatch() ->
    [[routine, "rt_acr_dio_exec_job", [[job, i64]], '->', nil, [attrs, noguard], (['let'] ++ [[[op, i64, [load, i64, ['i64->ptr', job], 16]], [arg0, i64, [load, i64, ['i64->ptr', job], 24]], [arg1, i64, [load, i64, ['i64->ptr', job], 32]], [arg2, i64, [load, i64, ['i64->ptr', job], 40]], [arg3, i64, [load, i64, ['i64->ptr', job], 48]], [nofollow, i64, ['if', ['==', ['arch-id'], 0], 131072, 32768]]]] ++ xa_acr_dio_dispatch_read() ++ xa_acr_dio_dispatch_write() ++ xa_acr_dio_dispatch_stat() ++ xa_acr_dio_dispatch_paths_and_proc() ++ xa_acr_dio_dispatch_ring_and_streams() ++ [['if', ['and', ['>=', op, 23], ['<=', op, 25]], ['call-void', "rt_acr_dio_exec_fd", job, op, arg0, arg1]]])]].

%% Emit lane selection and OS thread creation.
% local
xa_acr_dio_pool_spawn() ->
    [
        [
            routine,
            "rt_acr_dio_op_is_fast",
            [[op, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                ret,
                [
                    'if',
                    [
                        'or',
                        ['and', ['>=', op, 1], ['<=', op, 8]],
                        ['and', ['>=', op, 10], ['<=', op, 13]],
                        ['==', op, 20]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_spawn_worker",
            [[wid, i64], [lane, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let',
                        [
                            [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [tid_out, i64, ['ptr->i64', [alloca, 8]]],
                            [
                                entry,
                                i64,
                                [
                                    'if',
                                    ['!=', lane, 0],
                                    ['sym-addr', "rt_acr_dio_fast_worker_entry"],
                                    ['sym-addr', "rt_acr_dio_worker_entry"]
                                ]
                            ]
                        ],
                        ['if', ['==', tc, 0], [ret, -1]],
                        [
                            'if',
                            ['<', [call, "rt_pal_thread_spawn_tc", entry, wid, tc, tid_out], 0],
                            [progn, ['sys-void', munmap, tc, 131072], [ret, -1]]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    android,
                    [
                        'let',
                        [
                            [tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [tid_out, i64, ['ptr->i64', [alloca, 8]]],
                            [
                                entry,
                                i64,
                                [
                                    'if',
                                    ['!=', lane, 0],
                                    ['sym-addr', "rt_acr_dio_fast_worker_entry"],
                                    ['sym-addr', "rt_acr_dio_worker_entry"]
                                ]
                            ]
                        ],
                        ['if', ['==', tc, 0], [ret, -1]],
                        [
                            'if',
                            ['<', [call, "rt_pal_thread_spawn_tc", entry, wid, tc, tid_out], 0],
                            [progn, ['sys-void', munmap, tc, 131072], [ret, -1]]
                        ],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[stk, i64, [sys, mmap, 0, 524288, 3, 34, -1, 0]]],
                        ['if', ['or', ['<=', stk, 0], ['u>', stk, -4096]], [ret, -1]],
                        [
                            'if',
                            ['<', [sys, mprotect, stk, 4096, 0], 0],
                            [progn, ['sys-void', munmap, stk, 524288], [ret, -1]]
                        ],
                        [
                            'let',
                            [[tc, i64, [call, "rt_w2p_alloc_thread_tc", 0, 3, 0, ['+', stk, 65536], 0, 0, 0]]],
                            ['if', ['==', tc, 0], [progn, ['sys-void', munmap, stk, 524288], [ret, -1]]],
                            [
                                'let*',
                                [
                                    [
                                        entry,
                                        i64,
                                        [
                                            'if',
                                            ['!=', lane, 0],
                                            ['sym-addr', "rt_acr_dio_fast_worker_entry"],
                                            ['sym-addr', "rt_acr_dio_worker_entry"]
                                        ]
                                    ],
                                    [tid, i64, [call, "rt_clone_thread", entry, wid, ['+', stk, 524272], tc]]
                                ],
                                [
                                    'if',
                                    ['<', tid, 0],
                                    [progn, ['sys-void', munmap, tc, 131072], ['sys-void', munmap, stk, 524288], [ret, -1]]
                                ],
                                [ret, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit elastic growth for both lanes and lane-specific job classification.
% local
xa_acr_dio_pool_grow() ->
    [
        [
            routine,
            "rt_acr_dio_maybe_grow",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_nworkers"]], 0]],
                    [q, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_queued"]], 0]],
                    [r, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_running"]], 0]],
                    [s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_slow"]], 0]],
                    [b, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_readers"]], 0]],
                    [base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_base"]], 0]],
                    [lim, i64, ['if', ['and', ['>=', b, 56], ['<', ['+', base, s], 64]], 64, ['+', base, s]]]
                ],
                ['if', ['or', ['<=', q, 0], ['<=', ['+', q, r], nw], ['>=', nw, lim], ['>=', nw, 64]], [ret]],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_dio_init_lock"]]],
                    ['call-void', "rt_spin_lock", lk],
                    ['set!', nw, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_nworkers"]], 0]],
                    ['set!', q, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_queued"]], 0]],
                    ['set!', r, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_running"]], 0]],
                    ['set!', s, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_slow"]], 0]],
                    ['set!', b, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_readers"]], 0]],
                    ['set!', lim, ['if', ['and', ['>=', b, 56], ['<', ['+', base, s], 64]], 64, ['+', base, s]]],
                    [
                        'if',
                        ['and', ['>', q, 0], ['>', ['+', q, r], nw], ['<', nw, lim], ['<', nw, 64]],
                        [
                            'if',
                            ['==', [call, "rt_acr_dio_spawn_worker", nw, 0], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_nworkers"]], 0, ['+', nw, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", lk]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_blocked_maybe_grow",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_acr_dio_maybe_grow"],
            [
                'let*',
                [
                    [d, i64, ['sym-addr', "acr_dio_deferred"]],
                    [s, i64, ['sym-addr', "acr_dio_slow"]],
                    [n, i64, ['sym-addr', "acr_dio_nworkers"]],
                    [nw, i64, ['load-acq', i64, ['i64->ptr', n], 0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', ['load-acq', i64, ['i64->ptr', d], 0], 0],
                        ['<', ['load-acq', i64, ['i64->ptr', s], 0], nw],
                        ['>=', nw, 64]
                    ],
                    [ret]
                ],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_dio_init_lock"]]],
                    ['call-void', "rt_spin_lock", lk],
                    ['set!', nw, ['load-acq', i64, ['i64->ptr', n], 0]],
                    [
                        'if',
                        [
                            'and',
                            ['!=', ['load-acq', i64, ['i64->ptr', d], 0], 0],
                            ['>=', ['load-acq', i64, ['i64->ptr', s], 0], nw],
                            ['<', nw, 64]
                        ],
                        [
                            'if',
                            ['==', [call, "rt_acr_dio_spawn_worker", nw, 0], 0],
                            ['store-rel', i64, ['i64->ptr', n], 0, ['+', nw, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", lk]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_fast_maybe_grow",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [nw, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_nworkers"]], 0]],
                    [q, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_queued"]], 0]],
                    [r, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_running"]], 0]],
                    [s, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_slow"]], 0]],
                    [b, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_readers"]], 0]],
                    [base, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_base"]], 0]],
                    [lim, i64, ['if', ['and', ['>=', b, 24], ['<', ['+', base, s], 25]], 25, ['+', base, s]]]
                ],
                ['if', ['or', ['<=', q, 0], ['<=', ['+', q, r], nw], ['>=', nw, lim], ['>=', nw, 32]], [ret]],
                [
                    'let',
                    [[lk, i64, ['sym-addr', "acr_dio_fast_init_lock"]]],
                    ['call-void', "rt_spin_lock", lk],
                    ['set!', nw, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_nworkers"]], 0]],
                    ['set!', q, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_queued"]], 0]],
                    ['set!', r, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_running"]], 0]],
                    ['set!', s, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_slow"]], 0]],
                    ['set!', b, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_readers"]], 0]],
                    ['set!', lim, ['if', ['and', ['>=', b, 24], ['<', ['+', base, s], 25]], 25, ['+', base, s]]],
                    [
                        'if',
                        ['and', ['>', q, 0], ['>', ['+', q, r], nw], ['<', nw, lim], ['<', nw, 32]],
                        [
                            'if',
                            ['==', [call, "rt_acr_dio_spawn_worker", nw, 1], 0],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_nworkers"]], 0, ['+', nw, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", lk]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_job_blocking",
            [[job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[op, i64, [load, i64, ['i64->ptr', job], 16]]],
                [ret, ['if', ['or', ['==', op, 14], ['and', ['>=', op, 18], ['<=', op, 21]]], 1, 0]]
            ]
        ]
    ].

%% Emit cancellation and resource cleanup for queued work.
% local
xa_acr_dio_pool_cancel() ->
    [
        [
            routine,
            "rt_acr_dio_cancel_job",
            [[job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[op, i64, [load, i64, ['i64->ptr', job], 16]], [arg0, i64, [load, i64, ['i64->ptr', job], 24]]],
                [
                    'if',
                    ['or', ['==', op, 21], ['==', op, 22]],
                    [
                        progn,
                        ['if', ['>=', arg0, 0], ['sys-void', close, arg0]],
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 64, 0],
                        [store, i64, ['i64->ptr', job], 72, 0],
                        [store, i64, ['i64->ptr', job], 88, 1],
                        [ret]
                    ]
                ],
                [
                    'if',
                    ['==', op, 18],
                    [
                        progn,
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 64, 0],
                        [store, i64, ['i64->ptr', job], 72, 0],
                        [store, i64, ['i64->ptr', job], 80, 0],
                        ['call-void', "rt_acr_dio_cancel_proc", job, arg0],
                        [store, i64, ['i64->ptr', job], 88, 6],
                        [ret]
                    ]
                ],
                ['if', ['==', op, 19], [progn, ['call-void', "rt_acr_dio_exec_proc_wait", job], [ret]]],
                [
                    'if',
                    ['==', op, 20],
                    [progn, [store, i64, ['i64->ptr', job], 56, 0], [store, i64, ['i64->ptr', job], 88, 0], [ret]]
                ],
                [store, i64, ['i64->ptr', job], 56, 0],
                [store, i64, ['i64->ptr', job], 64, 0],
                [store, i64, ['i64->ptr', job], 72, 0],
                [store, i64, ['i64->ptr', job], 80, 0],
                [store, i64, ['i64->ptr', job], 88, ['if', ['==', op, 14], 0, 1]]
            ]
        ]
    ].

%% Emit constant-time FIFO link updates and the wake-free flock requeue.
% local
xa_acr_dio_pool_queues() ->
    [
        [
            routine,
            "rt_acr_dio_append_locked",
            [[job, i64], [head, i64], [tail, i64]],
            '->',
            nil,
            [attrs, noguard],
            [store, i64, ['i64->ptr', job], 0, 0],
            [
                'let',
                [[prev, i64, [load, i64, ['i64->ptr', tail], 0]]],
                [
                    'if',
                    ['==', prev, 0],
                    [store, i64, ['i64->ptr', head], 0, job],
                    [store, i64, ['i64->ptr', prev], 0, job]
                ]
            ],
            [store, i64, ['i64->ptr', tail], 0, job]
        ],
        [
            routine,
            "rt_acr_dio_unlink_locked",
            [[job, i64], [prev, i64], [head, i64], [tail, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[next, i64, [load, i64, ['i64->ptr', job], 0]]],
                [store, i64, ['i64->ptr', job], 0, 0],
                [store, i64, ['i64->ptr', ['if', ['==', prev, 0], head, prev]], 0, next],
                ['if', ['==', next, 0], [store, i64, ['i64->ptr', tail], 0, prev]]
            ]
        ],
        [
            routine,
            "rt_acr_dio_retry_head_locked",
            nil,
            '->',
            [i64, i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [short_head, i64, ['sym-addr', "acr_dio_d_head"]],
                    [long_head, i64, ['sym-addr', "acr_dio_d_backoff_head"]],
                    [short_job, i64, [load, i64, ['i64->ptr', short_head], 0]],
                    [long_job, i64, [load, i64, ['i64->ptr', long_head], 0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['==', long_job, 0],
                        [
                            'and',
                            ['!=', short_job, 0],
                            ['<=', [load, i64, ['i64->ptr', short_job], 96], [load, i64, ['i64->ptr', long_job], 96]]
                        ]
                    ],
                    [ret, short_job, short_head, ['sym-addr', "acr_dio_d_tail"]]
                ],
                [ret, long_job, long_head, ['sym-addr', "acr_dio_d_backoff_tail"]]
            ]
        ],
        [
            routine,
            "rt_acr_dio_defer_flock",
            [[job, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[qlk, i64, ['sym-addr', "acr_dio_q_lock"]], [dcnt, i64, ['sym-addr', "acr_dio_deferred"]]],
                ['call-void', "rt_spin_lock", qlk],
                [
                    'let',
                    [[now, i64, [call, "rt_acr_now_ns"]]],
                    [
                        'if',
                        ['>=', now, 0],
                        [
                            'let*',
                            [[n, i64, [load, i64, ['i64->ptr', dcnt], 0]], [step, i64, [load, i64, ['i64->ptr', job], 104]]],
                            ['if', ['<', step, 4], [store, i64, ['i64->ptr', job], 104, ['+', step, 1]]],
                            [
                                'if',
                                ['or', ['<', step, 4], ['==', n, 0]],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', job], 96, ['+', now, 5000000]],
                                    [
                                        'call-void',
                                        "rt_acr_dio_append_locked",
                                        job,
                                        ['sym-addr', "acr_dio_d_head"],
                                        ['sym-addr', "acr_dio_d_tail"]
                                    ]
                                ],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', job], 96, ['+', now, 25000000]],
                                    [
                                        'call-void',
                                        "rt_acr_dio_append_locked",
                                        job,
                                        ['sym-addr', "acr_dio_d_backoff_head"],
                                        ['sym-addr', "acr_dio_d_backoff_tail"]
                                    ]
                                ]
                            ],
                            ['store-rel', i64, ['i64->ptr', dcnt], 0, ['+', n, 1]]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", qlk],
                    [ret, ['if', ['<', now, 0], now, 0]]
                ]
            ]
        ]
    ].

%% Emit the shared worker loop, including the slow lane's exclusive retry role.
% local
xa_acr_dio_pool_worker() ->
    [[routine, "rt_acr_dio_worker_loop", [[lane, i64], [wid, i64]], '->', nil, [attrs, noguard], [
        'let',
        [
            [
                qlk,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_q_lock"], ['sym-addr', "acr_dio_q_lock"]]
            ],
            [
                qhd,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_q_head"], ['sym-addr', "acr_dio_q_head"]]
            ],
            [
                qtl,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_q_tail"], ['sym-addr', "acr_dio_q_tail"]]
            ],
            [
                qft,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_q_futex"], ['sym-addr', "acr_dio_q_futex"]]
            ],
            [
                qcnt,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_queued"], ['sym-addr', "acr_dio_queued"]]
            ],
            [
                rcnt,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_running"], ['sym-addr', "acr_dio_running"]]
            ],
            [
                bcnt,
                i64,
                ['if', ['!=', lane, 0], ['sym-addr', "acr_dio_fast_readers"], ['sym-addr', "acr_dio_readers"]]
            ],
            [bcap, i64, ['if', ['!=', lane, 0], 24, 56]],
            [dcnt, i64, ['sym-addr', "acr_dio_deferred"]],
            [owner, i64, ['sym-addr', "acr_dio_retry_owner"]],
            [ts, i64, ['ptr->i64', [alloca, 16]]],
            [token, i64, ['+', wid, 1]],
            [last_ready, i64, 0]
        ],
        [
            while,
            ['==', 1, 1],
            [
                'let',
                [
                    [job, i64, 0],
                    [first, i64, 0],
                    [dhead, i64, 0],
                    [dtail, i64, 0],
                    [flock_ns, i64, 0],
                    [prev, i64, 0],
                    [blk, i64, 0],
                    [can_cancel, i64, 0],
                    [wait_ns, i64, 0],
                    [wake_retry, i64, 0],
                    [stopping, i64, 0],
                    [seq, i64, 0],
                    [picked_cnt, i64, qcnt]
                ],
                ['call-void', "rt_spin_lock", qlk],
                [
                    'if',
                    ['==', lane, 0],
                    [
                        'let',
                        [[who, i64, [load, i64, ['i64->ptr', owner], 0]]],
                        [
                            'if',
                            ['or', ['==', who, 0], ['==', who, token], ['==', who, ['-', 0, token]]],
                            [
                                'if',
                                ['==', [load, i64, ['i64->ptr', dcnt], 0], 0],
                                ['if', ['!=', who, 0], [store, i64, ['i64->ptr', owner], 0, 0]],
                                [
                                    'let-mv',
                                    [[head_job, i64], [head_cell, i64], [tail_cell, i64]],
                                    [call, "rt_acr_dio_retry_head_locked"],
                                    ['set!', first, head_job],
                                    ['set!', dhead, head_cell],
                                    ['set!', dtail, tail_cell],
                                    [
                                        'let',
                                        [[now, i64, [call, "rt_acr_now_ns"]]],
                                        ['if', ['>=', now, 0], ['set!', flock_ns, ['-', [load, i64, ['i64->ptr', first], 96], now]]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['or', ['==', last_ready, 0], ['==', first, 0], ['>', flock_ns, 0]],
                    [
                        progn,
                        ['set!', job, [load, i64, ['i64->ptr', qhd], 0]],
                        [
                            while,
                            ['!=', job, 0],
                            ['set!', blk, [call, "rt_acr_dio_job_blocking", job]],
                            ['if', ['==', blk, 0], [break]],
                            ['if', ['!=', [call, "rt_acr_dio_cancelled", job], 0], [progn, ['set!', can_cancel, 1], [break]]],
                            ['if', ['<', ['load-acq', i64, ['i64->ptr', bcnt], 0], bcap], [break]],
                            ['set!', prev, job],
                            ['set!', job, [load, i64, ['i64->ptr', job], 0]]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', job, 0],
                    [
                        progn,
                        ['set!', last_ready, 1],
                        ['call-void', "rt_acr_dio_unlink_locked", job, prev, qhd, qtl],
                        [
                            'if',
                            ['!=', first, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', owner], 0, 0],
                                ['set!', wake_retry, 1],
                                [xadd, i64, ['i64->ptr', qft], 0, 1]
                            ]
                        ]
                    ],
                    [
                        progn,
                        ['set!', seq, ['load-acq', i64, ['i64->ptr', qft], 0]],
                        [
                            impl,
                            [
                                'acr-lib',
                                ['set!', stopping, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_lib_stopping"]], 0]]
                            ]
                        ],
                        [
                            'if',
                            ['==', first, 0],
                            ['if', ['!=', prev, 0], ['set!', wait_ns, 20000000]],
                            [
                                'if',
                                ['or', ['!=', stopping, 0], ['<=', flock_ns, 0]],
                                [
                                    progn,
                                    ['set!', job, first],
                                    ['set!', blk, 0],
                                    ['set!', last_ready, 0],
                                    [store, i64, ['i64->ptr', owner], 0, token],
                                    ['set!', picked_cnt, dcnt],
                                    ['call-void', "rt_acr_dio_unlink_locked", job, 0, dhead, dtail]
                                ],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', owner], 0, ['-', 0, token]],
                                    ['set!', wait_ns, ['if', ['>', flock_ns, 5000000], 5000000, flock_ns]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    'if',
                    ['!=', job, 0],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', picked_cnt], 0, ['-', [load, i64, ['i64->ptr', picked_cnt], 0], 1]],
                        [xadd, i64, ['i64->ptr', rcnt], 0, 1],
                        ['if', ['and', ['!=', blk, 0], ['==', can_cancel, 0]], [xadd, i64, ['i64->ptr', bcnt], 0, 1]]
                    ]
                ],
                ['call-void', "rt_spin_unlock", qlk],
                ['if', ['!=', wake_retry, 0], ['sys-void', futex, qft, 129, 1, 0, 0, 0]],
                [
                    'if',
                    ['==', job, 0],
                    [
                        progn,
                        ['if', ['!=', stopping, 0], [break]],
                        [
                            'if',
                            ['>', wait_ns, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ts], 0, 0],
                                [store, i64, ['i64->ptr', ts], 8, wait_ns],
                                ['sys-void', futex, qft, 128, seq, ts, 0, 0]
                            ],
                            ['sys-void', futex, qft, 128, seq, 0, 0, 0]
                        ],
                        [continue]
                    ]
                ],
                [
                    'let',
                    [[act, i64, [load, i64, ['i64->ptr', job], 8]]],
                    ['store-rel', i64, ['i64->ptr', job], 120, -1],
                    [
                        'if',
                        ['!=', can_cancel, 0],
                        ['call-void', "rt_acr_dio_cancel_job", job],
                        ['call-void', "rt_acr_dio_exec_job", job]
                    ],
                    [xadd, i64, ['i64->ptr', rcnt], 0, -1],
                    ['if', ['and', ['!=', blk, 0], ['==', can_cancel, 0]], [xadd, i64, ['i64->ptr', bcnt], 0, -1]],
                    [
                        'if',
                        [
                            'and',
                            ['==', lane, 0],
                            ['==', [load, i64, ['i64->ptr', job], 16], 23],
                            ['==', [load, i64, ['i64->ptr', job], 56], -11]
                        ],
                        [
                            'let',
                            [[rc, i64, [call, "rt_acr_dio_defer_flock", job]]],
                            ['if', ['==', rc, 0], [continue]],
                            [store, i64, ['i64->ptr', job], 56, rc]
                        ]
                    ],
                    [xadd, i64, ['i64->ptr', act], 208, 1],
                    ['store-rel', i64, ['i64->ptr', job], 120, 1],
                    ['call-void', "rt_acr_wake_from_io", act],
                    ['call-void', "rt_acr_desc_release", act]
                ]
            ]
        ]
    ]]].

%% Emit the native entrypoints for the two dirty lanes.
% local
xa_acr_dio_pool_worker_entries() ->
    [
        [
            routine,
            "rt_acr_dio_worker_entry",
            [[wid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_acr_dio_worker_loop", 0, wid]
        ],
        [
            routine,
            "rt_acr_dio_fast_worker_entry",
            [[wid, i64]],
            '->',
            nil,
            [attrs, noguard],
            [tailcall, "rt_acr_dio_worker_loop", 1, wid]
        ]
    ].

%% Emit the per-lane lazy pool initialization routines.
% local
xa_acr_dio_pool_init() ->
    [
        [
            routine,
            "rt_acr_dio_ensure",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_inited"]], 0], 0], [ret]],
            ['call-void', "rt_w2p_enter_multicore"],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_dio_init_lock"]]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'if',
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_inited"]], 0], 0],
                    [progn, ['call-void', "rt_spin_unlock", lk], [ret]]
                ],
                [
                    'let',
                    [
                        [
                            nw,
                            i64,
                            [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_dirty_workers"]], 24, 2, 1, 16]
                        ],
                        [i, i64, 0]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_base"]], 0, nw],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_nworkers"]], 0, nw],
                    [
                        while,
                        ['<', i, nw],
                        [
                            'if',
                            ['!=', [call, "rt_acr_dio_spawn_worker", i, 0], 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_dio_init_err"]],
                                [ret]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_inited"]], 0, 1],
                    ['call-void', "rt_spin_unlock", lk]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_dio_fast_ensure",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_inited"]], 0], 0], [ret]],
            ['call-void', "rt_w2p_enter_multicore"],
            [
                'let',
                [[lk, i64, ['sym-addr', "acr_dio_fast_init_lock"]]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'if',
                    ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_inited"]], 0], 0],
                    [progn, ['call-void', "rt_spin_unlock", lk], [ret]]
                ],
                [
                    'let',
                    [
                        [
                            nw,
                            i64,
                            [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_dirty_workers"]], 24, 2, 1, 16]
                        ],
                        [i, i64, 0]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_base"]], 0, nw],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_nworkers"]], 0, nw],
                    [
                        while,
                        ['<', i, nw],
                        [
                            'if',
                            ['!=', [call, "rt_acr_dio_spawn_worker", i, 1], 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", lk],
                                ['call-void', "rt_fatal_str", [data, "acr_d_msg_dio_init_err"]],
                                [ret]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_dio_fast_inited"]], 0, 1],
                    ['call-void', "rt_spin_unlock", lk]
                ]
            ]
        ]
    ].

%% Emit the job enqueue, actor park, and final completion handshake.
% local
xa_acr_dio_pool_submit() ->
    [
        [
            routine,
            "rt_acr_dio_enqueue",
            [[job, i64], [fast, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [
                        qlk,
                        i64,
                        ['if', ['!=', fast, 0], ['sym-addr', "acr_dio_fast_q_lock"], ['sym-addr', "acr_dio_q_lock"]]
                    ],
                    [
                        qhd,
                        i64,
                        ['if', ['!=', fast, 0], ['sym-addr', "acr_dio_fast_q_head"], ['sym-addr', "acr_dio_q_head"]]
                    ],
                    [
                        qtl,
                        i64,
                        ['if', ['!=', fast, 0], ['sym-addr', "acr_dio_fast_q_tail"], ['sym-addr', "acr_dio_q_tail"]]
                    ],
                    [
                        qft,
                        i64,
                        ['if', ['!=', fast, 0], ['sym-addr', "acr_dio_fast_q_futex"], ['sym-addr', "acr_dio_q_futex"]]
                    ],
                    [
                        qcnt,
                        i64,
                        ['if', ['!=', fast, 0], ['sym-addr', "acr_dio_fast_queued"], ['sym-addr', "acr_dio_queued"]]
                    ]
                ],
                ['call-void', "rt_spin_lock", qlk],
                ['call-void', "rt_acr_dio_append_locked", job, qhd, qtl],
                ['store-rel', i64, ['i64->ptr', qcnt], 0, ['+', [load, i64, ['i64->ptr', qcnt], 0], 1]],
                [xadd, i64, ['i64->ptr', qft], 0, 1],
                ['call-void', "rt_spin_unlock", qlk],
                ['sys-void', futex, qft, 129, 1, 0, 0, 0]
            ]
        ],
        [
            routine,
            "rt_acr_dio_submit_and_wait",
            [[act, i64], [job, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[fast, i64, [call, "rt_acr_dio_op_is_fast", [load, i64, ['i64->ptr', job], 16]]]],
                ['if', ['!=', fast, 0], ['call-void', "rt_acr_dio_fast_ensure"], ['call-void', "rt_acr_dio_ensure"]],
                [store, i64, ['i64->ptr', job], 8, act],
                [store, i64, ['i64->ptr', job], 120, 0],
                ['store-rel', i64, ['i64->ptr', act], 216, 0],
                [
                    'let',
                    [[mlk, i64, ['+', act, 64]], [tc, i64, 0]],
                    ['call-void', "rt_spin_lock", mlk],
                    ['set!', tc, [load, i64, ['i64->ptr', act], 32]],
                    ['if', ['!=', tc, 0], ['store-rel', i64, ['i64->ptr', ['+', tc, 122984]], 0, job]],
                    ['call-void', "rt_spin_unlock", mlk]
                ],
                ['call-void', "rt_acr_dio_enqueue", job, fast],
                [
                    'if',
                    ['!=', fast, 0],
                    ['call-void', "rt_acr_dio_fast_maybe_grow"],
                    ['call-void', "rt_acr_dio_maybe_grow"]
                ],
                [
                    while,
                    ['!=', ['load-acq', i64, ['i64->ptr', job], 120], 1],
                    ['call-void', "rt_acr_park_wait_io", act]
                ],
                [
                    'let',
                    [[mlk, i64, ['+', act, 64]], [tc, i64, 0]],
                    ['call-void', "rt_spin_lock", mlk],
                    ['set!', tc, [load, i64, ['i64->ptr', act], 32]],
                    [
                        'if',
                        ['!=', tc, 0],
                        [
                            'if',
                            ['==', ['load-acq', i64, ['i64->ptr', ['+', tc, 122984]], 0], job],
                            ['store-rel', i64, ['i64->ptr', ['+', tc, 122984]], 0, 0]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", mlk]
                ]
            ]
        ]
    ].

%% Collect detached-buffer, job, and worker routines in declaration order.
xa_acr_dio_pool_routines() ->
    (xa_acr_dio_pool_buffers() ++ xa_acr_dio_pool_streams() ++ xa_acr_dio_pool_stat() ++ xa_acr_dio_pool_exec_buffers() ++ xa_acr_dio_pool_line_readiness() ++ xa_acr_dio_pool_lines() ++ xa_acr_dio_pool_readdir() ++ xa_acr_dio_pool_exec_failure() ++ xa_acr_dio_pool_exec() ++ xa_acr_dio_pool_child_state() ++ xa_acr_dio_pool_proc_spawn() ++ xa_acr_dio_pool_proc_pipes() ++ xa_acr_dio_pool_proc_wait() ++ xa_acr_dio_pool_write_slow() ++ xa_acr_dio_pool_fd() ++ xa_acr_dio_pool_dispatch() ++ xa_acr_dio_pool_spawn() ++ xa_acr_dio_pool_grow() ++ xa_acr_dio_pool_cancel() ++ xa_acr_dio_pool_queues() ++ xa_acr_dio_pool_worker() ++ xa_acr_dio_pool_worker_entries() ++ xa_acr_dio_pool_init() ++ xa_acr_dio_pool_submit()).

