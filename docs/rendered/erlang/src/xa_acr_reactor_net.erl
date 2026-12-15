% [Alien pure view (erlang) | 28 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_reactor_unix_routines/0, xa_acr_reactor_tcp_routines/0, xa_acr_reactor_udp_fifo_routines/0, xa_acr_reactor_udp_mshot_routines/0, xa_acr_reactor_v6_udp_routines/0]).

%% Emit the nofollow lstat helper and Unix-domain listen.
% local
xa_acr_reactor_unix_listen_routines() ->
    [
        [
            routine,
            "rt_acr_ux_lstat",
            [[cpath, i64], [out_i, i64]],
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
                            [[rc, i64, [sys, newfstatat, -100, cpath, ['ptr->i64', buf], 256]]],
                            ['if', ['!=', rc, 0], [ret, rc]],
                            [
                                'let*',
                                [
                                    [st_dev, i64, [load, i64, buf, 0]],
                                    [maj, i64, ['or', ['and', [shr, st_dev, 8], 4095], ['and', [shr, st_dev, 32], 4294963200]]],
                                    [min, i64, ['or', ['and', st_dev, 255], ['and', [shr, st_dev, 12], 4294967040]]],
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
                                [store, i64, ['i64->ptr', out_i], 24, [load, i64, buf, 8]],
                                [store, i64, ['i64->ptr', out_i], 32, ['or', [shl, maj, 32], min]],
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
                            [[rc, i64, [sys, statx, -100, cpath, 2304, 2047, ['ptr->i64', buf]]]],
                            [
                                'if',
                                ['==', rc, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', out_i], 0, ['and', [zext, i64, [load, i16, buf, 28]], 65535]],
                                    [store, i64, ['i64->ptr', out_i], 24, [load, i64, buf, 32]],
                                    [
                                        store,
                                        i64,
                                        ['i64->ptr', out_i],
                                        32,
                                        [
                                            'or',
                                            [shl, [zext, i64, [load, i32, buf, 136]], 32],
                                            ['and', [zext, i64, [load, i32, buf, 140]], 4294967295]
                                        ]
                                    ],
                                    [ret, 0]
                                ]
                            ],
                            [
                                'if',
                                ['or', ['==', rc, -38], ['==', rc, -1]],
                                [
                                    progn,
                                    [memset, buf, 0, 256],
                                    ['set!', rc, [sys, newfstatat, -100, cpath, ['ptr->i64', buf], 256]],
                                    [
                                        'if',
                                        ['==', rc, 0],
                                        [
                                            'let*',
                                            [
                                                [st_dev, i64, [load, i64, buf, 0]],
                                                [maj, i64, ['or', ['and', [shr, st_dev, 8], 4095], ['and', [shr, st_dev, 32], 4294963200]]],
                                                [min, i64, ['or', ['and', st_dev, 255], ['and', [shr, st_dev, 12], 4294967040]]],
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
                                            [store, i64, ['i64->ptr', out_i], 24, [load, i64, buf, 8]],
                                            [store, i64, ['i64->ptr', out_i], 32, ['or', [shl, maj, 32], min]],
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
            "rt_acr_unix_listen",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[w, i64, ['val->i64', path]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]]],
                    ['if', ['or', ['<', slen, 1], ['>', slen, 107]], [ret, [nil]]],
                    ['call-void', "rt_w1s_str_check_no_nul", path],
                    [
                        'let',
                        [[sfd, i64, [sys, socket, 1, 526337, 0]]],
                        ['if', ['<', sfd, 0], [ret, [nil]]],
                        ['if', ['u>=', sfd, 4096], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                        [
                            'let',
                            [[sa, i64, ['ptr->i64', [alloca, 112]]], [st_i, i64, ['ptr->i64', [alloca, 48]]]],
                            ['call-void', "rt_w1s_fill_sockaddr", sa, path],
                            [
                                'let',
                                [[path_cstr, i64, ['+', sa, 2]]],
                                ['if', ['<', [sys, bind, sfd, sa, 110], 0], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                                [
                                    'if',
                                    ['<', [call, "rt_acr_ux_lstat", path_cstr, st_i], 0],
                                    [progn, ['sys-void', close, sfd], [ret, [nil]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [mode, i64, [load, i64, ['i64->ptr', st_i], 0]],
                                        [ino, i64, [load, i64, ['i64->ptr', st_i], 24]],
                                        [dev, i64, [load, i64, ['i64->ptr', st_i], 32]]
                                    ],
                                    ['if', ['!=', ['and', mode, 61440], 49152], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                                    [
                                        'if',
                                        ['or', ['<', [sys, fchmodat, -100, path_cstr, 384, 0], 0], ['<', [sys, listen, sfd, 128], 0]],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['==', [call, "rt_acr_ux_lstat", path_cstr, st_i], 0],
                                                [
                                                    'let',
                                                    [
                                                        [cur_mode, i64, [load, i64, ['i64->ptr', st_i], 0]],
                                                        [cur_ino, i64, [load, i64, ['i64->ptr', st_i], 24]],
                                                        [cur_dev, i64, [load, i64, ['i64->ptr', st_i], 32]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', cur_mode, 61440], 49152], ['==', cur_ino, ino], ['==', cur_dev, dev]],
                                                        ['sys-void', unlinkat, -100, path_cstr, 0]
                                                    ]
                                                ]
                                            ],
                                            ['sys-void', close, sfd],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[pub, val, [call, "rt_w1s_ux_fd_publish", sfd]]],
                                        [
                                            'if',
                                            ['==', ['val->i64', pub], 7],
                                            [
                                                'if',
                                                ['==', [call, "rt_acr_ux_lstat", path_cstr, st_i], 0],
                                                [
                                                    'let',
                                                    [
                                                        [cur_mode, i64, [load, i64, ['i64->ptr', st_i], 0]],
                                                        [cur_ino, i64, [load, i64, ['i64->ptr', st_i], 24]],
                                                        [cur_dev, i64, [load, i64, ['i64->ptr', st_i], 32]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', cur_mode, 61440], 49152], ['==', cur_ino, ino], ['==', cur_dev, dev]],
                                                        ['sys-void', unlinkat, -100, path_cstr, 0]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [ret, pub]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit Unix-domain connect and accept.
% local
xa_acr_reactor_unix_connect_routines() ->
    [
        [
            routine,
            "rt_acr_unix_connect",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[w, i64, ['val->i64', path]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]]],
                    ['if', ['or', ['<', slen, 1], ['>', slen, 107]], [ret, [nil]]],
                    ['call-void', "rt_w1s_str_check_no_nul", path],
                    [
                        'let',
                        [[sfd, i64, [sys, socket, 1, 526337, 0]]],
                        ['if', ['<', sfd, 0], [ret, [nil]]],
                        ['if', ['u>=', sfd, 4096], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                        [
                            'let',
                            [[sa, i64, ['ptr->i64', [alloca, 112]]], [retries, i64, 0]],
                            ['call-void', "rt_w1s_fill_sockaddr", sa, path],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let',
                                    [[rc, i64, [sys, connect, sfd, sa, 110]]],
                                    ['if', ['==', rc, 0], [break]],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['==', rc, -115],
                                        [
                                            'let',
                                            [[ev, i64, [call, "rt_acr_reactor_wait_fd", sfd, 4, -1]]],
                                            ['if', ['<=', ev, 0], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                                            [
                                                'let',
                                                [[so_err, ptr, [alloca, 8]], [optlen, ptr, [alloca, 8]]],
                                                [store, i32, so_err, 0, [trunc, i32, 0]],
                                                [store, i32, optlen, 0, [trunc, i32, 4]],
                                                [
                                                    impl,
                                                    [
                                                        apple,
                                                        [
                                                            'if',
                                                            [
                                                                'or',
                                                                ['<', [call, "rt_pal_getsockopt", sfd, 1, 4, ['ptr->i64', so_err], ['ptr->i64', optlen]], 0],
                                                                ['!=', [zext, i64, [load, i32, so_err, 0]], 0]
                                                            ],
                                                            [progn, ['sys-void', close, sfd], [ret, [nil]]]
                                                        ]
                                                    ],
                                                    [
                                                        portable,
                                                        [
                                                            'if',
                                                            [
                                                                'or',
                                                                ['<', [sys, getsockopt, sfd, 1, 4, ['ptr->i64', so_err], ['ptr->i64', optlen]], 0],
                                                                ['!=', [zext, i64, [load, i32, so_err, 0]], 0]
                                                            ],
                                                            [progn, ['sys-void', close, sfd], [ret, [nil]]]
                                                        ]
                                                    ]
                                                ],
                                                [break]
                                            ]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', rc, -11],
                                        [
                                            progn,
                                            ['set!', retries, ['+', retries, 1]],
                                            ['if', ['>', retries, 500], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                                            [call, "rt_acr_reactor_wait_fd", sfd, 4, 10],
                                            [continue]
                                        ]
                                    ],
                                    ['sys-void', close, sfd],
                                    [ret, [nil]]
                                ]
                            ],
                            [tailcall, "rt_w1s_ux_fd_publish", sfd]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_unix_accept",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[lfd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 0]]],
                    ['if', ['<', lfd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[cfd, i64, -1]],
                        [
                            while,
                            ['==', 1, 1],
                            ['set!', cfd, [sys, accept4, lfd, 0, 0, 526336]],
                            ['if', ['==', cfd, -4], [continue]],
                            [
                                'if',
                                ['==', cfd, -11],
                                [
                                    'let',
                                    [
                                        [
                                            ev,
                                            i64,
                                            [call, "rt_acr_reactor_wait_fd_key", lfd, 1, -1, ['or', [shl, 1, 62], ['+', [sar, hw, 3], 1]]]
                                        ]
                                    ],
                                    ['if', ['>', ev, 0], [continue]],
                                    ['set!', cfd, -1],
                                    [break]
                                ]
                            ],
                            [break]
                        ],
                        ['call-void', "rt_acr_reactor_del_fd", lfd, 1],
                        ['sys-void', close, lfd],
                        ['if', ['<', cfd, 0], [ret, [nil]]],
                        [tailcall, "rt_w1s_ux_fd_publish", cfd]
                    ]
                ]
            ]
        ]
    ].

%% Emit the shared non-blocking Unix-domain line reader.
% local
xa_acr_reactor_unix_read_routines() ->
    [[routine, "rt_acr_ux_read_line_impl", [[h, val], [max_b, i64], [tmo_ms, i64]], '->', [val], ['call-void', "rt_w1s_ux_sb_chk"], ['let', [[hw, i64, ['val->i64', h]]], ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]], ['let', [[fd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 0]]], ['if', ['<', fd, 0], [ret, [nil]]], [
        'let',
        [[tc, i64, ['tc-load', base]], [deadline, i64, -1]],
        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
        [
            'if',
            ['>=', tmo_ms, 0],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                [
                    'if',
                    ['<', now, 0],
                    [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, fd], [ret, [nil]]]
                ],
                [
                    'let-mv',
                    [[dl, i64], [ovf, b1]],
                    ['add-ovf', now, ['*', tmo_ms, 1000000]],
                    [
                        'if',
                        ovf,
                        [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, fd], [ret, [nil]]]
                    ],
                    ['set!', deadline, dl]
                ]
            ]
        ],
        [
            'let*',
            [
                [cap, i64, ['if', ['>=', tmo_ms, 0], ['+', max_b, 1], max_b]],
                [buf, i64, [call, "rt_w1s_mmap_anon", cap, 1]]
            ],
            [
                'if',
                ['<=', buf, 0],
                [progn, [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0], ['sys-void', close, fd], [ret, [nil]]]
            ],
            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, cap],
            [
                'let',
                [[n, i64, 0], [got, i64, 0], [failed, i64, 0], [peek_buf, i64, ['ptr->i64', [alloca, 4096]]]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['>=', deadline, 0],
                        [
                            'let',
                            [[left, i64, ['-', deadline, [call, "rt_acr_now_ns"]]]],
                            ['if', ['<=', left, 0], [progn, ['set!', failed, 1], [break]]]
                        ]
                    ],
                    ['if', ['u>=', n, cap], [progn, ['set!', failed, 1], [break]]],
                    [
                        'let*',
                        [
                            [rem_cap, i64, ['-', cap, n]],
                            [want, i64, ['if', ['>', rem_cap, 4096], 4096, rem_cap]],
                            [rc, i64, [sys, recvfrom, fd, peek_buf, want, 66, 0, 0]]
                        ],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [
                                'let',
                                [[wms, i64, -1]],
                                [
                                    'if',
                                    ['>=', deadline, 0],
                                    [
                                        'let',
                                        [[left, i64, ['-', deadline, [call, "rt_acr_now_ns"]]]],
                                        ['if', ['<=', left, 0], [progn, ['set!', failed, 1], [break]]],
                                        ['set!', wms, [sdiv, ['+', left, 999999], 1000000]],
                                        ['if', ['<', wms, 1], ['set!', wms, 1]]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [
                                            ev,
                                            i64,
                                            [call, "rt_acr_reactor_wait_fd_key", fd, 1, wms, ['or', [shl, 1, 62], ['+', [sar, hw, 3], 1]]]
                                        ]
                                    ],
                                    ['if', ['>', ev, 0], [continue]],
                                    ['set!', failed, 1],
                                    [break]
                                ]
                            ]
                        ],
                        ['if', ['<', rc, 0], [progn, ['set!', failed, 1], [break]]],
                        ['if', ['==', rc, 0], [progn, ['if', ['>=', deadline, 0], ['set!', failed, 1]], [break]]],
                        [
                            'let',
                            [[j, i64, 0], [found_nl, i64, 0]],
                            [
                                while,
                                ['<', j, rc],
                                [
                                    'if',
                                    ['==', [zext, i64, [load, i8, ['i64->ptr', peek_buf], j]], 10],
                                    [progn, ['set!', found_nl, 1], [break]]
                                ],
                                ['set!', j, ['+', j, 1]]
                            ],
                            [
                                'let',
                                [[consume, i64, ['if', ['!=', found_nl, 0], ['+', j, 1], rc]], [off, i64, 0], [c_err, i64, 0]],
                                [
                                    while,
                                    ['<', off, consume],
                                    [
                                        'let',
                                        [[crc, i64, [sys, recvfrom, fd, ['+', ['+', buf, n], off], ['-', consume, off], 64, 0, 0]]],
                                        [
                                            'if',
                                            ['==', crc, -4],
                                            [
                                                progn,
                                                [
                                                    'if',
                                                    ['and', ['>=', deadline, 0], ['<=', ['-', deadline, [call, "rt_acr_now_ns"]], 0]],
                                                    [progn, ['set!', c_err, 1], [break]]
                                                ],
                                                [continue]
                                            ]
                                        ],
                                        [
                                            'if',
                                            ['==', crc, -11],
                                            [
                                                'let',
                                                [[wms, i64, -1]],
                                                [
                                                    'if',
                                                    ['>=', deadline, 0],
                                                    ['let', [[left, i64, ['-', deadline, [call, "rt_acr_now_ns"]]]], ['if', ['<=', left, 0], [progn, ['set!', c_err, 1], [break]]], ['set!', wms, [sdiv, ['+', left, 999999], 1000000]], ['if', ['<', wms, 1], ['set!', wms, 1]]]
                                                ],
                                                [
                                                    'let',
                                                    [[ev, i64, [call, "rt_acr_reactor_wait_fd_key", fd, 1, wms, ['or', [shl, 1, 62], ['+', [sar, hw, 3], 1]]]]],
                                                    ['if', ['>', ev, 0], [continue]],
                                                    ['set!', c_err, 1],
                                                    [break]
                                                ]
                                            ]
                                        ],
                                        ['if', ['<=', crc, 0], [progn, ['set!', c_err, 1], [break]]],
                                        ['set!', off, ['+', off, crc]]
                                    ]
                                ],
                                ['if', ['!=', c_err, 0], [progn, ['set!', failed, 1], [break]]],
                                ['set!', got, 1],
                                ['if', ['!=', found_nl, 0], [progn, ['set!', n, ['+', n, j]], [break]]],
                                ['set!', n, ['+', n, consume]]
                            ]
                        ]
                    ]
                ],
                ['call-void', "rt_acr_reactor_del_fd", fd, 1],
                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                ['sys-void', close, fd],
                [
                    'if',
                    ['or', ['!=', failed, 0], ['==', got, 0]],
                    [
                        progn,
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                        ['sys-void', munmap, buf, cap],
                        [ret, [nil]]
                    ]
                ],
                [
                    'if',
                    ['and', ['>', n, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', buf], ['-', n, 1]]], 13]],
                    ['set!', n, ['-', n, 1]]
                ],
                [
                    'let',
                    [[s, val, [call, "rt_w1s_str_from_buf", buf, n]]],
                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                    ['sys-void', munmap, buf, cap],
                    [ret, s]
                ]
            ]
        ]
    ]]]]].

%% Emit the line-read entry points, the shared writer, write entry points and close.
% local
xa_acr_reactor_unix_write_routines() ->
    [
        [
            routine,
            "rt_acr_unix_read_line",
            [[h, val]],
            '->',
            [val],
            [tailcall, "rt_acr_ux_read_line_impl", h, 16777216, -1]
        ],
        [
            routine,
            "rt_acr_unix_read_line_bounded",
            [[h, val], [max_bytes, val], [timeout_ms, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[mw, i64, ['val->i64', max_bytes]], [tw, i64, ['val->i64', timeout_ms]]],
                [
                    'if',
                    ['or', ['!=', ['and', mw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[mb, i64, [sar, mw, 3]], [tm, i64, [sar, tw, 3]]],
                    [
                        'if',
                        ['or', ['<', mb, 1], ['>', mb, 16777216], ['<', tm, 1], ['>', tm, 60000]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [tailcall, "rt_acr_ux_read_line_impl", h, mb, tm]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_ux_write_impl",
            [[h, val], [s, val], [tmo_ms, i64]],
            '->',
            [val],
            [
                'let',
                [[hw, i64, ['val->i64', h]], [sw, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[fd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 0]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[deadline, i64, -1]],
                        [
                            'if',
                            ['>=', tmo_ms, 0],
                            [
                                'let',
                                [[now, i64, [call, "rt_acr_now_ns"]]],
                                ['if', ['<', now, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                [
                                    'let-mv',
                                    [[dl, i64], [ovf, b1]],
                                    ['add-ovf', now, ['*', tmo_ms, 1000000]],
                                    ['if', ovf, [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                    ['set!', deadline, dl]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', s], 2]], 8]], [off, i64, 0], [ok, i64, 1]],
                            [
                                while,
                                ['<', off, slen],
                                [
                                    'if',
                                    ['>=', deadline, 0],
                                    ['if', ['<=', ['-', deadline, [call, "rt_acr_now_ns"]], 0], [progn, ['set!', ok, 0], [break]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [p, i64, ['+', ['+', ['-', ['val->i64', s], 2], 16], off]],
                                        [rc, i64, [sys, sendto, fd, p, ['-', slen, off], 16448, 0, 0]]
                                    ],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['==', rc, -11],
                                        [
                                            'let',
                                            [[wms, i64, -1]],
                                            [
                                                'if',
                                                ['>=', deadline, 0],
                                                [
                                                    'let',
                                                    [[left, i64, ['-', deadline, [call, "rt_acr_now_ns"]]]],
                                                    ['if', ['<=', left, 0], [progn, ['set!', ok, 0], [break]]],
                                                    ['set!', wms, [sdiv, ['+', left, 999999], 1000000]],
                                                    ['if', ['<', wms, 1], ['set!', wms, 1]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [
                                                    [
                                                        ev,
                                                        i64,
                                                        [call, "rt_acr_reactor_wait_fd_key", fd, 4, wms, ['or', [shl, 1, 62], ['+', [sar, hw, 3], 1]]]
                                                    ]
                                                ],
                                                ['if', ['>', ev, 0], [continue]],
                                                ['set!', ok, 0],
                                                [break]
                                            ]
                                        ]
                                    ],
                                    ['if', ['<=', rc, 0], [progn, ['set!', ok, 0], [break]]],
                                    ['set!', off, ['+', off, rc]]
                                ]
                            ],
                            ['call-void', "rt_acr_reactor_del_fd", fd, 1],
                            ['sys-void', close, fd],
                            [ret, ['if', ['!=', ok, 0], ['$alien:sym:true'], [nil]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_unix_write",
            [[h, val], [s, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [tailcall, "rt_acr_ux_write_impl", h, s, -1]
        ],
        [
            routine,
            "rt_acr_unix_write_bounded",
            [[h, val], [s, val], [timeout_ms, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[tw, i64, ['val->i64', timeout_ms]]],
                ['if', ['!=', ['and', tw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[tm, i64, [sar, tw, 3]]],
                    ['if', ['or', ['<', tm, 1], ['>', tm, 60000]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [tailcall, "rt_acr_ux_write_impl", h, s, tm]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_unix_close",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[uh, i64, [sar, hw, 3]], [fd, i64, [call, "rt_w1s_ux_fd_get", uh, 1]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    ['sys-void', shutdown, fd, 2],
                    ['call-void', "rt_acr_reactor_cancel_key", ['or', [shl, 1, 62], ['+', uh, 1]]],
                    ['call-void', "rt_acr_reactor_del_fd", fd, 1],
                    ['sys-void', close, fd],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ]
    ].

%% Return Alien-S v2 routines for all 8 non-blocking green-actor unix-* builtins.
xa_acr_reactor_unix_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_unix_listen_routines(),
            xa_acr_reactor_unix_connect_routines(),
            xa_acr_reactor_unix_read_routines(),
            xa_acr_reactor_unix_write_routines()
        ]
    ).

%% Emit the owned handle table lock, publication, slot lookup and liveness checks.
% local
xa_acr_reactor_tcp_table_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_fd_lock_ptr",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, ['+', ['sym-addr', "acr_tcp_fd_locks"], [shl, ['and', h, 63], 6]]]
        ],
        [
            routine,
            "rt_acr_tcp_fd_publish",
            [[fd, i64]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_acr_tcp_fd_publish_kind", fd, 0]
        ],
        [
            routine,
            "rt_acr_tcp_fd_publish_stream",
            [[fd, i64]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_acr_tcp_fd_publish_kind", fd, 1]
        ],
        [
            routine,
            "rt_acr_tcp_fd_publish_kind",
            [[fd, i64], [kind, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['or', ['<', fd, 0], ['u>=', fd, 1048576]],
                [progn, ['if', ['>=', fd, 0], ['sys-void', close, fd]], [ret, [nil]]]
            ],
            [
                'let',
                [[init_lk, i64, ['sym-addr', "acr_tcp_fd_lock"]], [tp, i64, ['sym-addr', "acr_tcp_fd_tbl"]]],
                ['call-void', "rt_spin_lock", init_lk],
                [
                    'let',
                    [[tbl, i64, [load, i64, ['i64->ptr', tp], 0]]],
                    [
                        'if',
                        ['==', tbl, 0],
                        [
                            progn,
                            ['set!', tbl, [sys, mmap, 0, 67108864, 3, 16418, -1, 0]],
                            [
                                'if',
                                ['or', ['<=', tbl, 0], ['u>', tbl, -4096]],
                                [progn, ['call-void', "rt_spin_unlock", init_lk], ['sys-void', close, fd], [ret, [nil]]]
                            ],
                            [impl, ['linux-kernel', [call, "rt_acr_madvise", tbl, 67108864, 15]], [portable, [progn]]],
                            [
                                impl,
                                [apple, [progn]],
                                [android, [progn]],
                                [windows, [progn]],
                                [
                                    portable,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_opt_sbworker"]], 0], 0],
                                            ['!=', ['tc-load', sandbox], 2],
                                            ['==', [call, "rt_acr_sys_membarrier", 16, 0], 0]
                                        ],
                                        [
                                            'let',
                                            [[pins, i64, [sys, mmap, 0, 16384, 3, 34, -1, 0]]],
                                            [
                                                'if',
                                                ['and', ['>', pins, 0], ['u<=', pins, -4096]],
                                                [
                                                    progn,
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0, pins],
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0, pins]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['store-rel', i64, ['i64->ptr', tp], 0, tbl]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", init_lk],
                    [
                        'let',
                        [[start, i64, ['and', fd, 1048575]], [step, i64, 0], [h, i64, -1]],
                        [
                            while,
                            ['<', step, 1048576],
                            [
                                'let*',
                                [[i, i64, ['and', ['+', start, step], 1048575]], [ep, i64, ['+', tbl, [shl, i, 6]]]],
                                [
                                    'if',
                                    ['==', ['load-acq', i64, ['i64->ptr', ep], 8], 0],
                                    [
                                        'let',
                                        [[lk, i64, [call, "rt_acr_tcp_fd_lock_ptr", i]]],
                                        ['call-void', "rt_spin_lock", lk],
                                        [
                                            'if',
                                            ['==', [load, i64, ['i64->ptr', ep], 8], 0],
                                            [
                                                'let',
                                                [
                                                    [gen, i64, ['and', ['+', [load, i64, ['i64->ptr', ep], 0], 1], 1099511627775]],
                                                    [hip, ptr, ['i64->ptr', ['sym-addr', "acr_tcp_fd_hi"]]],
                                                    [want_hi, i64, ['+', i, 1]]
                                                ],
                                                ['if', ['==', gen, 0], ['set!', gen, 1]],
                                                [
                                                    while,
                                                    ['<', ['load-acq', i64, hip, 0], want_hi],
                                                    [
                                                        'let',
                                                        [[cur_hi, i64, ['load-acq', i64, hip, 0]]],
                                                        ['if', ['>=', cur_hi, want_hi], [break]],
                                                        ['let-mv', [['_oh', i64], [ok_h, b1]], [cas, i64, hip, 0, cur_hi, want_hi], ['if', ok_h, [break]]]
                                                    ]
                                                ],
                                                [store, i64, ['i64->ptr', ep], 0, gen],
                                                ['call-void', "rt_acr_upb_spill_drop", ep],
                                                [store, i64, ['i64->ptr', ep], 16, 0],
                                                [store, i64, ['i64->ptr', ep], 24, kind],
                                                [store, i64, ['i64->ptr', ep], 48, 0],
                                                [store, i64, ['i64->ptr', ep], 56, 0],
                                                ['store-rel', i64, ['i64->ptr', ep], 8, ['+', fd, 1]],
                                                ['set!', h, ['or', i, [shl, gen, 20]]]
                                            ]
                                        ],
                                        ['call-void', "rt_spin_unlock", lk]
                                    ]
                                ]
                            ],
                            ['if', ['>=', h, 0], [break]],
                            ['set!', step, ['+', step, 1]]
                        ],
                        ['if', ['<', h, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                        [ret, ['fix-word', [shl, h, 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_fd_slot_locked",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', h, 1048576], ['u>=', h, 1152921504606846976]], [ret, 0]],
            [
                'let',
                [[tbl, i64, [load, i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [
                    'let*',
                    [[ep, i64, ['+', tbl, [shl, ['and', h, 1048575], 6]]], [st, i64, [load, i64, ['i64->ptr', ep], 8]]],
                    [
                        'if',
                        [
                            'or',
                            ['==', ['and', st, 2097151], 0],
                            ['!=', ['and', st, 2097152], 0],
                            ['!=', [load, i64, ['i64->ptr', ep], 0], [shr, h, 20]]
                        ],
                        [ret, 0]
                    ],
                    [ret, ep]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_fd_live_p",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', h, 1048576], ['u>=', h, 1152921504606846976]], [ret, 0]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]],
                ['if', ['==', tbl, 0], [ret, 0]],
                [
                    'let*',
                    [
                        [ep, i64, ['+', tbl, [shl, ['and', h, 1048575], 6]]],
                        [st, i64, ['load-acq', i64, ['i64->ptr', ep], 8]],
                        [gen, i64, ['load-acq', i64, ['i64->ptr', ep], 0]]
                    ],
                    [
                        ret,
                        [
                            'if',
                            ['and', ['!=', ['and', st, 2097151], 0], ['==', ['and', st, 2097152], 0], ['==', gen, [shr, h, 20]]],
                            1,
                            0
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit asymmetric-barrier per-worker hazard unpin helper.
% local
xa_acr_reactor_tcp_pin_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_fd_unpin_cur",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[pins, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0]]],
                [
                    'if',
                    ['!=', pins, 0],
                    [
                        'let',
                        [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                        [
                            'if',
                            ['!=', cw, 0],
                            ['store-rel', i64, ['i64->ptr', ['+', pins, [shl, [load, i64, ['i64->ptr', cw], 72], 6]]], 0, 0]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit handle reference get and take routines.
% local
xa_acr_reactor_tcp_ref_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_fd_get",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', h, 1048576], ['u>=', h, 1152921504606846976]], [ret, -1]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]],
                ['if', ['==', tbl, 0], [ret, -1]],
                [
                    'let',
                    [
                        [ep, i64, ['+', tbl, [shl, ['and', h, 1048575], 6]]],
                        [want_gen, i64, [shr, h, 20]],
                        [fd_res, i64, -1],
                        [done, i64, 0]
                    ],
                    [
                        while,
                        ['==', done, 0],
                        [
                            'let',
                            [[st, i64, ['load-acq', i64, ['i64->ptr', ep], 8]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', ['and', st, 2097151], 0],
                                    ['!=', ['and', st, 2097152], 0],
                                    ['>=', ['and', [shr, st, 23], 268435455], 268435454]
                                ],
                                [ret, -1]
                            ],
                            ['if', ['!=', ['load-acq', i64, ['i64->ptr', ep], 0], want_gen], [ret, -1]],
                            [
                                'let',
                                [[nxt, i64, ['+', st, 8388608]]],
                                [
                                    'if',
                                    [
                                        'and',
                                        ['==', ['and', st, 4194304], 0],
                                        ['==', [load, i64, ['i64->ptr', ep], 24], 1],
                                        ['!=', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0], 0]
                                    ],
                                    [
                                        'let',
                                        [[bc, i64, ['and', [shr, st, 51], 7]]],
                                        [
                                            'if',
                                            ['<', bc, 4],
                                            ['set!', nxt, ['+', nxt, 2251799813685248]],
                                            [
                                                'let',
                                                [[cw_p, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                                                [
                                                    'if',
                                                    ['!=', cw_p, 0],
                                                    [
                                                        'let*',
                                                        [
                                                            [ow, i64, ['+', [load, i64, ['i64->ptr', cw_p], 72], 1]],
                                                            [rfd, i64, ['-', ['and', st, 2097151], 1]],
                                                            [
                                                                fdst_p,
                                                                i64,
                                                                [
                                                                    'if',
                                                                    ['u<', rfd, 1048576],
                                                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_fdst"]], 0],
                                                                    0
                                                                ]
                                                            ],
                                                            [
                                                                cell,
                                                                i64,
                                                                [
                                                                    'if',
                                                                    ['!=', fdst_p, 0],
                                                                    ['and', ['load-acq', i64, ['i64->ptr', ['+', ['+', fdst_p, 16], [shl, rfd, 6]]], 0], 65535],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            'if',
                                                            ['and', ['>', ow, 0], ['<=', ow, 256]],
                                                            [
                                                                'if',
                                                                ['or', ['==', cell, ow], ['and', ['==', cell, 0], ['>=', bc, 5]]],
                                                                ['set!', nxt, ['or', nxt, ['or', 4194304, [shl, ow, 54]]]],
                                                                ['if', ['and', ['==', cell, 0], ['<', bc, 5]], ['set!', nxt, ['+', nxt, 2251799813685248]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let-mv',
                                    [[seen, i64], [ok, b1]],
                                    [cas, i64, ['i64->ptr', ep], 8, st, nxt],
                                    [
                                        'if',
                                        ok,
                                        [
                                            'let',
                                            [[g2, i64, ['load-acq', i64, ['i64->ptr', ep], 0]]],
                                            [
                                                'if',
                                                ['==', g2, want_gen],
                                                [progn, ['set!', fd_res, ['-', ['and', st, 2097151], 1]], ['set!', done, 1]],
                                                [progn, ['call-void', "rt_acr_tcp_fd_put", ['or', ['and', h, 1048575], [shl, g2, 20]]], [ret, -1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, fd_res]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_fd_take",
            [[h, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lk, i64, [call, "rt_acr_tcp_fd_lock_ptr", h]]],
                ['call-void', "rt_spin_lock", lk],
                [
                    'let',
                    [[ep, i64, 0], [fd_res, i64, -1], [was_pinned, i64, 0], [done, i64, 0]],
                    [
                        while,
                        ['==', done, 0],
                        ['set!', ep, [call, "rt_acr_tcp_fd_slot_locked", h]],
                        ['if', ['==', ep, 0], [progn, ['call-void', "rt_spin_unlock", lk], [ret, -1]]],
                        [
                            'let',
                            [[st, i64, ['load-acq', i64, ['i64->ptr', ep], 8]]],
                            [
                                'let-mv',
                                [[seen, i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', ep], 8, st, ['+', ['or', st, 2097152], 8388608]],
                                [
                                    'if',
                                    ok,
                                    [
                                        progn,
                                        ['if', ['==', [load, i64, ['i64->ptr', ep], 24], 2], ['call-void', "rt_acr_upb_spill_drop", ep]],
                                        ['set!', was_pinned, ['if', ['!=', ['and', st, 4194304], 0], ['and', [shr, st, 54], 511], 0]],
                                        ['set!', fd_res, ['-', ['and', st, 2097151], 1]],
                                        ['set!', done, 1]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['call-void', "rt_spin_unlock", lk],
                    [
                        'if',
                        ['and', ['>', was_pinned, 0], ['<=', was_pinned, 256]],
                        [
                            'let*',
                            [
                                [cw_c, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]],
                                [my_ow, i64, ['if', ['!=', cw_c, 0], ['+', [load, i64, ['i64->ptr', cw_c], 72], 1], 0]]
                            ],
                            [
                                'if',
                                ['!=', was_pinned, my_ow],
                                [
                                    'let',
                                    [[pins, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins_raw"]], 0]]],
                                    [
                                        'if',
                                        ['!=', pins, 0],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['<', [call, "rt_acr_sys_membarrier", 8, 0], 0],
                                                [
                                                    'let',
                                                    [[ts, i64, ['ptr->i64', [alloca, 16]]]],
                                                    ['store-rel', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0, 0],
                                                    [store, i64, ['i64->ptr', ts], 0, 0],
                                                    [store, i64, ['i64->ptr', ts], 8, 1000000],
                                                    ['sys-void', nanosleep, ts, 0]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[ps, i64, ['+', pins, [shl, ['-', was_pinned, 1], 6]]], [sp, i64, 0]],
                                                [
                                                    while,
                                                    ['==', ['load-acq', i64, ['i64->ptr', ps], 0], h],
                                                    ['set!', sp, ['+', sp, 1]],
                                                    ['if', ['>=', sp, 1024], [progn, ['sys-void', sched_yield], ['set!', sp, 0]], ['spin-hint']]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, fd_res]
                ]
            ]
        ]
    ].

%% Emit handle reference release (split cold closing path from fast register-only CAS) and deadline helper.
% local
xa_acr_reactor_tcp_put_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_fd_put_close",
            [[h, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]],
                    [ep, i64, ['+', tbl, [shl, ['and', h, 1048575], 6]]],
                    [want_gen, i64, [shr, h, 20]],
                    [lk, i64, [call, "rt_acr_tcp_fd_lock_ptr", h]],
                    [done, i64, 0]
                ],
                [
                    while,
                    ['==', done, 0],
                    [
                        'let',
                        [[cfd, i64, -1], [dgram, i64, ['if', ['==', [load, i64, ['i64->ptr', ep], 24], 2], 1, 0]]],
                        ['call-void', "rt_spin_lock", lk],
                        [
                            'let*',
                            [
                                [st2, i64, ['load-acq', i64, ['i64->ptr', ep], 8]],
                                [refs2, i64, ['and', [shr, st2, 23], 268435455]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', ['and', st2, 2097151], 0],
                                    ['==', refs2, 0],
                                    ['!=', [load, i64, ['i64->ptr', ep], 0], want_gen]
                                ],
                                ['set!', done, 1],
                                [
                                    'if',
                                    ['and', ['!=', ['and', st2, 2097152], 0], ['==', refs2, 1]],
                                    [
                                        'let-mv',
                                        [[seen, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', ep], 8, st2, 0],
                                        [
                                            'if',
                                            ok,
                                            [
                                                progn,
                                                ['call-void', "rt_acr_upb_spill_drop", ep],
                                                ['set!', cfd, ['-', ['and', st2, 2097151], 1]],
                                                ['set!', done, 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        'let-mv',
                                        [[seen, i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', ep], 8, st2, ['-', st2, 8388608]],
                                        ['if', ok, ['set!', done, 1]]
                                    ]
                                ]
                            ]
                        ],
                        ['call-void', "rt_spin_unlock", lk],
                        [
                            'if',
                            ['>=', cfd, 0],
                            [progn, ['call-void', "rt_acr_reactor_del_fd", cfd, dgram], ['sys-void', close, cfd]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_fd_put",
            [[h, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['or', ['<', h, 1048576], ['u>=', h, 1152921504606846976]], [ret]],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]],
                ['if', ['==', tbl, 0], [ret]],
                [
                    'let',
                    [[ep, i64, ['+', tbl, [shl, ['and', h, 1048575], 6]]], [want_gen, i64, [shr, h, 20]]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let*',
                            [[st, i64, ['load-acq', i64, ['i64->ptr', ep], 8]], [refs, i64, ['and', [shr, st, 23], 268435455]]],
                            [
                                'if',
                                [
                                    'or',
                                    ['==', ['and', st, 2097151], 0],
                                    ['==', refs, 0],
                                    ['!=', ['load-acq', i64, ['i64->ptr', ep], 0], want_gen]
                                ],
                                [ret]
                            ],
                            [
                                'if',
                                ['and', ['!=', ['and', st, 2097152], 0], ['==', refs, 1]],
                                [tailcall, "rt_acr_tcp_fd_put_close", h]
                            ],
                            [
                                'let-mv',
                                [[seen, i64], [ok, b1]],
                                [cas, i64, ['i64->ptr', ep], 8, st, ['-', st, 8388608]],
                                ['if', ok, [ret]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_net_wait_dl",
            [[deadline, i64], [tmo_ms, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                ['if', ['<', now, 0], [ret, -1, -1]],
                [
                    'let',
                    [
                        [
                            dl0,
                            i64,
                            [
                                'if',
                                ['<', deadline, 0],
                                ['+', now, ['*', ['if', ['>', tmo_ms, 86400000], 86400000, tmo_ms], 1000000]],
                                deadline
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[left, i64, ['-', dl0, now]]],
                        ['if', ['<=', left, 0], [ret, -1, -1]],
                        [
                            'let',
                            [[wms, i64, [sdiv, ['+', left, 999999], 1000000]]],
                            [ret, dl0, ['+', now, ['*', ['if', ['<', wms, 1], 1, wms], 1000000]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the owner-epoch CAS that lib/acr_tls.aln uses to reject stale or handed-off TLS connection states.
% local
xa_acr_reactor_tcp_owner_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_owner_cas",
            [[fd_val, val], [lane_val, val], [expect_val, val], [new_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [lw, i64, ['val->i64', lane_val]],
                    [ew, i64, ['val->i64', expect_val]],
                    [nw, i64, ['val->i64', new_val]]
                ],
                ['if', ['!=', ['and', ['or', ['or', fw, ew], nw], 7], 0], [ret, [nil]]],
                [
                    'if',
                    ['==', lw, 8],
                    [
                        'if',
                        ['or', ['>', ew, -16], ['and', ['!=', nw, -8], ['or', ['>', nw, -16], ['!=', nw, ['-', ew, 8]]]]],
                        [ret, [nil]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['and', ['!=', lw, 0], ['!=', lw, 16]],
                            ['<', ew, 0],
                            [
                                'and',
                                ['!=', nw, -8],
                                ['not', ['and', ['==', lw, 0], ['==', nw, -16]]],
                                ['or', ['<', nw, 0], ['!=', nw, ['+', ew, 8]]]
                            ]
                        ],
                        [ret, [nil]]
                    ]
                ],
                [
                    'let*',
                    [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let*',
                        [
                            [
                                ep,
                                i64,
                                [
                                    '+',
                                    ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0],
                                    [shl, ['and', th, 1048575], 6]
                                ]
                            ],
                            [at, i64, ['+', ep, ['if', ['==', lw, 16], 56, 48]]]
                        ],
                        [
                            'if',
                            ['and', ['==', lw, 16], ['>', ['load-acq', i64, ['i64->ptr', ep], 48], -16]],
                            [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]
                        ],
                        [
                            'let-mv',
                            [[seen, i64], [ok, b1]],
                            [cas, i64, ['i64->ptr', at], 0, ew, nw],
                            ['call-void', "rt_acr_tcp_fd_put", th],
                            [ret, ['if', ok, ['$alien:sym:true'], [nil]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the connect wait and IPv4 listen variants.
% local
xa_acr_reactor_tcp_listen_routines() ->
    [
        [
            routine,
            "rt_acr_connect_wait",
            [[fd, i64], [tmo_ms, i64], [deadline, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [so_err, i64, ['ptr->i64', [alloca, 8]]],
                    [optlen, i64, ['ptr->i64', [alloca, 8]]],
                    [pfd, i64, ['ptr->i64', [alloca, 8]]],
                    [ts, i64, ['ptr->i64', [alloca, 16]]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[wms, i64, -1]],
                        ['if', ['==', tmo_ms, 0], [ret, 0]],
                        [
                            'if',
                            ['>', tmo_ms, 0],
                            [
                                'let',
                                [[left, i64, ['-', deadline, [call, "rt_acr_now_ns"]]]],
                                ['if', ['<=', left, 0], [ret, 0]],
                                ['set!', wms, [sdiv, ['+', left, 999999], 1000000]],
                                ['if', ['<', wms, 1], ['set!', wms, 1]]
                            ]
                        ],
                        ['if', ['<=', [call, "rt_acr_reactor_wait_fd", fd, 4, wms], 0], [ret, 0]],
                        [store, i32, ['i64->ptr', so_err], 0, [trunc, i32, 0]],
                        [store, i32, ['i64->ptr', optlen], 0, [trunc, i32, 4]],
                        [
                            impl,
                            [
                                apple,
                                [
                                    'if',
                                    [
                                        'or',
                                        ['<', [call, "rt_pal_getsockopt", fd, 1, 4, so_err, optlen], 0],
                                        ['!=', [zext, i64, [load, i32, ['i64->ptr', so_err], 0]], 0]
                                    ],
                                    [ret, 0]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'if',
                                    [
                                        'or',
                                        ['<', [sys, getsockopt, fd, 1, 4, so_err, optlen], 0],
                                        ['!=', [zext, i64, [load, i32, ['i64->ptr', so_err], 0]], 0]
                                    ],
                                    [ret, 0]
                                ]
                            ]
                        ],
                        [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, fd]],
                        [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, 4]],
                        [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
                        [store, i64, ['i64->ptr', ts], 0, 0],
                        [store, i64, ['i64->ptr', ts], 8, 0],
                        [
                            'if',
                            ['>', [sys, ppoll, pfd, 1, ts, 0, 8], 0],
                            [
                                'let',
                                [[rev, i64, [zext, i64, [load, i16, ['i64->ptr', pfd], 6]]]],
                                ['if', ['!=', ['and', rev, 24], 0], [ret, 0]],
                                ['if', ['!=', ['and', rev, 4], 0], [ret, 1]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_listen_publish",
            [[lfd, i64], [salen, i64]],
            '->',
            [val],
            [
                'let',
                [[sa_out_i, i64, ['ptr->i64', [alloca, 32]]], [alen_i, i64, ['ptr->i64', [alloca, 8]]]],
                [memset, ['i64->ptr', sa_out_i], 0, 32],
                [store, i32, ['i64->ptr', alen_i], 0, [trunc, i32, salen]],
                [
                    'if',
                    ['<', [call, "rt_acr_sys_getsockname", lfd, sa_out_i, alen_i], 0],
                    [progn, ['sys-void', close, lfd], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [hi, i64, [zext, i64, [load, i8, ['i64->ptr', sa_out_i], 2]]],
                        [lo, i64, [zext, i64, [load, i8, ['i64->ptr', sa_out_i], 3]]],
                        [bport, i64, ['or', [shl, hi, 8], lo]],
                        [pub, val, [call, "rt_acr_tcp_fd_publish", lfd]]
                    ],
                    ['if', ['==', ['val->i64', pub], 7], [ret, [nil]]],
                    [tailcall, "rt_b_cons", pub, ['fix-word', [shl, bport, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_listen",
            [[port_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[pw, i64, ['val->i64', port_val]]],
                ['if', ['!=', ['and', pw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [raw_p, i64, [sar, pw, 3]],
                        [bind_ip, i64, ['if', ['<', raw_p, 0], 0, 16777343]],
                        [port, i64, ['if', ['<', raw_p, 0], ['-', 0, raw_p], raw_p]]
                    ],
                    ['if', ['or', ['<', port, 0], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[lfd, i64, [sys, socket, 2, 526337, 0]]],
                        ['if', ['<', lfd, 0], [ret, [nil]]],
                        [
                            'let',
                            [[one_i, i64, ['ptr->i64', [alloca, 8]]], [sa_i, i64, ['ptr->i64', [alloca, 16]]]],
                            [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                            ['sys-void', setsockopt, lfd, 1, 2, one_i, 4],
                            [memset, ['i64->ptr', sa_i], 0, 16],
                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                            [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, bind_ip]],
                            ['if', ['<', [sys, bind, lfd, sa_i, 16], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            ['if', ['<', [sys, listen, lfd, 4096], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            [tailcall, "rt_acr_tcp_listen_publish", lfd, 16]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_listen_reuseport",
            [[port_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[pw, i64, ['val->i64', port_val]]],
                ['if', ['!=', ['and', pw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [raw_p, i64, [sar, pw, 3]],
                        [bind_ip, i64, ['if', ['<', raw_p, 0], 0, 16777343]],
                        [port, i64, ['if', ['<', raw_p, 0], ['-', 0, raw_p], raw_p]]
                    ],
                    ['if', ['or', ['<', port, 0], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[lfd, i64, [sys, socket, 2, 526337, 0]]],
                        ['if', ['<', lfd, 0], [ret, [nil]]],
                        [
                            'let',
                            [[one_i, i64, ['ptr->i64', [alloca, 8]]], [sa_i, i64, ['ptr->i64', [alloca, 16]]]],
                            [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                            ['sys-void', setsockopt, lfd, 1, 2, one_i, 4],
                            [
                                'if',
                                ['<', [sys, setsockopt, lfd, 1, 15, one_i, 4], 0],
                                [progn, ['sys-void', close, lfd], [ret, [nil]]]
                            ],
                            [memset, ['i64->ptr', sa_i], 0, 16],
                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                            [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, bind_ip]],
                            ['if', ['<', [sys, bind, lfd, sa_i, 16], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            ['if', ['<', [sys, listen, lfd, 4096], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            [tailcall, "rt_acr_tcp_listen_publish", lfd, 16]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit IPv6 reuseport listen, accept, connect and the read entry point.
% local
xa_acr_reactor_tcp_accept_routines() ->
    [
        [
            routine,
            "rt_acr_tcp6_listen_reuseport",
            [[port_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[pw, i64, ['val->i64', port_val]]],
                ['if', ['!=', ['and', pw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [raw_p, i64, [sar, pw, 3]],
                        [loopback, i64, ['if', ['<', raw_p, 0], 0, 1]],
                        [port, i64, ['if', ['<', raw_p, 0], ['-', 0, raw_p], raw_p]]
                    ],
                    ['if', ['or', ['<', port, 0], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[lfd, i64, [sys, socket, 10, 526337, 0]]],
                        ['if', ['<', lfd, 0], [ret, [nil]]],
                        [
                            'let',
                            [[one_i, i64, ['ptr->i64', [alloca, 8]]], [sa_i, i64, ['ptr->i64', [alloca, 32]]]],
                            [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                            ['sys-void', setsockopt, lfd, 1, 2, one_i, 4],
                            [
                                'if',
                                ['<', [sys, setsockopt, lfd, 1, 15, one_i, 4], 0],
                                [progn, ['sys-void', close, lfd], [ret, [nil]]]
                            ],
                            [memset, ['i64->ptr', sa_i], 0, 28],
                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                            ['if', ['!=', loopback, 0], [store, i8, ['i64->ptr', sa_i], 23, [trunc, i8, 1]]],
                            ['if', ['<', [sys, bind, lfd, sa_i, 28], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            ['if', ['<', [sys, listen, lfd, 4096], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            [tailcall, "rt_acr_tcp_listen_publish", lfd, 28]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_accept",
            [[lfd_val, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[lw, i64, ['val->i64', lfd_val]], [tw, i64, ['val->i64', timeout_ms_val]]],
                [
                    'if',
                    ['or', ['!=', ['and', lw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [lh, i64, [sar, lw, 3]],
                        [lfd, i64, [call, "rt_acr_tcp_fd_get", lh]],
                        [tmo_ms, i64, [sar, tw, 3]],
                        [dp, i64, ['ptr->i64', [alloca, 8]]]
                    ],
                    ['if', ['<', lfd, 0], [ret, [nil]]],
                    [store, i64, ['i64->ptr', dp], 0, -1],
                    [
                        'let',
                        [[cfd, i64, [call, "rt_acr_upb_accept", lh, lfd, tmo_ms, dp]]],
                        [
                            'if',
                            ['==', cfd, -1000],
                            ['set!', cfd, [call, "rt_acr_tcp_accept_poll", lh, lfd, tmo_ms, [load, i64, ['i64->ptr', dp], 0]]]
                        ],
                        ['call-void', "rt_acr_tcp_fd_put", lh],
                        ['if', ['<', cfd, 0], [ret, [nil]]],
                        [tailcall, "rt_acr_tcp_accept_publish", cfd]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_accept_poll",
            [[lh, i64], [lfd, i64], [tmo_ms, i64], [dl, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[deadline, i64, dl], [act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                [
                    while,
                    ['==', 1, 1],
                    ['if', ['and', ['!=', act, 0], ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2]], [ret, -4]],
                    ['if', ['==', [call, "rt_acr_tcp_fd_live_p", lh], 0], [ret, -9]],
                    [
                        'let',
                        [[saved, i64, [call, "rt_acr_upb_accept_saved", lh, -1]]],
                        ['if', ['>=', saved, 0], [tailcall, "rt_acr_upb_accept_result", act, lh, lfd, ['+', saved, 1]]]
                    ],
                    [
                        'let*',
                        [
                            [epp, i64, ['if', ['==', tmo_ms, 0], 0, [call, "rt_acr_reactor_fdep_ptr", lfd]]],
                            [
                                tok,
                                i64,
                                [
                                    'if',
                                    ['u<', lfd, 1048576],
                                    ['+', ['if', ['==', epp, 0], 0, [zext, i64, ['load-acq', i32, ['i64->ptr', epp], 0]]], 1],
                                    0
                                ]
                            ],
                            [rc, i64, [sys, accept4, lfd, 0, 0, 526336]],
                            [wdl, i64, -1]
                        ],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['or', ['!=', rc, -11], ['==', tmo_ms, 0]], [ret, rc]],
                        [
                            'if',
                            ['>', tmo_ms, 0],
                            [
                                'let-mv',
                                [[d2, i64], [w2, i64]],
                                [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                ['set!', deadline, d2],
                                ['set!', wdl, w2]
                            ]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['and', ['>', tmo_ms, 0], ['<', wdl, 0]],
                                ['<=', [call, "rt_acr_reactor_wait_fd_tok", lfd, 1, wdl, ['+', lh, 1], tok], 0]
                            ],
                            [ret, -11]
                        ]
                    ]
                ],
                [ret, -11]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_accept_publish",
            [[cfd, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[one_i, i64, ['ptr->i64', [alloca, 8]]]],
                [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                ['sys-void', setsockopt, cfd, 6, 1, one_i, 4],
                [tailcall, "rt_acr_tcp_fd_publish_stream", cfd]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_connect",
            [[host_str, val], [port_val, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [hw, i64, ['val->i64', host_str]],
                    [pw, i64, ['val->i64', port_val]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                ['if', ['!=', ['and', hw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['or', ['!=', ['and', pw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [ho, i64, ['-', hw, 2]],
                        [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
                        [port, i64, [sar, pw, 3]],
                        [tmo_ms, i64, [sar, tw, 3]]
                    ],
                    ['if', ['or', ['<', port, 1], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[ip, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]],
                        ['if', ['<', ip, 0], [ret, [nil]]],
                        [
                            'let',
                            [[fd, i64, [sys, socket, 2, 526337, 0]]],
                            ['if', ['<', fd, 0], [ret, [nil]]],
                            [
                                'let',
                                [
                                    [one_i, i64, ['ptr->i64', [alloca, 8]]],
                                    [sa_i, i64, ['ptr->i64', [alloca, 16]]],
                                    [deadline, i64, -1]
                                ],
                                [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                                ['sys-void', setsockopt, fd, 6, 1, one_i, 4],
                                [memset, ['i64->ptr', sa_i], 0, 16],
                                [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                                [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, ip]],
                                [
                                    'if',
                                    ['>', tmo_ms, 0],
                                    [
                                        'let',
                                        [[now, i64, [call, "rt_acr_now_ns"]]],
                                        ['if', ['<', now, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                        [
                                            'let',
                                            [[tc, i64, ['if', ['>', tmo_ms, 86400000], 86400000, tmo_ms]]],
                                            ['set!', deadline, ['+', now, ['*', tc, 1000000]]]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[rc, i64, [sys, connect, fd, sa_i, 16]]],
                                    ['if', ['==', rc, 0], [tailcall, "rt_acr_tcp_fd_publish_stream", fd]],
                                    [
                                        'if',
                                        ['or', ['==', rc, -115], ['==', rc, -114], ['==', rc, -4]],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['==', [call, "rt_acr_connect_wait", fd, tmo_ms, deadline], 0],
                                                [progn, ['sys-void', close, fd], [ret, [nil]]]
                                            ],
                                            [tailcall, "rt_acr_tcp_fd_publish_stream", fd]
                                        ]
                                    ],
                                    ['sys-void', close, fd],
                                    [ret, [nil]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the TCP read entry point with direct worker-pinned fast dispatch.
% local
xa_acr_reactor_tcp_read_entry_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_read",
            [[fd_val, val], [max_bytes_val, val], [timeout_ms_val, val]],
            '->',
            [val],
            [
                'let',
                [[cw, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0]]],
                ['if', ['==', cw, 0], [tailcall, "rt_acr_tcp_read_stk", fd_val, max_bytes_val, timeout_ms_val]],
                [
                    'let',
                    [
                        [fw, i64, ['val->i64', fd_val]],
                        [mw, i64, ['val->i64', max_bytes_val]],
                        [tw, i64, ['val->i64', timeout_ms_val]]
                    ],
                    [
                        'if',
                        ['==', ['and', ['or', ['or', fw, mw], tw], 7], 0],
                        [
                            'let',
                            [[max_b, i64, [sar, mw, 3]], [th, i64, [sar, fw, 3]]],
                            [
                                'if',
                                [
                                    'and',
                                    ['>', max_b, 0],
                                    ['<=', max_b, 65536],
                                    ['>=', th, 1048576],
                                    ['u<', th, 1152921504606846976],
                                    ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_pbuf_on"]], 0], 0]
                                ],
                                [
                                    'let',
                                    [
                                        [pins, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0]],
                                        [tbl_p, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]
                                    ],
                                    [
                                        'if',
                                        ['and', ['!=', pins, 0], ['!=', tbl_p, 0]],
                                        [
                                            'let',
                                            [[st0, i64, ['load-acq', i64, ['i64->ptr', ['+', tbl_p, [shl, ['and', th, 1048575], 6]]], 8]]],
                                            [
                                                'if',
                                                [
                                                    'and',
                                                    ['!=', ['and', st0, 4194304], 0],
                                                    ['==', ['and', [shr, st0, 54], 511], ['+', [load, i64, ['i64->ptr', cw], 72], 1]]
                                                ],
                                                [
                                                    progn,
                                                    [
                                                        'if',
                                                        ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 8], 0]],
                                                        [tailcall, "rt_w2p_sb_cap_err_val"]
                                                    ],
                                                    [tailcall, "rt_acr_tcp_read_pinned", th, max_b, [sar, tw, 3], pins]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [tailcall, "rt_acr_tcp_read_core", fd_val, max_bytes_val, timeout_ms_val, 0]
            ]
        ]
    ].

%% Emit TCP write, sendfile entry and transfer liveness and deadline helpers.
% local
xa_acr_reactor_tcp_write_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_write_slow",
            [[th, i64], [data_str, val], [tmo_ms, i64], [off0, i64]],
            '->',
            [val],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_acr_tcp_fd_get", th]],
                    [slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', data_str], 2]], 8]],
                    [deadline, i64, -1],
                    [off, i64, off0],
                    [ok, i64, 1]
                ],
                ['if', ['<', fd, 0], [ret, [nil]]],
                [
                    'if',
                    ['==', off, 0],
                    [
                        'let',
                        [[u, val, [call, "rt_acr_upb_write", th, fd, data_str, tmo_ms]]],
                        ['if', ['!=', ['val->i64', u], -8], [ret, u]]
                    ]
                ],
                [
                    while,
                    ['<', off, slen],
                    [
                        'let*',
                        [
                            [p, i64, ['+', ['+', ['-', ['val->i64', data_str], 2], 16], off]],
                            [rc, i64, [sys, sendto, fd, p, ['-', slen, off], 16448, 0, 0]]
                        ],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [
                                'let',
                                [[wdl, i64, -1]],
                                ['if', ['==', tmo_ms, 0], [progn, ['set!', ok, 0], [break]]],
                                [
                                    'if',
                                    ['>', tmo_ms, 0],
                                    [
                                        'let-mv',
                                        [[d2, i64], [w2, i64]],
                                        [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                        ['set!', deadline, d2],
                                        ['set!', wdl, w2]
                                    ]
                                ],
                                ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [progn, ['set!', ok, 0], [break]]],
                                [
                                    'if',
                                    ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 4, wdl, ['+', th, 1]], 0],
                                    [progn, ['set!', ok, 0], [break]]
                                ],
                                [continue]
                            ]
                        ],
                        ['if', ['<=', rc, 0], [progn, ['set!', ok, 0], [break]]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                ['call-void', "rt_acr_tcp_fd_put", th],
                [ret, ['if', ['!=', ok, 0], ['fix-word', [shl, off, 3]], [nil]]]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_write_pinned",
            [[th, i64], [data_str, val], [tmo_ms, i64], [pins, i64], [cw, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'let',
                [[tbl, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0]]],
                ['if', ['==', tbl, 0], [ret, [nil]]],
                [
                    'let*',
                    [
                        [wid, i64, [load, i64, ['i64->ptr', cw], 72]],
                        [ep, i64, ['+', tbl, [shl, ['and', th, 1048575], 6]]],
                        [ps, i64, ['+', pins, [shl, wid, 6]]]
                    ],
                    ['store-rel', i64, ['i64->ptr', ps], 0, th],
                    [
                        'let',
                        [[st, i64, ['load-acq', i64, ['i64->ptr', ep], 8]]],
                        [
                            'if',
                            [
                                'and',
                                ['!=', ['and', st, 2097151], 0],
                                ['==', ['and', st, 6291456], 4194304],
                                ['==', ['and', [shr, st, 54], 511], ['+', wid, 1]],
                                ['==', ['load-acq', i64, ['i64->ptr', ep], 0], [shr, th, 20]],
                                ['==', ['load-acq', i64, ['i64->ptr', ep], 40], 0]
                            ],
                            [
                                'let',
                                [[slen, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', data_str], 2]], 8]]],
                                ['if', ['==', slen, 0], [progn, ['store-rel', i64, ['i64->ptr', ps], 0, 0], [ret, ['fix-word', 0]]]],
                                [
                                    'let',
                                    [[fd, i64, ['-', ['and', st, 2097151], 1]], [rc, i64, -4]],
                                    [
                                        while,
                                        ['==', rc, -4],
                                        ['set!', rc, [sys, sendto, fd, ['+', ['-', ['val->i64', data_str], 2], 16], slen, 16448, 0, 0]]
                                    ],
                                    ['store-rel', i64, ['i64->ptr', ps], 0, 0],
                                    ['if', ['==', rc, slen], [ret, ['fix-word', [shl, rc, 3]]]],
                                    [
                                        'if',
                                        ['==', rc, -11],
                                        [
                                            'if',
                                            ['==', tmo_ms, 0],
                                            [ret, [nil]],
                                            [tailcall, "rt_acr_tcp_write_slow", th, data_str, tmo_ms, 0]
                                        ]
                                    ],
                                    ['if', ['>', rc, 0], [tailcall, "rt_acr_tcp_write_slow", th, data_str, tmo_ms, rc]],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ps], 0, 0],
                                [tailcall, "rt_acr_tcp_write_slow", th, data_str, tmo_ms, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_write_err",
            [[kind, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['==', kind, 0], ['call-void', "rt_err_not_num"], ['call-void', "rt_err_not_str"]],
            [ret, [nil]]
        ],
        [
            routine,
            "rt_acr_tcp_write",
            [[fd_val, val], [data_str, val], [timeout_ms_val, val]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['and', ['==', ['tc-load', sandbox], 2], ['==', ['and', ['tc-load', 'caps-mask'], 8], 0]],
                [tailcall, "rt_w2p_sb_cap_err_val"]
            ],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [dw, i64, ['val->i64', data_str]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [tailcall, "rt_acr_tcp_write_err", 0]
                ],
                [
                    'if',
                    ['==', ['and', dw, 7], 5],
                    [tailcall, "rt_acr_tcp_xfer", fd_val, data_str, timeout_ms_val, 0]
                ],
                ['if', ['!=', ['and', dw, 7], 2], [tailcall, "rt_acr_tcp_write_err", 1]],
                [
                    'let*',
                    [
                        [th, i64, [sar, fw, 3]],
                        [tmo_ms, i64, [sar, tw, 3]],
                        [pins, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_pins"]], 0]],
                        [
                            cw,
                            i64,
                            ['if', ['!=', pins, 0], [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0], 0]
                        ],
                        [on, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_pbuf_on"]], 0]],
                        [slen, i64, [load, i64, ['i64->ptr', ['-', dw, 2]], 8]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', cw, 0],
                            ['>=', th, 1048576],
                            ['u<', th, 1152921504606846976],
                            [
                                'or',
                                ['==', on, 0],
                                [
                                    'and',
                                    ['==', ['and', on, 65536], 0],
                                    ['<=', slen, 65536],
                                    [
                                        'or',
                                        ['<', slen, 16384],
                                        ['==', ['and', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_p3_ok"]], 0], 4], 0]
                                    ]
                                ]
                            ]
                        ],
                        [tailcall, "rt_acr_tcp_write_pinned", th, data_str, tmo_ms, pins, cw]
                    ],
                    [tailcall, "rt_acr_tcp_write_slow", th, data_str, tmo_ms, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_sendfile",
            [[fd_val, val], [spec, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [sw, i64, ['val->i64', spec]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', sw, 7], 5], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [tailcall, "rt_acr_tcp_xfer", fd_val, spec, timeout_ms_val, 1]
            ]
        ],
        [
            routine,
            "rt_acr_xfer_live",
            [[act, i64], [deadline, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2], [ret, 0]],
            ['if', ['<', deadline, 0], [ret, 1]],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                [ret, ['if', ['or', ['<', now, 0], ['>=', now, deadline]], 0, 1]]
            ]
        ],
        [
            routine,
            "rt_acr_xfer_deadline",
            [[tmo_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', tmo_ms, 0], [ret, -1]],
            [
                'let',
                [[now, i64, [call, "rt_acr_now_ns"]]],
                ['if', ['<', now, 0], [ret, 0]],
                [ret, ['+', now, ['*', ['if', ['>', tmo_ms, 86400000], 86400000, tmo_ms], 1000000]]]
            ]
        ]
    ].

%% Emit the shared non-blocking transfer loop.
% local
xa_acr_reactor_tcp_xfer_routines() ->
    [[routine, "rt_acr_tcp_xfer", [[fd_val, val], [spec, val], [timeout_ms_val, val], [allow_file, i64]], '->', [val], ['let*', [
        [fw, i64, ['val->i64', fd_val]],
        [sw, i64, ['val->i64', spec]],
        [tw, i64, ['val->i64', timeout_ms_val]],
        [so, i64, ['-', sw, 5]]
    ], [
        'if',
        [
            'or',
            ['!=', ['and', [load, i64, ['i64->ptr', so], 0], 248], 104],
            ['!=', [load, i64, ['i64->ptr', so], 8], 5]
        ],
        [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
    ], [
        'let',
        [
            [e0, i64, [load, i64, ['i64->ptr', so], 16]],
            [e1, i64, [load, i64, ['i64->ptr', so], 24]],
            [e2, i64, [load, i64, ['i64->ptr', so], 32]],
            [e3, i64, [load, i64, ['i64->ptr', so], 40]],
            [e4, i64, [load, i64, ['i64->ptr', so], 48]]
        ],
        [
            'if',
            [
                'or',
                ['!=', ['and', e0, 7], 0],
                ['!=', ['and', e1, 7], 2],
                ['!=', ['and', e2, 7], 0],
                ['!=', ['and', e3, 7], 0],
                ['!=', ['and', e4, 7], 2]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [
                [op, i64, [sar, e0, 3]],
                [th, i64, [sar, fw, 3]],
                [tmo_ms, i64, [sar, tw, 3]],
                [a, i64, [sar, e2, 3]],
                [b, i64, [sar, e3, 3]]
            ],
            ['if', ['!=', ['if', ['==', op, 1], 1, 0], allow_file], [ret, [nil]]],
            ['if', ['==', op, 3], [ret, ['fix-word', [shl, [call, "rt_acr_uring_probe"], 3]]]],
            ['if', ['==', op, 4], [ret, ['fix-word', [shl, [call, "rt_acr_uring_shards"], 3]]]],
            ['if', ['==', op, 5], [ret, ['fix-word', [shl, [call, "rt_acr_upb_test_stat", a], 3]]]],
            [
                'if',
                ['==', op, 6],
                [
                    'let',
                    [[fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[rc, i64, [sys, shutdown, fd, 1]]],
                        ['call-void', "rt_acr_tcp_fd_put", th],
                        [ret, ['if', ['<', rc, 0], [nil], ['fix-word', 0]]]
                    ]
                ]
            ],
            [
                'if',
                ['==', op, 1],
                [
                    progn,
                    ['call-void', "rt_w1s_chk_cap", 2],
                    [
                        'let*',
                        [
                            [po, i64, ['-', [load, i64, ['i64->ptr', ['-', ['val->i64', spec], 5]], 24], 2]],
                            [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                            [pstack, i64, ['ptr->i64', [alloca, 4096]]]
                        ],
                        ['if', ['or', ['<', a, 0], ['<=', plen, 0], ['>=', plen, 4096]], [ret, ['fix-word', -8]]],
                        [
                            'let-mv',
                            [[cpath, i64], ['_pcap', i64]],
                            [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                            ['if', ['==', cpath, 0], [ret, ['fix-word', -8]]],
                            [
                                'let*',
                                [
                                    [deadline, i64, [call, "rt_acr_xfer_deadline", tmo_ms]],
                                    [act, i64, [call, "rt_acr_current_actor"]],
                                    [fd, i64, [call, "rt_acr_tcp_fd_get", th]]
                                ],
                                ['if', ['<', fd, 0], [ret, [nil]]],
                                [
                                    'let-mv',
                                    [[ffd, i64], ['rem', i64]],
                                    [call, "rt_acr_tcp_file_open", cpath, a, b],
                                    [
                                        'let',
                                        [
                                            [
                                                xlen,
                                                i64,
                                                [load, i64, ['i64->ptr', ['-', [load, i64, ['i64->ptr', ['-', ['val->i64', spec], 5]], 48], 2]], 8]
                                            ]
                                        ],
                                        ['if', ['<', ffd, 0], [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, ['fix-word', -8]]]],
                                        [
                                            'if',
                                            ['>=', ['+', 'rem', xlen], 1152921504606846976],
                                            [progn, ['sys-void', close, ffd], ['call-void', "rt_acr_tcp_fd_put", th], [ret, ['fix-word', -8]]]
                                        ],
                                        [
                                            'if',
                                            ['==', [call, "rt_acr_xfer_live", act, deadline], 0],
                                            [progn, ['sys-void', close, ffd], ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]
                                        ],
                                        [
                                            'let',
                                            [[off, i64, 0], [ok, i64, 1]],
                                            [
                                                while,
                                                ['<', off, xlen],
                                                ['if', ['==', [call, "rt_acr_xfer_live", act, deadline], 0], [progn, ['set!', ok, 0], [break]]],
                                                [
                                                    'let*',
                                                    [
                                                        [xs, i64, [load, i64, ['i64->ptr', ['-', ['val->i64', spec], 5]], 48]],
                                                        [p, i64, ['+', ['+', ['-', xs, 2], 16], off]],
                                                        [left, i64, ['-', xlen, off]],
                                                        [chunk, i64, ['if', ['>', left, 262144], 262144, left]],
                                                        [rc, i64, [sys, sendto, fd, p, chunk, ['if', ['or', ['>', 'rem', 0], ['<', chunk, left]], 49216, 16448], 0, 0]]
                                                    ],
                                                    ['if', ['==', rc, -4], [continue]],
                                                    [
                                                        'if',
                                                        ['==', rc, -11],
                                                        [progn, ['if', ['==', tmo_ms, 0], [progn, ['set!', ok, 0], [break]]], ['let-mv', [[wr, i64], [d2, i64]], [call, "rt_acr_reactor_wait_op", fd, 4, deadline, tmo_ms, ['+', th, 1], 0], ['set!', deadline, d2], ['if', ['<=', wr, 0], [progn, ['set!', ok, 0], [break]]]], [continue]]
                                                    ],
                                                    ['if', ['<=', rc, 0], [progn, ['set!', ok, 0], [break]]],
                                                    ['set!', off, ['+', off, rc]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[stp, i64, ['ptr->i64', [alloca, 16]]]],
                                                [store, i64, ['i64->ptr', stp], 0, a],
                                                [store, i64, ['i64->ptr', stp], 8, deadline],
                                                [
                                                    'let',
                                                    [[sent, i64, ['if', ['!=', ok, 0], [call, "rt_acr_tcp_sendfile_impl", th, fd, ffd, 'rem', tmo_ms, stp], -1]]],
                                                    ['sys-void', close, ffd],
                                                    ['call-void', "rt_acr_tcp_fd_put", th],
                                                    [ret, ['if', ['<', sent, 0], [nil], ['fix-word', [shl, ['+', off, sent], 3]]]]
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
                'if',
                ['==', op, 2],
                [
                    'let',
                    [[fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[sfd, i64, ['if', ['==', a, th], -1, [call, "rt_acr_tcp_fd_get", a]]]],
                        ['if', ['<', sfd, 0], [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]],
                        [
                            'let',
                            [[tot, i64, [call, "rt_acr_tcp_splice_impl", th, fd, a, sfd, b, tmo_ms]]],
                            ['call-void', "rt_acr_tcp_fd_put", a],
                            ['call-void', "rt_acr_tcp_fd_put", th],
                            [ret, ['if', ['<', tot, 0], [nil], ['fix-word', [shl, tot, 3]]]]
                        ]
                    ]
                ]
            ],
            [ret, [nil]]
        ]
    ]]]].

%% Emit sendfile file opening and transfer, the ring probe and TCP close.
% local
xa_acr_reactor_tcp_sendfile_routines() ->
    [
        [
            routine,
            "rt_acr_tcp_file_open",
            [[cpath, i64], [off, i64], [cnt, i64]],
            '->',
            [i64, i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [nofollow, i64, ['if', ['==', ['arch-id'], 0], 131072, 32768]],
                    [oflags, i64, ['or', 526336, ['if', ['==', ['tc-load', sandbox], 2], nofollow, 0]]],
                    [ffd, i64, [sys, openat, -100, cpath, oflags, 0]]
                ],
                ['if', ['<', ffd, 0], [ret, -1, 0]],
                [
                    'let*',
                    [
                        [st_i, i64, ['ptr->i64', [alloca, 48]]],
                        [src, i64, [call, "rt_acr_dio_stat_fd", ffd, st_i]],
                        [mode, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 0]]],
                        [fsize, i64, ['if', ['<', src, 0], 0, [load, i64, ['i64->ptr', st_i], 8]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['<', src, 0],
                            ['!=', ['and', mode, 61440], 32768],
                            ['<', fsize, 0],
                            ['>=', fsize, 1152921504606846976],
                            ['>', off, fsize],
                            ['and', ['>=', cnt, 0], ['>', cnt, ['-', fsize, off]]]
                        ],
                        [progn, ['sys-void', close, ffd], [ret, -1, 0]]
                    ],
                    [ret, ffd, ['if', ['<', cnt, 0], ['-', fsize, off], cnt]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp_sendfile_impl",
            [[th, i64], [fd, i64], [ffd, i64], [rem0, i64], [tmo_ms, i64], [stp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [offp, i64, stp],
                    [act, i64, [call, "rt_acr_current_actor"]],
                    ['rem', i64, rem0],
                    [tot, i64, 0],
                    [deadline, i64, [load, i64, ['i64->ptr', stp], 8]],
                    [ok, i64, 1]
                ],
                [
                    while,
                    ['>', 'rem', 0],
                    ['if', ['==', [call, "rt_acr_xfer_live", act, deadline], 0], [progn, ['set!', ok, 0], [break]]],
                    [
                        'let',
                        [
                            [
                                rc,
                                i64,
                                [call, "rt_acr_sys_sendfile", fd, ffd, offp, ['if', ['>', 'rem', 1048576], 1048576, 'rem']]
                            ]
                        ],
                        ['if', ['==', rc, -4], [continue]],
                        [
                            'if',
                            ['==', rc, -11],
                            [
                                progn,
                                ['if', ['==', tmo_ms, 0], [progn, ['set!', ok, 0], [break]]],
                                [
                                    'let-mv',
                                    [[wr, i64], [d2, i64]],
                                    [call, "rt_acr_reactor_wait_op", fd, 4, deadline, tmo_ms, ['+', th, 1], 0],
                                    ['set!', deadline, d2],
                                    ['if', ['<=', wr, 0], [progn, ['set!', ok, 0], [break]]]
                                ],
                                [continue]
                            ]
                        ],
                        ['if', ['==', rc, 0], [break]],
                        ['if', ['<', rc, 0], [progn, ['set!', ok, 0], [break]]],
                        ['set!', tot, ['+', tot, rc]],
                        ['set!', 'rem', ['-', 'rem', rc]]
                    ]
                ],
                [
                    'if',
                    ['and', ['!=', ok, 0], ['==', [call, "rt_acr_xfer_live", act, deadline], 0]],
                    ['set!', ok, 0]
                ],
                [ret, ['if', ['!=', ok, 0], tot, -1]]
            ]
        ],
        [
            routine,
            "rt_acr_uring_probe",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [android, [ret, -38]],
                [
                    portable,
                    [
                        'let',
                        [[params, i64, ['ptr->i64', [alloca, 128]]], [i, i64, 0]],
                        [while, ['<', i, 128], [store, i64, ['i64->ptr', ['+', params, i]], 0, 0], ['set!', i, ['+', i, 8]]],
                        [
                            'let',
                            [[rfd, i64, [call, "rt_acr_sys_io_uring_setup", 4, params]]],
                            ['if', ['<', rfd, 0], [ret, rfd]],
                            ['sys-void', close, rfd],
                            [
                                ret,
                                [
                                    'or',
                                    1,
                                    [
                                        'if',
                                        ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0],
                                        0,
                                        ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_p3_ok"]], 0]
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
            "rt_acr_tcp_close",
            [[fd_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[fw, i64, ['val->i64', fd_val]]],
                ['if', ['!=', ['and', fw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_take", th]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    ['call-void', "rt_acr_reactor_cancel_key_fd", ['+', th, 1], fd],
                    ['if', ['!=', [call, "rt_acr_upb_accept_close", th, fd], 0], [ret, ['$alien:sym:true']]],
                    ['sys-void', shutdown, fd, 2],
                    ['call-void', "rt_acr_tcp_fd_put", th],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ]
    ].

%% Return Alien-S v2 routines for the owned TCP handle table and all 6 non-blocking IPv4 TCP primitives.
xa_acr_reactor_tcp_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_tcp_table_routines(),
            xa_acr_reactor_tcp_pin_routines(),
            xa_acr_reactor_tcp_ref_routines(),
            xa_acr_reactor_tcp_put_routines(),
            xa_acr_reactor_tcp_owner_routines(),
            xa_acr_reactor_tcp_listen_routines(),
            xa_acr_reactor_tcp_accept_routines(),
            xa_acr_reactor_tcp_read_entry_routines(),
            xa_acr_reactor_tcp_write_routines(),
            xa_acr_reactor_tcp_xfer_routines(),
            xa_acr_reactor_tcp_sendfile_routines()
        ]
    ).

%% Emit the IPv6 literal parser.
% local
xa_acr_reactor_v6_parse_routines() ->
    [
        [
            routine,
            "rt_acr_parse_ipv6",
            [[s_ptr, i64], [slen, i64], [out16, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'if',
                ['==', slen, 9],
                [
                    'let',
                    [[lc, i64, ['val->i64', [data, "acr_d_reactor_localhost"]]], [eq_p, i64, 1], [k, i64, 0]],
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
                    [
                        'if',
                        ['!=', eq_p, 0],
                        [
                            progn,
                            [memset, ['i64->ptr', out16], 0, 16],
                            [store, i8, ['i64->ptr', out16], 15, [trunc, i8, 1]],
                            [ret, 1]
                        ]
                    ]
                ]
            ],
            ['if', ['or', ['<', slen, 2], ['>', slen, 45]], [ret, 0]],
            [
                'let',
                [[groups, i64, ['ptr->i64', [alloca, 16]]], [ng, i64, 0], [dc_idx, i64, -1], [pos, i64, 0]],
                [memset, ['i64->ptr', groups], 0, 16],
                [
                    'if',
                    ['==', [zext, i64, [load, i8, ['i64->ptr', s_ptr], 0]], 58],
                    [
                        progn,
                        ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', s_ptr], 1]], 58], [ret, 0]],
                        ['set!', dc_idx, 0],
                        ['set!', pos, 2]
                    ]
                ],
                [
                    while,
                    ['<', pos, slen],
                    ['if', ['>=', ng, 8], [ret, 0]],
                    [
                        'let',
                        [[gstart, i64, pos], [gval, i64, 0], [nd, i64, 0]],
                        [
                            while,
                            ['<', pos, slen],
                            [
                                'let',
                                [[c, i64, [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]]], [d, i64, -1]],
                                [
                                    'if',
                                    ['and', ['>=', c, 48], ['<=', c, 57]],
                                    ['set!', d, ['-', c, 48]],
                                    [
                                        'if',
                                        ['and', ['>=', c, 97], ['<=', c, 102]],
                                        ['set!', d, ['-', c, 87]],
                                        ['if', ['and', ['>=', c, 65], ['<=', c, 70]], ['set!', d, ['-', c, 55]]]
                                    ]
                                ],
                                ['if', ['<', d, 0], [break]],
                                ['set!', gval, ['or', [shl, gval, 4], d]],
                                ['set!', nd, ['+', nd, 1]],
                                ['if', ['>', nd, 4], [ret, 0]],
                                ['set!', pos, ['+', pos, 1]]
                            ]
                        ],
                        ['if', ['==', nd, 0], [ret, 0]],
                        [
                            'if',
                            ['and', ['<', pos, slen], ['==', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 46]],
                            [
                                progn,
                                ['if', ['or', ['and', ['==', ng, 0], ['<', dc_idx, 0]], ['>', ng, 6]], [ret, 0]],
                                [
                                    'let',
                                    [[ip4, i64, [call, "rt_w2p_parse_ipv4", ['+', s_ptr, gstart], ['-', slen, gstart]]]],
                                    ['if', ['<', ip4, 0], [ret, 0]],
                                    [store, i8, ['i64->ptr', groups], ['*', ng, 2], [trunc, i8, ['and', ip4, 255]]],
                                    [store, i8, ['i64->ptr', groups], ['+', ['*', ng, 2], 1], [trunc, i8, ['and', [shr, ip4, 8], 255]]],
                                    [store, i8, ['i64->ptr', groups], ['+', ['*', ng, 2], 2], [trunc, i8, ['and', [shr, ip4, 16], 255]]],
                                    [store, i8, ['i64->ptr', groups], ['+', ['*', ng, 2], 3], [trunc, i8, ['and', [shr, ip4, 24], 255]]],
                                    ['set!', ng, ['+', ng, 2]],
                                    ['set!', pos, slen],
                                    [break]
                                ]
                            ]
                        ],
                        [store, i8, ['i64->ptr', groups], ['*', ng, 2], [trunc, i8, ['and', [shr, gval, 8], 255]]],
                        [store, i8, ['i64->ptr', groups], ['+', ['*', ng, 2], 1], [trunc, i8, ['and', gval, 255]]],
                        ['set!', ng, ['+', ng, 1]],
                        ['if', ['==', pos, slen], [break]],
                        ['if', ['!=', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 58], [ret, 0]],
                        ['set!', pos, ['+', pos, 1]],
                        ['if', ['==', pos, slen], [ret, 0]],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', s_ptr], pos]], 58],
                            [
                                progn,
                                ['if', ['>=', dc_idx, 0], [ret, 0]],
                                ['set!', dc_idx, ng],
                                ['set!', pos, ['+', pos, 1]],
                                ['if', ['==', pos, slen], [break]]
                            ]
                        ]
                    ]
                ],
                [memset, ['i64->ptr', out16], 0, 16],
                [
                    'if',
                    ['<', dc_idx, 0],
                    [
                        progn,
                        ['if', ['!=', ng, 8], [ret, 0]],
                        [
                            'let',
                            [[i, i64, 0]],
                            [
                                while,
                                ['<', i, 16],
                                [store, i8, ['i64->ptr', out16], i, [load, i8, ['i64->ptr', groups], i]],
                                ['set!', i, ['+', i, 1]]
                            ]
                        ],
                        [ret, 1]
                    ],
                    [
                        progn,
                        ['if', ['>=', ng, 8], [ret, 0]],
                        [
                            'let',
                            [
                                [head_b, i64, ['*', dc_idx, 2]],
                                [zero_b, i64, ['*', ['-', 8, ng], 2]],
                                [tail_b, i64, ['*', ['-', ng, dc_idx], 2]],
                                [i, i64, 0]
                            ],
                            [
                                while,
                                ['<', i, head_b],
                                [store, i8, ['i64->ptr', out16], i, [load, i8, ['i64->ptr', groups], i]],
                                ['set!', i, ['+', i, 1]]
                            ],
                            ['set!', i, 0],
                            [
                                while,
                                ['<', i, tail_b],
                                [
                                    store,
                                    i8,
                                    ['i64->ptr', out16],
                                    ['+', ['+', head_b, zero_b], i],
                                    [load, i8, ['i64->ptr', groups], ['+', head_b, i]]
                                ],
                                ['set!', i, ['+', i, 1]]
                            ],
                            [ret, 1]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit IPv4/IPv6 address formatting and IPv6 TCP listen.
% local
xa_acr_reactor_v6_fmt_routines() ->
    [
        [
            routine,
            "rt_acr_fmt_ipv4",
            [[ip_ptr, i64]],
            '->',
            [val],
            [
                'let',
                [[buf, i64, ['ptr->i64', [alloca, 24]]], [pos, i64, 0], [oct, i64, 0]],
                [
                    while,
                    ['<', oct, 4],
                    [
                        'if',
                        ['>', oct, 0],
                        [progn, [store, i8, ['i64->ptr', buf], pos, [trunc, i8, 46]], ['set!', pos, ['+', pos, 1]]]
                    ],
                    [
                        'let',
                        [[v, i64, [zext, i64, [load, i8, ['i64->ptr', ip_ptr], oct]]]],
                        [
                            'if',
                            ['>=', v, 100],
                            [
                                'let*',
                                [
                                    [d0, i64, [sdiv, v, 100]],
                                    [r0, i64, ['-', v, ['*', d0, 100]]],
                                    [d1, i64, [sdiv, r0, 10]],
                                    [d2, i64, ['-', r0, ['*', d1, 10]]]
                                ],
                                [store, i8, ['i64->ptr', buf], pos, [trunc, i8, ['+', 48, d0]]],
                                [store, i8, ['i64->ptr', buf], ['+', pos, 1], [trunc, i8, ['+', 48, d1]]],
                                [store, i8, ['i64->ptr', buf], ['+', pos, 2], [trunc, i8, ['+', 48, d2]]],
                                ['set!', pos, ['+', pos, 3]]
                            ],
                            [
                                'if',
                                ['>=', v, 10],
                                [
                                    'let*',
                                    [[d1, i64, [sdiv, v, 10]], [d2, i64, ['-', v, ['*', d1, 10]]]],
                                    [store, i8, ['i64->ptr', buf], pos, [trunc, i8, ['+', 48, d1]]],
                                    [store, i8, ['i64->ptr', buf], ['+', pos, 1], [trunc, i8, ['+', 48, d2]]],
                                    ['set!', pos, ['+', pos, 2]]
                                ],
                                [
                                    progn,
                                    [store, i8, ['i64->ptr', buf], pos, [trunc, i8, ['+', 48, v]]],
                                    ['set!', pos, ['+', pos, 1]]
                                ]
                            ]
                        ]
                    ],
                    ['set!', oct, ['+', oct, 1]]
                ],
                [ret, [call, "rt_w1s_str_from_buf", buf, pos]]
            ]
        ],
        [
            routine,
            "rt_acr_fmt_ipv6",
            [[addr16, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [ws, i64, ['ptr->i64', [alloca, 64]]],
                    [buf, i64, ['ptr->i64', [alloca, 48]]],
                    [i, i64, 0],
                    [best_pos, i64, -1],
                    [best_len, i64, 0],
                    [cur_pos, i64, -1],
                    [cur_len, i64, 0]
                ],
                [
                    while,
                    ['<', i, 8],
                    [
                        'let*',
                        [
                            [hi, i64, [zext, i64, [load, i8, ['i64->ptr', addr16], ['*', i, 2]]]],
                            [lo, i64, [zext, i64, [load, i8, ['i64->ptr', addr16], ['+', ['*', i, 2], 1]]]],
                            [w, i64, ['or', [shl, hi, 8], lo]]
                        ],
                        [store, i64, ['i64->ptr', ws], ['*', i, 8], w],
                        [
                            'if',
                            ['==', w, 0],
                            [
                                progn,
                                ['if', ['<', cur_pos, 0], ['set!', cur_pos, i]],
                                ['set!', cur_len, ['+', cur_len, 1]],
                                [
                                    'if',
                                    ['and', ['>=', cur_len, 2], ['>', cur_len, best_len]],
                                    [progn, ['set!', best_pos, cur_pos], ['set!', best_len, cur_len]]
                                ]
                            ],
                            [progn, ['set!', cur_pos, -1], ['set!', cur_len, 0]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'let',
                    [[pos, i64, 0]],
                    ['set!', i, 0],
                    [
                        while,
                        ['<', i, 8],
                        [
                            'if',
                            ['and', ['>=', best_len, 2], ['==', i, best_pos]],
                            [
                                progn,
                                [store, i8, ['i64->ptr', buf], pos, [trunc, i8, 58]],
                                [store, i8, ['i64->ptr', buf], ['+', pos, 1], [trunc, i8, 58]],
                                ['set!', pos, ['+', pos, 2]],
                                ['set!', i, ['+', i, best_len]],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['>', i, 0], ['not', ['and', ['>=', best_len, 2], ['==', i, ['+', best_pos, best_len]]]]],
                            [progn, [store, i8, ['i64->ptr', buf], pos, [trunc, i8, 58]], ['set!', pos, ['+', pos, 1]]]
                        ],
                        [
                            'let',
                            [[w, i64, [load, i64, ['i64->ptr', ws], ['*', i, 8]]], [started, i64, 0], [sh, i64, 12]],
                            [
                                while,
                                ['>=', sh, 0],
                                [
                                    'let',
                                    [[nib, i64, ['and', [shr, w, sh], 15]]],
                                    [
                                        'if',
                                        ['or', ['!=', nib, 0], ['!=', started, 0], ['==', sh, 0]],
                                        [
                                            'let',
                                            [[ch, i64, ['if', ['<', nib, 10], ['+', 48, nib], ['+', 87, nib]]]],
                                            [store, i8, ['i64->ptr', buf], pos, [trunc, i8, ch]],
                                            ['set!', pos, ['+', pos, 1]],
                                            ['set!', started, 1]
                                        ]
                                    ]
                                ],
                                ['set!', sh, ['-', sh, 4]]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, [call, "rt_w1s_str_from_buf", buf, pos]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_tcp6_listen",
            [[port_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[pw, i64, ['val->i64', port_val]]],
                ['if', ['!=', ['and', pw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [raw_p, i64, [sar, pw, 3]],
                        [loopback, i64, ['if', ['<', raw_p, 0], 0, 1]],
                        [port, i64, ['if', ['<', raw_p, 0], ['-', 0, raw_p], raw_p]]
                    ],
                    ['if', ['or', ['<', port, 0], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[lfd, i64, [sys, socket, 10, 526337, 0]]],
                        ['if', ['<', lfd, 0], [ret, [nil]]],
                        [
                            'let',
                            [[one_i, i64, ['ptr->i64', [alloca, 8]]], [sa_i, i64, ['ptr->i64', [alloca, 32]]]],
                            [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                            ['sys-void', setsockopt, lfd, 1, 2, one_i, 4],
                            [memset, ['i64->ptr', sa_i], 0, 28],
                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                            ['if', ['!=', loopback, 0], [store, i8, ['i64->ptr', sa_i], 23, [trunc, i8, 1]]],
                            ['if', ['<', [sys, bind, lfd, sa_i, 28], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            ['if', ['<', [sys, listen, lfd, 4096], 0], [progn, ['sys-void', close, lfd], [ret, [nil]]]],
                            [tailcall, "rt_acr_tcp_listen_publish", lfd, 28]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit IPv6 TCP connect and UDP bind.
% local
xa_acr_reactor_v6_udp_bind_routines() ->
    [
        [
            routine,
            "rt_acr_tcp6_connect",
            [[host_str, val], [port_val, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [hw, i64, ['val->i64', host_str]],
                    [pw, i64, ['val->i64', port_val]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                ['if', ['!=', ['and', hw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'if',
                    ['or', ['!=', ['and', pw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [ho, i64, ['-', hw, 2]],
                        [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
                        [port, i64, [sar, pw, 3]],
                        [tmo_ms, i64, [sar, tw, 3]]
                    ],
                    ['if', ['or', ['<', port, 1], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[sa_i, i64, ['ptr->i64', [alloca, 32]]]],
                        [memset, ['i64->ptr', sa_i], 0, 28],
                        ['if', ['==', [call, "rt_acr_parse_ipv6", ['+', ho, 16], hlen, ['+', sa_i, 8]], 0], [ret, [nil]]],
                        [
                            'let',
                            [[fd, i64, [sys, socket, 10, 526337, 0]]],
                            ['if', ['<', fd, 0], [ret, [nil]]],
                            [
                                'let',
                                [[one_i, i64, ['ptr->i64', [alloca, 8]]], [deadline, i64, -1]],
                                [store, i32, ['i64->ptr', one_i], 0, [trunc, i32, 1]],
                                ['sys-void', setsockopt, fd, 6, 1, one_i, 4],
                                [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                                [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                [
                                    'if',
                                    ['>', tmo_ms, 0],
                                    [
                                        'let',
                                        [[now, i64, [call, "rt_acr_now_ns"]]],
                                        ['if', ['<', now, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                        [
                                            'let',
                                            [[tc, i64, ['if', ['>', tmo_ms, 86400000], 86400000, tmo_ms]]],
                                            ['set!', deadline, ['+', now, ['*', tc, 1000000]]]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[rc, i64, [sys, connect, fd, sa_i, 28]]],
                                    ['if', ['==', rc, 0], [tailcall, "rt_acr_tcp_fd_publish_stream", fd]],
                                    [
                                        'if',
                                        ['or', ['==', rc, -115], ['==', rc, -114], ['==', rc, -4]],
                                        [
                                            progn,
                                            [
                                                'if',
                                                ['==', [call, "rt_acr_connect_wait", fd, tmo_ms, deadline], 0],
                                                [progn, ['sys-void', close, fd], [ret, [nil]]]
                                            ],
                                            [tailcall, "rt_acr_tcp_fd_publish_stream", fd]
                                        ]
                                    ],
                                    ['sys-void', close, fd],
                                    [ret, [nil]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_bind",
            [[host_str, val], [port_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[hw, i64, ['val->i64', host_str]], [pw, i64, ['val->i64', port_val]]],
                ['if', ['!=', ['and', hw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                ['if', ['!=', ['and', pw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[ho, i64, ['-', hw, 2]], [hlen, i64, [load, i64, ['i64->ptr', ho], 8]], [port, i64, [sar, pw, 3]]],
                    ['if', ['or', ['<', port, 0], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [
                            [sa_i, i64, ['ptr->i64', [alloca, 32]]],
                            [sa_out_i, i64, ['ptr->i64', [alloca, 32]]],
                            [alen_i, i64, ['ptr->i64', [alloca, 8]]],
                            [af, i64, 0],
                            [salen, i64, 0]
                        ],
                        [memset, ['i64->ptr', sa_i], 0, 28],
                        [
                            'if',
                            ['==', hlen, 0],
                            [
                                progn,
                                ['set!', af, 2],
                                ['set!', salen, 16],
                                [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                                [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, 0]]
                            ],
                            [
                                'let',
                                [[ip4, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]],
                                [
                                    'if',
                                    ['>=', ip4, 0],
                                    [
                                        progn,
                                        ['set!', af, 2],
                                        ['set!', salen, 16],
                                        [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                                        [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                        [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                        [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, ip4]]
                                    ],
                                    [
                                        'if',
                                        ['!=', [call, "rt_acr_parse_ipv6", ['+', ho, 16], hlen, ['+', sa_i, 8]], 0],
                                        [
                                            progn,
                                            ['set!', af, 10],
                                            ['set!', salen, 28],
                                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]]
                                        ],
                                        [ret, [nil]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[fd, i64, [sys, socket, af, 526338, 0]]],
                            ['if', ['<', fd, 0], [ret, [nil]]],
                            ['if', ['<', [sys, bind, fd, sa_i, salen], 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                            [memset, ['i64->ptr', sa_out_i], 0, 28],
                            [store, i32, ['i64->ptr', alen_i], 0, [trunc, i32, 28]],
                            [
                                'if',
                                ['<', [call, "rt_acr_sys_getsockname", fd, sa_out_i, alen_i], 0],
                                [progn, ['sys-void', close, fd], [ret, [nil]]]
                            ],
                            [
                                'let*',
                                [
                                    [hi, i64, [zext, i64, [load, i8, ['i64->ptr', sa_out_i], 2]]],
                                    [lo, i64, [zext, i64, [load, i8, ['i64->ptr', sa_out_i], 3]]],
                                    [bport, i64, ['or', [shl, hi, 8], lo]],
                                    [pub, val, [call, "rt_acr_tcp_fd_publish_kind", fd, 2]]
                                ],
                                ['if', ['==', ['val->i64', pub], 7], [ret, [nil]]],
                                [tailcall, "rt_b_cons", pub, ['fix-word', [shl, bport, 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the UDP FIFO copy, drain and page reclaim shared by recvfrom and recvmmsg.
xa_acr_reactor_udp_fifo_routines() ->
    [
        [
            routine,
            "rt_acr_udp_copy_msg",
            [[src, ptr], [p, ptr], [maxb, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [iov, ptr, ['i64->ptr', [load, i64, p, 16]]],
                    [n, i64, [zext, i64, [load, i32, src, 8]]],
                    [k, i64, ['if', ['<', n, maxb], n, maxb]]
                ],
                [
                    memcpy,
                    ['i64->ptr', [load, i64, p, 0]],
                    ['i64->ptr', ['+', ['ptr->i64', src], 16]],
                    [zext, i64, [load, i32, src, 0]]
                ],
                [
                    'if',
                    ['>', k, 0],
                    [memcpy, ['i64->ptr', [load, i64, iov, 0]], ['i64->ptr', ['+', ['ptr->i64', src], 44]], k]
                ],
                [store, i32, p, 56, [trunc, i32, k]]
            ]
        ],
        [
            routine,
            "rt_acr_udp_reclaim",
            [[a, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [hi, i64, ['+', ['+', a, 4096], [load, i64, ['i64->ptr', a], 88]]],
                    [pg, i64, [call, "rt_acr_pagesz"]]
                ],
                ['if', ['==', pg, 0], [ret]],
                [
                    'let',
                    [[lo, i64, ['and', ['+', ['+', a, 4096], ['-', pg, 1]], ['-', 0, pg]]]],
                    [
                        'if',
                        ['or', ['<=', hi, lo], ['==', [call, "rt_acr_madvise", lo, ['-', hi, lo], 4], 0]],
                        [store, i64, ['i64->ptr', a], 88, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_pop",
            [[a, i64], [mvec, i64], [cnt, i64], [maxb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [head, i64, [load, i64, ['i64->ptr', a], 40]],
                    [tail, i64, [load, i64, ['i64->ptr', a], 48]],
                    [i, i64, 0]
                ],
                [
                    while,
                    ['and', ['<', i, cnt], ['!=', head, tail]],
                    [
                        'let*',
                        [
                            [src, ptr, ['i64->ptr', ['+', ['+', a, 4096], ['*', ['and', head, 63], 69632]]]],
                            [p, ptr, ['i64->ptr', ['+', mvec, [shl, i, 6]]]]
                        ],
                        ['call-void', "rt_acr_udp_copy_msg", src, p, maxb]
                    ],
                    ['set!', i, ['+', i, 1]],
                    ['set!', head, ['+', head, 1]]
                ],
                [
                    'if',
                    ['and', ['>', i, 0], ['==', head, tail]],
                    [
                        progn,
                        ['call-void', "rt_acr_udp_reclaim", a],
                        [store, i64, ['i64->ptr', a], 40, 0],
                        [store, i64, ['i64->ptr', a], 48, 0]
                    ],
                    [store, i64, ['i64->ptr', a], 40, head]
                ],
                [ret, i]
            ]
        ]
    ].

%% Emit UDP multishot receive routing, parking and retirement handoff.
xa_acr_reactor_udp_mshot_routines() ->
    [[
        routine,
        "rt_acr_udp_mshot_recv",
        [[th, i64], [fd, i64], [mvec, i64], [cnt, i64], [maxb, i64], [tmo, i64]],
        '->',
        [i64, i64],
        [attrs, noguard],
        [
            'let',
            [
                [
                    ep,
                    i64,
                    [
                        '+',
                        ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_tcp_fd_tbl"]], 0],
                        [shl, ['and', th, 1048575], 6]
                    ]
                ]
            ],
            ['if', ['!=', [load, i64, ['i64->ptr', ep], 24], 2], [ret, -1000, -1]],
            [
                'if',
                ['!=', ['load-acq', i64, ['i64->ptr', ep], 16], 0],
                [ret, [call, "rt_acr_udp_spill_take", th, ep, mvec, cnt, maxb], -1]
            ],
            [
                'if',
                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_reactor_inited"]], 0], 0],
                [
                    'if',
                    ['==', [call, "rt_acr_parse_env_u64", ['val->i64', [data, "acr_d_env_uring"]], 19, 0, 0, 1], 0],
                    [ret, -1000, -1],
                    ['call-void', "rt_acr_reactor_ensure"]
                ]
            ],
            [
                'if',
                ['==', ['and', ['load-acq', i64, ['i64->ptr', ['sym-addr', "acr_uring_p3_ok"]], 0], 2], 0],
                [ret, -1000, -1]
            ],
            [
                'let',
                [[deadline, i64, -1], [w, i64, ['ptr->i64', [alloca, 208]]], [polled, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let*',
                        [
                            [sb, i64, [call, "rt_acr_reactor_lock_route", fd, 1]],
                            [r, i64, ['if', ['==', [load, i64, ['i64->ptr', sb], 64], 0], 0, [load, i64, ['i64->ptr', sb], 48]]],
                            [a, i64, ['if', ['==', r, 0], 0, [call, "rt_acr_udp_state", r, fd]]]
                        ],
                        [
                            'if',
                            ['==', [call, "rt_acr_tcp_fd_live_p", th], 0],
                            [progn, ['call-void', "rt_spin_unlock", sb], [ret, -9, deadline]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['!=', ['load-acq', i64, ['i64->ptr', ep], 16], 0],
                                ['==', r, 0],
                                ['==', ['and', [load, i64, ['i64->ptr', r], 240], 8192], 0]
                            ],
                            [
                                progn,
                                ['store-rel', i64, ['i64->ptr', ep], 16, 1],
                                ['call-void', "rt_spin_unlock", sb],
                                [ret, [call, "rt_acr_udp_spill_take", th, ep, mvec, cnt, maxb], deadline]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', a, 0], ['!=', tmo, 0]],
                            [
                                progn,
                                ['set!', a, [call, "rt_acr_udp_new", r, fd, th]],
                                [
                                    'if',
                                    ['==', a, 0],
                                    [
                                        progn,
                                        ['store-rel', i64, ['i64->ptr', ep], 16, 1],
                                        ['call-void', "rt_spin_unlock", sb],
                                        [ret, -1000, deadline]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['!=', a, 0], ['!=', [load, i64, ['i64->ptr', a], 40], [load, i64, ['i64->ptr', a], 48]]],
                            [
                                'let',
                                [[n, i64, [call, "rt_acr_udp_pop", a, mvec, cnt, maxb]]],
                                ['call-void', "rt_spin_unlock", sb],
                                [ret, n, deadline]
                            ]
                        ],
                        [
                            'if',
                            ['or', ['==', a, 0], ['==', [load, i64, ['i64->ptr', a], 24], 0]],
                            [
                                'let',
                                [[f, i64, ['if', ['==', a, 0], 0, [load, i64, ['i64->ptr', a], 32]]]],
                                [
                                    'if',
                                    ['!=', ['and', f, 8], 0],
                                    [
                                        progn,
                                        ['store-rel', i64, ['i64->ptr', ep], 16, 1],
                                        ['call-void', "rt_spin_unlock", sb],
                                        [ret, -1000, deadline]
                                    ]
                                ],
                                [
                                    'if',
                                    ['or', ['==', tmo, 0], ['!=', ['and', f, 16], 0]],
                                    [
                                        'let',
                                        [[n, i64, [call, "rt_acr_sys_recvmmsg", fd, mvec, cnt, 64, 0]]],
                                        ['if', ['==', n, -4], [progn, ['call-void', "rt_spin_unlock", sb], [continue]]],
                                        [
                                            'if',
                                            ['or', ['==', tmo, 0], ['!=', n, -11]],
                                            [
                                                progn,
                                                ['call-void', "rt_spin_unlock", sb],
                                                [ret, ['if', ['or', ['>', n, 0], ['==', n, -11]], n, -1000], deadline]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['==', tmo, 0],
                            [
                                progn,
                                ['call-void', "rt_spin_unlock", sb],
                                [
                                    'if',
                                    ['or', ['!=', polled, 0], ['==', [call, "rt_acr_uring_local_p", sb], 0]],
                                    [ret, -11, deadline]
                                ],
                                ['set!', polled, 1],
                                [
                                    'call-void',
                                    "rt_acr_reactor_poll_shard",
                                    [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122896]], 0],
                                    0,
                                    0,
                                    0,
                                    0
                                ],
                                [continue]
                            ]
                        ],
                        [
                            'if',
                            ['==', [call, "rt_acr_udp_arm", sb, r, a, fd], 0],
                            [progn, ['call-void', "rt_spin_unlock", sb], [ret, -1000, deadline]]
                        ],
                        [
                            'let',
                            [[dl, i64, 0]],
                            [
                                'if',
                                ['>', tmo, 0],
                                [
                                    'let-mv',
                                    [[d2, i64], [w2, i64]],
                                    [call, "rt_acr_net_wait_dl", deadline, tmo],
                                    ['set!', deadline, d2],
                                    ['set!', dl, w2]
                                ]
                            ],
                            [
                                'if',
                                ['<', dl, 0],
                                [
                                    progn,
                                    ['call-void', "rt_acr_udp_wait_cancelled", sb, fd],
                                    ['call-void', "rt_spin_unlock", sb],
                                    [ret, -11, deadline]
                                ]
                            ],
                            ['call-void', "rt_acr_upb_fill", w, fd, th, 27, 0, dl],
                            [store, i64, ['i64->ptr', w], 112, 8],
                            [store, i64, ['i64->ptr', w], 168, maxb],
                            [store, i64, ['i64->ptr', w], 184, mvec],
                            [store, i64, ['i64->ptr', w], 192, cnt],
                            [
                                'let*',
                                [[rc, i64, [call, "rt_acr_upb_park", sb, w, 0]], [filled, i64, [load, i64, ['i64->ptr', w], 176]]],
                                ['if', ['>', filled, 0], [ret, filled, deadline]],
                                ['if', ['and', ['<=', rc, 0], ['!=', rc, -1000]], [ret, rc, deadline]]
                            ]
                        ]
                    ]
                ],
                [ret, -11, deadline]
            ]
        ]
    ], [
        routine,
        "rt_acr_udp_spill_take",
        [[th, i64], [ep, i64], [mvec, i64], [cnt, i64], [maxb, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['==', ['load-acq', i64, ['i64->ptr', ep], 32], 0], [ret, -1000]],
        [
            'let*',
            [[lk, i64, [call, "rt_acr_tcp_fd_lock_ptr", th]], [n, i64, 0]],
            ['call-void', "rt_spin_lock", lk],
            [
                'let',
                [[a, i64, [load, i64, ['i64->ptr', ep], 32]]],
                ['if', ['!=', a, 0], ['set!', n, [call, "rt_acr_udp_pop", a, mvec, cnt, maxb]]]
            ],
            ['call-void', "rt_spin_unlock", lk],
            [ret, ['if', ['==', n, 0], -1000, n]]
        ]
    ], [
        routine,
        "rt_acr_udp_arm",
        [[sb, i64], [r, i64], [a, i64], [fd, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['!=', [load, i64, ['i64->ptr', a], 24], 0], [ret, 1]],
        [
            'let',
            [[id, i64, [call, "rt_acr_upb_token_locked", r, fd, 1]]],
            ['if', ['==', id, 0], [ret, 0]],
            ['if', ['==', [call, "rt_acr_uring_enqueue_locked", r, id, 0], 0], [ret, 0]],
            [store, i64, ['i64->ptr', a], 24, id],
            ['if', ['==', [call, "rt_acr_uring_local_p", sb], 0], ['call-void', "rt_acr_uring_kick", sb]],
            [ret, 1]
        ]
    ], [
        routine,
        "rt_acr_udp_mshot_one",
        [[th, i64], [fd, i64], [buf, i64], [sa, i64], [maxb, i64], [tmo, i64]],
        '->',
        [i64, i64],
        [attrs, noguard],
        [
            'let',
            [[m, i64, ['ptr->i64', [alloca, 64]]], [iov, i64, ['ptr->i64', [alloca, 16]]]],
            [memset, ['i64->ptr', m], 0, 64],
            [store, i64, ['i64->ptr', m], 0, sa],
            [store, i32, ['i64->ptr', m], 8, [trunc, i32, 32]],
            [store, i64, ['i64->ptr', m], 16, iov],
            [store, i64, ['i64->ptr', m], 24, 1],
            [store, i64, ['i64->ptr', iov], 0, buf],
            [store, i64, ['i64->ptr', iov], 8, maxb],
            [
                'let-mv',
                [[rc, i64], [dl, i64]],
                [call, "rt_acr_udp_mshot_recv", th, fd, m, 1, maxb, tmo],
                [
                    ret,
                    ['if', ['>', rc, 0], [zext, i64, [load, i32, ['i64->ptr', m], 56]], ['if', ['==', rc, 0], -11, rc]],
                    dl
                ]
            ]
        ]
    ]].

%% Emit UDP send, receive and close.
% local
xa_acr_reactor_v6_udp_io_routines() ->
    [
        [
            routine,
            "rt_acr_udp_send_to",
            [[fd_val, val], [host_str, val], [port_val, val], [data_str, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [hw, i64, ['val->i64', host_str]],
                    [pw, i64, ['val->i64', port_val]],
                    [dw, i64, ['val->i64', data_str]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', pw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', hw, 7], 2], ['!=', ['and', dw, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [ho, i64, ['-', hw, 2]],
                        [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
                        [port, i64, [sar, pw, 3]],
                        [tmo_ms, i64, [sar, tw, 3]]
                    ],
                    ['if', ['or', ['<', port, 1], ['>', port, 65535]], [ret, [nil]]],
                    [
                        'let',
                        [[sa_i, i64, ['ptr->i64', [alloca, 32]]], [salen, i64, 0]],
                        [memset, ['i64->ptr', sa_i], 0, 28],
                        [
                            'let',
                            [[ip4, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]],
                            [
                                'if',
                                ['>=', ip4, 0],
                                [
                                    progn,
                                    ['set!', salen, 16],
                                    [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                                    [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                    [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                    [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, ip4]]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_acr_parse_ipv6", ['+', ho, 16], hlen, ['+', sa_i, 8]], 0],
                                    [
                                        progn,
                                        ['set!', salen, 28],
                                        [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                                        [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                        [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]]
                                    ],
                                    [ret, [nil]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [th, i64, [sar, fw, 3]],
                                [fd, i64, [call, "rt_acr_tcp_fd_get", th]],
                                [deadline, i64, -1],
                                [rc, i64, -1]
                            ],
                            ['if', ['<', fd, 0], [ret, [nil]]],
                            [
                                while,
                                ['==', 1, 1],
                                [
                                    'let*',
                                    [[doff, i64, ['-', ['val->i64', data_str], 2]], [slen, i64, [load, i64, ['i64->ptr', doff], 8]]],
                                    ['set!', rc, [sys, sendto, fd, ['+', doff, 16], slen, 16448, sa_i, salen]]
                                ],
                                ['if', ['==', rc, -4], [continue]],
                                ['if', ['!=', rc, -11], [break]],
                                ['if', ['==', tmo_ms, 0], [break]],
                                [
                                    'let',
                                    [[wdl, i64, -1]],
                                    [
                                        'if',
                                        ['>', tmo_ms, 0],
                                        [
                                            'let-mv',
                                            [[d2, i64], [w2, i64]],
                                            [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                            ['set!', deadline, d2],
                                            ['set!', wdl, w2]
                                        ]
                                    ],
                                    ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                                    ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 4, wdl, ['+', th, 1]], 0], [break]]
                                ]
                            ],
                            ['call-void', "rt_acr_tcp_fd_put", th],
                            [ret, ['if', ['<', rc, 0], [nil], ['fix-word', [shl, rc, 3]]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_recv_from",
            [[fd_val, val], [max_bytes_val, val], [timeout_ms_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [mw, i64, ['val->i64', max_bytes_val]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', mw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[max_b, i64, [sar, mw, 3]], [tmo_ms, i64, [sar, tw, 3]]],
                    ['if', ['or', ['<', max_b, 0], ['>', max_b, 16777216]], [ret, [nil]]],
                    [
                        'let*',
                        [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                        ['if', ['<', fd, 0], [ret, [nil]]],
                        [
                            'let',
                            [
                                [sbuf, i64, ['ptr->i64', [alloca, 4096]]],
                                [sa_i, i64, ['ptr->i64', [alloca, 128]]],
                                [alen_i, i64, ['ptr->i64', [alloca, 8]]],
                                [buf, i64, 0],
                                [mcap, i64, 0],
                                [deadline, i64, -1],
                                [rc, i64, -1]
                            ],
                            [memset, ['i64->ptr', sa_i], 0, 128],
                            [
                                'if',
                                ['<=', max_b, 4096],
                                ['set!', buf, sbuf],
                                [
                                    'let*',
                                    [[cap, i64, ['and', ['+', max_b, 4095], -4096]], [m, i64, [sys, mmap, 0, cap, 3, 34, -1, 0]]],
                                    [
                                        'if',
                                        ['or', ['<=', m, 0], ['u>', m, -4096]],
                                        [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]
                                    ],
                                    ['set!', buf, m],
                                    ['set!', mcap, cap]
                                ]
                            ],
                            [
                                'let-mv',
                                [[nr, i64], [dl, i64]],
                                [call, "rt_acr_udp_mshot_one", th, fd, buf, sa_i, max_b, tmo_ms],
                                ['set!', rc, nr],
                                ['set!', deadline, dl]
                            ],
                            [
                                while,
                                ['==', rc, -1000],
                                [memset, ['i64->ptr', sa_i], 0, 128],
                                [store, i32, ['i64->ptr', alen_i], 0, [trunc, i32, 128]],
                                ['set!', rc, [sys, recvfrom, fd, buf, max_b, 64, sa_i, alen_i]],
                                ['if', ['==', rc, -4], [progn, ['set!', rc, -1000], [continue]]],
                                ['if', ['!=', rc, -11], [break]],
                                ['if', ['==', tmo_ms, 0], [break]],
                                [
                                    'let',
                                    [[wdl, i64, -1]],
                                    [
                                        'if',
                                        ['>', tmo_ms, 0],
                                        [
                                            'let-mv',
                                            [[d2, i64], [w2, i64]],
                                            [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                            ['set!', deadline, d2],
                                            ['set!', wdl, w2]
                                        ]
                                    ],
                                    ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                                    ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 1, wdl, ['+', th, 1]], 0], [break]]
                                ],
                                ['set!', rc, -1000]
                            ],
                            ['call-void', "rt_acr_tcp_fd_put", th],
                            ['if', ['<', rc, 0], [progn, ['if', ['>', mcap, 0], ['sys-void', munmap, buf, mcap]], [ret, [nil]]]],
                            [
                                'let',
                                [
                                    [
                                        payload,
                                        val,
                                        ['if', ['==', rc, 0], [data, "acr_d_reactor_empty"], [call, "rt_w1s_str_from_buf", buf, rc]]
                                    ]
                                ],
                                ['if', ['>', mcap, 0], ['sys-void', munmap, buf, mcap]],
                                [
                                    'let*',
                                    [
                                        [fam, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', sa_i], 0]], 65535]],
                                        [phi, i64, [zext, i64, [load, i8, ['i64->ptr', sa_i], 2]]],
                                        [plo, i64, [zext, i64, [load, i8, ['i64->ptr', sa_i], 3]]],
                                        [pport, i64, ['or', [shl, phi, 8], plo]],
                                        [
                                            peer_ip,
                                            val,
                                            [
                                                'if',
                                                ['==', fam, 2],
                                                [call, "rt_acr_fmt_ipv4", ['+', sa_i, 4]],
                                                ['if', ['==', fam, 10], [call, "rt_acr_fmt_ipv6", ['+', sa_i, 8]], [data, "acr_d_reactor_empty"]]
                                            ]
                                        ],
                                        [l2, val, [call, "rt_b_cons", ['fix-word', [shl, pport, 3]], [nil]]],
                                        [l1, val, [call, "rt_b_cons", peer_ip, l2]]
                                    ],
                                    [tailcall, "rt_b_cons", payload, l1]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [routine, "rt_acr_udp_close", [[fd_val, val]], '->', [val], [tailcall, "rt_acr_tcp_close", fd_val]]
    ].

%% Emit batched UDP receive routine using Linux recvmmsg(2) with non-blocking recvfrom fallback.
% local
xa_acr_reactor_v6_udp_recv_batch_routine() ->
    [[routine, "rt_acr_udp_recv_batch", [[fd_val, val], [max_bytes_val, val], [max_count_val, val], [timeout_ms_val, val]], '->', [val], ['call-void', "rt_w1s_chk_cap", 8], ['let', [
        [fw, i64, ['val->i64', fd_val]],
        [mw, i64, ['val->i64', max_bytes_val]],
        [cw, i64, ['val->i64', max_count_val]],
        [tw, i64, ['val->i64', timeout_ms_val]]
    ], [
        'if',
        [
            'or',
            ['!=', ['and', fw, 7], 0],
            ['!=', ['and', mw, 7], 0],
            ['!=', ['and', cw, 7], 0],
            ['!=', ['and', tw, 7], 0]
        ],
        [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
    ], ['let', [[max_b, i64, [sar, mw, 3]], [cnt, i64, [sar, cw, 3]], [tmo_ms, i64, [sar, tw, 3]]], ['if', ['or', ['<', max_b, 0], ['>', max_b, 65536], ['<=', cnt, 0]], [ret, [nil]]], ['if', ['>', cnt, 64], ['set!', cnt, 64]], ['let*', [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]], ['if', ['<', fd, 0], [ret, [nil]]], [
        'let*',
        [
            [stride, i64, ['and', ['+', max_b, 7], -8]],
            [mvec_sz, i64, [shl, cnt, 6]],
            [iov_sz, i64, [shl, cnt, 4]],
            [sa_sz, i64, [shl, cnt, 5]],
            [
                tot,
                i64,
                ['+', ['+', ['+', mvec_sz, iov_sz], sa_sz], ['*', cnt, ['if', ['>', stride, 0], stride, 8]]]
            ],
            [cap, i64, ['if', ['<=', tot, 69632], 69632, ['and', ['+', tot, 4095], -4096]]],
            [slab, i64, 0]
        ],
        [
            'if',
            ['==', cap, 69632],
            [
                'let',
                [[cbase, i64, ['sym-addr', "acr_udp_batch_cache"]], [s, i64, 0]],
                [
                    while,
                    ['and', ['<', s, 4], ['==', slab, 0]],
                    [
                        'let',
                        [[p, i64, [xchg, i64, ['i64->ptr', ['+', cbase, [shl, s, 3]]], 0, 0]]],
                        ['if', ['!=', p, 0], ['set!', slab, p]]
                    ],
                    ['set!', s, ['+', s, 1]]
                ]
            ]
        ],
        ['if', ['==', slab, 0], ['set!', slab, [sys, mmap, 0, cap, 3, 34, -1, 0]]],
        [
            'if',
            ['or', ['<=', slab, 0], ['u>', slab, -4096]],
            [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]
        ],
        [
            'let',
            [
                [mvec, i64, slab],
                [iovs, i64, ['+', slab, mvec_sz]],
                [sas, i64, ['+', ['+', slab, mvec_sz], iov_sz]],
                [bufs, i64, ['+', ['+', ['+', slab, mvec_sz], iov_sz], sa_sz]],
                [bstride, i64, ['if', ['>', stride, 0], stride, 8]],
                [alen_i, i64, ['ptr->i64', [alloca, 8]]],
                [deadline, i64, -1],
                [rc, i64, -1],
                [i, i64, 0],
                [try_mshot, i64, 1]
            ],
            [
                while,
                ['==', 1, 1],
                [memset, ['i64->ptr', mvec], 0, mvec_sz],
                [memset, ['i64->ptr', sas], 0, sa_sz],
                ['set!', i, 0],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[mp, i64, ['+', mvec, [shl, i, 6]]], [ip, i64, ['+', iovs, [shl, i, 4]]]],
                        [store, i64, ['i64->ptr', ip], 0, ['+', bufs, ['*', i, bstride]]],
                        [store, i64, ['i64->ptr', ip], 8, max_b],
                        [store, i64, ['i64->ptr', mp], 0, ['+', sas, [shl, i, 5]]],
                        [store, i32, ['i64->ptr', mp], 8, [trunc, i32, 32]],
                        [store, i64, ['i64->ptr', mp], 16, ip],
                        [store, i64, ['i64->ptr', mp], 24, 1]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['!=', try_mshot, 0],
                    [
                        progn,
                        ['set!', try_mshot, 0],
                        [
                            'let-mv',
                            [[nr, i64], [dl, i64]],
                            [call, "rt_acr_udp_mshot_recv", th, fd, mvec, cnt, max_b, tmo_ms],
                            ['set!', rc, nr],
                            ['set!', deadline, dl]
                        ],
                        ['if', ['!=', rc, -1000], [break]]
                    ]
                ],
                ['set!', rc, [call, "rt_acr_sys_recvmmsg", fd, mvec, cnt, 64, 0]],
                [
                    'if',
                    ['==', rc, -38],
                    [
                        'let',
                        [[k, i64, 0]],
                        ['set!', rc, 0],
                        [
                            while,
                            ['<', k, cnt],
                            [store, i32, ['i64->ptr', alen_i], 0, [trunc, i32, 32]],
                            [
                                'let',
                                [
                                    [
                                        r,
                                        i64,
                                        [sys, recvfrom, fd, ['+', bufs, ['*', k, bstride]], max_b, 64, ['+', sas, [shl, k, 5]], alen_i]
                                    ]
                                ],
                                ['if', ['==', r, -4], [continue]],
                                ['if', ['<', r, 0], [progn, ['if', ['==', k, 0], ['set!', rc, r]], [break]]],
                                [store, i32, ['i64->ptr', ['+', mvec, [shl, k, 6]]], 56, [trunc, i32, r]],
                                ['set!', k, ['+', k, 1]],
                                ['set!', rc, k]
                            ]
                        ]
                    ]
                ],
                ['if', ['==', rc, -4], [continue]],
                ['if', ['!=', rc, -11], [break]],
                ['if', ['==', tmo_ms, 0], [break]],
                [
                    'let',
                    [[wdl, i64, -1]],
                    [
                        'if',
                        ['>', tmo_ms, 0],
                        [
                            'let-mv',
                            [[d2, i64], [w2, i64]],
                            [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                            ['set!', deadline, d2],
                            ['set!', wdl, w2]
                        ]
                    ],
                    ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                    ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 1, wdl, ['+', th, 1]], 0], [break]]
                ]
            ],
            ['call-void', "rt_acr_tcp_fd_put", th],
            [
                'if',
                ['<=', rc, 0],
                [
                    progn,
                    [
                        'let',
                        [[kept, i64, 0]],
                        [
                            'if',
                            ['==', cap, 69632],
                            [
                                'let',
                                [[cbase, i64, ['sym-addr', "acr_udp_batch_cache"]], [s, i64, 0]],
                                [
                                    while,
                                    ['and', ['<', s, 4], ['==', kept, 0]],
                                    [
                                        'let-mv',
                                        [['_o', i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', ['+', cbase, [shl, s, 3]]], 0, 0, slab],
                                        ['if', ok, ['set!', kept, 1]]
                                    ],
                                    ['set!', s, ['+', s, 1]]
                                ]
                            ]
                        ],
                        ['if', ['==', kept, 0], ['sys-void', munmap, slab, cap]]
                    ],
                    [ret, [nil]]
                ]
            ],
            [
                'let',
                [[acc, val, [nil]], [j, i64, ['-', rc, 1]]],
                [
                    while,
                    ['>=', j, 0],
                    [
                        'let*',
                        [
                            [n, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', mvec, [shl, j, 6]]], 56]]],
                            [
                                payload,
                                val,
                                [
                                    'if',
                                    ['==', n, 0],
                                    [data, "acr_d_reactor_empty"],
                                    [call, "rt_w1s_str_from_buf", ['+', bufs, ['*', j, bstride]], n]
                                ]
                            ],
                            [sa, i64, ['+', sas, [shl, j, 5]]],
                            [fam, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', sa], 0]], 65535]],
                            [
                                pport,
                                i64,
                                [
                                    'or',
                                    [shl, [zext, i64, [load, i8, ['i64->ptr', sa], 2]], 8],
                                    [zext, i64, [load, i8, ['i64->ptr', sa], 3]]
                                ]
                            ],
                            [
                                peer_ip,
                                val,
                                [
                                    'if',
                                    ['==', fam, 2],
                                    [call, "rt_acr_fmt_ipv4", ['+', sa, 4]],
                                    ['if', ['==', fam, 10], [call, "rt_acr_fmt_ipv6", ['+', sa, 8]], [data, "acr_d_reactor_empty"]]
                                ]
                            ],
                            [l2, val, [call, "rt_b_cons", ['fix-word', [shl, pport, 3]], [nil]]],
                            [l1, val, [call, "rt_b_cons", peer_ip, l2]],
                            [item, val, [call, "rt_b_cons", payload, l1]]
                        ],
                        ['set!', acc, [call, "rt_b_cons", item, acc]]
                    ],
                    ['set!', j, ['-', j, 1]]
                ],
                [
                    'let',
                    [[kept, i64, 0]],
                    [
                        'if',
                        ['==', cap, 69632],
                        [
                            'let',
                            [[cbase, i64, ['sym-addr', "acr_udp_batch_cache"]], [s, i64, 0]],
                            [
                                while,
                                ['and', ['<', s, 4], ['==', kept, 0]],
                                [
                                    'let-mv',
                                    [['_o', i64], [ok, b1]],
                                    [cas, i64, ['i64->ptr', ['+', cbase, [shl, s, 3]]], 0, 0, slab],
                                    ['if', ok, ['set!', kept, 1]]
                                ],
                                ['set!', s, ['+', s, 1]]
                            ]
                        ]
                    ],
                    ['if', ['==', kept, 0], ['sys-void', munmap, slab, cap]]
                ],
                [ret, acc]
            ]
        ]
    ]]]]]].

%% Emit batched UDP send routine using Linux sendmmsg(2) with non-blocking sendto fallback.
% local
xa_acr_reactor_v6_udp_send_batch_routine() ->
    [[routine, "rt_acr_udp_send_batch", [[fd_val, val], [host_str, val], [port_val, val], [pkts_val, val], [timeout_ms_val, val]], '->', [val], ['call-void', "rt_w1s_chk_cap", 8], ['let', [
        [fw, i64, ['val->i64', fd_val]],
        [hw, i64, ['val->i64', host_str]],
        [pw, i64, ['val->i64', port_val]],
        [tw, i64, ['val->i64', timeout_ms_val]]
    ], [
        'if',
        ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', pw, 7], 0], ['!=', ['and', tw, 7], 0]],
        [progn, ['call-void', "rt_err_not_num"], [ret, ['fix-word', [shl, -1, 3]]]]
    ], [
        'if',
        ['!=', ['and', hw, 7], 2],
        [progn, ['call-void', "rt_err_not_str"], [ret, ['fix-word', [shl, -1, 3]]]]
    ], [
        'let*',
        [
            [ho, i64, ['-', hw, 2]],
            [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
            [port, i64, [sar, pw, 3]],
            [tmo_ms, i64, [sar, tw, 3]]
        ],
        ['if', ['or', ['<', port, 1], ['>', port, 65535]], [ret, ['fix-word', [shl, -1, 3]]]],
        [
            'let',
            [[sa_i, i64, ['ptr->i64', [alloca, 32]]], [salen, i64, 0]],
            [memset, ['i64->ptr', sa_i], 0, 28],
            [
                'let',
                [[ip4, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]],
                [
                    'if',
                    ['>=', ip4, 0],
                    [
                        progn,
                        ['set!', salen, 16],
                        [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                        [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                        [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                        [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, ip4]]
                    ],
                    [
                        'if',
                        ['!=', [call, "rt_acr_parse_ipv6", ['+', ho, 16], hlen, ['+', sa_i, 8]], 0],
                        [
                            progn,
                            ['set!', salen, 28],
                            [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                            [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                            [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]]
                        ],
                        [ret, ['fix-word', [shl, -1, 3]]]
                    ]
                ]
            ],
            [
                'let*',
                [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                ['if', ['<', fd, 0], [ret, ['fix-word', [shl, -1, 3]]]],
                [
                    'let',
                    [
                        [mvec, i64, ['ptr->i64', [alloca, 2048]]],
                        [iovs, i64, ['ptr->i64', [alloca, 512]]],
                        [cur, val, pkts_val],
                        [total, i64, 0],
                        [deadline, i64, -1]
                    ],
                    [
                        while,
                        ['==', ['and', ['val->i64', cur], 7], 1],
                        [
                            'let',
                            [[scan, val, cur], [cnt, i64, 0]],
                            [memset, ['i64->ptr', mvec], 0, 2048],
                            [
                                while,
                                ['and', ['<', cnt, 32], ['==', ['and', ['val->i64', scan], 7], 1]],
                                [
                                    'let*',
                                    [
                                        [cell, i64, ['-', ['val->i64', scan], 1]],
                                        [hd, val, [load, val, ['i64->ptr', cell], 8]],
                                        [hw2, i64, ['val->i64', hd]]
                                    ],
                                    ['if', ['!=', ['and', hw2, 7], 2], [break]],
                                    [
                                        'let',
                                        [
                                            [doff, i64, ['-', hw2, 2]],
                                            [mp, i64, ['+', mvec, [shl, cnt, 6]]],
                                            [ip, i64, ['+', iovs, [shl, cnt, 4]]]
                                        ],
                                        [store, i64, ['i64->ptr', ip], 0, ['+', doff, 16]],
                                        [store, i64, ['i64->ptr', ip], 8, [load, i64, ['i64->ptr', doff], 8]],
                                        [store, i64, ['i64->ptr', mp], 0, sa_i],
                                        [store, i32, ['i64->ptr', mp], 8, [trunc, i32, salen]],
                                        [store, i64, ['i64->ptr', mp], 16, ip],
                                        [store, i64, ['i64->ptr', mp], 24, 1]
                                    ],
                                    ['set!', scan, [load, val, ['i64->ptr', cell], 16]],
                                    ['set!', cnt, ['+', cnt, 1]]
                                ]
                            ],
                            ['if', ['==', cnt, 0], [break]],
                            [
                                'let',
                                [[rc, i64, [call, "rt_acr_sys_sendmmsg", fd, mvec, cnt, 16448]]],
                                [
                                    'if',
                                    ['==', rc, -38],
                                    [
                                        'let',
                                        [[k, i64, 0]],
                                        ['set!', rc, 0],
                                        [
                                            while,
                                            ['<', k, cnt],
                                            [
                                                'let*',
                                                [
                                                    [ip, i64, ['+', iovs, [shl, k, 4]]],
                                                    [
                                                        r,
                                                        i64,
                                                        [sys, sendto, fd, [load, i64, ['i64->ptr', ip], 0], [load, i64, ['i64->ptr', ip], 8], 16448, sa_i, salen]
                                                    ]
                                                ],
                                                ['if', ['==', r, -4], [continue]],
                                                ['if', ['<', r, 0], [progn, ['if', ['==', k, 0], ['set!', rc, r]], [break]]],
                                                ['set!', k, ['+', k, 1]],
                                                ['set!', rc, k]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['==', rc, -4], [continue]],
                                [
                                    'if',
                                    ['==', rc, -11],
                                    [
                                        progn,
                                        ['if', ['==', tmo_ms, 0], [break]],
                                        [
                                            'let',
                                            [[wdl, i64, -1]],
                                            [
                                                'if',
                                                ['>', tmo_ms, 0],
                                                [
                                                    'let-mv',
                                                    [[d2, i64], [w2, i64]],
                                                    [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                                    ['set!', deadline, d2],
                                                    ['set!', wdl, w2]
                                                ]
                                            ],
                                            ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                                            ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 4, wdl, ['+', th, 1]], 0], [break]]
                                        ],
                                        [continue]
                                    ]
                                ],
                                ['if', ['<=', rc, 0], [break]],
                                ['set!', total, ['+', total, rc]],
                                [
                                    'let',
                                    [[adv, i64, 0]],
                                    [
                                        while,
                                        ['<', adv, rc],
                                        ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]],
                                        ['set!', adv, ['+', adv, 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['call-void', "rt_acr_tcp_fd_put", th],
                    [ret, ['fix-word', [shl, total, 3]]]
                ]
            ]
        ]
    ]]]].

%% Emit Linux UDP_GRO setsockopt and UDP_SEGMENT (GSO) sendmsg routines with negative-errno fallback.
% local
xa_acr_reactor_v6_udp_gso_routines() ->
    [
        [
            routine,
            "rt_acr_udp_set_gro",
            [[fd_val, val], [enable_val, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [[fw, i64, ['val->i64', fd_val]]],
                ['if', ['!=', ['and', fw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let*',
                    [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[opt_i, i64, ['ptr->i64', [alloca, 8]]]],
                        [
                            store,
                            i32,
                            ['i64->ptr', opt_i],
                            0,
                            [trunc, i32, ['if', ['==', ['val->i64', enable_val], 7], 0, 1]]
                        ],
                        [
                            'let',
                            [[rc, i64, [sys, setsockopt, fd, 17, 104, opt_i, 4]]],
                            ['call-void', "rt_acr_tcp_fd_put", th],
                            [ret, ['if', ['==', rc, 0], ['$alien:sym:true'], [nil]]]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_udp_send_gso",
            [
                [fd_val, val],
                [host_str, val],
                [port_val, val],
                [data_str, val],
                [seg_val, val],
                [timeout_ms_val, val]
            ],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 8],
            [
                'let',
                [
                    [fw, i64, ['val->i64', fd_val]],
                    [hw, i64, ['val->i64', host_str]],
                    [pw, i64, ['val->i64', port_val]],
                    [dw, i64, ['val->i64', data_str]],
                    [sw, i64, ['val->i64', seg_val]],
                    [tw, i64, ['val->i64', timeout_ms_val]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', ['and', fw, 7], 0],
                        ['!=', ['and', pw, 7], 0],
                        ['!=', ['and', sw, 7], 0],
                        ['!=', ['and', tw, 7], 0]
                    ],
                    [progn, ['call-void', "rt_err_not_num"], [ret, ['fix-word', [shl, -1, 3]]]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', hw, 7], 2], ['!=', ['and', dw, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, ['fix-word', [shl, -1, 3]]]]
                ],
                [
                    'let*',
                    [
                        [ho, i64, ['-', hw, 2]],
                        [hlen, i64, [load, i64, ['i64->ptr', ho], 8]],
                        [port, i64, [sar, pw, 3]],
                        [seg_sz, i64, [sar, sw, 3]],
                        [tmo_ms, i64, [sar, tw, 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', port, 1], ['>', port, 65535], ['<', seg_sz, 1], ['>', seg_sz, 65507]],
                        [ret, ['fix-word', [shl, -22, 3]]]
                    ],
                    [
                        'let',
                        [[sa_i, i64, ['ptr->i64', [alloca, 32]]], [salen, i64, 0]],
                        [memset, ['i64->ptr', sa_i], 0, 28],
                        [
                            'let',
                            [[ip4, i64, [call, "rt_w2p_parse_ipv4", ['+', ho, 16], hlen]]],
                            [
                                'if',
                                ['>=', ip4, 0],
                                [
                                    progn,
                                    ['set!', salen, 16],
                                    [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 2]],
                                    [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                    [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]],
                                    [store, i32, ['i64->ptr', sa_i], 4, [trunc, i32, ip4]]
                                ],
                                [
                                    'if',
                                    ['!=', [call, "rt_acr_parse_ipv6", ['+', ho, 16], hlen, ['+', sa_i, 8]], 0],
                                    [
                                        progn,
                                        ['set!', salen, 28],
                                        [store, i16, ['i64->ptr', sa_i], 0, [trunc, i16, 10]],
                                        [store, i8, ['i64->ptr', sa_i], 2, [trunc, i8, ['and', [shr, port, 8], 255]]],
                                        [store, i8, ['i64->ptr', sa_i], 3, [trunc, i8, ['and', port, 255]]]
                                    ],
                                    [ret, ['fix-word', [shl, -22, 3]]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                            ['if', ['<', fd, 0], [ret, ['fix-word', [shl, -9, 3]]]],
                            [
                                'let',
                                [
                                    [mh, i64, ['ptr->i64', [alloca, 64]]],
                                    [iov, i64, ['ptr->i64', [alloca, 16]]],
                                    [cmsg, i64, ['ptr->i64', [alloca, 32]]],
                                    [deadline, i64, -1],
                                    [rc, i64, -1]
                                ],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'let*',
                                        [[doff, i64, ['-', ['val->i64', data_str], 2]], [dlen, i64, [load, i64, ['i64->ptr', doff], 8]]],
                                        ['if', ['<=', dlen, 0], [progn, ['set!', rc, 0], [break]]],
                                        [memset, ['i64->ptr', mh], 0, 56],
                                        [memset, ['i64->ptr', cmsg], 0, 24],
                                        [store, i64, ['i64->ptr', iov], 0, ['+', doff, 16]],
                                        [store, i64, ['i64->ptr', iov], 8, dlen],
                                        [store, i64, ['i64->ptr', cmsg], 0, 18],
                                        [store, i32, ['i64->ptr', cmsg], 8, [trunc, i32, 17]],
                                        [store, i32, ['i64->ptr', cmsg], 12, [trunc, i32, 103]],
                                        [store, i16, ['i64->ptr', cmsg], 16, [trunc, i16, seg_sz]],
                                        [store, i64, ['i64->ptr', mh], 0, sa_i],
                                        [store, i32, ['i64->ptr', mh], 8, [trunc, i32, salen]],
                                        [store, i64, ['i64->ptr', mh], 16, iov],
                                        [store, i64, ['i64->ptr', mh], 24, 1],
                                        [store, i64, ['i64->ptr', mh], 32, cmsg],
                                        [store, i64, ['i64->ptr', mh], 40, 24],
                                        ['set!', rc, [call, "rt_acr_sys_sendmsg", fd, mh, 16448]]
                                    ],
                                    ['if', ['==', rc, -4], [continue]],
                                    ['if', ['!=', rc, -11], [break]],
                                    ['if', ['==', tmo_ms, 0], [break]],
                                    [
                                        'let',
                                        [[wdl, i64, -1]],
                                        [
                                            'if',
                                            ['>', tmo_ms, 0],
                                            [
                                                'let-mv',
                                                [[d2, i64], [w2, i64]],
                                                [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                                ['set!', deadline, d2],
                                                ['set!', wdl, w2]
                                            ]
                                        ],
                                        ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                                        ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 4, wdl, ['+', th, 1]], 0], [break]]
                                    ]
                                ],
                                ['call-void', "rt_acr_tcp_fd_put", th],
                                [ret, ['fix-word', [shl, rc, 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit Linux UDP_GRO recvmsg routine and segment-splitting helper sharing the 64 KiB slab cache.
% local
xa_acr_reactor_v6_udp_gro_routines() ->
    [[
        routine,
        "rt_acr_udp_gro_split",
        [[buf, i64], [n, i64], [gso, i64], [sa, i64]],
        '->',
        [val],
        [
            'let*',
            [
                [fam, i64, ['and', [zext, i64, [load, i16, ['i64->ptr', sa], 0]], 65535]],
                [
                    pport,
                    i64,
                    [
                        'or',
                        [shl, [zext, i64, [load, i8, ['i64->ptr', sa], 2]], 8],
                        [zext, i64, [load, i8, ['i64->ptr', sa], 3]]
                    ]
                ],
                [
                    peer_ip,
                    val,
                    [
                        'if',
                        ['==', fam, 2],
                        [call, "rt_acr_fmt_ipv4", ['+', sa, 4]],
                        ['if', ['==', fam, 10], [call, "rt_acr_fmt_ipv6", ['+', sa, 8]], [data, "acr_d_reactor_empty"]]
                    ]
                ],
                [tail, val, [call, "rt_b_cons", peer_ip, [call, "rt_b_cons", ['fix-word', [shl, pport, 3]], [nil]]]],
                [seg, i64, ['if', ['and', ['>', gso, 0], ['<', gso, n]], gso, n]],
                [nsegs, i64, [sdiv, ['+', n, ['-', seg, 1]], seg]],
                [idx, i64, ['-', nsegs, 1]],
                [acc, val, [nil]]
            ],
            [
                while,
                ['>=', idx, 0],
                [
                    'let*',
                    [
                        [off, i64, ['*', idx, seg]],
                        ['rem', i64, ['-', n, off]],
                        [slen, i64, ['if', ['<', 'rem', seg], 'rem', seg]],
                        [
                            payload,
                            val,
                            [
                                'if',
                                ['==', slen, 0],
                                [data, "acr_d_reactor_empty"],
                                [call, "rt_w1s_str_from_buf", ['+', buf, off], slen]
                            ]
                        ],
                        [item, val, [call, "rt_b_cons", payload, tail]]
                    ],
                    ['set!', acc, [call, "rt_b_cons", item, acc]]
                ],
                ['set!', idx, ['-', idx, 1]]
            ],
            [ret, acc]
        ]
    ], [routine, "rt_acr_udp_recv_gro", [[fd_val, val], [max_bytes_val, val], [timeout_ms_val, val]], '->', [val], ['call-void', "rt_w1s_chk_cap", 8], [
        'let',
        [
            [fw, i64, ['val->i64', fd_val]],
            [mw, i64, ['val->i64', max_bytes_val]],
            [tw, i64, ['val->i64', timeout_ms_val]]
        ],
        [
            'if',
            ['or', ['!=', ['and', fw, 7], 0], ['!=', ['and', mw, 7], 0], ['!=', ['and', tw, 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[max_b, i64, [sar, mw, 3]], [tmo_ms, i64, [sar, tw, 3]]],
            [
                'if',
                ['or', ['<=', max_b, 0], ['>', max_b, 65535]],
                ['set!', max_b, ['if', ['<=', max_b, 0], 0, 65535]]
            ],
            ['if', ['==', max_b, 0], [ret, [nil]]],
            [
                'let*',
                [[th, i64, [sar, fw, 3]], [fd, i64, [call, "rt_acr_tcp_fd_get", th]]],
                ['if', ['<', fd, 0], [ret, [nil]]],
                [
                    'let',
                    [[slab, i64, 0], [cbase, i64, ['sym-addr', "acr_udp_batch_cache"]], [s, i64, 0]],
                    [
                        while,
                        ['and', ['<', s, 4], ['==', slab, 0]],
                        [
                            'let',
                            [[p, i64, [xchg, i64, ['i64->ptr', ['+', cbase, [shl, s, 3]]], 0, 0]]],
                            ['if', ['!=', p, 0], ['set!', slab, p]]
                        ],
                        ['set!', s, ['+', s, 1]]
                    ],
                    ['if', ['==', slab, 0], ['set!', slab, [sys, mmap, 0, 69632, 3, 34, -1, 0]]],
                    [
                        'if',
                        ['or', ['<=', slab, 0], ['u>', slab, -4096]],
                        [progn, ['call-void', "rt_acr_tcp_fd_put", th], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [
                            [mh, i64, slab],
                            [iov, i64, ['+', slab, 64]],
                            [sa, i64, ['+', slab, 80]],
                            [cmsg, i64, ['+', slab, 112]],
                            [buf, i64, ['+', slab, 256]],
                            [alen_i, i64, ['ptr->i64', [alloca, 8]]],
                            [deadline, i64, -1],
                            [rc, i64, -1]
                        ],
                        [
                            while,
                            ['==', 1, 1],
                            [memset, ['i64->ptr', mh], 0, 56],
                            [memset, ['i64->ptr', sa], 0, 32],
                            [memset, ['i64->ptr', cmsg], 0, 128],
                            [store, i64, ['i64->ptr', iov], 0, buf],
                            [store, i64, ['i64->ptr', iov], 8, max_b],
                            [store, i64, ['i64->ptr', mh], 0, sa],
                            [store, i32, ['i64->ptr', mh], 8, [trunc, i32, 32]],
                            [store, i64, ['i64->ptr', mh], 16, iov],
                            [store, i64, ['i64->ptr', mh], 24, 1],
                            [store, i64, ['i64->ptr', mh], 32, cmsg],
                            [store, i64, ['i64->ptr', mh], 40, 128],
                            ['set!', rc, [call, "rt_acr_sys_recvmsg", fd, mh, 64]],
                            [
                                'if',
                                ['==', rc, -38],
                                [
                                    progn,
                                    [store, i32, ['i64->ptr', alen_i], 0, [trunc, i32, 32]],
                                    [store, i64, ['i64->ptr', mh], 40, 0],
                                    ['set!', rc, [sys, recvfrom, fd, buf, max_b, 64, sa, alen_i]]
                                ]
                            ],
                            ['if', ['==', rc, -4], [continue]],
                            ['if', ['!=', rc, -11], [break]],
                            ['if', ['==', tmo_ms, 0], [break]],
                            [
                                'let',
                                [[wdl, i64, -1]],
                                [
                                    'if',
                                    ['>', tmo_ms, 0],
                                    [
                                        'let-mv',
                                        [[d2, i64], [w2, i64]],
                                        [call, "rt_acr_net_wait_dl", deadline, tmo_ms],
                                        ['set!', deadline, d2],
                                        ['set!', wdl, w2]
                                    ]
                                ],
                                ['if', ['and', ['>', tmo_ms, 0], ['<', wdl, 0]], [break]],
                                ['if', ['<=', [call, "rt_acr_reactor_wait_fd_dl", fd, 1, wdl, ['+', th, 1]], 0], [break]]
                            ]
                        ],
                        ['call-void', "rt_acr_tcp_fd_put", th],
                        [
                            'let',
                            [[res, val, [nil]]],
                            [
                                'if',
                                ['>', rc, 0],
                                [
                                    'let',
                                    [
                                        [clen, i64, [load, i64, ['i64->ptr', mh], 40]],
                                        [mflags, i64, [zext, i64, [load, i32, ['i64->ptr', mh], 48]]],
                                        [pos, i64, 0],
                                        [gso, i64, 0],
                                        [eff_rc, i64, rc]
                                    ],
                                    ['if', ['>', clen, 128], ['set!', clen, 128]],
                                    [
                                        while,
                                        ['<=', ['+', pos, 16], clen],
                                        [
                                            'let',
                                            [[cl, i64, [load, i64, ['i64->ptr', ['+', cmsg, pos]], 0]]],
                                            ['if', ['or', ['<', cl, 16], ['>', ['+', pos, cl], clen]], [break]],
                                            [
                                                'let',
                                                [
                                                    [lvl, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', cmsg, pos]], 8]]],
                                                    [typ, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', cmsg, pos]], 12]]]
                                                ],
                                                [
                                                    'if',
                                                    ['and', ['==', lvl, 17], ['==', typ, 104], ['>=', cl, 18]],
                                                    ['set!', gso, ['and', [zext, i64, [load, i16, ['i64->ptr', ['+', cmsg, pos]], 16]], 65535]]
                                                ]
                                            ],
                                            ['set!', pos, ['+', pos, ['and', ['+', cl, 7], -8]]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['!=', ['and', mflags, 32], 0],
                                        ['set!', eff_rc, ['if', ['>', gso, 0], ['*', [sdiv, rc, gso], gso], 0]]
                                    ],
                                    ['if', ['>', eff_rc, 0], ['set!', res, [call, "rt_acr_udp_gro_split", buf, eff_rc, gso, sa]]]
                                ]
                            ],
                            [
                                'let',
                                [[kept, i64, 0], [k, i64, 0]],
                                [
                                    while,
                                    ['and', ['<', k, 4], ['==', kept, 0]],
                                    [
                                        'let-mv',
                                        [['_o', i64], [ok, b1]],
                                        [cas, i64, ['i64->ptr', ['+', cbase, [shl, k, 3]]], 0, 0, slab],
                                        ['if', ok, ['set!', kept, 1]]
                                    ],
                                    ['set!', k, ['+', k, 1]]
                                ],
                                ['if', ['==', kept, 0], ['sys-void', munmap, slab, 69632]]
                            ],
                            [ret, res]
                        ]
                    ]
                ]
            ]
        ]
    ]]].

%% Return Alien-S v2 routines for IPv6 parsing/formatting, IPv6 TCP, and non-blocking UDP.
xa_acr_reactor_v6_udp_routines() ->
    xa_acr_reactor_concat(
        [
            xa_acr_reactor_v6_parse_routines(),
            xa_acr_reactor_v6_fmt_routines(),
            xa_acr_reactor_v6_udp_bind_routines(),
            xa_acr_reactor_v6_udp_io_routines(),
            xa_acr_reactor_v6_udp_recv_batch_routine(),
            xa_acr_reactor_v6_udp_send_batch_routine(),
            xa_acr_reactor_v6_udp_gso_routines(),
            xa_acr_reactor_v6_udp_gro_routines()
        ]
    ).

