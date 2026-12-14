% [Alien pure view (erlang) | 16 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_pal_win_data/0, xa_air_rt_pal_win_routines/0, xa_air_rt_pal_win_import_names/0]).

%% Return static (data ...) forms for the Win32 PAL (all Win32 PAL state lives inside rt_pal_futex_table).
xa_air_rt_pal_win_data() ->
    nil.

%% Normalize Win32 errors and provide virtual memory wrappers.
% local
xa_air_rt_pal_win_core() ->
    [
        [
            routine,
            "rt_pal_init_fsgsbase",
            nil,
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [buf, ptr, [alloca, 8]],
                    [
                        n_avx,
                        i64,
                        [
                            zext,
                            i64,
                            [
                                trunc,
                                i32,
                                [
                                    'call-ext-raw',
                                    "GetEnvironmentVariableA",
                                    0,
                                    ['+', ['val->i64', [data, "rt_d_pal_no_avx2"]], 14],
                                    ['ptr->i64', buf],
                                    4
                                ]
                            ]
                        ]
                    ],
                    [no_avx, i64, ['if', ['and', ['==', n_avx, 1], ['==', [zext, i64, [load, i8, buf, 0]], 49]], 1, 0]],
                    [
                        n_fma,
                        i64,
                        [
                            zext,
                            i64,
                            [
                                trunc,
                                i32,
                                [
                                    'call-ext-raw',
                                    "GetEnvironmentVariableA",
                                    0,
                                    ['+', ['val->i64', [data, "rt_d_pal_no_fma3"]], 14],
                                    ['ptr->i64', buf],
                                    4
                                ]
                            ]
                        ]
                    ],
                    [no_fma, i64, ['if', ['and', ['==', n_fma, 1], ['==', [zext, i64, [load, i8, buf, 0]], 49]], 1, 0]],
                    [
                        n_sse,
                        i64,
                        [
                            zext,
                            i64,
                            [
                                trunc,
                                i32,
                                [
                                    'call-ext-raw',
                                    "GetEnvironmentVariableA",
                                    0,
                                    ['+', ['val->i64', [data, "rt_d_pal_no_sse42"]], 14],
                                    ['ptr->i64', buf],
                                    4
                                ]
                            ]
                        ]
                    ],
                    [no_sse, i64, ['if', ['and', ['==', n_sse, 1], ['==', [zext, i64, [load, i8, buf, 0]], 49]], 1, 0]]
                ],
                [
                    'if',
                    ['!=', no_sse, 0],
                    [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 2],
                    ['if', ['!=', no_avx, 0], [store, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0, 8]]
                ],
                [
                    'if',
                    ['and', ['==', no_avx, 0], ['==', no_fma, 0]],
                    [
                        progn,
                        ['call-void', "rt_x64_detect_avx2_fma"],
                        [
                            'let',
                            [
                                [
                                    n_512,
                                    i64,
                                    [
                                        zext,
                                        i64,
                                        [
                                            trunc,
                                            i32,
                                            [
                                                'call-ext-raw',
                                                "GetEnvironmentVariableA",
                                                0,
                                                ['+', ['val->i64', [data, "rt_d_pal_no_avx512"]], 14],
                                                ['ptr->i64', buf],
                                                4
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['not', ['and', ['==', n_512, 1], ['==', [zext, i64, [load, i8, buf, 0]], 49]]],
                                ['call-void', "rt_x64_detect_avx512vl_dq"]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [
                        [
                            n_s41,
                            i64,
                            [
                                zext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    [
                                        'call-ext-raw',
                                        "GetEnvironmentVariableA",
                                        0,
                                        ['+', ['val->i64', [data, "rt_d_pal_no_sse41"]], 14],
                                        ['ptr->i64', buf],
                                        4
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['not', ['and', ['==', n_s41, 1], ['==', [zext, i64, [load, i8, buf, 0]], 49]]],
                        ['call-void', "rt_x64_detect_sse41"]
                    ]
                ],
                [ret]
            ]
        ],
        [
            routine,
            "rt_pal_map_os_errno",
            [[e, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', e, 0], [ret, 0]],
            ['if', ['or', ['==', e, 2], ['==', e, 3]], [ret, 2]],
            ['if', ['==', e, 4], [ret, 24]],
            ['if', ['or', ['==', e, 5], ['==', e, 32]], [ret, 13]],
            ['if', ['==', e, 6], [ret, 9]],
            ['if', ['or', ['==', e, 8], ['==', e, 14]], [ret, 12]],
            ['if', ['==', e, 87], [ret, 22]],
            ['if', ['or', ['==', e, 80], ['==', e, 183]], [ret, 17]],
            ['if', ['or', ['==', e, 109], ['==', e, 232]], [ret, 32]],
            ['if', ['==', e, 112], [ret, 28]],
            ['if', ['or', ['==', e, 122], ['==', e, 206]], [ret, 34]],
            ['if', ['==', e, 145], [ret, 39]],
            ['if', ['==', e, 267], [ret, 20]],
            ['if', ['or', ['==', e, 258], ['==', e, 1460], ['==', e, 10060]], [ret, 110]],
            ['if', ['==', e, 10004], [ret, 4]],
            ['if', ['==', e, 10009], [ret, 9]],
            ['if', ['==', e, 10013], [ret, 13]],
            ['if', ['==', e, 10014], [ret, 14]],
            ['if', ['==', e, 10022], [ret, 22]],
            ['if', ['==', e, 10024], [ret, 24]],
            ['if', ['==', e, 10035], [ret, 11]],
            ['if', ['==', e, 10036], [ret, 115]],
            ['if', ['==', e, 10037], [ret, 114]],
            ['if', ['==', e, 10038], [ret, 88]],
            ['if', ['==', e, 10040], [ret, 90]],
            ['if', ['==', e, 10042], [ret, 92]],
            ['if', ['==', e, 10047], [ret, 97]],
            ['if', ['==', e, 10048], [ret, 98]],
            ['if', ['==', e, 10049], [ret, 99]],
            ['if', ['==', e, 10051], [ret, 101]],
            ['if', ['==', e, 10053], [ret, 103]],
            ['if', ['==', e, 10054], [ret, 104]],
            ['if', ['==', e, 10055], [ret, 105]],
            ['if', ['==', e, 10056], [ret, 106]],
            ['if', ['==', e, 10057], [ret, 107]],
            ['if', ['==', e, 10058], [ret, 32]],
            ['if', ['==', e, 10061], [ret, 111]],
            ['if', ['==', e, 10065], [ret, 113]],
            [ret, 5]
        ],
        [
            routine,
            "rt_pal_neg_errno",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[e, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetLastError", 0]]]]],
                [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
            ]
        ],
        [
            routine,
            "rt_pal_neg_errno_raw",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[e, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetLastError", 0]]]]],
                [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
            ]
        ],
        [
            routine,
            "rt_pal_mmap_anon",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, ['call-ext-raw', "VirtualAlloc", 0, 0, sz, 12288, 4]]],
                ['if', ['==', p, 0], [ret, -12], [ret, p]]
            ]
        ],
        [
            routine,
            "rt_pal_mmap_anon_raw",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[p, i64, ['call-ext-raw', "VirtualAlloc", 0, 0, sz, 12288, 4]]],
                ['if', ['==', p, 0], [ret, -12], [ret, p]]
            ]
        ],
        [
            routine,
            "rt_pal_munmap",
            [[addr, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "VirtualFree", 0, addr, 0, 32768]]]]],
                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]], [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_pal_munmap_raw",
            [[addr, i64], [sz, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "VirtualFree", 0, addr, 0, 32768]]]]],
                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno_raw"]], [ret, 0]]
            ]
        ],
        [
            routine,
            "rt_pal_win_prot",
            [[prot, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[p, i64, ['and', prot, 7]]],
                ['if', ['==', p, 0], [ret, 1]],
                ['if', ['==', p, 1], [ret, 2]],
                ['if', ['or', ['==', p, 2], ['==', p, 3]], [ret, 4]],
                ['if', ['==', p, 4], [ret, 16]],
                ['if', ['==', p, 5], [ret, 32]],
                [ret, 64]
            ]
        ],
        [
            routine,
            "rt_pal_mprotect",
            [[addr, i64], [sz, i64], [prot, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[wp, i64, [call, "rt_pal_win_prot", prot]], [oldp, ptr, [alloca, 8]]],
                [
                    'let',
                    [
                        [
                            ok,
                            i64,
                            [zext, i64, [trunc, i32, ['call-ext-raw', "VirtualProtect", 0, addr, sz, wp, ['ptr->i64', oldp]]]]
                        ]
                    ],
                    ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]], [ret, 0]]
                ]
            ]
        ],
        [routine, "rt_pal_mmap_file_ro", [[fd, i64], [sz, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [routine, "rt_pal_jit_wx", [[write_p, i64]], '->', nil, [attrs, noguard], [ret]]
    ].

%% Store native handles and sockets behind PAL descriptors.
% local
xa_air_rt_pal_win_fd_table() ->
    [
        [
            routine,
            "rt_win_fdt",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1568]]],
                    [cur, i64, ['load-acq', i64, sp, 0]]
                ],
                ['if', ['!=', cur, 0], [ret, cur]],
                [
                    'let',
                    [[nt, i64, ['call-ext-raw', "VirtualAlloc", 0, 0, 65536, 12288, 4]]],
                    ['if', ['==', nt, 0], [ret, 0]],
                    [
                        'let-mv',
                        [[old, i64], [ok, b1]],
                        [cas, i64, sp, 0, 0, nt],
                        ['if', ok, [ret, nt]],
                        ['call-ext-raw-void', "VirtualFree", 0, nt, 0, 32768],
                        [ret, old]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_win_fd_alloc",
            [[h, i64], [kind, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[ft, i64, [call, "rt_win_fdt"]], [i, i64, 3]],
                ['if', ['==', ft, 0], [ret, -12]],
                [
                    while,
                    ['<', i, 4096],
                    [
                        'let',
                        [[kp, ptr, ['i64->ptr', ['+', ft, ['+', [shl, i, 4], 8]]]]],
                        [
                            'if',
                            ['==', ['load-acq', i64, kp, 0], 0],
                            [
                                'let-mv',
                                [[old, i64], [ok, b1]],
                                [cas, i64, kp, 0, 0, -1],
                                [
                                    'if',
                                    ok,
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', ft, [shl, i, 4]]], 0, h],
                                        ['store-rel', i64, kp, 0, kind],
                                        [ret, i]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [ret, -24]
            ]
        ],
        [
            routine,
            "rt_win_fd_kind",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['and', ['>=', fd, 0], ['<', fd, 3]], [ret, 1]],
            ['if', ['or', ['<', fd, 3], ['>=', fd, 4096]], [ret, 0]],
            [
                'let',
                [[ft, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1568]], 0]]],
                ['if', ['==', ft, 0], [ret, 0]],
                [
                    'let',
                    [[k, i64, ['load-acq', i64, ['i64->ptr', ['+', ft, ['+', [shl, fd, 4], 8]]], 0]]],
                    ['if', ['<', k, 0], [ret, 0], [ret, k]]
                ]
            ]
        ],
        [
            routine,
            "rt_win_fd_to_handle",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', fd, 0], [ret, ['call-ext-raw', "GetStdHandle", 0, -10]]],
            ['if', ['==', fd, 1], [ret, ['call-ext-raw', "GetStdHandle", 0, -11]]],
            ['if', ['==', fd, 2], [ret, ['call-ext-raw', "GetStdHandle", 0, -12]]],
            ['if', ['==', [call, "rt_win_fd_kind", fd], 0], [ret, -1]],
            [
                'let',
                [[ft, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1568]], 0]]],
                [ret, [load, i64, ['i64->ptr', ['+', ft, [shl, fd, 4]]], 0]]
            ]
        ],
        [
            routine,
            "rt_win_fd_release",
            [[fd, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['<', fd, 3], ['>=', fd, 4096]], [ret]],
            [
                'let',
                [[ft, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1568]], 0]]],
                ['if', ['==', ft, 0], [ret]],
                [store, i64, ['i64->ptr', ['+', ft, [shl, fd, 4]]], 0, 0],
                ['store-rel', i64, ['i64->ptr', ['+', ft, ['+', [shl, fd, 4], 8]]], 0, 0],
                [ret]
            ]
        ]
    ].

%% Open, close, read, write, and stat Win32 files and console handles.
% local
xa_air_rt_pal_win_fd_io() ->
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
                [[amode, i64, ['and', pal_flags, 3]], [access, i64, 2147483648], [disp, i64, 3], [kind, i64, 1]],
                ['if', ['==', amode, 1], ['set!', access, 1073741824]],
                ['if', ['==', amode, 2], ['set!', access, 3221225472]],
                [
                    'let',
                    [[creat, i64, ['and', pal_flags, 4]], [trunc_f, i64, ['and', pal_flags, 8]]],
                    [
                        'if',
                        ['!=', ['and', pal_flags, 16], 0],
                        [
                            'if',
                            ['==', trunc_f, 0],
                            ['set!', access, ['or', ['if', ['==', amode, 2], 2147483648, 0], 1048580]],
                            ['set!', kind, 3]
                        ]
                    ],
                    [
                        'if',
                        ['and', ['!=', creat, 0], ['!=', trunc_f, 0]],
                        ['set!', disp, 2],
                        ['if', ['!=', creat, 0], ['set!', disp, 4], ['if', ['!=', trunc_f, 0], ['set!', disp, 5]]]
                    ]
                ],
                [
                    'let',
                    [[h, i64, ['call-ext-raw', "CreateFileA", 0, path, access, 7, 0, disp, 128, 0]]],
                    ['if', ['==', h, -1], [ret, [call, "rt_pal_neg_errno"]]],
                    [
                        'let',
                        [[fd, i64, [call, "rt_win_fd_alloc", h, kind]]],
                        ['if', ['<', fd, 0], ['call-ext-raw-void', "CloseHandle", 0, h]],
                        [ret, fd]
                    ]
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
                'if',
                ['and', ['>=', fd, 0], ['<', fd, 3]],
                [
                    'let',
                    [[h, i64, [call, "rt_win_fd_to_handle", fd]]],
                    [
                        'let',
                        [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "CloseHandle", 0, h]]]]],
                        ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]]],
                        [ret, 0]
                    ]
                ]
            ],
            ['if', ['or', ['<', fd, 3], ['>=', fd, 4096]], [ret, -9]],
            [
                'let',
                [[ft, i64, ['load-acq', i64, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1568]], 0]]],
                ['if', ['==', ft, 0], [ret, -9]],
                [
                    'let*',
                    [[kp, ptr, ['i64->ptr', ['+', ft, ['+', [shl, fd, 4], 8]]]], [k, i64, ['load-acq', i64, kp, 0]]],
                    ['if', ['<=', k, 0], [ret, -9]],
                    ['let-mv', [[old, i64], [ok_cas, b1]], [cas, i64, kp, 0, k, -1], ['if', ['not', ok_cas], [ret, -9]]],
                    [
                        'let',
                        [[h, i64, [load, i64, ['i64->ptr', ['+', ft, [shl, fd, 4]]], 0]], [res, i64, 0]],
                        [
                            'if',
                            ['==', k, 2],
                            [
                                'let',
                                [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "closesocket", 0, h]]]]],
                                ['if', ['!=', rc, 0], ['set!', res, [call, "rt_win_wsa_neg_errno"]]]
                            ],
                            [
                                'let',
                                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "CloseHandle", 0, h]]]]],
                                ['if', ['==', ok, 0], ['set!', res, [call, "rt_pal_neg_errno"]]]
                            ]
                        ],
                        ['call-void', "rt_win_fd_release", fd],
                        [ret, res]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_read",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [
                'let',
                [[k, i64, [call, "rt_win_fd_kind", fd]]],
                ['if', ['==', k, 0], [ret, -9]],
                ['if', ['==', k, 2], [ret, [call, "rt_pal_recvfrom", fd, buf, n, 0, 0, 0]]],
                [
                    'let',
                    [[h, i64, [call, "rt_win_fd_to_handle", fd]], [nr, ptr, [alloca, 8]], [cnt, i64, n]],
                    ['if', ['>', cnt, 2147483647], ['set!', cnt, 2147483647]],
                    [store, i64, nr, 0, 0],
                    [
                        'let',
                        [
                            [
                                ok,
                                i64,
                                [zext, i64, [trunc, i32, ['call-ext-raw', "ReadFile", 0, h, buf, cnt, ['ptr->i64', nr], 0]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', ok, 0],
                            [
                                'let',
                                [[e, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetLastError", 0]]]]],
                                ['if', ['==', e, 109], [ret, 0]],
                                [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
                            ]
                        ],
                        [ret, [zext, i64, [load, i32, nr, 0]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_write",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [
                'let',
                [[k, i64, [call, "rt_win_fd_kind", fd]]],
                ['if', ['==', k, 0], [ret, -9]],
                ['if', ['==', k, 2], [ret, [call, "rt_pal_sendto", fd, buf, n, 0, 0, 0]]],
                [
                    'let',
                    [[h, i64, [call, "rt_win_fd_to_handle", fd]], [nw, ptr, [alloca, 8]], [cnt, i64, n]],
                    [
                        'if',
                        ['==', k, 3],
                        [
                            'let',
                            [[sk, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "SetFilePointerEx", 0, h, 0, 0, 2]]]]],
                            ['if', ['==', sk, 0], [ret, [call, "rt_pal_neg_errno"]]]
                        ]
                    ],
                    ['if', ['>', cnt, 2147483647], ['set!', cnt, 2147483647]],
                    [store, i64, nw, 0, 0],
                    [
                        'let',
                        [
                            [
                                ok,
                                i64,
                                [zext, i64, [trunc, i32, ['call-ext-raw', "WriteFile", 0, h, buf, cnt, ['ptr->i64', nw], 0]]]
                            ]
                        ],
                        ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]]],
                        [ret, [zext, i64, [load, i32, nw, 0]]]
                    ]
                ]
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
                'let',
                [[fad, ptr, [alloca, 40]]],
                [
                    'let',
                    [
                        [
                            ok,
                            i64,
                            [zext, i64, [trunc, i32, ['call-ext-raw', "GetFileAttributesExA", 0, path, 0, ['ptr->i64', fad]]]]
                        ]
                    ],
                    ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]]],
                    [
                        'let*',
                        [
                            [attrs, i64, [zext, i64, [load, i32, fad, 0]]],
                            [sz_hi, i64, [zext, i64, [load, i32, fad, 28]]],
                            [sz_lo, i64, [zext, i64, [load, i32, fad, 32]]],
                            [sz, i64, ['or', [shl, sz_hi, 32], sz_lo]],
                            [ft_lo, i64, [zext, i64, [load, i32, fad, 20]]],
                            [ft_hi, i64, [zext, i64, [load, i32, fad, 24]]],
                            [ft, i64, ['or', [shl, ft_hi, 32], ft_lo]],
                            [unix_100ns, i64, ['-', ft, 116444736000000000]],
                            [mtime_ns, i64, ['*', unix_100ns, 100]],
                            [mode, i64, ['if', ['!=', ['and', attrs, 16], 0], 16877, 33188]],
                            [op, ptr, ['i64->ptr', out_i]]
                        ],
                        [store, i64, op, 0, sz],
                        [store, i64, op, 8, mode],
                        [store, i64, op, 16, mtime_ns],
                        [ret, 0]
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
            ['if', ['==', [call, "rt_win_fd_kind", fd], 0], [ret, -9]],
            [
                'let',
                [[h, i64, [call, "rt_win_fd_to_handle", fd]], [szp, ptr, [alloca, 8]]],
                [store, i64, szp, 0, 0],
                [
                    'let',
                    [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetFileSizeEx", 0, h, ['ptr->i64', szp]]]]]],
                    ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]]],
                    [
                        'let',
                        [[op, ptr, ['i64->ptr', out_i]]],
                        [store, i64, op, 0, [load, i64, szp, 0]],
                        [store, i64, op, 8, 33188],
                        [store, i64, op, 16, 0],
                        [ret, 0]
                    ]
                ]
            ]
        ]
    ].

%% Wrap Windows path operations and descriptor flags; stub unsupported calls.
% local
xa_air_rt_pal_win_paths_and_flags() ->
    [
        [
            routine,
            "rt_pal_mkdir",
            [[path, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "CreateDirectoryA", 0, path, 0]]]]],
                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]], [ret, 0]]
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
                'let',
                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "DeleteFileA", 0, path]]]]],
                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]], [ret, 0]]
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
                'let',
                [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "MoveFileExA", 0, src, dst, 1]]]]],
                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]], [ret, 0]]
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
                'let',
                [[n, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetCurrentDirectoryA", 0, buflen, buf]]]]],
                ['if', ['==', n, 0], [ret, [call, "rt_pal_neg_errno"]]],
                ['if', ['>=', n, buflen], [ret, -34]],
                [ret, ['+', n, 1]]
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
                'let',
                [[n, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetModuleFileNameA", 0, 0, buf, buflen]]]]],
                ['if', ['==', n, 0], [ret, [call, "rt_pal_neg_errno"]]],
                ['if', ['>=', n, buflen], [ret, -34]],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_pal_readlink",
            [[path, i64], [buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [routine, "rt_pal_chmod", [[path, i64], [mode, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [routine, "rt_pal_fcntl_cloexec", [[fd, i64]], '->', [i64], [attrs, noguard], [ret, 0]],
        [routine, "rt_pal_pipe", [[fds_ptr, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [
            routine,
            "rt_pal_posix_spawn",
            [[pid_out, i64], [path, i64], [file_actions, i64], [attrp, i64], [argv, i64], [envp, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_fcntl_nonblock",
            [[fd, i64], [on, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', [call, "rt_win_fd_kind", fd], 2], [ret, -38]],
            [
                'let',
                [[argp, ptr, [alloca, 8]]],
                [store, i64, argp, 0, ['if', ['!=', on, 0], 1, 0]],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    [
                                        'call-ext-raw',
                                        "ioctlsocket",
                                        0,
                                        [call, "rt_win_fd_to_handle", fd],
                                        2147772030,
                                        ['ptr->i64', argp]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['!=', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ]
    ].

%% Provide clocks, RNG, process operations, and thread stack bounds.
% local
xa_air_rt_pal_win_process_and_threads() ->
    [
        [
            routine,
            "rt_pal_clock_ns",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [fp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_pal_futex_table"], 1032]]],
                    [freq, i64, [load, i64, fp, 0]]
                ],
                [
                    'if',
                    ['==', freq, 0],
                    [
                        'let',
                        [[fbuf, ptr, [alloca, 8]]],
                        ['call-ext-raw-void', "QueryPerformanceFrequency", 0, ['ptr->i64', fbuf]],
                        ['set!', freq, [load, i64, fbuf, 0]],
                        ['if', ['<=', freq, 0], ['set!', freq, 10000000]],
                        [store, i64, fp, 0, freq]
                    ]
                ],
                [
                    'let',
                    [[cbuf, ptr, [alloca, 8]]],
                    ['call-ext-raw-void', "QueryPerformanceCounter", 0, ['ptr->i64', cbuf]],
                    [
                        'let*',
                        [[cnt, i64, [load, i64, cbuf, 0]], [sec, i64, [sdiv, cnt, freq]], ['rem', i64, [srem, cnt, freq]]],
                        [ret, ['+', ['*', sec, 1000000000], [sdiv, ['*', 'rem', 1000000000], freq]]]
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
            ['if', ['<=', ns, 0], [progn, ['call-ext-raw-void', "Sleep", 0, 0], [ret, 0]]],
            [
                'let',
                [[ms, i64, [sdiv, ns, 1000000]]],
                ['if', ['==', ms, 0], ['set!', ms, 1]],
                [
                    while,
                    ['>', ms, 0],
                    [
                        'let',
                        [[chunk, i64, ['if', ['>', ms, 2147483647], 2147483647, ms]]],
                        ['call-ext-raw-void', "Sleep", 0, chunk],
                        ['set!', ms, ['-', ms, chunk]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_pal_getrandom",
            [[buf, i64], [n, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [
                'let',
                [[off, i64, 0]],
                [
                    while,
                    ['<', off, n],
                    [
                        'let*',
                        [
                            ['rem', i64, ['-', n, off]],
                            [chunk, i64, ['if', ['>', 'rem', 2147483647], 2147483647, 'rem']],
                            [
                                st,
                                i64,
                                [zext, i64, [trunc, i32, ['call-ext-raw', "BCryptGenRandom", 0, 0, ['+', buf, off], chunk, 2]]]
                            ]
                        ],
                        ['if', ['!=', st, 0], [ret, -5]],
                        ['set!', off, ['+', off, chunk]]
                    ]
                ],
                [ret, n]
            ]
        ],
        [
            routine,
            "rt_pal_exit",
            [[code, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-ext-raw-void', "ExitProcess", 0, code],
            [ret]
        ],
        [
            routine,
            "rt_pal_tid",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [ret, [zext, i64, [trunc, i32, ['call-ext-raw', "GetCurrentThreadId", 0]]]]
        ],
        [
            routine,
            "rt_pal_sched_yield",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['call-ext-raw-void', "SwitchToThread", 0],
            [ret]
        ],
        [
            routine,
            "rt_pal_stack_limit",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[lo, ptr, [alloca, 8]], [hi, ptr, [alloca, 8]]],
                [store, i64, lo, 0, 0],
                ['call-ext-raw-void', "GetCurrentThreadStackLimits", 0, ['ptr->i64', lo], ['ptr->i64', hi]],
                ['let', [[v, i64, [load, i64, lo, 0]]], ['if', ['==', v, 0], [ret, 0], [ret, ['+', v, 65536]]]]
            ]
        ],
        [
            routine,
            "rt_pal_stack_limit_raw",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[lo, ptr, [alloca, 8]], [hi, ptr, [alloca, 8]]],
                [store, i64, lo, 0, 0],
                ['call-ext-raw-void', "GetCurrentThreadStackLimits", 0, ['ptr->i64', lo], ['ptr->i64', hi]],
                ['let', [[v, i64, [load, i64, lo, 0]]], ['if', ['==', v, 0], [ret, 0], [ret, ['+', v, 65536]]]]
            ]
        ],
        [
            routine,
            "rt_pal_spawn_thread",
            [[entry, i64], [arg, i64], [sbase, i64], [ssz, i64], [tc, i64], [counted, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_thread_handle",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [ret, [zext, i64, [trunc, i32, ['call-ext-raw', "GetCurrentThreadId", 0]]]]
        ]
    ].

%% Provide Win32 futex waits and wakes using SRW locks and condition variables.
% local
xa_air_rt_pal_win_futex() ->
    [
        [routine, "rt_pal_futex_table_init", nil, '->', [i64], [attrs, noguard, 'no-tc'], [ret, 0]],
        [routine, "rt_pal_futex_table_destroy", nil, '->', nil, [attrs, noguard, 'no-tc'], [ret]],
        [
            routine,
            "rt_pal_futex_wait",
            [[addr, i64], [expected, i64], [timeout_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', timeout_ns, -1], [ret, -22]],
            [
                'let*',
                [
                    [tbl, i64, ['sym-addr', "rt_pal_futex_table"]],
                    [b, i64, ['and', ['xor', [shr, addr, 3], [shr, addr, 11]], 63]],
                    [srw, i64, ['+', tbl, ['*', b, 8]]],
                    [cv, i64, ['+', ['+', tbl, 512], ['*', b, 8]]],
                    [wc, ptr, ['i64->ptr', ['+', ['+', tbl, 2048], ['*', b, 8]]]]
                ],
                ['call-ext-raw-void', "AcquireSRWLockExclusive", 0, srw],
                [
                    'let',
                    [[cur, i64, [zext, i64, ['load-acq', i32, ['i64->ptr', addr], 0]]]],
                    [
                        'if',
                        ['!=', cur, ['and', expected, 4294967295]],
                        [progn, ['call-ext-raw-void', "ReleaseSRWLockExclusive", 0, srw], [ret, -11]]
                    ]
                ],
                [
                    'if',
                    ['==', timeout_ns, 0],
                    [progn, ['call-ext-raw-void', "ReleaseSRWLockExclusive", 0, srw], [ret, -110]]
                ],
                [
                    'let',
                    [[tms, i64, 4294967295]],
                    [
                        'if',
                        ['>', timeout_ns, 0],
                        [
                            'if',
                            ['>', timeout_ns, 4294967294000000],
                            ['set!', tms, 4294967294],
                            ['set!', tms, [sdiv, ['+', timeout_ns, 999999], 1000000]]
                        ]
                    ],
                    [store, i64, wc, 0, ['+', [load, i64, wc, 0], 1]],
                    [
                        'let',
                        [
                            [
                                ok,
                                i64,
                                [zext, i64, [trunc, i32, ['call-ext-raw', "SleepConditionVariableSRW", 0, cv, srw, tms, 0]]]
                            ]
                        ],
                        [
                            'if',
                            ['==', ok, 0],
                            [
                                'let',
                                [[e, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "GetLastError", 0]]]]],
                                [store, i64, wc, 0, ['-', [load, i64, wc, 0], 1]],
                                ['call-ext-raw-void', "ReleaseSRWLockExclusive", 0, srw],
                                ['if', ['==', e, 1460], [ret, -110]],
                                [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
                            ]
                        ],
                        [store, i64, wc, 0, ['-', [load, i64, wc, 0], 1]],
                        ['call-ext-raw-void', "ReleaseSRWLockExclusive", 0, srw],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_futex_wake",
            [[addr, i64], [count, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', count, 0], [ret, 0]],
            [
                'let*',
                [
                    [tbl, i64, ['sym-addr', "rt_pal_futex_table"]],
                    [b, i64, ['and', ['xor', [shr, addr, 3], [shr, addr, 11]], 63]],
                    [srw, i64, ['+', tbl, ['*', b, 8]]],
                    [cv, i64, ['+', ['+', tbl, 512], ['*', b, 8]]],
                    [wc, ptr, ['i64->ptr', ['+', ['+', tbl, 2048], ['*', b, 8]]]]
                ],
                ['call-ext-raw-void', "AcquireSRWLockExclusive", 0, srw],
                [
                    'let',
                    [[w, i64, [load, i64, wc, 0]]],
                    ['if', ['>', w, 0], ['call-ext-raw-void', "WakeAllConditionVariable", 0, cv]],
                    ['call-ext-raw-void', "ReleaseSRWLockExclusive", 0, srw],
                    ['if', ['<', w, count], [ret, w], [ret, count]]
                ]
            ]
        ]
    ].

%% Initialize Winsock and translate PAL socket handles, addresses, and flags.
% local
xa_air_rt_pal_win_socket_helpers() ->
    [
        [
            routine,
            "rt_win_wsa_ensure",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [[tbl, i64, ['sym-addr', "rt_pal_futex_table"]], [sp, ptr, ['i64->ptr', ['+', tbl, 1040]]]],
                [
                    'if',
                    ['==', ['load-acq', i64, sp, 0], 0],
                    [
                        'let*',
                        [
                            [wsa, ptr, [alloca, 408]],
                            [rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "WSAStartup", 0, 514, ['ptr->i64', wsa]]]]]
                        ],
                        ['if', ['==', rc, 0], ['store-rel', i64, sp, 0, 1]]
                    ]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_win_wsa_neg_errno",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[e, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "WSAGetLastError", 0]]]]],
                [ret, ['-', 0, [call, "rt_pal_map_os_errno", e]]]
            ]
        ],
        [
            routine,
            "rt_win_sock_of",
            [[fd, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['!=', [call, "rt_win_fd_kind", fd], 2], [ret, -1]],
            [ret, [call, "rt_win_fd_to_handle", fd]]
        ],
        [
            routine,
            "rt_win_sa_in",
            [[addr, i64], [len, i64], [tmp, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['or', ['==', addr, 0], ['<', len, 2], ['>', len, 128]], [ret, addr]],
            [memcpy, ['i64->ptr', tmp], ['i64->ptr', addr], len],
            [
                'if',
                ['==', [zext, i64, [load, i16, ['i64->ptr', tmp], 0]], 10],
                [store, i16, ['i64->ptr', tmp], 0, [trunc, i16, 23]]
            ],
            [ret, tmp]
        ],
        [
            routine,
            "rt_win_sa_out",
            [[addr, i64]],
            '->',
            nil,
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['!=', addr, 0],
                [
                    'if',
                    ['==', [zext, i64, [load, i16, ['i64->ptr', addr], 0]], 23],
                    [store, i16, ['i64->ptr', addr], 0, [trunc, i16, 10]]
                ]
            ],
            [ret]
        ],
        [
            routine,
            "rt_win_msg_flags",
            [[fl, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[w, i64, ['and', fl, 3]]],
                ['if', ['!=', ['and', fl, 256], 0], ['set!', w, ['or', w, 8]]],
                [ret, w]
            ]
        ],
        [
            routine,
            "rt_win_sock_ready",
            [[s, i64], [want, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, ptr, [alloca, 16]]],
                [store, i64, p, 0, s],
                [store, i16, p, 8, [trunc, i16, want]],
                [store, i16, p, 10, [trunc, i16, 0]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "WSAPoll", 0, ['ptr->i64', p], 1, 0]]]]],
                    ['if', ['>', rc, 0], [ret, 1], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_win_sock_flags",
            [[s, i64], [fl, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'if',
                ['!=', ['and', fl, 2048], 0],
                [
                    'let',
                    [[argp, ptr, [alloca, 8]]],
                    [store, i64, argp, 0, 1],
                    ['call-ext-raw-void', "ioctlsocket", 0, s, 2147772030, ['ptr->i64', argp]]
                ]
            ],
            [ret]
        ]
    ].

%% Provide Winsock connection setup and datagram I/O.
% local
xa_air_rt_pal_win_socket_io() ->
    [
        [
            routine,
            "rt_pal_socket",
            [[domain, i64], [stype, i64], [proto, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['call-void', "rt_win_wsa_ensure"],
            [
                'let*',
                [
                    [wd, i64, ['if', ['==', domain, 10], 23, domain]],
                    [s, i64, ['call-ext-raw', "socket", 0, wd, ['and', stype, 15], proto]]
                ],
                ['if', ['==', s, -1], [ret, [call, "rt_win_wsa_neg_errno"]]],
                ['call-void', "rt_win_sock_flags", s, stype],
                [
                    'let',
                    [[fd, i64, [call, "rt_win_fd_alloc", s, 2]]],
                    ['if', ['<', fd, 0], ['call-ext-raw-void', "closesocket", 0, s]],
                    [ret, fd]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_bind",
            [[fd, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]], [tmp, ptr, [alloca, 128]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    ['call-ext-raw', "bind", 0, s, [call, "rt_win_sa_in", addr, addrlen, ['ptr->i64', tmp]], addrlen]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_listen",
            [[fd, i64], [backlog, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "listen", 0, s, backlog]]]]],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_accept",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ls, i64, [call, "rt_win_sock_of", fd]]],
                ['if', ['==', ls, -1], [ret, -88]],
                [
                    'let',
                    [[s, i64, ['call-ext-raw', "accept", 0, ls, addr, addrlen_ptr]]],
                    ['if', ['==', s, -1], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    ['call-void', "rt_win_sa_out", addr],
                    ['call-void', "rt_win_sock_flags", s, flags],
                    [
                        'let',
                        [[nfd, i64, [call, "rt_win_fd_alloc", s, 2]]],
                        ['if', ['<', nfd, 0], ['call-ext-raw-void', "closesocket", 0, s]],
                        [ret, nfd]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_connect",
            [[fd, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]], [tmp, ptr, [alloca, 128]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    ['call-ext-raw', "connect", 0, s, [call, "rt_win_sa_in", addr, addrlen, ['ptr->i64', tmp]], addrlen]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_sendto",
            [[fd, i64], [buf, i64], [n, i64], [flags, i64], [addr, i64], [addrlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]], [tmp, ptr, [alloca, 128]], [cnt, i64, n]],
                ['if', ['==', s, -1], [ret, -88]],
                ['if', ['>', cnt, 2147483647], ['set!', cnt, 2147483647]],
                [
                    'if',
                    ['!=', ['and', flags, 64], 0],
                    ['if', ['==', [call, "rt_win_sock_ready", s, 16], 0], [ret, -11]]
                ],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    [
                                        'call-ext-raw',
                                        "sendto",
                                        0,
                                        s,
                                        buf,
                                        cnt,
                                        [call, "rt_win_msg_flags", flags],
                                        [call, "rt_win_sa_in", addr, addrlen, ['ptr->i64', tmp]],
                                        addrlen
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, rc]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_recvfrom",
            [[fd, i64], [buf, i64], [n, i64], [flags, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', n, 0], [ret, -22]],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]], [cnt, i64, n]],
                ['if', ['==', s, -1], [ret, -88]],
                ['if', ['>', cnt, 2147483647], ['set!', cnt, 2147483647]],
                [
                    'if',
                    ['!=', ['and', flags, 64], 0],
                    ['if', ['==', [call, "rt_win_sock_ready", s, 256], 0], [ret, -11]]
                ],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    ['call-ext-raw', "recvfrom", 0, s, buf, cnt, [call, "rt_win_msg_flags", flags], addr, addrlen_ptr]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    ['call-void', "rt_win_sa_out", addr],
                    [ret, rc]
                ]
            ]
        ]
    ].

%% Translate socket options and provide option access and shutdown.
% local
xa_air_rt_pal_win_socket_options() ->
    [
        [
            routine,
            "rt_win_sol_opt",
            [[opt, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['if', ['==', opt, 2], [ret, 4]],
            ['if', ['==', opt, 3], [ret, 4104]],
            ['if', ['==', opt, 4], [ret, 4103]],
            ['if', ['==', opt, 6], [ret, 32]],
            ['if', ['==', opt, 7], [ret, 4097]],
            ['if', ['==', opt, 8], [ret, 4098]],
            ['if', ['==', opt, 9], [ret, 8]],
            ['if', ['==', opt, 13], [ret, 128]],
            ['if', ['==', opt, 20], [ret, 4102]],
            ['if', ['==', opt, 21], [ret, 4101]],
            [ret, -1]
        ],
        [
            routine,
            "rt_pal_setsockopt",
            [[fd, i64], [level, i64], [optname, i64], [optval, i64], [optlen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [
                    [s, i64, [call, "rt_win_sock_of", fd]],
                    [wl, i64, level],
                    [wo, i64, optname],
                    [vp, i64, optval],
                    [vl, i64, optlen],
                    [tmp, ptr, [alloca, 16]]
                ],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'if',
                    ['==', level, 1],
                    [
                        progn,
                        ['set!', wl, 65535],
                        ['set!', wo, [call, "rt_win_sol_opt", optname]],
                        ['if', ['<', wo, 0], [ret, -92]],
                        [
                            'if',
                            ['and', ['or', ['==', optname, 20], ['==', optname, 21]], ['>=', optlen, 16]],
                            [
                                'let*',
                                [
                                    [tv, ptr, ['i64->ptr', optval]],
                                    [ms, i64, ['+', ['*', [load, i64, tv, 0], 1000], [sdiv, [load, i64, tv, 8], 1000]]]
                                ],
                                ['if', ['and', ['==', ms, 0], ['>', [load, i64, tv, 8], 0]], ['set!', ms, 1]],
                                [store, i32, tmp, 0, [trunc, i32, ms]],
                                ['set!', vp, ['ptr->i64', tmp]],
                                ['set!', vl, 4]
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', optname, 13], ['>=', optlen, 8]],
                            [
                                'let',
                                [[lp, ptr, ['i64->ptr', optval]]],
                                [store, i16, tmp, 0, [trunc, i16, [load, i32, lp, 0]]],
                                [store, i16, tmp, 2, [trunc, i16, [load, i32, lp, 4]]],
                                ['set!', vp, ['ptr->i64', tmp]],
                                ['set!', vl, 4]
                            ]
                        ]
                    ]
                ],
                ['if', ['and', ['==', level, 41], ['==', optname, 26]], ['set!', wo, 27]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "setsockopt", 0, s, wl, wo, vp, vl]]]]],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_getsockopt",
            [[fd, i64], [level, i64], [optname, i64], [optval, i64], [optlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]], [wl, i64, level], [wo, i64, optname]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'if',
                    ['==', level, 1],
                    [
                        progn,
                        ['set!', wl, 65535],
                        ['set!', wo, [call, "rt_win_sol_opt", optname]],
                        ['if', ['<', wo, 0], [ret, -92]]
                    ]
                ],
                ['if', ['and', ['==', level, 41], ['==', optname, 26]], ['set!', wo, 27]],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [sext, i64, [trunc, i32, ['call-ext-raw', "getsockopt", 0, s, wl, wo, optval, optlen_ptr]]]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    [
                        'if',
                        ['and', ['==', level, 1], ['==', optname, 4]],
                        [
                            'let',
                            [[ev, i64, [zext, i64, [load, i32, ['i64->ptr', optval], 0]]]],
                            [store, i32, ['i64->ptr', optval], 0, [trunc, i32, [call, "rt_pal_map_os_errno", ev]]]
                        ]
                    ],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_getsockname",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getsockname", 0, s, addr, addrlen_ptr]]]]],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    ['call-void', "rt_win_sa_out", addr],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_getpeername",
            [[fd, i64], [addr, i64], [addrlen_ptr, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "getpeername", 0, s, addr, addrlen_ptr]]]]],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    ['call-void', "rt_win_sa_out", addr],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_pal_shutdown",
            [[fd, i64], [how, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[s, i64, [call, "rt_win_sock_of", fd]]],
                ['if', ['==', s, -1], [ret, -88]],
                [
                    'let',
                    [[rc, i64, [sext, i64, [trunc, i32, ['call-ext-raw', "shutdown", 0, s, how]]]]],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]], [ret, 0]]
                ]
            ]
        ]
    ].

%% Translate poll event masks and poll Win32 sockets.
% local
xa_air_rt_pal_win_poll() ->
    [
        [
            routine,
            "rt_win_poll_rev",
            [[w, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[r, i64, 0]],
                ['if', ['!=', ['and', w, 768], 0], ['set!', r, ['or', r, 1]]],
                ['if', ['!=', ['and', w, 1024], 0], ['set!', r, ['or', r, 2]]],
                ['if', ['!=', ['and', w, 48], 0], ['set!', r, ['or', r, 4]]],
                ['if', ['!=', ['and', w, 1], 0], ['set!', r, ['or', r, 8]]],
                ['if', ['!=', ['and', w, 2], 0], ['set!', r, ['or', r, 16]]],
                ['if', ['!=', ['and', w, 4], 0], ['set!', r, ['or', r, 32]]],
                [ret, r]
            ]
        ],
        [
            routine,
            "rt_pal_poll",
            [[fds, i64], [nfds, i64], [timeout_ms, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['or', ['<', nfds, 0], ['>', nfds, 64]], [ret, -22]],
            [
                'let',
                [[wp, ptr, [alloca, 1024]], [i, i64, 0], [nsock, i64, 0], [nready, i64, 0]],
                [
                    while,
                    ['<', i, nfds],
                    [
                        'let*',
                        [
                            [lp, ptr, ['i64->ptr', ['+', fds, ['*', i, 8]]]],
                            [fd, i64, [sext, i64, [load, i32, lp, 0]]],
                            [ev, i64, [zext, i64, [load, i16, lp, 4]]],
                            [wq, ptr, ['i64->ptr', ['+', ['ptr->i64', wp], ['*', i, 16]]]]
                        ],
                        [store, i16, lp, 6, [trunc, i16, 0]],
                        [store, i64, wq, 0, -1],
                        [store, i16, wq, 8, [trunc, i16, 0]],
                        [store, i16, wq, 10, [trunc, i16, 0]],
                        [
                            'if',
                            ['>=', fd, 0],
                            [
                                'let',
                                [[k, i64, [call, "rt_win_fd_kind", fd]]],
                                [
                                    'if',
                                    ['==', k, 2],
                                    [
                                        'let',
                                        [[wev, i64, 0]],
                                        ['if', ['!=', ['and', ev, 1], 0], ['set!', wev, ['or', wev, 256]]],
                                        ['if', ['!=', ['and', ev, 4], 0], ['set!', wev, ['or', wev, 16]]],
                                        [store, i64, wq, 0, [call, "rt_win_fd_to_handle", fd]],
                                        [store, i16, wq, 8, [trunc, i16, wev]],
                                        ['set!', nsock, ['+', nsock, 1]]
                                    ],
                                    [
                                        'if',
                                        ['==', k, 0],
                                        [progn, [store, i16, lp, 6, [trunc, i16, 32]], ['set!', nready, ['+', nready, 1]]],
                                        [
                                            'let',
                                            [[rv, i64, ['and', ev, 5]]],
                                            [
                                                'if',
                                                ['!=', rv, 0],
                                                [progn, [store, i16, lp, 6, [trunc, i16, rv]], ['set!', nready, ['+', nready, 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ],
                [
                    'if',
                    ['==', nsock, 0],
                    [
                        progn,
                        [
                            'if',
                            ['==', nready, 0],
                            [
                                'if',
                                ['>', timeout_ms, 0],
                                ['call-ext-raw-void', "Sleep", 0, timeout_ms],
                                ['if', ['<', timeout_ms, 0], ['call-ext-raw-void', "Sleep", 0, 4294967295]]
                            ]
                        ],
                        [ret, nready]
                    ]
                ],
                [
                    'let',
                    [
                        [
                            rc,
                            i64,
                            [
                                sext,
                                i64,
                                [
                                    trunc,
                                    i32,
                                    ['call-ext-raw', "WSAPoll", 0, ['ptr->i64', wp], nfds, ['if', ['>', nready, 0], 0, timeout_ms]]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['<', rc, 0], [ret, [call, "rt_win_wsa_neg_errno"]]],
                    ['set!', i, 0],
                    [
                        while,
                        ['<', i, nfds],
                        [
                            'let',
                            [[wq, ptr, ['i64->ptr', ['+', ['ptr->i64', wp], ['*', i, 16]]]]],
                            [
                                'if',
                                ['!=', [load, i64, wq, 0], -1],
                                [
                                    'let',
                                    [[lr, i64, [call, "rt_win_poll_rev", [zext, i64, [load, i16, wq, 10]]]]],
                                    [
                                        'if',
                                        ['!=', lr, 0],
                                        [
                                            progn,
                                            [store, i16, ['i64->ptr', ['+', fds, ['*', i, 8]]], 6, [trunc, i16, lr]],
                                            ['set!', nready, ['+', nready, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, nready]
                ]
            ]
        ]
    ].

%% Bridge the legacy Linux syscall surface or report unsupported calls.
% local
xa_air_rt_pal_win_compat() ->
    [
        [
            routine,
            "rt_pal_sys_mmap",
            [[addr, i64], [sz, i64], [prot, i64], [flags, i64], [fd, i64], [off, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['and', flags, 32], 0], [ret, [call, "rt_pal_mmap_anon", sz]]],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_openat",
            [[dirfd, i64], [path, i64], [lfl, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pf, i64, ['and', lfl, 3]]],
                ['if', ['!=', ['and', lfl, 64], 0], ['set!', pf, ['or', pf, 4]]],
                ['if', ['!=', ['and', lfl, 512], 0], ['set!', pf, ['or', pf, 8]]],
                ['if', ['!=', ['and', lfl, 1024], 0], ['set!', pf, ['or', pf, 16]]],
                [ret, [call, "rt_pal_open", path, pf, mode]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_getrandom",
            [[buf, i64], [n, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [call, "rt_pal_getrandom", buf, n]]
        ],
        [
            routine,
            "rt_win_ft_sum_ns",
            [[kp, i64], [up, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [ret, ['*', ['+', [load, i64, ['i64->ptr', kp], 0], [load, i64, ['i64->ptr', up], 0]], 100]]
        ],
        [
            routine,
            "rt_pal_sys_clock_gettime",
            [[clk, i64], [ts_i, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ns, i64, 0], [fb, ptr, [alloca, 32]]],
                [
                    'if',
                    ['or', ['==', clk, 0], ['==', clk, 5]],
                    [
                        progn,
                        ['call-ext-raw-void', "GetSystemTimePreciseAsFileTime", 0, ['ptr->i64', fb]],
                        ['set!', ns, ['*', ['-', [load, i64, fb, 0], 116444736000000000], 100]]
                    ],
                    [
                        'if',
                        ['or', ['==', clk, 1], ['==', clk, 4], ['==', clk, 6], ['==', clk, 7]],
                        ['set!', ns, [call, "rt_pal_clock_ns"]],
                        [
                            'if',
                            ['or', ['==', clk, 2], ['==', clk, 3]],
                            [
                                'let*',
                                [
                                    [hp, i64, ['if', ['==', clk, 2], -1, -2]],
                                    [b, i64, ['ptr->i64', fb]],
                                    [
                                        ok,
                                        i64,
                                        [
                                            'if',
                                            ['==', clk, 2],
                                            [
                                                zext,
                                                i64,
                                                [trunc, i32, ['call-ext-raw', "GetProcessTimes", 0, hp, b, ['+', b, 8], ['+', b, 16], ['+', b, 24]]]
                                            ],
                                            [
                                                zext,
                                                i64,
                                                [trunc, i32, ['call-ext-raw', "GetThreadTimes", 0, hp, b, ['+', b, 8], ['+', b, 16], ['+', b, 24]]]
                                            ]
                                        ]
                                    ]
                                ],
                                ['if', ['==', ok, 0], [ret, [call, "rt_pal_neg_errno"]]],
                                ['set!', ns, [call, "rt_win_ft_sum_ns", ['+', b, 16], ['+', b, 24]]]
                            ],
                            [ret, -22]
                        ]
                    ]
                ],
                [
                    'let',
                    [[tsp, ptr, ['i64->ptr', ts_i]]],
                    [store, i64, tsp, 0, [sdiv, ns, 1000000000]],
                    [store, i64, tsp, 8, [srem, ns, 1000000000]]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_pal_sys_nanosleep",
            [[req, i64], ['rem', i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [rp, ptr, ['i64->ptr', req]],
                    [ns, i64, ['+', ['*', [load, i64, rp, 0], 1000000000], [load, i64, rp, 8]]]
                ],
                [ret, [call, "rt_pal_nanosleep", ns]]
            ]
        ],
        [
            routine,
            "rt_pal_sys_futex",
            [[addr, i64], [op, i64], [val, i64], [ts_i, i64], [u2, i64], [v3, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[cmd, i64, ['and', op, 127]]],
                [
                    'if',
                    ['==', cmd, 0],
                    [
                        'let',
                        [[tns, i64, -1]],
                        [
                            'if',
                            ['!=', ts_i, 0],
                            [
                                'let*',
                                [[tp, ptr, ['i64->ptr', ts_i]], [sec, i64, [load, i64, tp, 0]], [nsec, i64, [load, i64, tp, 8]]],
                                ['if', ['or', ['<', sec, 0], ['<', nsec, 0], ['>=', nsec, 1000000000]], [ret, -22]],
                                [
                                    'set!',
                                    tns,
                                    [
                                        'if',
                                        ['or', ['>', sec, 9223372036], ['and', ['==', sec, 9223372036], ['>', nsec, 854775807]]],
                                        9223372036854775807,
                                        ['+', ['*', sec, 1000000000], nsec]
                                    ]
                                ]
                            ]
                        ],
                        [ret, [call, "rt_pal_futex_wait", addr, val, tns]]
                    ]
                ],
                ['if', ['==', cmd, 1], [ret, [call, "rt_pal_futex_wake", addr, val]]],
                [ret, -38]
            ]
        ],
        [
            routine,
            "rt_pal_sys_fcntl",
            [[fd, i64], [cmd, i64], [arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_accept4",
            [[fd, i64], [addr, i64], [addrlen, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [call, "rt_pal_accept", fd, addr, addrlen, flags]]
        ],
        [
            routine,
            "rt_pal_sys_ppoll",
            [[fds, i64], [nfds, i64], [ts_i, i64], [sm, i64], [ssz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ms, i64, -1]],
                [
                    'if',
                    ['!=', ts_i, 0],
                    [
                        'let',
                        [[tp, ptr, ['i64->ptr', ts_i]]],
                        ['set!', ms, ['+', ['*', [load, i64, tp, 0], 1000], [sdiv, [load, i64, tp, 8], 1000000]]]
                    ]
                ],
                [ret, [call, "rt_pal_poll", fds, nfds, ms]]
            ]
        ],
        [routine, "rt_pal_sys_pipe2", [[fds, i64], [flags, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [
            routine,
            "rt_pal_sys_mkdirat",
            [[dirfd, i64], [path, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [call, "rt_pal_mkdir", path, mode]]
        ],
        [
            routine,
            "rt_pal_sys_unlinkat",
            [[dirfd, i64], [path, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [call, "rt_pal_unlink", path]]
        ],
        [
            routine,
            "rt_pal_sys_renameat",
            [[d1, i64], [src, i64], [d2, i64], [dst, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, [call, "rt_pal_rename", src, dst]]
        ],
        [
            routine,
            "rt_pal_sys_readlinkat",
            [[dirfd, i64], [path, i64], [buf, i64], [buflen, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [routine, "rt_pal_sys_fchmod", [[fd, i64], [mode, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [
            routine,
            "rt_pal_sys_fchmodat",
            [[dirfd, i64], [path, i64], [mode, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_wait4",
            [[pid, i64], [st_ptr, i64], [opts, i64], [ru, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [routine, "rt_pal_sys_kill", [[pid, i64], [sig, i64]], '->', [i64], [attrs, noguard], [ret, -38]],
        [
            routine,
            "rt_pal_sys_dup3",
            [[oldfd, i64], [newfd, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_ioctl",
            [[fd, i64], [req, i64], [arg, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_sigaction",
            [[sig, i64], [act, i64], [oldact, i64], [sigsetsize, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_prlimit64",
            [[pid, i64], [res, i64], [newlim, i64], [oldlim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_getrlimit",
            [[res, i64], [rlim, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_statx",
            [[dirfd, i64], [path, i64], [flags, i64], [mask, i64], [out_buf, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ],
        [
            routine,
            "rt_pal_sys_fstatat",
            [[dirfd, i64], [path, i64], [out_buf, i64], [flags, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [ret, -38]
        ]
    ].

%% Initialize library TLS and attach caller threads under the lifecycle lock.
% local
xa_air_rt_pal_win_init_and_attach() ->
    [
        [
            routine,
            "rt_lib_ensure_init_locked",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                ['if', ['==', st, 1], [ret, 0]],
                ['if', ['!=', st, 0], [ret, -1]]
            ],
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
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -1],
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
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -1],
                        [ret, -1]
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
                            ['call-void', "rt_lib_tc_free", itc],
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
                            ['call-void', "rt_lib_free_perm_slabs"],
                            ['call-void', "rt_pal_futex_table_destroy"],
                            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -1],
                            [ret, -1]
                        ]
                    ]
                ],
                ['call-void', "rt_lib_tc_free", itc]
            ],
            [
                'let',
                [[tidx, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "TlsAlloc", 0]]]]],
                [
                    'if',
                    ['==', tidx, 4294967295],
                    [
                        progn,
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
                        ['call-void', "rt_pal_futex_table_destroy"],
                        ['call-void', "rt_lib_free_perm_slabs"],
                        [
                            'call-void',
                            "rt_lib_set_init_err",
                            ['+', ['-', ['val->i64', [data, "rt_d_lib_init_fail"]], 2], 16]
                        ],
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -1],
                        [ret, -1]
                    ]
                ],
                [store, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0, tidx]
            ],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 1],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_multicore_active"]], 0, 1],
            [store, i8, ['i64->ptr', ['sym-addr', "rt_lib_init_errbuf"]], 0, [trunc, i8, 0]],
            ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, 1],
            [ret, 0]
        ],
        [
            routine,
            "rt_lib_init",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_lib_lock_acquire"],
            [
                'let',
                [[rc, i64, [call, "rt_lib_ensure_init_locked"]]],
                ['call-void', "rt_lib_lock_release"],
                [ret, rc]
            ]
        ],
        [
            routine,
            "rt_lib_attach_tc_slow",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_lib_lock_acquire"],
            [
                'let',
                [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                [
                    'if',
                    ['==', st, 0],
                    [
                        'let',
                        [[irc, i64, [call, "rt_lib_ensure_init_locked"]]],
                        ['if', ['!=', irc, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]]
                    ],
                    [
                        'if',
                        ['!=', st, 1],
                        [
                            progn,
                            [
                                'if',
                                ['==', st, -2],
                                [
                                    'call-void',
                                    "rt_lib_set_init_err",
                                    ['+', ['-', ['val->i64', [data, "rt_d_lib_shutdown_msg"]], 2], 16]
                                ]
                            ],
                            ['call-void', "rt_lib_lock_release"],
                            [ret, 0]
                        ]
                    ]
                ]
            ],
            [
                'let*',
                [
                    [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                    [tc0, i64, ['call-ext-raw', "TlsGetValue", 0, key]]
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
                        [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "TlsSetValue", 0, key, tc]]]]],
                        [
                            'if',
                            ['==', ok, 0],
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
        ],
        [
            routine,
            "rt_lib_attach_tc",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['==', ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0], 1],
                [
                    'let*',
                    [
                        [key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]],
                        [tc, i64, ['call-ext-raw', "TlsGetValue", 0, key]]
                    ],
                    ['if', ['!=', tc, 0], [ret, tc]]
                ]
            ],
            [tailcall, "rt_lib_attach_tc_slow"]
        ]
    ].

%% Detach threads, tear down library TLS, and report the last error.
% local
xa_air_rt_pal_win_shutdown_and_error() ->
    [
        [
            routine,
            "rt_lib_thread_detach",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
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
                    [tc, i64, ['call-ext-raw', "TlsGetValue", 0, key]]
                ],
                ['if', ['==', tc, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]],
                [
                    'if',
                    [
                        'or',
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 70040]], 0], 0],
                        ['!=', [load, i64, ['i64->ptr', ['+', tc, 70072]], 0], 0]
                    ],
                    [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                ],
                [
                    'let',
                    [[ok, i64, [zext, i64, [trunc, i32, ['call-ext-raw', "TlsSetValue", 0, key, 0]]]]],
                    ['if', ['==', ok, 0], [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]]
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
        ],
        [
            routine,
            "rt_lib_shutdown",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_lib_lock_acquire"],
            [
                'let',
                [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]]],
                ['if', ['==', st, -2], [progn, ['call-void', "rt_lib_lock_release"], [ret, 0]]],
                [
                    'if',
                    ['!=', st, 1],
                    [
                        progn,
                        ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                        ['call-void', "rt_lib_lock_release"],
                        [ret, 0]
                    ]
                ],
                [
                    'if',
                    ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_count"]], 0], 0],
                    [progn, ['call-void', "rt_lib_lock_release"], [ret, -1]]
                ],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0, -2],
                [
                    'let',
                    [[key, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_lib_tc_key"]], 0]]],
                    ['call-ext-raw-void', "TlsFree", 0, key]
                ],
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
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_const_frozen"]], 0, 0],
                ['call-void', "rt_lib_free_perm_slabs"],
                ['call-void', "rt_pal_futex_table_destroy"],
                ['call-void', "rt_lib_lock_release"],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_lib_last_error",
            nil,
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            ['call-void', "rt_lib_lock_acquire"],
            [
                'let',
                [[st, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_lib_init_state"]], 0]], [res, i64, 0]],
                [
                    'if',
                    ['==', st, 0],
                    ['set!', res, 0],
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
                                [tc, i64, ['call-ext-raw', "TlsGetValue", 0, key]]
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
    ].

%% Return Win32 PAL (routine ...) overrides for x86-64-pc-windows-msvc.
xa_air_rt_pal_win_routines() ->
    _Th1 = xa_air_rt_pal_win_shutdown_and_error(),
    _Th2 = xa_append_fast(xa_air_rt_pal_win_init_and_attach(), _Th1),
    _Th3 = xa_append_fast(xa_air_rt_pal_win_compat(), _Th2),
    _Th4 = xa_append_fast(xa_air_rt_pal_win_poll(), _Th3),
    _Th5 = xa_append_fast(xa_air_rt_pal_win_socket_options(), _Th4),
    _Th6 = xa_append_fast(xa_air_rt_pal_win_socket_io(), _Th5),
    _Th7 = xa_append_fast(xa_air_rt_pal_win_socket_helpers(), _Th6),
    _Th8 = xa_append_fast(xa_air_rt_pal_win_futex(), _Th7),
    _Th9 = xa_append_fast(xa_air_rt_pal_win_process_and_threads(), _Th8),
    _Th10 = xa_append_fast(xa_air_rt_pal_win_paths_and_flags(), _Th9),
    _Th11 = xa_append_fast(xa_air_rt_pal_win_fd_io(), _Th10),
    _Th12 = xa_append_fast(xa_air_rt_pal_win_fd_table(), _Th11),
    xa_append_fast(xa_air_rt_pal_win_core(), _Th12).

%% Return the deduplicated Win32 symbols the Windows PAL overrides import (every call-ext target): the extra legitimate
%% external references of a Windows relocatable object.
xa_air_rt_pal_win_import_names() ->
    xa_air_rt_pal_ext_names_loop(xa_air_rt_pal_win_routines(), nil).

