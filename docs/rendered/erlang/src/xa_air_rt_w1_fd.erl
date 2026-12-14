% [Alien pure view (erlang) | 97 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1f_data/0, xa_air_rt_w1f_open_flags_routine/0, xa_air_rt_w1f_fd_open_routine/0, xa_air_rt_w1f_fd_close_routine/0, xa_air_rt_w1f_fd_size_routine/0, xa_air_rt_w1f_fd_pread_routine/0, xa_air_rt_w1f_fd_pwrite_routine/0, xa_air_rt_w1f_fd_write_append_routine/0, xa_air_rt_w1f_fd_pread_u8_routine/0, xa_air_rt_w1f_fd_pwrite_u8_routine/0, xa_air_rt_w1f_fd_fdatasync_routine/0, xa_air_rt_w1f_fd_ftruncate_routine/0, xa_air_rt_w1f_fallocate_routine/0, xa_air_rt_w1f_fd_fallocate_routine/0, xa_air_rt_w1f_fd_fallocate_keep_routine/0, xa_air_rt_w1f_fd_fsync_dir_routine/0, xa_air_rt_w1f_fd_flock_routine/0, xa_air_rt_w1f_crc_steps/2, xa_air_rt_w1f_crc_t0/2, xa_air_rt_w1f_crc_next/3, xa_air_rt_w1f_crc_le_bytes/2, xa_air_rt_w1f_crc_table_bytes/0, xa_air_rt_w1f_crc32c_sw_routine/0, xa_air_rt_w1f_crc32c_raw_routine/0, xa_air_rt_w1f_crc32c_u8_vec_routine/0, xa_air_rt_w1f_crc32c_str_routine/0, xa_air_rt_w1f_crc_ieee_steps/2, xa_air_rt_w1f_crc_ieee_t0/2, xa_air_rt_w1f_crc_ieee_t0_bytes/0, xa_air_rt_w1f_crc_ieee_s8_bytes/0, xa_air_rt_w1f_media_hw_probe_routine/0, xa_air_rt_w1f_crc32_ieee_hw_routine/0, xa_air_rt_w1f_adler32_hw_routine/0, xa_air_rt_w1f_media_hw_flags_routine/0, xa_air_rt_w1f_crc32_ieee_sw_routine/0, xa_air_rt_w1f_crc32_ieee_raw_slow_routine/0, xa_air_rt_w1f_crc32_ieee_raw_routine/0, xa_air_rt_w1f_crc32_ieee_sb_routine/0, xa_air_rt_w1f_crc32_ieee_u8_vec_routine/0, xa_air_rt_w1f_crc32_ieee_str_routine/0, xa_air_rt_w1f_adler32_sw_routine/0, xa_air_rt_w1f_adler32_raw_routine/0, xa_air_rt_w1f_adler32_update_routine/0, xa_air_rt_w1f_adler32_combine_routine/0, xa_air_rt_w1f_u8_vec_u16_at_routine/0, xa_air_rt_w1f_u8_vec_u32_at_routine/0, xa_air_rt_w1f_u8_vec_u56_at_routine/0, xa_air_rt_w1f_u8_set_word_routine/0, xa_air_rt_w1f_u8_vec_set_u16_routine/0, xa_air_rt_w1f_fbip_u8_vec_set_u16_routine/0, xa_air_rt_w1f_u8_vec_set_u32_routine/0, xa_air_rt_w1f_fbip_u8_vec_set_u32_routine/0, xa_air_rt_w1f_u8_vec_set_u56_routine/0, xa_air_rt_w1f_fbip_u8_vec_set_u56_routine/0, xa_air_rt_w1f_u8_copy_avx_routine/0, xa_air_rt_w1f_fbip_u8_vec_copy_routine/0, xa_air_rt_w1f_u8_vec_copy_routine/0, xa_air_rt_w1f_u8_fill_routine/0, xa_air_rt_w1f_u8_vec_fill_routine/0, xa_air_rt_w1f_fbip_u8_vec_fill_routine/0, xa_air_rt_w1f_u8_vec_eq_range_routine/0, xa_air_rt_w1f_routines/0]).

%% Returns static data forms: fd/adler error messages, 4 KiB CRC32C table, 1 KiB wasm32 IEEE CRC-32 table,
%% and 8 KiB native slicing-by-8 IEEE CRC-32 table.
xa_air_rt_w1f_data() ->
    [
        [data, "rt_d_w1f_bad_u8v", "string", "fd-*: expected u8-vec"],
        [
            data,
            "rt_d_w1f_bad_adler_state",
            "string",
            "adler32-*: non-canonical state (expected a, b in 0..65520)"
        ],
        [data, "rt_d_w1f_bad_adler_len", "string", "adler32-combine: len2 must be non-negative"],
        [data, "rt_d_w1f_no_hw_media", "string", "ALIEN_NO_HW_MEDIA"],
        [data, "rt_d_w1f_a64_crc32", "string", "ALIEN_A64_CRC32"],
        [data, "rt_d_w1f_crc32c_tab", "raw", xa_air_rt_w1f_crc_table_bytes()],
        [data, "rt_d_w1f_crc32_ieee_t0", "raw", xa_air_rt_w1f_crc_ieee_t0_bytes()],
        [data, "rt_d_w1f_crc32_ieee_s8", "raw", xa_air_rt_w1f_crc_ieee_s8_bytes()],
        [data, "rt_d_w1r5_qrecip", "raw", xa_air_rt_w1r5_qrecip_bytes()]
    ].

%% Translate portable Alien open-flags bitmask to Linux kernel flags, always OR-ing O_CLOEXEC.
%% Portable: 0=RDONLY 1=WRONLY 2=RDWR 4=CREAT 8=EXCL 16=TRUNC 32=APPEND 64=NOFOLLOW 128=NONBLOCK 256=REGONLY.
%% When NONBLOCK or REGONLY is set, also OR O_NOCTTY (256) so opening a tty device never acquires a controlling terminal.
xa_air_rt_w1f_open_flags_routine() ->
    [
        routine,
        "rt_w1f_flags",
        [[af, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [[mode, i64, ['and', af, 3]], [kf, i64, mode]],
            ['if', ['!=', ['and', af, 4], 0], ['set!', kf, ['or', kf, 64]]],
            ['if', ['!=', ['and', af, 8], 0], ['set!', kf, ['or', kf, 128]]],
            ['if', ['!=', ['and', af, 16], 0], ['set!', kf, ['or', kf, 512]]],
            ['if', ['!=', ['and', af, 32], 0], ['set!', kf, ['or', kf, 1024]]],
            [
                'if',
                ['!=', ['and', af, 64], 0],
                ['set!', kf, ['or', kf, ['if', ['==', ['arch-id'], 0], 131072, 32768]]]
            ],
            ['if', ['!=', ['and', af, 128], 0], ['set!', kf, ['or', kf, 2048]]],
            ['if', ['!=', ['and', af, 384], 0], ['set!', kf, ['or', kf, 256]]],
            [ret, ['or', kf, ['if', ['==', ['arch-id'], 0], 524288, 524288]]]
        ]
    ].

%% Returns the fd-open builtin routine: opens a file by path with portable flags, returns fd or -errno.
%% When portable flag 256 (REGONLY) is set, verifies S_IFREG on the open fd via kernel rt_w1s_stat_fd (zero /proc dep).
xa_air_rt_w1f_fd_open_routine() ->
    [
        routine,
        "rt_b_fd_open",
        [[path, val], [flags, val], [mode, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', path], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', flags], 7], 0], ['!=', ['and', ['val->i64', mode], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        ['call-void', "rt_w1s_str_check_no_nul", path],
        [
            'let*',
            [
                [af, i64, [sar, ['val->i64', flags], 3]],
                [am, i64, [sar, ['val->i64', mode], 3]],
                [kf, i64, [call, "rt_w1f_flags", af]],
                [cpath, i64, ['+', ['-', ['val->i64', path], 2], 16]],
                [rc, i64, -4]
            ],
            [while, ['==', rc, -4], ['set!', rc, [sys, openat, -100, cpath, kf, am]]],
            [
                'if',
                ['and', ['>=', rc, 0], ['!=', ['and', af, 256], 0]],
                [
                    'let*',
                    [
                        [st, ptr, [alloca, 48]],
                        [src, i64, [call, "rt_w1s_stat_fd", rc, st]],
                        [fmode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]]
                    ],
                    [
                        'if',
                        ['or', ['<', src, 0], ['!=', ['and', fmode, 61440], 32768]],
                        [progn, ['sys-void', close, rc], ['set!', rc, -22]]
                    ]
                ]
            ],
            [ret, ['fix-word', [shl, rc, 3]]]
        ]
    ].

%% Returns fd-close routine: closes an open fd, returns 0 or -errno.
xa_air_rt_w1f_fd_close_routine() ->
    [
        routine,
        "rt_b_fd_close",
        [[fd_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', fd_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[fd, i64, [sar, ['val->i64', fd_v], 3]]],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            ['let', [[rc, i64, [sys, close, fd]]], [ret, ['fix-word', [shl, rc, 3]]]]
        ]
    ].

%% Returns fd-size routine: fstat on open fd to get st_size, returns size or -errno.
xa_air_rt_w1f_fd_size_routine() ->
    [
        routine,
        "rt_b_fd_size",
        [[fd_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            ['!=', ['and', ['val->i64', fd_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let',
            [[fd, i64, [sar, ['val->i64', fd_v], 3]]],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            [
                'let*',
                [[st, ptr, [alloca, 48]], [rc, i64, [call, "rt_w1s_stat_fd", fd, st]]],
                ['if', ['<', rc, 0], [ret, ['fix-word', [shl, rc, 3]]]],
                [
                    'let',
                    [[fsize, i64, [load, i64, st, 8]]],
                    [
                        'if',
                        ['and', ['>=', fsize, -1152921504606846976], ['<=', fsize, 1152921504606846975]],
                        [ret, ['fix-word', [shl, fsize, 3]]],
                        [tailcall, "rt_i64_to_val", fsize]
                    ]
                ]
            ]
        ]
    ].

%% Returns fd-pread routine: positional read of up to len bytes, returns string.
xa_air_rt_w1f_fd_pread_routine() ->
    [
        routine,
        "rt_b_fd_pread",
        [[fd_v, val], [len_v, val], [off_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', fd_v], 7], 0],
                ['!=', ['and', ['val->i64', len_v], 7], 0],
                ['!=', ['and', ['val->i64', off_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [rlen, i64, [sar, ['val->i64', len_v], 3]],
                [off, i64, [sar, ['val->i64', off_v], 3]]
            ],
            [
                'if',
                ['or', ['<', off, 0], ['u>', fd, 2147483647]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            ['if', ['<', rlen, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
            ['if', ['==', rlen, 0], [ret, [data, "rt_d_empty"]]],
            ['if', ['u>', rlen, 67108864], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
            [
                'let*',
                [
                    [out, val, [call, "rt_str_alloc", rlen]],
                    [buf, i64, ['+', ['-', ['val->i64', out], 2], 16]],
                    [done, i64, 0]
                ],
                [
                    while,
                    ['<', done, rlen],
                    [
                        'let',
                        [[rc, i64, [sys, pread64, fd, ['+', buf, done], ['-', rlen, done], ['+', off, done]]]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['<', rc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                        ['if', ['==', rc, 0], [break]],
                        ['set!', done, ['+', done, rc]]
                    ]
                ],
                [
                    'if',
                    ['<', done, rlen],
                    [
                        'if',
                        ['==', done, 0],
                        [ret, [data, "rt_d_empty"]],
                        [
                            'let',
                            [[shrunk, val, [call, "rt_str_alloc", done]]],
                            [
                                memcpy,
                                ['i64->ptr', ['+', ['-', ['val->i64', shrunk], 2], 16]],
                                ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]],
                                done
                            ],
                            [ret, shrunk]
                        ]
                    ]
                ],
                [ret, out]
            ]
        ]
    ].

%% Returns fd-pwrite routine: positional write of string data, returns bytes written or -errno.
xa_air_rt_w1f_fd_pwrite_routine() ->
    [
        routine,
        "rt_b_fd_pwrite",
        [[fd_v, val], [data_v, val], [off_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', data_v], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', fd_v], 7], 0], ['!=', ['and', ['val->i64', off_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [off, i64, [sar, ['val->i64', off_v], 3]],
                [co, i64, ['-', ['val->i64', data_v], 2]],
                [slen, i64, [load, i64, ['i64->ptr', co], 8]],
                [buf, i64, ['+', co, 16]],
                [done, i64, 0]
            ],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            ['if', ['<', off, 0], [ret, ['fix-word', [shl, -22, 3]]]],
            [
                while,
                ['<', done, slen],
                [
                    'let',
                    [[rc, i64, [sys, pwrite64, fd, ['+', buf, done], ['-', slen, done], ['+', off, done]]]],
                    ['if', ['==', rc, -4], [continue]],
                    ['if', ['<', rc, 0], [ret, ['fix-word', [shl, rc, 3]]]],
                    ['if', ['==', rc, 0], [break]],
                    ['set!', done, ['+', done, rc]]
                ]
            ],
            [ret, ['fix-word', [shl, done, 3]]]
        ]
    ].

%% Returns fd-write-append routine: appends data via write(2) on O_APPEND fd, returns bytes or -errno.
xa_air_rt_w1f_fd_write_append_routine() ->
    [
        routine,
        "rt_b_fd_write_append",
        [[fd_v, val], [data_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', data_v], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ],
        [
            'if',
            ['!=', ['and', ['val->i64', fd_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [co, i64, ['-', ['val->i64', data_v], 2]],
                [slen, i64, [load, i64, ['i64->ptr', co], 8]],
                [buf, i64, ['+', co, 16]],
                [done, i64, 0]
            ],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            [
                while,
                ['<', done, slen],
                [
                    'let',
                    [[rc, i64, [sys, write, fd, ['+', buf, done], ['-', slen, done]]]],
                    ['if', ['==', rc, -4], [continue]],
                    ['if', ['<', rc, 0], [ret, ['fix-word', [shl, rc, 3]]]],
                    ['if', ['==', rc, 0], [break]],
                    ['set!', done, ['+', done, rc]]
                ]
            ],
            [ret, ['fix-word', [shl, done, 3]]]
        ]
    ].

%% Returns fd-pread-u8 routine: positional read into a fresh u8-vec.
xa_air_rt_w1f_fd_pread_u8_routine() ->
    [
        routine,
        "rt_b_fd_pread_u8",
        [[fd_v, val], [len_v, val], [off_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 2],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', fd_v], 7], 0],
                ['!=', ['and', ['val->i64', len_v], 7], 0],
                ['!=', ['and', ['val->i64', off_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [rlen, i64, [sar, ['val->i64', len_v], 3]],
                [off, i64, [sar, ['val->i64', off_v], 3]]
            ],
            [
                'if',
                ['or', ['<', off, 0], ['<', rlen, 0], ['u>', fd, 2147483647]],
                [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
            ],
            ['if', ['==', rlen, 0], [ret, [call, "rt_b_u8_vec_make", ['fix-word', 0], ['fix-word', 0]]]],
            ['if', ['u>', rlen, 67108864], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
            [
                'let*',
                [
                    [u8v, val, [call, "rt_b_u8_vec_make", ['fix-word', [shl, rlen, 3]], ['fix-word', 0]]],
                    [base, i64, ['+', ['-', ['val->i64', u8v], 5], 16]],
                    [done, i64, 0]
                ],
                [
                    while,
                    ['<', done, rlen],
                    [
                        'let',
                        [[rc, i64, [sys, pread64, fd, ['+', base, done], ['-', rlen, done], ['+', off, done]]]],
                        ['if', ['==', rc, -4], [continue]],
                        ['if', ['<', rc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                        ['if', ['==', rc, 0], [break]],
                        ['set!', done, ['+', done, rc]]
                    ]
                ],
                [
                    'let*',
                    [[obj0, i64, ['-', ['val->i64', u8v], 5]], [totb, i64, ['and', ['+', ['+', 16, done], 7], -8]]],
                    [
                        'if',
                        ['!=', totb, [shr, [load, i64, ['i64->ptr', obj0], 0], 8]],
                        [
                            'let*',
                            [[p, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', p]]],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                            [store, i64, pp, 8, done],
                            [
                                'if',
                                ['>', done, 0],
                                [
                                    progn,
                                    [store, i64, pp, ['-', totb, 8], 0],
                                    [memcpy, ['i64->ptr', ['+', p, 16]], ['i64->ptr', ['+', ['-', ['val->i64', u8v], 5], 16]], done]
                                ]
                            ],
                            [ret, ['i64->val', ['or', p, 5]]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', obj0], 8, done],
                    [ret, u8v]
                ]
            ]
        ]
    ].

%% Returns fd-pwrite-u8 routine: writes len bytes from u8-vec at buf-off to file at file-off.
xa_air_rt_w1f_fd_pwrite_u8_routine() ->
    [
        routine,
        "rt_b_fd_pwrite_u8",
        [[fd_v, val], [buf_v, val], [boff_v, val], [blen_v, val], [foff_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'let',
            [[bw, i64, ['val->i64', buf_v]]],
            [
                'if',
                ['!=', ['and', bw, 7], 5],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', ['val->i64', fd_v], 7], 0],
                    ['!=', ['and', ['val->i64', boff_v], 7], 0],
                    ['!=', ['and', ['val->i64', blen_v], 7], 0],
                    ['!=', ['and', ['val->i64', foff_v], 7], 0]
                ],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let',
                [[vp, ptr, ['i64->ptr', ['-', bw, 5]]]],
                [
                    'if',
                    ['!=', ['and', [load, i64, vp, 0], 248], 248],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [vlen, i64, [load, i64, vp, 8]],
                        [fd, i64, [sar, ['val->i64', fd_v], 3]],
                        [boff, i64, [sar, ['val->i64', boff_v], 3]],
                        [blen, i64, [sar, ['val->i64', blen_v], 3]],
                        [foff, i64, [sar, ['val->i64', foff_v], 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', boff, 0], ['<', blen, 0], ['u>', ['+', boff, blen], vlen]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
                    ['if', ['<', foff, 0], [ret, ['fix-word', [shl, -22, 3]]]],
                    [
                        'let*',
                        [[base, i64, ['+', ['-', bw, 5], 16, boff]], [done, i64, 0]],
                        [
                            while,
                            ['<', done, blen],
                            [
                                'let',
                                [[rc, i64, [sys, pwrite64, fd, ['+', base, done], ['-', blen, done], ['+', foff, done]]]],
                                ['if', ['==', rc, -4], [continue]],
                                ['if', ['<', rc, 0], [ret, ['fix-word', [shl, rc, 3]]]],
                                ['if', ['==', rc, 0], [break]],
                                ['set!', done, ['+', done, rc]]
                            ]
                        ],
                        [ret, ['fix-word', [shl, done, 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Returns fd-fdatasync routine: fdatasync syscall with EINTR retry, returns 0 or -errno.
xa_air_rt_w1f_fd_fdatasync_routine() ->
    [
        routine,
        "rt_b_fd_fdatasync",
        [[fd_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', fd_v], 7], 0],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [[fd, i64, [sar, ['val->i64', fd_v], 3]], [rc, i64, -4]],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            [while, ['==', rc, -4], ['set!', rc, [sys, fdatasync, fd]]],
            [ret, ['fix-word', [shl, rc, 3]]]
        ]
    ].

%% Returns fd-ftruncate routine: ftruncate syscall, returns 0 or -errno.
xa_air_rt_w1f_fd_ftruncate_routine() ->
    [
        routine,
        "rt_b_fd_ftruncate",
        [[fd_v, val], [sz_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', fd_v], 7], 0], ['!=', ['and', ['val->i64', sz_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [[fd, i64, [sar, ['val->i64', fd_v], 3]], [sz, i64, [sar, ['val->i64', sz_v], 3]], [rc, i64, -4]],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            [while, ['==', rc, -4], ['set!', rc, [sys, ftruncate, fd, sz]]],
            [ret, ['fix-word', [shl, rc, 3]]]
        ]
    ].

%% Shared fd-fallocate body: Linux fallocate(fd, mode, off, len) with EINTR retry, returning 0 or -errno (-EBADF for
%% an fd outside 0..2^31-1, -EINVAL for off < 0 or len <= 0, -ENOSYS on the Apple/Windows PAL).
xa_air_rt_w1f_fallocate_routine() ->
    [
        routine,
        "rt_w1f_fallocate",
        [[fd_v, val], [off_v, val], [len_v, val], [mode, i64]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', fd_v], 7], 0],
                ['!=', ['and', ['val->i64', off_v], 7], 0],
                ['!=', ['and', ['val->i64', len_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [fd, i64, [sar, ['val->i64', fd_v], 3]],
                [off, i64, [sar, ['val->i64', off_v], 3]],
                [n, i64, [sar, ['val->i64', len_v], 3]],
                [rc, i64, -4]
            ],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            ['if', ['or', ['<', off, 0], ['<=', n, 0]], [ret, ['fix-word', [shl, -22, 3]]]],
            [while, ['==', rc, -4], ['set!', rc, [sys, fallocate, fd, mode, off, n]]],
            [ret, ['fix-word', [shl, rc, 3]]]
        ]
    ].

%% Returns fd-fallocate routine: mode 0 reserves the range and zero-extends the file size past it.
xa_air_rt_w1f_fd_fallocate_routine() ->
    [
        routine,
        "rt_b_fd_fallocate",
        [[fd_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [tailcall, "rt_w1f_fallocate", fd_v, off_v, len_v, 0]
    ].

%% Returns fd-fallocate-keep-size routine: FALLOC_FL_KEEP_SIZE (1) reserves blocks without moving EOF.
xa_air_rt_w1f_fd_fallocate_keep_routine() ->
    [
        routine,
        "rt_b_fd_fallocate_keep_size",
        [[fd_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [tailcall, "rt_w1f_fallocate", fd_v, off_v, len_v, 1]
    ].

%% Returns fd-fsync-dir routine: opens dir O_RDONLY|O_DIRECTORY|O_CLOEXEC, fsync, close.
xa_air_rt_w1f_fd_fsync_dir_routine() ->
    [
        routine,
        "rt_b_fd_fsync_dir",
        [[path, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['!=', ['and', ['val->i64', path], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ],
        ['call-void', "rt_w1s_str_check_no_nul", path],
        [
            'let*',
            [
                [cpath, i64, ['+', ['-', ['val->i64', path], 2], 16]],
                [oflags, i64, ['if', ['==', ['arch-id'], 0], 589824, 540672]],
                [fd, i64, -4]
            ],
            [while, ['==', fd, -4], ['set!', fd, [sys, openat, -100, cpath, oflags, 0]]],
            ['if', ['<', fd, 0], [ret, ['fix-word', [shl, fd, 3]]]],
            [
                'let',
                [[rc, i64, -4]],
                [while, ['==', rc, -4], ['set!', rc, [sys, fsync, fd]]],
                ['sys-void', close, fd],
                [ret, ['fix-word', [shl, rc, 3]]]
            ]
        ]
    ].

%% Returns fd-flock routine: flock syscall with portable op mapping, EINTR retry, returns 0 or -errno.
%% Portable ops: 1=LOCK_SH 2=LOCK_EX 4=LOCK_NB 8=LOCK_UN.
xa_air_rt_w1f_fd_flock_routine() ->
    [
        routine,
        "rt_b_fd_flock",
        [[fd_v, val], [op_v, val]],
        '->',
        [val],
        ['call-void', "rt_w1s_chk_cap", 4],
        [
            'if',
            ['or', ['!=', ['and', ['val->i64', fd_v], 7], 0], ['!=', ['and', ['val->i64', op_v], 7], 0]],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [[fd, i64, [sar, ['val->i64', fd_v], 3]], [op, i64, [sar, ['val->i64', op_v], 3]]],
            ['if', ['u>', fd, 2147483647], [ret, ['fix-word', [shl, -9, 3]]]],
            ['if', ['or', ['==', op, 0], ['!=', ['and', op, -16], 0]], [ret, ['fix-word', [shl, -22, 3]]]],
            [
                'let*',
                [[kop, i64, 0]],
                ['if', ['!=', ['and', op, 1], 0], ['set!', kop, ['or', kop, 1]]],
                ['if', ['!=', ['and', op, 2], 0], ['set!', kop, ['or', kop, 2]]],
                ['if', ['!=', ['and', op, 4], 0], ['set!', kop, ['or', kop, 4]]],
                ['if', ['!=', ['and', op, 8], 0], ['set!', kop, ['or', kop, 8]]],
                [
                    'let',
                    [[rc, i64, -4]],
                    [while, ['==', rc, -4], ['set!', rc, [sys, flock, fd, kop]]],
                    [ret, ['fix-word', [shl, rc, 3]]]
                ]
            ]
        ]
    ].

%% Fold 8 reflected CRC32C (polynomial 0x82F63B78) shift steps into c, for the build-time slicing table.
xa_air_rt_w1f_crc_steps(C, K) ->
    case (K >= 8) of
        true -> C;
        false ->
            xa_air_rt_w1f_crc_steps(
                case ((C band 1) =:= 1) of
                    true -> ((C bsr 1) bxor 2197175160);
                    false -> (C bsr 1)
                end,
                al_wrap((K + 1))
            )
    end.

%% Build the 256-entry base CRC32C table T0 (byte -> CRC) as a list, accumulating in reverse.
xa_air_rt_w1f_crc_t0(I, Acc) ->
    case (I >= 256) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_w1f_crc_t0(al_wrap((I + 1)), al_cons(xa_air_rt_w1f_crc_steps(I, 0), Acc))
    end.

%% Derive the next slicing table Tk[i] = (Tk-1[i] >> 8) ^ T0[Tk-1[i] & 255] from the previous table list.
xa_air_rt_w1f_crc_next(Prev, T0v, Acc) ->
    case (Prev =:= nil orelse Prev =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Prev),
            xa_air_rt_w1f_crc_next(al_cdr(Prev), T0v, al_cons(((X bsr 8) bxor al_at(T0v, (X band 255))), Acc))
    end.

%% Append the little-endian bytes of each u32 in ws onto acc (reversed), for the raw slicing-table data.
xa_air_rt_w1f_crc_le_bytes(Ws, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> Acc;
        false ->
            W = al_car(Ws),
            xa_air_rt_w1f_crc_le_bytes(
                al_cdr(Ws),
                [((W bsr 24) band 255) | [((W bsr 16) band 255) | [((W bsr 8) band 255) | al_cons((W band 255), Acc)]]]
            )
    end.

%% Return the 4 KiB slicing-by-4 CRC32C table (T0..T3, 256 LE u32 each) as a raw byte list for the portable loop.
xa_air_rt_w1f_crc_table_bytes() ->
    T0 = xa_air_rt_w1f_crc_t0(0, nil),
    T0v = al_apply(vec, T0),
    T1 = xa_air_rt_w1f_crc_next(T0, T0v, nil),
    T2 = xa_air_rt_w1f_crc_next(T1, T0v, nil),
    T3 = xa_air_rt_w1f_crc_next(T2, T0v, nil),
    lists:reverse(xa_air_rt_w1f_crc_le_bytes(
    T3,
    xa_air_rt_w1f_crc_le_bytes(T2, xa_air_rt_w1f_crc_le_bytes(T1, xa_air_rt_w1f_crc_le_bytes(T0, nil)))
)).

%% Portable CRC32C over raw bytes, chaining a finished CRC like dbt/crc32c-update: slicing-by-4 over the
%% `rt_d_w1f_crc32c_tab` table, then a byte loop. The fallback on AArch64 and on x86-64 without SSE4.2.
xa_air_rt_w1f_crc32c_sw_routine() ->
    [
        routine,
        "rt_crc32c_sw",
        [[seed, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let*',
            [
                [crc, i64, ['xor', ['and', seed, 4294967295], 4294967295]],
                [tab, i64, ['val->i64', [data, "rt_d_w1f_crc32c_tab"]]],
                [pos, i64, 0]
            ],
            [
                while,
                ['<=', ['+', pos, 4], len],
                [
                    'let',
                    [[x, i64, ['xor', crc, [zext, i64, [load, i32, ['i64->ptr', ['+', base, pos]], 0]]]]],
                    [
                        'set!',
                        crc,
                        [
                            'xor',
                            [
                                'xor',
                                [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 3072]], [shl, ['and', x, 255], 2]]],
                                [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 2048]], [shl, ['and', [shr, x, 8], 255], 2]]]
                            ],
                            [
                                'xor',
                                [zext, i64, [load, i32, ['i64->ptr', ['+', tab, 1024]], [shl, ['and', [shr, x, 16], 255], 2]]],
                                [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', [shr, x, 24], 255], 2]]]
                            ]
                        ]
                    ],
                    ['set!', pos, ['+', pos, 4]]
                ]
            ],
            [
                while,
                ['<', pos, len],
                [
                    'let',
                    [[b, i64, [zext, i64, [load, i8, ['i64->ptr', ['+', base, pos]], 0]]]],
                    [
                        'set!',
                        crc,
                        [
                            'xor',
                            [shr, crc, 8],
                            [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', ['xor', crc, b], 255], 2]]]
                        ]
                    ],
                    ['set!', pos, ['+', pos, 1]]
                ]
            ],
            [ret, ['xor', ['and', crc, 4294967295], 4294967295]]
        ]
    ].

%% CRC32C dispatcher over raw bytes: the SSE4.2 `rt_crc32c_hw` leaf when `rt_has_sse42` is 1, else the portable
%% `rt_crc32c_sw` loop (bit-identical, neither allocates). A flag still 0 (no static-ELF startup probe) is settled
%% first by the leaf's probe mode; the AArch64 stub returns its first argument, 0, so it keeps the portable loop.
xa_air_rt_w1f_crc32c_raw_routine() ->
    [
        routine,
        "rt_crc32c_raw",
        [[seed, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            impl,
            [
                static,
                [
                    'let',
                    [[f, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0]]],
                    ['if', ['==', ['and', f, 3], 0], ['set!', f, [call, "rt_crc32c_hw", 0, 0, -1]]],
                    ['if', ['!=', ['and', f, 1], 0], [tailcall, "rt_crc32c_hw", ['and', seed, 4294967295], base, len]],
                    [tailcall, "rt_crc32c_sw", seed, base, len]
                ]
            ],
            [
                apple,
                [
                    'let',
                    [[f, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0]]],
                    ['if', ['==', ['and', f, 3], 0], ['set!', f, [call, "rt_crc32c_hw", 0, 0, -1]]],
                    ['if', ['!=', ['and', f, 1], 0], [tailcall, "rt_crc32c_hw", ['and', seed, 4294967295], base, len]],
                    [tailcall, "rt_crc32c_sw", seed, base, len]
                ]
            ],
            [
                aarch64,
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_has_sse42"]]], [f, i64, ['load-acq', i64, p, 0]]],
                    [
                        'if',
                        ['==', ['and', f, 3], 0],
                        [
                            'let*',
                            [
                                [p_ov, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_w1f_a64_crc32"]], 14]]],
                                [
                                    dis,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', p_ov, 0],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_ov], 0]], 48],
                                            ['==', [zext, i64, [load, i8, ['i64->ptr', p_ov], 1]], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [hw, i64, ['if', ['==', dis, 0], ['call-ext-raw', "getauxval", 0, 16], 0]]
                            ],
                            ['set!', f, ['if', ['and', ['==', dis, 0], ['!=', ['and', hw, 128], 0]], 1, 2]],
                            ['store-rel', i64, p, 0, f]
                        ]
                    ],
                    ['if', ['!=', ['and', f, 1], 0], [tailcall, "rt_crc32c_hw", ['and', seed, 4294967295], base, len]],
                    [tailcall, "rt_crc32c_sw", seed, base, len]
                ]
            ],
            [
                portable,
                [
                    'let',
                    [[f, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_has_sse42"]], 0]]],
                    ['if', ['==', ['and', f, 3], 0], ['set!', f, [call, "rt_crc32c_hw", 0, 0, -1]]],
                    ['if', ['!=', ['and', f, 1], 0], [tailcall, "rt_crc32c_hw", ['and', seed, 4294967295], base, len]],
                    [tailcall, "rt_crc32c_sw", seed, base, len]
                ]
            ]
        ]
    ].

%% Pure CRC32C builtin for u8-vec: (crc32c-u8-vec seed buf off len) -> i64.
xa_air_rt_w1f_crc32c_u8_vec_routine() ->
    [
        routine,
        "rt_b_crc32c_u8_vec",
        [[seed_v, val], [buf_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [
            'let',
            [[bw, i64, ['val->i64', buf_v]]],
            [
                'if',
                ['!=', ['and', bw, 7], 5],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', ['val->i64', seed_v], 7], 0],
                    ['!=', ['and', ['val->i64', off_v], 7], 0],
                    ['!=', ['and', ['val->i64', len_v], 7], 0]
                ],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let',
                [[vp, ptr, ['i64->ptr', ['-', bw, 5]]]],
                [
                    'if',
                    ['!=', ['and', [load, i64, vp, 0], 248], 248],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [vlen, i64, [load, i64, vp, 8]],
                        [seed, i64, [sar, ['val->i64', seed_v], 3]],
                        [off, i64, [sar, ['val->i64', off_v], 3]],
                        [blen, i64, [sar, ['val->i64', len_v], 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', off, 0], ['<', blen, 0], ['u>', ['+', off, blen], vlen]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [[base, i64, ['+', ['-', bw, 5], 16, off]]],
                        ['if', ['==', blen, 0], [ret, ['fix-word', [shl, ['and', seed, 4294967295], 3]]]],
                        ['let', [[crc, i64, [call, "rt_crc32c_raw", seed, base, blen]]], [ret, ['fix-word', [shl, crc, 3]]]]
                    ]
                ]
            ]
        ]
    ].

%% Pure CRC32C builtin for str: (crc32c-str seed s off len) -> i64.
xa_air_rt_w1f_crc32c_str_routine() ->
    [
        routine,
        "rt_b_crc32c_str",
        [[seed_v, val], [s_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [
            'let',
            [[sw, i64, ['val->i64', s_v]]],
            ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', ['val->i64', seed_v], 7], 0],
                    ['!=', ['and', ['val->i64', off_v], 7], 0],
                    ['!=', ['and', ['val->i64', len_v], 7], 0]
                ],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['-', sw, 2]]],
                    [slen, i64, [load, i64, sp, 8]],
                    [seed, i64, [sar, ['val->i64', seed_v], 3]],
                    [off, i64, [sar, ['val->i64', off_v], 3]],
                    [blen, i64, [sar, ['val->i64', len_v], 3]]
                ],
                [
                    'if',
                    ['or', ['<', off, 0], ['<', blen, 0], ['u>', ['+', off, blen], slen]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                [
                    'let',
                    [[base, i64, ['+', ['-', sw, 2], 16, off]]],
                    ['if', ['==', blen, 0], [ret, ['fix-word', [shl, ['and', seed, 4294967295], 3]]]],
                    ['let', [[crc, i64, [call, "rt_crc32c_raw", seed, base, blen]]], [ret, ['fix-word', [shl, crc, 3]]]]
                ]
            ]
        ]
    ].

%% Fold 8 reflected IEEE 802.3 CRC-32 (polynomial 0xEDB88320) shift steps into c, for build-time tables.
xa_air_rt_w1f_crc_ieee_steps(C, K) ->
    case (K >= 8) of
        true -> C;
        false ->
            xa_air_rt_w1f_crc_ieee_steps(
                case ((C band 1) =:= 1) of
                    true -> ((C bsr 1) bxor 3988292384);
                    false -> (C bsr 1)
                end,
                al_wrap((K + 1))
            )
    end.

%% Build the 256-entry base IEEE CRC-32 table T0 (byte -> CRC) as a list, accumulating in reverse.
xa_air_rt_w1f_crc_ieee_t0(I, Acc) ->
    case (I >= 256) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_w1f_crc_ieee_t0(al_wrap((I + 1)), al_cons(xa_air_rt_w1f_crc_ieee_steps(I, 0), Acc))
    end.

%% Return the compact 1 KiB IEEE CRC-32 table T0 (256 LE u32s) for wasm32 so web/WASI bundles stay lean.
xa_air_rt_w1f_crc_ieee_t0_bytes() ->
    lists:reverse(xa_air_rt_w1f_crc_le_bytes(xa_air_rt_w1f_crc_ieee_t0(0, nil), nil)).

%% Return the 8 KiB slicing-by-8 IEEE CRC-32 table (T0..T7, 256 LE u32 each) for the native portable fallback.
xa_air_rt_w1f_crc_ieee_s8_bytes() ->
    T0 = xa_air_rt_w1f_crc_ieee_t0(0, nil),
    T0v = al_apply(vec, T0),
    T1 = xa_air_rt_w1f_crc_next(T0, T0v, nil),
    T2 = xa_air_rt_w1f_crc_next(T1, T0v, nil),
    T3 = xa_air_rt_w1f_crc_next(T2, T0v, nil),
    T4 = xa_air_rt_w1f_crc_next(T3, T0v, nil),
    T5 = xa_air_rt_w1f_crc_next(T4, T0v, nil),
    T6 = xa_air_rt_w1f_crc_next(T5, T0v, nil),
    T7 = xa_air_rt_w1f_crc_next(T6, T0v, nil),
    _Th1 = nil,
    _Th2 = xa_air_rt_w1f_crc_le_bytes(T0, _Th1),
    _Th3 = xa_air_rt_w1f_crc_le_bytes(T1, _Th2),
    _Th4 = xa_air_rt_w1f_crc_le_bytes(T2, _Th3),
    _Th5 = xa_air_rt_w1f_crc_le_bytes(T3, _Th4),
    _Th6 = xa_air_rt_w1f_crc_le_bytes(T4, _Th5),
    _Th7 = xa_air_rt_w1f_crc_le_bytes(T5, _Th6),
    _Th8 = xa_air_rt_w1f_crc_le_bytes(T6, _Th7),
    _Th9 = xa_air_rt_w1f_crc_le_bytes(T7, _Th8),
    lists:reverse(_Th9).

%% Hardware leaf stubs for IEEE CRC-32 and Adler-32: replaced by hand-assembled PCLMULQDQ / AVX2 / SSSE3 leaves on
%% x86-64 SysV (`x64-hw-leaf`) and PMULL / NEON leaves on AArch64 (`a64-media-hw`); portable stubs elsewhere.
xa_air_rt_w1f_media_hw_probe_routine() ->
    [
        routine,
        "rt_media_hw_probe",
        [[envp, i64]],
        '->',
        [i64],
        [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
        [ret, 1]
    ].

%% Hardware IEEE CRC-32 leaf stub (len >= 16): PCLMULQDQ / VPCLMULQDQ on x86-64 SysV, PMULL on AArch64.
xa_air_rt_w1f_crc32_ieee_hw_routine() ->
    [
        routine,
        "rt_crc32_ieee_hw",
        [[seed, i64], [base, i64], [len, i64], [mode, i64]],
        '->',
        [i64],
        [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
        [ret, 0]
    ].

%% Hardware Adler-32 leaf stub (len % 32 == 0 for AVX2 mode 2; len % 16 == 0 for SSSE3/NEON mode 1).
xa_air_rt_w1f_adler32_hw_routine() ->
    [
        routine,
        "rt_adler32_hw",
        [[state, i64], [base, i64], [len, i64], [mode, i64]],
        '->',
        [i64],
        [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
        [ret, 0]
    ].

%% Lazy cached media hardware feature flags: on native targets bit 0 = probed, bit 1 = PCLMULQDQ/PMULL CRC-32,
%% bit 2 = AVX2/NEON Adler-32/R4, bit 3 = SSSE3 Adler-32/R4/CRC-32 tail, bit 4 = VPCLMULQDQ+AVX2 CRC-32
%% (honors ALIEN_NO_HW_MEDIA=1/2/3; uses acquire/release for thread-safe --lib init). On wasm32 returns
%% rt_media_hw_probe(0): 1 when SIMD128 R4 leaves are enabled (default), 0 under --wasm-no-simd.
xa_air_rt_w1f_media_hw_flags_routine() ->
    [
        routine,
        "rt_w1f_media_hw_flags",
        nil,
        '->',
        [i64],
        [attrs, noguard],
        [
            impl,
            [wasm32, [ret, [call, "rt_media_hw_probe", 0]]],
            [windows, [ret, 1]],
            [freestanding, [ret, 1]],
            [
                apple,
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_media_hw_flags"]]], [f, i64, ['load-acq', i64, p, 0]]],
                    ['if', ['!=', f, 0], [ret, f]],
                    [
                        'let*',
                        [
                            [p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_w1f_no_hw_media"]], 14]]],
                            [
                                dis,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', p_no, 0],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 49],
                                        ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 0]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [v, i64, ['if', ['==', dis, 1], 1, ['if', ['==', ['arch-id'], 1], 7, 1]]]
                        ],
                        ['store-rel', i64, p, 0, v],
                        [ret, v]
                    ]
                ]
            ],
            [
                static,
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_media_hw_flags"]]], [f, i64, ['load-acq', i64, p, 0]]],
                    ['if', ['!=', f, 0], [ret, f]],
                    [
                        'let',
                        [[v, i64, [call, "rt_media_hw_probe", [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]]]],
                        ['store-rel', i64, p, 0, v],
                        [ret, v]
                    ]
                ]
            ],
            [
                aarch64,
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_media_hw_flags"]]], [f, i64, ['load-acq', i64, p, 0]]],
                    ['if', ['!=', f, 0], [ret, f]],
                    [
                        'let*',
                        [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]], [v, i64, 1]],
                        [
                            'if',
                            ['!=', envp, 0],
                            ['set!', v, [call, "rt_media_hw_probe", envp]],
                            [
                                'let*',
                                [
                                    [p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_w1f_no_hw_media"]], 14]]],
                                    [
                                        dis,
                                        i64,
                                        [
                                            'if',
                                            [
                                                'and',
                                                ['!=', p_no, 0],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 49],
                                                ['==', [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 0]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', dis, 0],
                                    [
                                        'let',
                                        [[hw, i64, ['call-ext-raw', "getauxval", 0, 16]]],
                                        [
                                            'if',
                                            ['or', ['==', hw, 0], ['!=', ['and', hw, 2], 0]],
                                            ['set!', v, ['if', ['!=', ['and', hw, 16], 0], 7, 5]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['store-rel', i64, p, 0, v],
                        [ret, v]
                    ]
                ]
            ],
            [
                portable,
                [
                    'let*',
                    [[p, ptr, ['i64->ptr', ['sym-addr', "rt_media_hw_flags"]]], [f, i64, ['load-acq', i64, p, 0]]],
                    ['if', ['!=', f, 0], [ret, f]],
                    [
                        'let*',
                        [[envp, i64, [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0]], [v, i64, 1]],
                        [
                            'if',
                            ['!=', envp, 0],
                            ['set!', v, [call, "rt_media_hw_probe", envp]],
                            [
                                'let*',
                                [
                                    [p_no, i64, ['call-ext-raw', "getenv", 0, ['+', ['val->i64', [data, "rt_d_w1f_no_hw_media"]], 14]]],
                                    [c0, i64, ['if', ['!=', p_no, 0], [zext, i64, [load, i8, ['i64->ptr', p_no], 0]], 0]],
                                    [
                                        c1,
                                        i64,
                                        ['if', ['and', ['>=', c0, 49], ['<=', c0, 51]], [zext, i64, [load, i8, ['i64->ptr', p_no], 1]], 1]
                                    ]
                                ],
                                [
                                    'if',
                                    ['and', ['==', c0, 49], ['==', c1, 0]],
                                    ['set!', v, 1],
                                    [
                                        'let',
                                        [[hw, i64, [call, "rt_media_hw_probe", 0]]],
                                        [
                                            'if',
                                            ['and', ['==', c0, 50], ['==', c1, 0]],
                                            ['set!', v, ['and', hw, -21]],
                                            ['if', ['and', ['==', c0, 51], ['==', c1, 0]], ['set!', v, ['and', hw, -17]], ['set!', v, hw]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['store-rel', i64, p, 0, v],
                        [ret, v]
                    ]
                ]
            ]
        ]
    ].

%% Portable IEEE 802.3 CRC-32 over raw bytes: compact 1 KiB T0 table on wasm32 (4-byte unrolled Sarwate loop),
%% 8 KiB slicing-by-8 table on native targets, followed by a byte tail loop.
xa_air_rt_w1f_crc32_ieee_sw_routine() ->
    [
        routine,
        "rt_crc32_ieee_sw",
        [[seed, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            impl,
            [
                wasm32,
                [
                    'let*',
                    [
                        [crc, i64, ['xor', ['and', seed, 4294967295], 4294967295]],
                        [tab, i64, ['val->i64', [data, "rt_d_w1f_crc32_ieee_t0"]]],
                        [p, i64, base],
                        ['end', i64, ['+', base, len]],
                        [lim4, i64, ['-', 'end', 3]]
                    ],
                    [
                        while,
                        ['<', p, lim4],
                        ['set!', crc, ['xor', crc, [zext, i64, [load, i32, ['i64->ptr', p], 0]]]],
                        [
                            'set!',
                            crc,
                            ['xor', [shr, crc, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', crc, 255], 2]]]]
                        ],
                        [
                            'set!',
                            crc,
                            ['xor', [shr, crc, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', crc, 255], 2]]]]
                        ],
                        [
                            'set!',
                            crc,
                            ['xor', [shr, crc, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', crc, 255], 2]]]]
                        ],
                        [
                            'set!',
                            crc,
                            ['xor', [shr, crc, 8], [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', crc, 255], 2]]]]
                        ],
                        ['set!', p, ['+', p, 4]]
                    ],
                    [
                        while,
                        ['<', p, 'end'],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', p], 0]]]],
                            [
                                'set!',
                                crc,
                                [
                                    'xor',
                                    [shr, crc, 8],
                                    [zext, i64, [load, i32, ['i64->ptr', tab], [shl, ['and', ['xor', crc, b], 255], 2]]]
                                ]
                            ],
                            ['set!', p, ['+', p, 1]]
                        ]
                    ],
                    [ret, ['xor', ['and', crc, 4294967295], 4294967295]]
                ]
            ],
            [
                portable,
                [
                    'let*',
                    [
                        [crc, i64, ['xor', ['and', seed, 4294967295], 4294967295]],
                        [tbase, i64, ['val->i64', [data, "rt_d_w1f_crc32_ieee_s8"]]],
                        [p, i64, base],
                        ['end', i64, ['+', base, len]],
                        [lim8, i64, ['-', 'end', 7]]
                    ],
                    [
                        while,
                        ['<', p, lim8],
                        [
                            'let*',
                            [
                                [w, i64, [load, i64, ['i64->ptr', p], 0]],
                                [lo, i64, ['xor', crc, ['and', w, 4294967295]]],
                                [hi, i64, [shr, w, 32]],
                                [c7, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', lo, 255], 2]]], 7168]]],
                                [
                                    c6,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, lo, 8], 255], 2]]], 6144]]
                                ],
                                [
                                    c5,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, lo, 16], 255], 2]]], 5120]]
                                ],
                                [
                                    c4,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, lo, 24], 255], 2]]], 4096]]
                                ],
                                [c3, i64, [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', hi, 255], 2]]], 3072]]],
                                [
                                    c2,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, hi, 8], 255], 2]]], 2048]]
                                ],
                                [
                                    c1,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, hi, 16], 255], 2]]], 1024]]
                                ],
                                [
                                    c0,
                                    i64,
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', [shr, hi, 24], 255], 2]]], 0]]
                                ]
                            ],
                            [
                                'set!',
                                crc,
                                ['xor', ['xor', ['xor', c7, c6], ['xor', c5, c4]], ['xor', ['xor', c3, c2], ['xor', c1, c0]]]
                            ],
                            ['set!', p, ['+', p, 8]]
                        ]
                    ],
                    [
                        while,
                        ['<', p, 'end'],
                        [
                            'let',
                            [[b, i64, [zext, i64, [load, i8, ['i64->ptr', p], 0]]]],
                            [
                                'set!',
                                crc,
                                [
                                    'xor',
                                    [shr, crc, 8],
                                    [zext, i64, [load, i32, ['i64->ptr', ['+', tbase, [shl, ['and', ['xor', crc, b], 255], 2]]], 0]]
                                ]
                            ],
                            ['set!', p, ['+', p, 1]]
                        ]
                    ],
                    [ret, ['xor', ['and', crc, 4294967295], 4294967295]]
                ]
            ]
        ]
    ].

%% Cold slow-path dispatcher for IEEE CRC-32: initializes shared `rt_media_hw_flags` on first call,
%% handles AArch64 PMULL / PCLMULQDQ-without-SSSE3 (`n16` + SW remainder), or falls back to SW.
xa_air_rt_w1f_crc32_ieee_raw_slow_routine() ->
    [
        routine,
        "rt_crc32_ieee_raw_slow",
        [[seed, i64], [base, i64], [len, i64], [f, i64]],
        '->',
        [i64],
        [attrs, noguard, noinline],
        ['if', ['==', f, 0], ['set!', f, [call, "rt_w1f_media_hw_flags"]]],
        [
            'if',
            ['==', ['and', f, 10], 10],
            [tailcall, "rt_crc32_ieee_hw", ['and', seed, 4294967295], base, len, f]
        ],
        [
            'if',
            ['!=', ['and', f, 2], 0],
            [
                'let*',
                [
                    [n16, i64, ['and', len, -16]],
                    [crc, i64, [call, "rt_crc32_ieee_hw", ['and', seed, 4294967295], base, n16, f]],
                    ['rem', i64, ['-', len, n16]]
                ],
                ['if', ['==', 'rem', 0], [ret, crc]],
                [tailcall, "rt_crc32_ieee_sw", crc, ['+', base, n16], 'rem']
            ]
        ],
        [tailcall, "rt_crc32_ieee_sw", seed, base, len]
    ].

%% IEEE CRC-32 dispatcher over raw bytes: hardware PCLMULQDQ/VPCLMULQDQ or PMULL leaf for >= 16 B spans.
%% Pure tailcall-only hot path reads shared `rt_media_hw_flags` directly with zero frame or spills when
%% PCLMULQDQ+SSSE3 are cached; cold init, AArch64 PMULL, and SW fallback tailcall `rt_crc32_ieee_raw_slow`.
xa_air_rt_w1f_crc32_ieee_raw_routine() ->
    [
        routine,
        "rt_crc32_ieee_raw",
        [[seed, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            impl,
            [wasm32, [tailcall, "rt_crc32_ieee_sw", seed, base, len]],
            [windows, [tailcall, "rt_crc32_ieee_sw", seed, base, len]],
            [
                portable,
                ['if', ['<', len, 16], [tailcall, "rt_crc32_ieee_sw", seed, base, len]],
                [
                    'let',
                    [[f, i64, ['load-acq', i64, ['i64->ptr', ['sym-addr', "rt_media_hw_flags"]], 0]]],
                    [
                        'if',
                        ['==', ['and', f, 10], 10],
                        [tailcall, "rt_crc32_ieee_hw", ['and', seed, 4294967295], base, len, f]
                    ],
                    [tailcall, "rt_crc32_ieee_raw_slow", seed, base, len, f]
                ]
            ]
        ]
    ].

%% Cold sandbox-budget helper for IEEE CRC-32 builtins (keeps the normal hot path frameless / zero-spill).
xa_air_rt_w1f_crc32_ieee_sb_routine() ->
    [
        routine,
        "rt_w1f_crc32_ieee_sb",
        [[seed, i64], [base, i64], [blen, i64]],
        '->',
        [val],
        [attrs, noguard, noinline],
        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, blen, 6]]],
        [ret, ['fix-word', [shl, [call, "rt_crc32_ieee_raw", seed, base, blen], 3]]]
    ].

%% Pure IEEE 802.3 CRC-32 builtin for u8-vec: (crc32-ieee-u8-vec seed buf off len) -> i64.
xa_air_rt_w1f_crc32_ieee_u8_vec_routine() ->
    [
        routine,
        "rt_b_crc32_ieee_u8_vec",
        [[seed_v, val], [buf_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[bw, i64, ['val->i64', buf_v]]],
            [
                'if',
                ['!=', ['and', bw, 7], 5],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
            ],
            [
                'let',
                [[vp, ptr, ['i64->ptr', ['-', bw, 5]]]],
                [
                    'if',
                    ['!=', ['and', [load, i64, vp, 0], 248], 248],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_u8v"]], [ret, [nil]]]
                ],
                [
                    'if',
                    [
                        '!=',
                        ['and', ['or', ['or', ['val->i64', seed_v], ['val->i64', off_v]], ['val->i64', len_v]], 7],
                        0
                    ],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [
                        [vlen, i64, [load, i64, vp, 8]],
                        [seed, i64, [sar, ['val->i64', seed_v], 3]],
                        [off, i64, [sar, ['val->i64', off_v], 3]],
                        [blen, i64, [sar, ['val->i64', len_v], 3]]
                    ],
                    [
                        'if',
                        ['or', ['<', ['or', off, blen], 0], ['u>', ['+', off, blen], vlen]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    ['if', ['==', blen, 0], [ret, ['fix-word', [shl, ['and', seed, 4294967295], 3]]]],
                    [
                        'let',
                        [[base, i64, ['+', ['-', bw, 5], 16, off]]],
                        ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1f_crc32_ieee_sb", seed, base, blen]],
                        [ret, ['fix-word', [shl, [call, "rt_crc32_ieee_raw", seed, base, blen], 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Pure IEEE 802.3 CRC-32 builtin for str: (crc32-ieee-str seed s off len) -> i64.
xa_air_rt_w1f_crc32_ieee_str_routine() ->
    [
        routine,
        "rt_b_crc32_ieee_str",
        [[seed_v, val], [s_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[sw, i64, ['val->i64', s_v]]],
            ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['or', ['val->i64', seed_v], ['val->i64', off_v]], ['val->i64', len_v]], 7],
                    0
                ],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['-', sw, 2]]],
                    [slen, i64, [load, i64, sp, 8]],
                    [seed, i64, [sar, ['val->i64', seed_v], 3]],
                    [off, i64, [sar, ['val->i64', off_v], 3]],
                    [blen, i64, [sar, ['val->i64', len_v], 3]]
                ],
                [
                    'if',
                    ['or', ['<', ['or', off, blen], 0], ['u>', ['+', off, blen], slen]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                ['if', ['==', blen, 0], [ret, ['fix-word', [shl, ['and', seed, 4294967295], 3]]]],
                [
                    'let',
                    [[base, i64, ['+', ['-', sw, 2], 16, off]]],
                    ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1f_crc32_ieee_sb", seed, base, blen]],
                    [ret, ['fix-word', [shl, [call, "rt_crc32_ieee_raw", seed, base, blen], 3]]]
                ]
            ]
        ]
    ].

%% Portable RFC 1950 Adler-32 over raw bytes with NMAX=5552 deferred modulo and 16-byte unrolled inner loop.
xa_air_rt_w1f_adler32_sw_routine() ->
    [
        routine,
        "rt_adler32_sw",
        [[state, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            'let',
            [[a, i64, ['and', state, 65535]], [b, i64, [shr, state, 16]], [p, i64, base], ['rem', i64, len]],
            [
                while,
                ['>', 'rem', 0],
                [
                    'let',
                    [[k, i64, ['if', ['<', 'rem', 5552], 'rem', 5552]]],
                    ['set!', 'rem', ['-', 'rem', k]],
                    [
                        while,
                        ['>=', k, 16],
                        [
                            'let',
                            [[q, ptr, ['i64->ptr', p]]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 0]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 1]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 2]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 3]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 4]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 5]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 6]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 7]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 8]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 9]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 10]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 11]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 12]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 13]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 14]]]],
                            ['set!', b, ['+', b, a]],
                            ['set!', a, ['+', a, [zext, i64, [load, i8, q, 15]]]],
                            ['set!', b, ['+', b, a]]
                        ],
                        ['set!', p, ['+', p, 16]],
                        ['set!', k, ['-', k, 16]]
                    ],
                    [
                        while,
                        ['>', k, 0],
                        ['set!', a, ['+', a, [zext, i64, [load, i8, ['i64->ptr', p], 0]]]],
                        ['set!', b, ['+', b, a]],
                        ['set!', p, ['+', p, 1]],
                        ['set!', k, ['-', k, 1]]
                    ],
                    ['set!', a, [urem, a, 65521]],
                    ['set!', b, [urem, b, 65521]]
                ]
            ],
            [ret, ['or', [shl, b, 16], a]]
        ]
    ].

%% Adler-32 dispatcher over raw bytes: AVX2 32B/iter or SSSE3 16B/iter on x86-64 SysV, NEON 16B/iter on AArch64,
%% and portable 16-unrolled NMAX=5552 loop for tails and other targets.
xa_air_rt_w1f_adler32_raw_routine() ->
    [
        routine,
        "rt_adler32_raw",
        [[state, i64], [base, i64], [len, i64]],
        '->',
        [i64],
        [attrs, noguard],
        [
            impl,
            [wasm32, [tailcall, "rt_adler32_sw", state, base, len]],
            [windows, [tailcall, "rt_adler32_sw", state, base, len]],
            [
                aarch64,
                ['if', ['<', len, 16], [tailcall, "rt_adler32_sw", state, base, len]],
                [
                    'let',
                    [[f, i64, [call, "rt_w1f_media_hw_flags"]]],
                    [
                        'if',
                        ['!=', ['and', f, 4], 0],
                        [
                            'let*',
                            [
                                [n16, i64, ['and', len, -16]],
                                [st, i64, [call, "rt_adler32_hw", state, base, n16, 1]],
                                ['rem', i64, ['-', len, n16]]
                            ],
                            ['if', ['==', 'rem', 0], [ret, st]],
                            [tailcall, "rt_adler32_sw", st, ['+', base, n16], 'rem']
                        ]
                    ],
                    [tailcall, "rt_adler32_sw", state, base, len]
                ]
            ],
            [
                portable,
                ['if', ['<', len, 16], [tailcall, "rt_adler32_sw", state, base, len]],
                [
                    'let',
                    [[f, i64, [call, "rt_w1f_media_hw_flags"]]],
                    [
                        'if',
                        ['and', ['!=', ['and', f, 4], 0], ['>=', len, 32]],
                        [
                            'let*',
                            [
                                [n32, i64, ['and', len, -32]],
                                [st, i64, [call, "rt_adler32_hw", state, base, n32, 2]],
                                ['rem', i64, ['-', len, n32]]
                            ],
                            ['if', ['==', 'rem', 0], [ret, st]],
                            [tailcall, "rt_adler32_sw", st, ['+', base, n32], 'rem']
                        ]
                    ],
                    [
                        'if',
                        ['!=', ['and', f, 8], 0],
                        [
                            'let*',
                            [
                                [n16, i64, ['and', len, -16]],
                                [st, i64, [call, "rt_adler32_hw", state, base, n16, 1]],
                                ['rem', i64, ['-', len, n16]]
                            ],
                            ['if', ['==', 'rem', 0], [ret, st]],
                            [tailcall, "rt_adler32_sw", st, ['+', base, n16], 'rem']
                        ]
                    ],
                    [tailcall, "rt_adler32_sw", state, base, len]
                ]
            ]
        ]
    ].

%% Pure RFC 1950 Adler-32 update builtin for str and u8-vec slices: (adler32-update adler s off len) -> i64.
%% Validates canonical state (a, b in 0..65520, no stray high bits) and bounds even when len == 0.
xa_air_rt_w1f_adler32_update_routine() ->
    [
        routine,
        "rt_b_adler32_update",
        [[adler_v, val], [s_v, val], [off_v, val], [len_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [[sw, i64, ['val->i64', s_v]], [tg, i64, ['and', sw, 7]], [slen, i64, 0], [poff, i64, 14]],
            [
                'if',
                ['==', tg, 2],
                ['set!', slen, [load, i64, ['i64->ptr', ['-', sw, 2]], 8]],
                [
                    'if',
                    ['and', ['==', tg, 5], ['==', ['and', [load, i64, ['i64->ptr', ['-', sw, 5]], 0], 248], 248]],
                    [progn, ['set!', slen, [load, i64, ['i64->ptr', ['-', sw, 5]], 8]], ['set!', poff, 11]],
                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                ]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', ['val->i64', adler_v], 7], 0],
                    ['!=', ['and', ['val->i64', off_v], 7], 0],
                    ['!=', ['and', ['val->i64', len_v], 7], 0]
                ],
                [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [state, i64, [sar, ['val->i64', adler_v], 3]],
                    [off, i64, [sar, ['val->i64', off_v], 3]],
                    [blen, i64, [sar, ['val->i64', len_v], 3]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', state, 4294967295],
                        ['>=', ['and', state, 65535], 65521],
                        ['>=', [shr, state, 16], 65521]
                    ],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_adler_state"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', off, 0], ['<', blen, 0], ['u>', ['+', off, blen], slen]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                ['if', ['==', blen, 0], [ret, adler_v]],
                ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, blen, 6]]]],
                [
                    'let*',
                    [
                        [base, i64, ['+', ['+', ['val->i64', s_v], poff], off]],
                        [res, i64, [call, "rt_adler32_raw", state, base, blen]]
                    ],
                    [ret, ['fix-word', [shl, res, 3]]]
                ]
            ]
        ]
    ].

%% Pure RFC 1950 Adler-32 combine builtin: (adler32-combine adler1 adler2 len2) -> i64.
%% Requires canonical adler1/adler2 (a, b in 0..65520) and non-negative fixnum len2 (no 0xffffffff sentinel).
xa_air_rt_w1f_adler32_combine_routine() ->
    [
        routine,
        "rt_b_adler32_combine",
        [[a1_v, val], [a2_v, val], [len2_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            [
                'or',
                ['!=', ['and', ['val->i64', a1_v], 7], 0],
                ['!=', ['and', ['val->i64', a2_v], 7], 0],
                ['!=', ['and', ['val->i64', len2_v], 7], 0]
            ],
            [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
        ],
        [
            'let*',
            [
                [s1, i64, [sar, ['val->i64', a1_v], 3]],
                [s2, i64, [sar, ['val->i64', a2_v], 3]],
                [len2, i64, [sar, ['val->i64', len2_v], 3]]
            ],
            [
                'if',
                [
                    'or',
                    ['u>', s1, 4294967295],
                    ['>=', ['and', s1, 65535], 65521],
                    ['>=', [shr, s1, 16], 65521],
                    ['u>', s2, 4294967295],
                    ['>=', ['and', s2, 65535], 65521],
                    ['>=', [shr, s2, 16], 65521]
                ],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_adler_state"]], [ret, [nil]]]
            ],
            [
                'if',
                ['<', len2, 0],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1f_bad_adler_len"]], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    ['rem', i64, [urem, len2, 65521]],
                    [a1, i64, ['and', s1, 65535]],
                    [sum2, i64, [urem, ['*', 'rem', a1], 65521]],
                    [sum1, i64, ['+', ['+', a1, ['and', s2, 65535]], 65520]]
                ],
                ['set!', sum2, ['-', ['+', ['+', ['+', sum2, [shr, s1, 16]], [shr, s2, 16]], 65521], 'rem']],
                ['if', ['>=', sum1, 131042], ['set!', sum1, ['-', sum1, 131042]]],
                ['if', ['>=', sum1, 65521], ['set!', sum1, ['-', sum1, 65521]]],
                ['if', ['>=', sum2, 131042], ['set!', sum2, ['-', sum2, 131042]]],
                ['if', ['>=', sum2, 65521], ['set!', sum2, ['-', sum2, 65521]]],
                [ret, ['fix-word', [shl, ['or', [shl, sum2, 16], sum1], 3]]]
            ]
        ]
    ].

%% Pure little-endian unsigned 16-bit load from a u8-vec: (u8-vec-u16-at v off) -> i64.
xa_air_rt_w1f_u8_vec_u16_at_routine() ->
    [
        routine,
        "rt_b_u8_vec_u16_at",
        [[v, val], [off, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[w, i64, ['val->i64', v]]],
            ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", w]
            ],
            [
                'let',
                [[wo, i64, ['val->i64', off]]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [n, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['or', ['u>', o, n], ['u>', 2, ['-', n, o]]], [tailcall, "rt_prim_oob_val"]],
                    [ret, ['fix-word', [shl, [zext, i64, [load, i16, ['i64->ptr', ['+', w, o]], 11]], 3]]]
                ]
            ]
        ]
    ].

%% Pure little-endian unsigned 32-bit load from a u8-vec: (u8-vec-u32-at v off) -> i64.
xa_air_rt_w1f_u8_vec_u32_at_routine() ->
    [
        routine,
        "rt_b_u8_vec_u32_at",
        [[v, val], [off, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[w, i64, ['val->i64', v]]],
            ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", w]
            ],
            [
                'let',
                [[wo, i64, ['val->i64', off]]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [n, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['or', ['u>', o, n], ['u>', 4, ['-', n, o]]], [tailcall, "rt_prim_oob_val"]],
                    [ret, ['fix-word', [shl, [zext, i64, [load, i32, ['i64->ptr', ['+', w, o]], 11]], 3]]]
                ]
            ]
        ]
    ].

%% Pure little-endian unsigned 56-bit load from a u8-vec: exact 4+2+1 composition so byte off+7 is never read.
xa_air_rt_w1f_u8_vec_u56_at_routine() ->
    [
        routine,
        "rt_b_u8_vec_u56_at",
        [[v, val], [off, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[w, i64, ['val->i64', v]]],
            ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", w]
            ],
            [
                'let',
                [[wo, i64, ['val->i64', off]]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [n, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['or', ['u>', o, n], ['u>', 7, ['-', n, o]]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let*',
                        [
                            [p, ptr, ['i64->ptr', ['+', w, o]]],
                            [lo, i64, [zext, i64, [load, i32, p, 11]]],
                            [mid, i64, [zext, i64, [load, i16, p, 15]]],
                            [hi, i64, [zext, i64, [load, i8, p, 17]]]
                        ],
                        [ret, ['fix-word', [shl, ['or', ['or', lo, [shl, mid, 32]], [shl, hi, 48]], 3]]]
                    ]
                ]
            ]
        ]
    ].

%% Checked little-endian word store (width 2, 4, or 7) into a u8-vec; validates receiver, bounds, and fixnum val
%% before any copy or write. Width 7 uses exact 4+2+1 stores so byte off+7 is never touched.
xa_air_rt_w1f_u8_set_word_routine() ->
    [
        routine,
        "rt_w1f_u8_set_word",
        [[v, val], [off, val], [val_v, val], [width, i64], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[w, i64, ['val->i64', v]]],
            ['if', ['!=', ['and', w, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", w]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', w], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", w]
            ],
            [
                'let',
                [[wo, i64, ['val->i64', off]]],
                ['if', ['!=', ['and', wo, 7], 0], [tailcall, "rt_prim_oob_val"]],
                [
                    'let',
                    [[o, i64, [sar, wo, 3]], [n, i64, [load, i64, ['i64->ptr', w], 3]]],
                    ['if', ['or', ['u>', o, n], ['u>', width, ['-', n, o]]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'let',
                        [[wv, i64, ['val->i64', val_v]]],
                        ['if', ['!=', ['and', wv, 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                        [
                            'let',
                            [[raw, i64, [sar, wv, 3]], [sb, i64, ['tc-load', sandbox]], [obj, i64, 0]],
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', v], 5]], 1]
                                ],
                                ['set!', obj, ['-', ['val->i64', v], 5]],
                                [
                                    'let',
                                    [[total, i64, ['and', ['+', n, 23], -8]]],
                                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, total, 6]]]],
                                    ['set!', obj, [call, "rt_alloc", total]],
                                    [
                                        'let',
                                        [[src, i64, ['-', ['val->i64', v], 5]]],
                                        [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', src, 8]], ['-', total, 8]],
                                        [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[dp, ptr, ['i64->ptr', ['+', ['+', obj, 16], o]]]],
                                [
                                    'if',
                                    ['==', width, 2],
                                    [store, i16, dp, 0, [trunc, i16, raw]],
                                    [
                                        'if',
                                        ['==', width, 4],
                                        [store, i32, dp, 0, [trunc, i32, raw]],
                                        [
                                            progn,
                                            [store, i32, dp, 0, [trunc, i32, raw]],
                                            [store, i16, dp, 4, [trunc, i16, [shr, raw, 32]]],
                                            [store, i8, dp, 6, [trunc, i8, [shr, raw, 48]]]
                                        ]
                                    ]
                                ]
                            ],
                            [ret, ['i64->val', ['or', obj, 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Shared copy-first entry for (u8-vec-set-u16 v off val).
xa_air_rt_w1f_u8_vec_set_u16_routine() ->
    [
        routine,
        "rt_b_u8_vec_set_u16",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 2, 0]
    ].

%% Affine in-place FBIP entry for (u8-vec-set-u16 v off val).
xa_air_rt_w1f_fbip_u8_vec_set_u16_routine() ->
    [
        routine,
        "rt_fbip_u8_vec_set_u16",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 2, 1]
    ].

%% Shared copy-first entry for (u8-vec-set-u32 v off val).
xa_air_rt_w1f_u8_vec_set_u32_routine() ->
    [
        routine,
        "rt_b_u8_vec_set_u32",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 4, 0]
    ].

%% Affine in-place FBIP entry for (u8-vec-set-u32 v off val).
xa_air_rt_w1f_fbip_u8_vec_set_u32_routine() ->
    [
        routine,
        "rt_fbip_u8_vec_set_u32",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 4, 1]
    ].

%% Shared copy-first entry for (u8-vec-set-u56 v off val).
xa_air_rt_w1f_u8_vec_set_u56_routine() ->
    [
        routine,
        "rt_b_u8_vec_set_u56",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 7, 0]
    ].

%% Affine in-place FBIP entry for (u8-vec-set-u56 v off val).
xa_air_rt_w1f_fbip_u8_vec_set_u56_routine() ->
    [
        routine,
        "rt_fbip_u8_vec_set_u56",
        [[v, val], [off, val], [x, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_set_word", v, off, x, 7, 1]
    ].

%% SIMD non-overlapping byte copy for `u8-vec-copy` (`n >= 32`): AVX2 256B/iter on x86-64 (fallback memcpy if no AVX2)
%% and 64B-unrolled NEON `(vec i32 4)` on AArch64 (`Apple Silicon`, Linux/Android ARM64).
xa_air_rt_w1f_u8_copy_avx_routine() ->
    [
        routine,
        "rt_w1f_u8_copy_avx",
        [[d, i64], [s, i64], [n, i64]],
        '->',
        nil,
        [attrs, noguard, noinline],
        [
            impl,
            [
                'x86-64',
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                    [memcpy, ['i64->ptr', d], ['i64->ptr', s], n],
                    [
                        progn,
                        [
                            'let',
                            [
                                [dp_end, ptr, ['i64->ptr', ['+', d, ['-', n, 32]]]],
                                [sp_end, ptr, ['i64->ptr', ['+', s, ['-', n, 32]]]]
                            ],
                            [
                                'if',
                                ['u<', n, 128],
                                [
                                    'let',
                                    [[dp, ptr, ['i64->ptr', d]], [sp, ptr, ['i64->ptr', s]], ['rem', i64, n]],
                                    [
                                        'if',
                                        ['u>=', 'rem', 64],
                                        [
                                            'let',
                                            [
                                                [v0, [vec, i32, 8], [vload, [vec, i32, 8], sp, 0]],
                                                [v1, [vec, i32, 8], [vload, [vec, i32, 8], sp, 32]]
                                            ],
                                            [vstore, [vec, i32, 8], dp, 0, v0],
                                            [vstore, [vec, i32, 8], dp, 32, v1],
                                            ['set!', dp, ['ptr+', dp, 64]],
                                            ['set!', sp, ['ptr+', sp, 64]],
                                            ['set!', 'rem', ['-', 'rem', 64]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['u>=', 'rem', 32],
                                        [
                                            progn,
                                            [vstore, [vec, i32, 8], dp, 0, [vload, [vec, i32, 8], sp, 0]],
                                            ['set!', 'rem', ['-', 'rem', 32]]
                                        ]
                                    ],
                                    ['if', ['>', 'rem', 0], [vstore, [vec, i32, 8], dp_end, 0, [vload, [vec, i32, 8], sp_end, 0]]]
                                ],
                                [
                                    'let*',
                                    [
                                        [adv, i64, ['-', 32, ['and', d, 31]]],
                                        [dp, ptr, ['i64->ptr', ['+', d, adv]]],
                                        [sp, ptr, ['i64->ptr', ['+', s, adv]]],
                                        ['rem', i64, ['-', n, adv]]
                                    ],
                                    [vstore, [vec, i32, 8], ['i64->ptr', d], 0, [vload, [vec, i32, 8], ['i64->ptr', s], 0]],
                                    [
                                        while,
                                        ['u>=', 'rem', 256],
                                        [
                                            'let',
                                            [
                                                [v0, [vec, i32, 8], [vload, [vec, i32, 8], sp, 0]],
                                                [v1, [vec, i32, 8], [vload, [vec, i32, 8], sp, 32]],
                                                [v2, [vec, i32, 8], [vload, [vec, i32, 8], sp, 64]],
                                                [v3, [vec, i32, 8], [vload, [vec, i32, 8], sp, 96]]
                                            ],
                                            [vstore, [vec, i32, 8], dp, 0, v0],
                                            [vstore, [vec, i32, 8], dp, 32, v1],
                                            [vstore, [vec, i32, 8], dp, 64, v2],
                                            [vstore, [vec, i32, 8], dp, 96, v3]
                                        ],
                                        [
                                            'let',
                                            [
                                                [v4, [vec, i32, 8], [vload, [vec, i32, 8], sp, 128]],
                                                [v5, [vec, i32, 8], [vload, [vec, i32, 8], sp, 160]],
                                                [v6, [vec, i32, 8], [vload, [vec, i32, 8], sp, 192]],
                                                [v7, [vec, i32, 8], [vload, [vec, i32, 8], sp, 224]]
                                            ],
                                            [vstore, [vec, i32, 8], dp, 128, v4],
                                            [vstore, [vec, i32, 8], dp, 160, v5],
                                            [vstore, [vec, i32, 8], dp, 192, v6],
                                            [vstore, [vec, i32, 8], dp, 224, v7]
                                        ],
                                        ['set!', dp, ['ptr+', dp, 256]],
                                        ['set!', sp, ['ptr+', sp, 256]],
                                        ['set!', 'rem', ['-', 'rem', 256]]
                                    ],
                                    [
                                        while,
                                        ['u>=', 'rem', 32],
                                        [vstore, [vec, i32, 8], dp, 0, [vload, [vec, i32, 8], sp, 0]],
                                        ['set!', dp, ['ptr+', dp, 32]],
                                        ['set!', sp, ['ptr+', sp, 32]],
                                        ['set!', 'rem', ['-', 'rem', 32]]
                                    ],
                                    [vstore, [vec, i32, 8], dp_end, 0, [vload, [vec, i32, 8], sp_end, 0]]
                                ]
                            ],
                            [vzeroupper]
                        ]
                    ]
                ]
            ],
            [
                aarch64,
                [
                    'let',
                    [
                        [dp, ptr, ['i64->ptr', d]],
                        [sp, ptr, ['i64->ptr', s]],
                        ['rem', i64, n],
                        [dp_end, ptr, ['i64->ptr', ['+', d, ['-', n, 16]]]],
                        [sp_end, ptr, ['i64->ptr', ['+', s, ['-', n, 16]]]]
                    ],
                    [
                        while,
                        ['u>=', 'rem', 64],
                        [
                            'let',
                            [
                                [v0, [vec, i32, 4], [vload, [vec, i32, 4], sp, 0]],
                                [v1, [vec, i32, 4], [vload, [vec, i32, 4], sp, 16]],
                                [v2, [vec, i32, 4], [vload, [vec, i32, 4], sp, 32]],
                                [v3, [vec, i32, 4], [vload, [vec, i32, 4], sp, 48]]
                            ],
                            [vstore, [vec, i32, 4], dp, 0, v0],
                            [vstore, [vec, i32, 4], dp, 16, v1],
                            [vstore, [vec, i32, 4], dp, 32, v2],
                            [vstore, [vec, i32, 4], dp, 48, v3]
                        ],
                        ['set!', dp, ['ptr+', dp, 64]],
                        ['set!', sp, ['ptr+', sp, 64]],
                        ['set!', 'rem', ['-', 'rem', 64]]
                    ],
                    [
                        while,
                        ['u>=', 'rem', 16],
                        [vstore, [vec, i32, 4], dp, 0, [vload, [vec, i32, 4], sp, 0]],
                        ['set!', dp, ['ptr+', dp, 16]],
                        ['set!', sp, ['ptr+', sp, 16]],
                        ['set!', 'rem', ['-', 'rem', 16]]
                    ],
                    ['if', ['>', 'rem', 0], [vstore, [vec, i32, 4], dp_end, 0, [vload, [vec, i32, 4], sp_end, 0]]]
                ]
            ],
            [portable, [memcpy, ['i64->ptr', d], ['i64->ptr', s], n]]
        ]
    ].

%% Tail-call wrapper around `rt_w1f_u8_copy_avx` returning `dst` so `rt_fbip_u8_vec_copy` stays a frameless leaf.
% local
xa_air_rt_w1f_u8_copy_avx_ret_routine() ->
    [
        routine,
        "rt_w1f_u8_copy_avx_ret",
        [[dst, val], [d, i64], [s, i64], [n, i64]],
        '->',
        [val],
        [attrs, noguard, noinline],
        ['call-void', "rt_w1f_u8_copy_avx", d, s, n],
        [ret, dst]
    ].

%% Frameless x86-64 1..64-byte copy returning `dst` (the x86-64 in-place `u8-vec-copy-str` tail): overlapping 16, 8,
%% 4, 2 and 1-byte copies, so every load stays in [s, s + n) and every store in [d, d + n); each size class loads all
%% its words before its first store, and the ranges must not overlap.
% local
xa_air_rt_w1f_u8_copy_short_routine() ->
    [
        routine,
        "rt_w1f_u8_copy_short",
        [[dst, val], [d, i64], [s, i64], [n, i64]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[dp, ptr, ['i64->ptr', d]], [sp, ptr, ['i64->ptr', s]]],
            [
                'if',
                ['u>=', n, 16],
                [
                    'let',
                    [
                        [v0, [vec, i8, 16], [vload, [vec, i8, 16], sp, 0]],
                        [v1, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 16]]]
                    ],
                    [
                        'if',
                        ['u>', n, 32],
                        [
                            'let',
                            [
                                [v2, [vec, i8, 16], [vload, [vec, i8, 16], sp, 16]],
                                [v3, [vec, i8, 16], [vload, [vec, i8, 16], sp, ['-', n, 32]]]
                            ],
                            [vstore, [vec, i8, 16], dp, 16, v2],
                            [vstore, [vec, i8, 16], dp, ['-', n, 32], v3]
                        ]
                    ],
                    [vstore, [vec, i8, 16], dp, 0, v0],
                    [vstore, [vec, i8, 16], dp, ['-', n, 16], v1],
                    [ret, dst]
                ]
            ],
            [
                'if',
                ['u>=', n, 8],
                [
                    'let',
                    [[w0, i64, [load, i64, sp, 0]], [w1, i64, [load, i64, sp, ['-', n, 8]]]],
                    [store, i64, dp, 0, w0],
                    [store, i64, dp, ['-', n, 8], w1],
                    [ret, dst]
                ]
            ],
            [
                'if',
                ['u>=', n, 4],
                [
                    'let',
                    [[w0, i32, [load, i32, sp, 0]], [w1, i32, [load, i32, sp, ['-', n, 4]]]],
                    [store, i32, dp, 0, w0],
                    [store, i32, dp, ['-', n, 4], w1],
                    [ret, dst]
                ]
            ],
            [
                'if',
                ['u>=', n, 2],
                [
                    'let',
                    [[w0, i16, [load, i16, sp, 0]], [w1, i16, [load, i16, sp, ['-', n, 2]]]],
                    [store, i16, dp, 0, w0],
                    [store, i16, dp, ['-', n, 2], w1],
                    [ret, dst]
                ]
            ],
            [store, i8, dp, 0, [load, i8, sp, 0]],
            [ret, dst]
        ]
    ].

%% AVX2 32B-destination-aligned 256B/iter 2D row blit for `rt_w1d_blit2d_rows` (`dst != 0`, `min(dst, w) >= 32`,
%% `rows >= 1`): amortizes `vzeroupper` and call overhead across all rows; portable arm uses rowwise `memcpy`.
% local
xa_air_rt_w1f_blit2d_rows_avx_routine() ->
    [
        routine,
        "rt_w1f_blit2d_rows_avx",
        [[dp, i64], [dst, i64], [sp, i64], [sst, i64], [w, i64], [rows, i64]],
        '->',
        nil,
        [attrs, noguard, noinline],
        [
            impl,
            [
                'x86-64',
                ['if', ['<=', rows, 0], [ret]],
                [
                    'let*',
                    [
                        [k, i64, ['if', ['u<', dst, w], dst, w]],
                        [nmain, i64, ['if', ['==', k, w], rows, ['-', rows, 1]]],
                        [r, i64, nmain],
                        [d, i64, dp],
                        [s, i64, sp]
                    ],
                    [
                        'if',
                        ['u<', k, 128],
                        [
                            while,
                            ['>', r, 0],
                            [
                                'let',
                                [[dp0, ptr, ['i64->ptr', d]], [sp0, ptr, ['i64->ptr', s]], ['rem', i64, k]],
                                [
                                    'if',
                                    ['u>=', 'rem', 64],
                                    [
                                        'let',
                                        [
                                            [v0, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 0]],
                                            [v1, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 32]]
                                        ],
                                        [vstore, [vec, i32, 8], dp0, 0, v0],
                                        [vstore, [vec, i32, 8], dp0, 32, v1],
                                        ['set!', dp0, ['ptr+', dp0, 64]],
                                        ['set!', sp0, ['ptr+', sp0, 64]],
                                        ['set!', 'rem', ['-', 'rem', 64]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['u>=', 'rem', 32],
                                    [
                                        progn,
                                        [vstore, [vec, i32, 8], dp0, 0, [vload, [vec, i32, 8], sp0, 0]],
                                        ['set!', 'rem', ['-', 'rem', 32]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['>', 'rem', 0],
                                    [
                                        vstore,
                                        [vec, i32, 8],
                                        ['i64->ptr', ['+', d, ['-', k, 32]]],
                                        0,
                                        [vload, [vec, i32, 8], ['i64->ptr', ['+', s, ['-', k, 32]]], 0]
                                    ]
                                ]
                            ],
                            ['set!', d, ['+', d, dst]],
                            ['set!', s, ['+', s, sst]],
                            ['set!', r, ['-', r, 1]]
                        ],
                        [
                            while,
                            ['>', r, 0],
                            [
                                'let*',
                                [
                                    [adv, i64, ['-', 32, ['and', d, 31]]],
                                    [dp0, ptr, ['i64->ptr', ['+', d, adv]]],
                                    [sp0, ptr, ['i64->ptr', ['+', s, adv]]],
                                    ['rem', i64, ['-', k, adv]]
                                ],
                                [vstore, [vec, i32, 8], ['i64->ptr', d], 0, [vload, [vec, i32, 8], ['i64->ptr', s], 0]],
                                [
                                    while,
                                    ['u>=', 'rem', 256],
                                    [
                                        'let',
                                        [
                                            [v0, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 0]],
                                            [v1, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 32]],
                                            [v2, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 64]],
                                            [v3, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 96]]
                                        ],
                                        [vstore, [vec, i32, 8], dp0, 0, v0],
                                        [vstore, [vec, i32, 8], dp0, 32, v1],
                                        [vstore, [vec, i32, 8], dp0, 64, v2],
                                        [vstore, [vec, i32, 8], dp0, 96, v3]
                                    ],
                                    [
                                        'let',
                                        [
                                            [v4, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 128]],
                                            [v5, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 160]],
                                            [v6, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 192]],
                                            [v7, [vec, i32, 8], [vload, [vec, i32, 8], sp0, 224]]
                                        ],
                                        [vstore, [vec, i32, 8], dp0, 128, v4],
                                        [vstore, [vec, i32, 8], dp0, 160, v5],
                                        [vstore, [vec, i32, 8], dp0, 192, v6],
                                        [vstore, [vec, i32, 8], dp0, 224, v7]
                                    ],
                                    ['set!', dp0, ['ptr+', dp0, 256]],
                                    ['set!', sp0, ['ptr+', sp0, 256]],
                                    ['set!', 'rem', ['-', 'rem', 256]]
                                ],
                                [
                                    while,
                                    ['u>=', 'rem', 32],
                                    [vstore, [vec, i32, 8], dp0, 0, [vload, [vec, i32, 8], sp0, 0]],
                                    ['set!', dp0, ['ptr+', dp0, 32]],
                                    ['set!', sp0, ['ptr+', sp0, 32]],
                                    ['set!', 'rem', ['-', 'rem', 32]]
                                ],
                                [
                                    vstore,
                                    [vec, i32, 8],
                                    ['i64->ptr', ['+', d, ['-', k, 32]]],
                                    0,
                                    [vload, [vec, i32, 8], ['i64->ptr', ['+', s, ['-', k, 32]]], 0]
                                ]
                            ],
                            ['set!', d, ['+', d, dst]],
                            ['set!', s, ['+', s, sst]],
                            ['set!', r, ['-', r, 1]]
                        ]
                    ],
                    [vzeroupper],
                    ['if', ['!=', k, w], [tailcall, "rt_w1f_u8_copy_avx", d, s, w]]
                ]
            ],
            [
                portable,
                [
                    'let',
                    [[k, i64, ['if', ['u<', dst, w], dst, w]], [r, i64, rows], [d, i64, dp], [s, i64, sp]],
                    [
                        while,
                        ['>', r, 1],
                        [memcpy, ['i64->ptr', d], ['i64->ptr', s], k],
                        ['set!', d, ['+', d, dst]],
                        ['set!', s, ['+', s, sst]],
                        ['set!', r, ['-', r, 1]]
                    ],
                    [memcpy, ['i64->ptr', d], ['i64->ptr', s], w]
                ]
            ]
        ]
    ].

%% SIMD byte fill for `u8-vec-fill` (`n >= 128`): AVX2 256B/iter on x86-64 (fallback memset if no AVX2)
%% and 64B-unrolled NEON `(vec i64 2)` on AArch64.
% local
xa_air_rt_w1f_u8_fill_avx_routine() ->
    [
        routine,
        "rt_w1f_u8_fill_avx",
        [[d, i64], [bv, i64], [n, i64]],
        '->',
        nil,
        [attrs, noguard, noinline],
        [
            impl,
            [
                'x86-64',
                [
                    'if',
                    ['==', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0],
                    [memset, ['i64->ptr', d], [trunc, i8, bv], n],
                    [
                        'let*',
                        [
                            [w64, i64, ['*', ['and', bv, 255], 72340172838076673]],
                            [v, [vec, i64, 4], [vbcast, [vec, i64, 4], w64]],
                            [dp_end, ptr, ['i64->ptr', ['+', d, ['-', n, 32]]]],
                            [adv, i64, ['-', 32, ['and', d, 31]]],
                            [dp, ptr, ['i64->ptr', ['+', d, adv]]],
                            ['rem', i64, ['-', n, adv]]
                        ],
                        [vstore, [vec, i64, 4], ['i64->ptr', d], 0, v],
                        [
                            while,
                            ['u>=', 'rem', 256],
                            [vstore, [vec, i64, 4], dp, 0, v],
                            [vstore, [vec, i64, 4], dp, 32, v],
                            [vstore, [vec, i64, 4], dp, 64, v],
                            [vstore, [vec, i64, 4], dp, 96, v],
                            [vstore, [vec, i64, 4], dp, 128, v],
                            [vstore, [vec, i64, 4], dp, 160, v],
                            [vstore, [vec, i64, 4], dp, 192, v],
                            [vstore, [vec, i64, 4], dp, 224, v],
                            ['set!', dp, ['ptr+', dp, 256]],
                            ['set!', 'rem', ['-', 'rem', 256]]
                        ],
                        [
                            while,
                            ['u>=', 'rem', 32],
                            [vstore, [vec, i64, 4], dp, 0, v],
                            ['set!', dp, ['ptr+', dp, 32]],
                            ['set!', 'rem', ['-', 'rem', 32]]
                        ],
                        [vstore, [vec, i64, 4], dp_end, 0, v],
                        [vzeroupper]
                    ]
                ]
            ],
            [
                aarch64,
                [
                    'let*',
                    [
                        [w64, i64, ['*', ['and', bv, 255], 72340172838076673]],
                        [v, [vec, i64, 2], [vbcast, [vec, i64, 2], w64]],
                        [dp, ptr, ['i64->ptr', d]],
                        ['rem', i64, n],
                        [dp_end, ptr, ['i64->ptr', ['+', d, ['-', n, 16]]]]
                    ],
                    [
                        while,
                        ['u>=', 'rem', 64],
                        [vstore, [vec, i64, 2], dp, 0, v],
                        [vstore, [vec, i64, 2], dp, 16, v],
                        [vstore, [vec, i64, 2], dp, 32, v],
                        [vstore, [vec, i64, 2], dp, 48, v],
                        ['set!', dp, ['ptr+', dp, 64]],
                        ['set!', 'rem', ['-', 'rem', 64]]
                    ],
                    [
                        while,
                        ['u>=', 'rem', 16],
                        [vstore, [vec, i64, 2], dp, 0, v],
                        ['set!', dp, ['ptr+', dp, 16]],
                        ['set!', 'rem', ['-', 'rem', 16]]
                    ],
                    ['if', ['>', 'rem', 0], [vstore, [vec, i64, 2], dp_end, 0, v]]
                ]
            ],
            [portable, [memset, ['i64->ptr', d], [trunc, i8, bv], n]]
        ]
    ].

%% Cold overlap helper for `rt_w1f_u8_copy`: dispatches forward-safe gaps (`dp < sp && sp - dp >= 128 && cnt >= 32`)
%% to 256B/iter AVX2 / 64B/iter NEON copy, falling back to `rt_w1d_u8_move` for tight or backward overlaps.
% local
xa_air_rt_w1f_u8_copy_overlap_routine() ->
    [
        routine,
        "rt_w1f_u8_copy_overlap",
        [[dst, val], [dp, i64], [sp, i64], [cnt, i64]],
        '->',
        [val],
        [attrs, noguard, noinline],
        [
            impl,
            [
                'x86-64',
                [
                    'if',
                    [
                        'and',
                        ['u<', dp, sp],
                        ['u>=', ['-', sp, dp], 128],
                        ['u>=', cnt, 32],
                        ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]
                    ],
                    [tailcall, "rt_w1f_u8_copy_avx_ret", dst, dp, sp, cnt]
                ]
            ],
            [
                aarch64,
                [
                    'if',
                    ['and', ['u<', dp, sp], ['u>=', ['-', sp, dp], 128], ['u>=', cnt, 32]],
                    [tailcall, "rt_w1f_u8_copy_avx_ret", dst, dp, sp, cnt]
                ]
            ],
            [portable, [progn]]
        ],
        ['call-void', "rt_w1d_u8_move", dp, sp, cnt],
        [ret, dst]
    ].

%% Cold non-nursery / CoW slow path for `rt_w1f_u8_copy`: checks `rt_w1d_vec_writable` for writable old-gen buffers
%% before allocating a fresh copy (preserving GC rooting of `dst` and `src` across `rt_alloc`).
% local
xa_air_rt_w1f_u8_copy_slow_routine() ->
    [
        routine,
        "rt_w1f_u8_copy",
        [[dst, val], [doff, i64], [src, val], [soff, i64], [cnt, i64], [affine, i64]],
        '->',
        [val],
        [attrs, noguard, noinline],
        [
            'let',
            [[sb, i64, ['tc-load', sandbox]]],
            [
                'if',
                [
                    'and',
                    ['!=', affine, 0],
                    ['!=', sb, 2],
                    ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', dst], 5]], 1]
                ],
                [
                    'let',
                    [
                        [dp, i64, ['+', ['+', ['val->i64', dst], 11], doff]],
                        [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['==', ['val->i64', dst], ['val->i64', src]],
                            ['if', ['u<', doff, soff], ['u<', ['-', soff, doff], cnt], ['u<', ['-', doff, soff], cnt]]
                        ],
                        [tailcall, "rt_w1f_u8_copy_overlap", dst, dp, sp, cnt]
                    ],
                    ['if', ['u>=', cnt, 32], [tailcall, "rt_w1f_u8_copy_avx_ret", dst, dp, sp, cnt]],
                    [memcpy, ['i64->ptr', dp], ['i64->ptr', sp], cnt],
                    [ret, dst]
                ]
            ],
            [
                'let*',
                [
                    [dlen, i64, [load, i64, ['i64->ptr', ['val->i64', dst]], 3]],
                    [total, i64, ['and', ['+', dlen, 23], -8]]
                ],
                [
                    'if',
                    ['==', sb, 2],
                    ['call-void', "rt_w1d_sb_charge", ['+', 1, ['+', [shr, total, 6], [shr, cnt, 6]]]]
                ],
                [
                    'let*',
                    [[obj, i64, [call, "rt_alloc", total]], [dsrc, i64, ['-', ['val->i64', dst], 5]]],
                    [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                    [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]],
                    [
                        memcpy,
                        ['i64->ptr', ['+', ['+', obj, 16], doff]],
                        ['i64->ptr', ['+', ['+', ['val->i64', src], 11], soff]],
                        cnt
                    ],
                    [ret, ['i64->val', ['or', obj, 5]]]
                ]
            ]
        ]
    ].

%% Baseline 16-byte SIMD (SSE2 on x86-64, NEON on AArch64) inline copy for 16 <= cnt <= 192 bytes.
%% Zero CPUID checks, zero vzeroupper, and zero nested call overhead.
% local
xa_air_rt_w1f_u8_copy_v16_body() ->
    [
        'if',
        ['u>=', cnt, 128],
        [
            'let*',
            [
                [de, ptr, ['i64->ptr', ['+', dp, ['-', cnt, 64]]]],
                [se, ptr, ['i64->ptr', ['+', sp, ['-', cnt, 64]]]],
                [v0, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 0]],
                [v1, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 16]],
                [v2, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 32]],
                [v3, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 48]],
                [v4, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 64]],
                [v5, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 80]],
                [v6, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 96]],
                [v7, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 112]]
            ],
            [vstore, [vec, i32, 4], dptr, 0, v0],
            [vstore, [vec, i32, 4], dptr, 16, v1],
            [vstore, [vec, i32, 4], dptr, 32, v2],
            [vstore, [vec, i32, 4], dptr, 48, v3],
            [vstore, [vec, i32, 4], dptr, 64, v4],
            [vstore, [vec, i32, 4], dptr, 80, v5],
            [vstore, [vec, i32, 4], dptr, 96, v6],
            [vstore, [vec, i32, 4], dptr, 112, v7],
            [
                'let*',
                [
                    [t0, [vec, i32, 4], [vload, [vec, i32, 4], se, 0]],
                    [t1, [vec, i32, 4], [vload, [vec, i32, 4], se, 16]],
                    [t2, [vec, i32, 4], [vload, [vec, i32, 4], se, 32]],
                    [t3, [vec, i32, 4], [vload, [vec, i32, 4], se, 48]]
                ],
                [vstore, [vec, i32, 4], de, 0, t0],
                [vstore, [vec, i32, 4], de, 16, t1],
                [vstore, [vec, i32, 4], de, 32, t2],
                [vstore, [vec, i32, 4], de, 48, t3]
            ]
        ],
        [
            'if',
            ['u>=', cnt, 64],
            [
                'let*',
                [
                    [de, ptr, ['i64->ptr', ['+', dp, ['-', cnt, 64]]]],
                    [se, ptr, ['i64->ptr', ['+', sp, ['-', cnt, 64]]]],
                    [v0, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 0]],
                    [v1, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 16]],
                    [v2, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 32]],
                    [v3, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 48]],
                    [v4, [vec, i32, 4], [vload, [vec, i32, 4], se, 0]],
                    [v5, [vec, i32, 4], [vload, [vec, i32, 4], se, 16]],
                    [v6, [vec, i32, 4], [vload, [vec, i32, 4], se, 32]],
                    [v7, [vec, i32, 4], [vload, [vec, i32, 4], se, 48]]
                ],
                [vstore, [vec, i32, 4], dptr, 0, v0],
                [vstore, [vec, i32, 4], dptr, 16, v1],
                [vstore, [vec, i32, 4], dptr, 32, v2],
                [vstore, [vec, i32, 4], dptr, 48, v3],
                [vstore, [vec, i32, 4], de, 0, v4],
                [vstore, [vec, i32, 4], de, 16, v5],
                [vstore, [vec, i32, 4], de, 32, v6],
                [vstore, [vec, i32, 4], de, 48, v7]
            ],
            [
                'if',
                ['u>=', cnt, 32],
                [
                    'let*',
                    [
                        [de, ptr, ['i64->ptr', ['+', dp, ['-', cnt, 32]]]],
                        [se, ptr, ['i64->ptr', ['+', sp, ['-', cnt, 32]]]],
                        [v0, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 0]],
                        [v1, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 16]],
                        [v2, [vec, i32, 4], [vload, [vec, i32, 4], se, 0]],
                        [v3, [vec, i32, 4], [vload, [vec, i32, 4], se, 16]]
                    ],
                    [vstore, [vec, i32, 4], dptr, 0, v0],
                    [vstore, [vec, i32, 4], dptr, 16, v1],
                    [vstore, [vec, i32, 4], de, 0, v2],
                    [vstore, [vec, i32, 4], de, 16, v3]
                ],
                [
                    'let*',
                    [
                        [de, ptr, ['i64->ptr', ['+', dp, ['-', cnt, 16]]]],
                        [se, ptr, ['i64->ptr', ['+', sp, ['-', cnt, 16]]]],
                        [v0, [vec, i32, 4], [vload, [vec, i32, 4], sptr, 0]],
                        [v1, [vec, i32, 4], [vload, [vec, i32, 4], se, 0]]
                    ],
                    [vstore, [vec, i32, 4], dptr, 0, v0],
                    [vstore, [vec, i32, 4], de, 0, v1]
                ]
            ]
        ]
    ].

%% Affine in-place FBIP entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
%% True frameless zero-spill leaf on the nursery fast path (uses only dw/sw so zero callee-saved regs are needed).
xa_air_rt_w1f_fbip_u8_vec_copy_routine() ->
    V16 = xa_air_rt_w1f_u8_copy_v16_body(),
    [
        routine,
        "rt_fbip_u8_vec_copy",
        [[dst, val], [doff_v, val], [src, val], [soff_v, val], [cnt_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]]],
            ['if', ['!=', ['and', dw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", dw]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            ['if', ['!=', ['and', sw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", sw]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]]
                ],
                [
                    'let',
                    [[dlen, i64, [load, i64, ['i64->ptr', dw], 3]]],
                    ['if', ['or', ['u>', doff, dlen], ['u>', cnt, ['-', dlen, doff]]], [tailcall, "rt_prim_oob_val"]]
                ],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', sw], 3]]],
                    ['if', ['or', ['u>', soff, slen], ['u>', cnt, ['-', slen, soff]]], [tailcall, "rt_prim_oob_val"]]
                ],
                ['if', ['or', ['==', cnt, 0], ['and', ['==', dw, sw], ['==', doff, soff]]], [ret, ['i64->val', dw]]],
                [
                    'let',
                    [[obj0, i64, ['-', dw, 5]]],
                    [
                        'if',
                        [
                            'or',
                            ['==', ['tc-load', sandbox], 2],
                            ['u<', obj0, ['tc-load', 'nursery-start']],
                            ['u<', obj0, ['tc-load', 'arena-base']],
                            ['u>=', obj0, ['tc-load', 'nursery-end']]
                        ],
                        [tailcall, "rt_w1f_u8_copy", ['i64->val', dw], doff, ['i64->val', sw], soff, cnt, 1]
                    ]
                ],
                [
                    'let',
                    [[dp, i64, ['+', ['+', dw, 11], doff]], [sp, i64, ['+', ['+', sw, 11], soff]]],
                    [
                        'if',
                        ['==', dw, sw],
                        [
                            'if',
                            ['if', ['u<', doff, soff], ['u<', ['-', soff, doff], cnt], ['u<', ['-', doff, soff], cnt]],
                            [tailcall, "rt_w1f_u8_copy_overlap", ['i64->val', dw], dp, sp, cnt]
                        ]
                    ],
                    ['if', ['u>', cnt, 192], [tailcall, "rt_w1f_u8_copy_avx_ret", ['i64->val', dw], dp, sp, cnt]],
                    [
                        'let',
                        [[dptr, ptr, ['i64->ptr', dp]], [sptr, ptr, ['i64->ptr', sp]]],
                        [
                            'if',
                            ['u>=', cnt, 16],
                            [impl, ['x86-64', V16], [aarch64, V16], [portable, [memcpy, dptr, sptr, cnt]]],
                            [
                                'if',
                                ['u>=', cnt, 8],
                                [
                                    'let',
                                    [[t1, i64, ['-', cnt, 8]]],
                                    [store, i64, dptr, 0, [load, i64, sptr, 0]],
                                    [store, i64, dptr, t1, [load, i64, sptr, t1]]
                                ],
                                [
                                    'if',
                                    ['u>=', cnt, 4],
                                    [
                                        'let',
                                        [[t1, i64, ['-', cnt, 4]]],
                                        [store, i32, dptr, 0, [load, i32, sptr, 0]],
                                        [store, i32, dptr, t1, [load, i32, sptr, t1]]
                                    ],
                                    [
                                        'if',
                                        ['u>=', cnt, 2],
                                        [
                                            'let',
                                            [[t1, i64, ['-', cnt, 2]]],
                                            [store, i16, dptr, 0, [load, i16, sptr, 0]],
                                            [store, i16, dptr, t1, [load, i16, sptr, t1]]
                                        ],
                                        [store, i8, dptr, 0, [load, i8, sptr, 0]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [ret, ['i64->val', dw]]
                ]
            ]
        ]
    ].

%% Shared copy-first entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
%% Validates arguments, returns dst on empty/self-identity spans, otherwise tail-calls `rt_w1f_u8_copy`.
xa_air_rt_w1f_u8_vec_copy_routine() ->
    [
        routine,
        "rt_b_u8_vec_copy",
        [[dst, val], [doff_v, val], [src, val], [soff_v, val], [cnt_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]]],
            ['if', ['!=', ['and', dw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", dw]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            ['if', ['!=', ['and', sw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", sw]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]]
                ],
                [
                    'let',
                    [[dlen, i64, [load, i64, ['i64->ptr', dw], 3]]],
                    ['if', ['or', ['u>', doff, dlen], ['u>', cnt, ['-', dlen, doff]]], [tailcall, "rt_prim_oob_val"]]
                ],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', sw], 3]]],
                    ['if', ['or', ['u>', soff, slen], ['u>', cnt, ['-', slen, soff]]], [tailcall, "rt_prim_oob_val"]]
                ],
                ['if', ['==', cnt, 0], [ret, dst]],
                ['if', ['and', ['==', dw, sw], ['==', doff, soff]], [ret, dst]],
                [tailcall, "rt_w1f_u8_copy", dst, doff, src, soff, cnt, 0]
            ]
        ]
    ].

%% Checked byte-span fill on a u8-vec: (u8-vec-fill dst off count byte) -> u8-vec.
%% Validates receiver, bounds, and fixnum byte before empty-span return, copy, or memset.
xa_air_rt_w1f_u8_fill_routine() ->
    [
        routine,
        "rt_w1f_u8_fill",
        [[dst, val], [off_v, val], [cnt_v, val], [byte_v, val], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]]],
            ['if', ['!=', ['and', dw, 7], 5], [tailcall, "rt_w1d_err_not_u8v_val", dw]],
            [
                'if',
                ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', off_v], ['val->i64', cnt_v]], 7], 0],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [
                    [off, i64, [sar, ['val->i64', off_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]]
                ],
                ['if', ['or', ['u>', off, dlen], ['u>', cnt, ['-', dlen, off]]], [tailcall, "rt_prim_oob_val"]],
                ['if', ['!=', ['and', ['val->i64', byte_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                ['if', ['==', cnt, 0], [ret, dst]],
                [
                    'let',
                    [
                        [bv, i8, [trunc, i8, [sar, ['val->i64', byte_v], 3]]],
                        [sb, i64, ['tc-load', sandbox]],
                        [obj, i64, 0]
                    ],
                    [
                        'if',
                        [
                            'and',
                            ['!=', affine, 0],
                            ['!=', sb, 2],
                            ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', dst], 5]], 1]
                        ],
                        ['set!', obj, ['-', ['val->i64', dst], 5]],
                        [
                            'let',
                            [[total, i64, ['and', ['+', dlen, 23], -8]]],
                            [
                                'if',
                                ['==', sb, 2],
                                ['call-void', "rt_w1d_sb_charge", ['+', 1, ['+', [shr, total, 6], [shr, cnt, 6]]]]
                            ],
                            ['set!', obj, [call, "rt_alloc", total]],
                            [
                                'let',
                                [[dsrc, i64, ['-', ['val->i64', dst], 5]]],
                                [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                                [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[dp, i64, ['+', ['+', obj, 16], off]]],
                        [
                            'if',
                            ['u>=', cnt, 128],
                            ['call-void', "rt_w1f_u8_fill_avx", dp, [zext, i64, bv], cnt],
                            [memset, ['i64->ptr', dp], bv, cnt]
                        ]
                    ],
                    [ret, ['i64->val', ['or', obj, 5]]]
                ]
            ]
        ]
    ].

%% Shared copy-first entry for (u8-vec-fill dst off count byte).
xa_air_rt_w1f_u8_vec_fill_routine() ->
    [
        routine,
        "rt_b_u8_vec_fill",
        [[dst, val], [off, val], [cnt, val], [b, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_fill", dst, off, cnt, b, 0]
    ].

%% Affine in-place FBIP entry for (u8-vec-fill dst off count byte).
xa_air_rt_w1f_fbip_u8_vec_fill_routine() ->
    [
        routine,
        "rt_fbip_u8_vec_fill",
        [[dst, val], [off, val], [cnt, val], [b, val]],
        '->',
        [val],
        [attrs, noguard],
        [tailcall, "rt_w1f_u8_fill", dst, off, cnt, b, 1]
    ].

%% Cold Tier-1 sandbox fuel-charging path for `rt_b_u8_vec_eq_range` so the hot path stays a zero-spill leaf.
% local
xa_air_rt_w1f_u8_eq_range_sb_routine() ->
    [
        routine,
        "rt_w1f_u8_eq_range_sb",
        [[a, val], [aoff, i64], [b, val], [boff, i64], [cnt, i64]],
        '->',
        [val],
        ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 6]]],
        ['if', ['==', cnt, 0], [ret, ['$alien:sym:true']]],
        [
            'let',
            [[aw, i64, ['val->i64', a]], [bw, i64, ['val->i64', b]]],
            ['if', ['and', ['==', aw, bw], ['==', aoff, boff]], [ret, ['$alien:sym:true']]],
            [tailcall, "rt_w1d_eq_bytes_val", ['+', ['+', aw, 11], aoff], cnt, ['+', ['+', bw, 11], boff], cnt]
        ]
    ].

%% Checked byte-range equality between two u8-vecs: (u8-vec-eq-range a a-off b b-off count) -> bool.
%% Validates both u8-vec receivers and unsigned bounds, delegates Tier-1 sandbox fuel to the cold tail helper, and
%% tailcalls AVX2 (`rt_w1x_eq_bytes_avx_val`) directly for >= 64B on AVX2 x86-64 hosts with zero prologue/spills.
xa_air_rt_w1f_u8_vec_eq_range_routine() ->
    [
        routine,
        "rt_b_u8_vec_eq_range",
        [[a, val], [aoff_v, val], [b, val], [boff_v, val], [cnt_v, val]],
        '->',
        [val],
        [attrs, noguard],
        [
            'let',
            [[aw, i64, ['val->i64', a]], [bw, i64, ['val->i64', b]]],
            [
                'if',
                ['!=', ['or', ['and', aw, 7], [shl, ['and', bw, 7], 3]], 45],
                [
                    'if',
                    ['or', ['!=', ['and', aw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', aw], -5], 248], 248]],
                    [tailcall, "rt_w1d_err_not_u8v_val", aw],
                    [tailcall, "rt_w1d_err_not_u8v_val", bw]
                ]
            ],
            [
                'if',
                [
                    '!=',
                    [
                        'or',
                        ['and', [load, i64, ['i64->ptr', aw], -5], 248],
                        [shl, ['and', [load, i64, ['i64->ptr', bw], -5], 248], 8]
                    ],
                    63736
                ],
                [
                    tailcall,
                    "rt_w1d_err_not_u8v_val",
                    ['if', ['!=', ['and', [load, i64, ['i64->ptr', aw], -5], 248], 248], aw, bw]
                ]
            ],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', aoff_v], ['or', ['val->i64', boff_v], ['val->i64', cnt_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let',
                [
                    [aoff, i64, [sar, ['val->i64', aoff_v], 3]],
                    [boff, i64, [sar, ['val->i64', boff_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [alen, i64, [load, i64, ['i64->ptr', aw], 3]],
                    [blen, i64, [load, i64, ['i64->ptr', bw], 3]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', aoff, alen],
                        ['u>', boff, blen],
                        ['u>', cnt, ['-', alen, aoff]],
                        ['u>', cnt, ['-', blen, boff]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', ['tc-load', sandbox], 2], [tailcall, "rt_w1f_u8_eq_range_sb", a, aoff, b, boff, cnt]],
                ['if', ['==', cnt, 0], [ret, ['$alien:sym:true']]],
                ['if', ['and', ['==', aw, bw], ['==', aoff, boff]], [ret, ['$alien:sym:true']]],
                [
                    'let',
                    [[pa, i64, ['+', ['+', aw, 11], aoff]], [pb, i64, ['+', ['+', bw, 11], boff]]],
                    [
                        impl,
                        [
                            'x86-64',
                            [
                                'if',
                                ['and', ['>=', cnt, 64], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_has_avx2_fma"]], 0], 0]],
                                [tailcall, "rt_w1x_eq_bytes_avx_val", ['i64->ptr', pa], ['i64->ptr', pb], cnt]
                            ],
                            [tailcall, "rt_w1d_eq_bytes_val", pa, cnt, pb, cnt]
                        ],
                        [portable, [tailcall, "rt_w1d_eq_bytes_val", pa, cnt, pb, cnt]]
                    ]
                ]
            ]
        ]
    ].

%% Clone a u8-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
% local
xa_air_rt_w1f_clone_u8v_routine() ->
    [
        routine,
        "rt_w1f_clone_u8v",
        [[dst, val], [dlen, i64], [sb, i64]],
        '->',
        [val],
        [
            'let',
            [[total, i64, ['and', ['+', dlen, 23], -8]]],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", [shr, total, 6]]],
            [
                'let*',
                [[obj, i64, [call, "rt_alloc", total]], [dsrc, i64, ['-', ['val->i64', dst], 5]]],
                [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 248]],
                [ret, ['i64->val', ['or', obj, 5]]]
            ]
        ]
    ].

%% Clone an i32-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
% local
xa_air_rt_w1f_clone_i32v_routine() ->
    [
        routine,
        "rt_w1f_clone_i32v",
        [[dst, val], [dlen, i64], [sb, i64]],
        '->',
        [val],
        [
            'let',
            [[total, i64, ['and', ['+', [shl, dlen, 2], 23], -8]]],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", [shr, total, 6]]],
            [
                'let*',
                [[obj, i64, [call, "rt_alloc", total]], [dsrc, i64, ['-', ['val->i64', dst], 5]]],
                [memcpy, ['i64->ptr', ['+', obj, 8]], ['i64->ptr', ['+', dsrc, 8]], ['-', total, 8]],
                [store, i64, ['i64->ptr', obj], 0, ['or', [shl, total, 8], 184]],
                [ret, ['i64->val', ['or', obj, 5]]]
            ]
        ]
    ].

%% Hardware leaf stubs for R4 byte-lane builtins (replaced by hand-assembled AVX2/SSSE3 or NEON leaves).
% local
xa_air_rt_w1f_r4_hw_stubs() ->
    [
        [
            routine,
            "rt_r4_byte_op_hw",
            [[op, i64], [dst, i64], [a, i64], [b, i64], [cnt, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_swizzle4_hw",
            [[dst, i64], [src, i64], [perm, i64], [cnt, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_deinterleave_hw",
            [[dst, i64], [dstr, i64], [src, i64], [ch, i64], [cnt, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_interleave_hw",
            [[dst, i64], [src, i64], [sstr, i64], [ch, i64], [cnt, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_macc_u8_hw",
            [[dst, i64], [ptrs, i64], [spec, i64], [cnt, i64], [mode, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_resample_h_hw",
            [[dst16, i64], [src, i64], [tidx, i64], [tw, i64], [toff, i64], [params, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ],
        [
            routine,
            "rt_r4_resample_v16_hw",
            [[dst, i64], [hbuf, i64], [hstr, i64], [tidx, i64], [tw, i64], [desc, i64]],
            '->',
            [i64],
            [attrs, noguard, noinline, 'x64-hw-leaf', 'a64-media-hw'],
            [ret, 0]
        ]
    ].

%% Portable scalar loop for u8-vec-byte-op (ops 0..5, forward when bwd == 0 else backward).
% local
xa_air_rt_w1f_u8_byte_op_sw_routine() ->
    [
        routine,
        "rt_w1f_u8_byte_op_sw",
        [[op, i64], [dp, i64], [ap, i64], [bp, i64], [cnt, i64], [bwd, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [
                [i, i64, ['if', ['!=', bwd, 0], ['-', cnt, 1], 0]],
                [step, i64, ['if', ['!=', bwd, 0], -1, 1]],
                ['rem', i64, cnt]
            ],
            [
                while,
                ['>', 'rem', 0],
                [
                    'let*',
                    [
                        [x, i64, [zext, i64, [load, i8, ['i64->ptr', ap], i]]],
                        [y, i64, [zext, i64, [load, i8, ['i64->ptr', bp], i]]],
                        [
                            r,
                            i64,
                            [
                                'if',
                                ['==', op, 0],
                                ['+', x, y],
                                [
                                    'if',
                                    ['==', op, 1],
                                    ['-', x, y],
                                    [
                                        'if',
                                        ['==', op, 2],
                                        [shr, ['+', x, y], 1],
                                        [
                                            'if',
                                            ['==', op, 3],
                                            ['if', ['>=', x, y], ['-', x, y], ['-', y, x]],
                                            ['if', ['==', op, 4], ['if', ['<', x, y], x, y], ['if', ['>', x, y], x, y]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i8, ['i64->ptr', dp], i, [trunc, i8, r]]
                ],
                ['set!', i, ['+', i, step]],
                ['set!', 'rem', ['-', 'rem', 1]]
            ]
        ]
    ].

%% Checked byte-lane binary op: (u8-vec-byte-op op dst doff a aoff b boff count) -> u8-vec.
%% Validates tags/bounds/op, handles two-source aliasing snapshots, charges sandbox fuel, and dispatches to SIMD.
% local
xa_air_rt_w1f_u8_byte_op_routine() ->
    [
        routine,
        "rt_w1f_u8_byte_op",
        [
            [op_v, val],
            [dst, val],
            [doff_v, val],
            [a, val],
            [aoff_v, val],
            [b, val],
            [boff_v, val],
            [cnt_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [aw, i64, ['val->i64', a]], [bw, i64, ['val->i64', b]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'let',
                [[atg, i64, ['and', aw, 7]], [btg, i64, ['and', bw, 7]]],
                [
                    'if',
                    [
                        'and',
                        ['!=', atg, 2],
                        ['or', ['!=', atg, 5], ['!=', ['and', [load, i64, ['i64->ptr', aw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                [
                    'if',
                    [
                        'and',
                        ['!=', btg, 2],
                        ['or', ['!=', btg, 5], ['!=', ['and', [load, i64, ['i64->ptr', bw], -5], 248], 248]]
                    ],
                    [tailcall, "rt_err_type_val"]
                ],
                ['if', ['!=', ['and', ['val->i64', op_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
                [
                    'if',
                    [
                        '!=',
                        [
                            'and',
                            [
                                'or',
                                ['val->i64', doff_v],
                                ['or', ['val->i64', aoff_v], ['or', ['val->i64', boff_v], ['val->i64', cnt_v]]]
                            ],
                            7
                        ],
                        0
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [op, i64, [sar, ['val->i64', op_v], 3]],
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [aoff, i64, [sar, ['val->i64', aoff_v], 3]],
                        [boff, i64, [sar, ['val->i64', boff_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                        [
                            alen,
                            i64,
                            ['if', ['==', atg, 2], [load, i64, ['i64->ptr', aw], 6], [load, i64, ['i64->ptr', aw], 3]]
                        ],
                        [
                            blen,
                            i64,
                            ['if', ['==', btg, 2], [load, i64, ['i64->ptr', bw], 6], [load, i64, ['i64->ptr', bw], 3]]
                        ],
                        [sb, i64, ['tc-load', sandbox]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['u>', op, 5],
                            ['u>', doff, dlen],
                            ['u>', aoff, alen],
                            ['u>', boff, blen],
                            ['u>', cnt, ['-', dlen, doff]],
                            ['u>', cnt, ['-', alen, aoff]],
                            ['u>', cnt, ['-', blen, boff]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', cnt, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 6]]]],
                    [
                        'let*',
                        [
                            [
                                bwd_a,
                                i64,
                                ['if', ['and', ['==', dw, aw], ['u<', aoff, doff], ['u<', ['-', doff, aoff], cnt]], 1, 0]
                            ],
                            [
                                fwd_a,
                                i64,
                                ['if', ['and', ['==', dw, aw], ['u<', doff, aoff], ['u<', ['-', aoff, doff], cnt]], 1, 0]
                            ],
                            [
                                bwd_b,
                                i64,
                                ['if', ['and', ['==', dw, bw], ['u<', boff, doff], ['u<', ['-', doff, boff], cnt]], 1, 0]
                            ],
                            [
                                fwd_b,
                                i64,
                                ['if', ['and', ['==', dw, bw], ['u<', doff, boff], ['u<', ['-', boff, doff], cnt]], 1, 0]
                            ],
                            [any_bwd, i64, ['or', bwd_a, bwd_b]],
                            [any_fwd, i64, ['or', fwd_a, fwd_b]],
                            [conflict, i64, ['and', any_bwd, any_fwd]],
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', conflict, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [ap, i64, ['+', ['+', ['val->i64', a], ['if', ['==', atg, 2], 14, 11]], aoff]],
                            [bp, i64, ['+', ['+', ['val->i64', b], ['if', ['==', btg, 2], 14, 11]], boff]]
                        ],
                        [
                            'if',
                            ['and', ['!=', in_p, 0], ['!=', any_bwd, 0]],
                            [progn, ['call-void', "rt_w1f_u8_byte_op_sw", op, dp, ap, bp, cnt, 1], [ret, out]]
                        ],
                        [
                            'let',
                            [[done, i64, 0]],
                            [
                                impl,
                                [
                                    wasm32,
                                    [
                                        'if',
                                        ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                        [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_byte_op_hw", op, dp, ap, bp, done, 1]]
                                    ]
                                ],
                                [windows, [progn]],
                                [
                                    aarch64,
                                    [
                                        'if',
                                        ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                        [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_byte_op_hw", op, dp, ap, bp, done, 1]]
                                    ]
                                ],
                                [
                                    portable,
                                    [
                                        'if',
                                        ['>=', cnt, 16],
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['and', ['!=', ['and', fl, 4], 0], ['>=', cnt, 32]],
                                                [progn, ['set!', done, ['and', cnt, -32]], [call, "rt_r4_byte_op_hw", op, dp, ap, bp, done, 2]],
                                                [
                                                    'if',
                                                    ['!=', ['and', fl, 8], 0],
                                                    [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_byte_op_hw", op, dp, ap, bp, done, 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['<', done, cnt],
                                [
                                    'call-void',
                                    "rt_w1f_u8_byte_op_sw",
                                    op,
                                    ['+', dp, done],
                                    ['+', ap, done],
                                    ['+', bp, done],
                                    ['-', cnt, done],
                                    0
                                ]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Checked 256-entry byte LUT lookup: (u8-vec-lut256 dst doff src soff lut count) -> u8-vec.
%% Uses an 8x-unrolled byte lookup loop after validating tags, bounds, overlap, and sandbox fuel.
% local
xa_air_rt_w1f_u8_lut256_routine() ->
    [
        routine,
        "rt_w1f_u8_lut256",
        [[dst, val], [doff_v, val], [src, val], [soff_v, val], [lut, val], [cnt_v, val], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]], [lw, i64, ['val->i64', lut]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            [
                'if',
                ['or', ['!=', ['and', lw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', lw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", lw]
            ],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [llen, i64, [load, i64, ['i64->ptr', lw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u<', llen, 256],
                        ['u>', doff, dlen],
                        ['u>', soff, slen],
                        ['u>', cnt, ['-', dlen, doff]],
                        ['u>', cnt, ['-', slen, soff]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', cnt, 0], [ret, dst]],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, cnt, 6]]]],
                [
                    'let*',
                    [
                        [ov_lut, i64, ['if', ['and', ['==', dw, lw], ['u<', doff, 256]], 1, 0]],
                        [
                            ov_src,
                            i64,
                            ['if', ['and', ['==', dw, sw], ['u<', soff, doff], ['u<', ['-', doff, soff], cnt]], 1, 0]
                        ],
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['==', ov_lut, 0],
                                    ['==', ov_src, 0],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                        [lp, i64, ['+', ['val->i64', lut], 11]],
                        [i, i64, 0],
                        [lim8, i64, ['and', cnt, -8]]
                    ],
                    [
                        while,
                        ['<', i, lim8],
                        [
                            'let',
                            [
                                [sptr, ptr, ['i64->ptr', ['+', sp, i]]],
                                [dptr, ptr, ['i64->ptr', ['+', dp, i]]],
                                [lptr, ptr, ['i64->ptr', lp]]
                            ],
                            [store, i8, dptr, 0, [load, i8, lptr, [zext, i64, [load, i8, sptr, 0]]]],
                            [store, i8, dptr, 1, [load, i8, lptr, [zext, i64, [load, i8, sptr, 1]]]],
                            [store, i8, dptr, 2, [load, i8, lptr, [zext, i64, [load, i8, sptr, 2]]]],
                            [store, i8, dptr, 3, [load, i8, lptr, [zext, i64, [load, i8, sptr, 3]]]],
                            [store, i8, dptr, 4, [load, i8, lptr, [zext, i64, [load, i8, sptr, 4]]]],
                            [store, i8, dptr, 5, [load, i8, lptr, [zext, i64, [load, i8, sptr, 5]]]],
                            [store, i8, dptr, 6, [load, i8, lptr, [zext, i64, [load, i8, sptr, 6]]]],
                            [store, i8, dptr, 7, [load, i8, lptr, [zext, i64, [load, i8, sptr, 7]]]]
                        ],
                        ['set!', i, ['+', i, 8]]
                    ],
                    [
                        while,
                        ['<', i, cnt],
                        [
                            store,
                            i8,
                            ['i64->ptr', dp],
                            i,
                            [load, i8, ['i64->ptr', lp], [zext, i64, [load, i8, ['i64->ptr', sp], i]]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Portable scalar loop for u8-vec-swizzle4 (4-byte pixel lane permutation with 0x00 / 0xff constants).
% local
xa_air_rt_w1f_u8_swizzle4_sw_routine() ->
    [
        routine,
        "rt_w1f_u8_swizzle4_sw",
        [[dp, i64], [sp, i64], [perm, i64], [cnt, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let',
            [
                [s0, i64, ['and', perm, 7]],
                [s1, i64, ['and', [shr, perm, 3], 7]],
                [s2, i64, ['and', [shr, perm, 6], 7]],
                [s3, i64, ['and', [shr, perm, 9], 7]],
                [i, i64, 0]
            ],
            [
                while,
                ['<', i, cnt],
                [
                    'let*',
                    [
                        [off, i64, [shl, i, 2]],
                        [sptr, ptr, ['i64->ptr', ['+', sp, off]]],
                        [dptr, ptr, ['i64->ptr', ['+', dp, off]]],
                        [b0, i8, ['if', ['<', s0, 4], [load, i8, sptr, s0], [trunc, i8, ['if', ['==', s0, 4], 0, 255]]]],
                        [b1, i8, ['if', ['<', s1, 4], [load, i8, sptr, s1], [trunc, i8, ['if', ['==', s1, 4], 0, 255]]]],
                        [b2, i8, ['if', ['<', s2, 4], [load, i8, sptr, s2], [trunc, i8, ['if', ['==', s2, 4], 0, 255]]]],
                        [b3, i8, ['if', ['<', s3, 4], [load, i8, sptr, s3], [trunc, i8, ['if', ['==', s3, 4], 0, 255]]]]
                    ],
                    [store, i8, dptr, 0, b0],
                    [store, i8, dptr, 1, b1],
                    [store, i8, dptr, 2, b2],
                    [store, i8, dptr, 3, b3]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ]
    ].

%% Checked 4-byte pixel swizzle: (u8-vec-swizzle4 dst doff src soff perm count-px) -> u8-vec.
% local
xa_air_rt_w1f_u8_swizzle4_routine() ->
    [
        routine,
        "rt_w1f_u8_swizzle4",
        [[dst, val], [doff_v, val], [src, val], [soff_v, val], [perm_v, val], [cnt_v, val], [affine, i64]],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            ['if', ['!=', ['and', ['val->i64', perm_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'if',
                [
                    '!=',
                    ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]], 7],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [perm, i64, [sar, ['val->i64', perm_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['!=', [shr, perm, 12], 0],
                        ['u>', ['and', perm, 7], 5],
                        ['u>', ['and', [shr, perm, 3], 7], 5],
                        ['u>', ['and', [shr, perm, 6], 7], 5],
                        ['u>', ['and', [shr, perm, 9], 7], 5],
                        ['u>', doff, dlen],
                        ['u>', soff, slen],
                        ['u>', cnt, [shr, ['-', dlen, doff], 2]],
                        ['u>', cnt, [shr, ['-', slen, soff], 2]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', cnt, 0], [ret, dst]],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, [shl, cnt, 2], 6]]]],
                [
                    'let*',
                    [
                        [nb, i64, [shl, cnt, 2]],
                        [
                            ov,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['==', dw, sw],
                                    ['!=', doff, soff],
                                    ['if', ['u<', doff, soff], ['u<', ['-', soff, doff], nb], ['u<', ['-', doff, soff], nb]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['==', ov, 0],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                        [done, i64, 0]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'if',
                                ['and', ['>=', cnt, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                            ]
                        ],
                        [windows, [progn]],
                        [
                            aarch64,
                            [
                                'if',
                                ['and', ['>=', cnt, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                            ]
                        ],
                        [
                            portable,
                            [
                                'if',
                                ['>=', cnt, 4],
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['and', ['!=', ['and', fl, 4], 0], ['>=', cnt, 8]],
                                        [progn, ['set!', done, ['and', cnt, -8]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 2]],
                                        [
                                            'if',
                                            ['!=', ['and', fl, 8], 0],
                                            [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['<', done, cnt],
                        [
                            'call-void',
                            "rt_w1f_u8_swizzle4_sw",
                            ['+', dp, [shl, done, 2]],
                            ['+', sp, [shl, done, 2]],
                            perm,
                            ['-', cnt, done]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Portable scalar deinterleave/interleave loops for ch in {2, 3, 4}.
% local
xa_air_rt_w1f_u8_interleave_sw_routines() ->
    [
        [
            routine,
            "rt_w1f_u8_deinterleave_sw",
            [[dp, i64], [dstr, i64], [sp, i64], [ch, i64], [cnt, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[c, i64, 0], [sb, i64, ['+', sp, ['*', i, ch]]]],
                        [
                            while,
                            ['<', c, ch],
                            [store, i8, ['i64->ptr', ['+', dp, ['*', c, dstr]]], i, [load, i8, ['i64->ptr', sb], c]],
                            ['set!', c, ['+', c, 1]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1f_u8_interleave_sw",
            [[dp, i64], [sp, i64], [sstr, i64], [ch, i64], [cnt, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[i, i64, 0]],
                [
                    while,
                    ['<', i, cnt],
                    [
                        'let',
                        [[c, i64, 0], [db, i64, ['+', dp, ['*', i, ch]]]],
                        [
                            while,
                            ['<', c, ch],
                            [store, i8, ['i64->ptr', db], c, [load, i8, ['i64->ptr', ['+', sp, ['*', c, sstr]]], i]],
                            ['set!', c, ['+', c, 1]]
                        ]
                    ],
                    ['set!', i, ['+', i, 1]]
                ]
            ]
        ]
    ].

%% Checked deinterleave: (u8-vec-deinterleave dst doff dstride src soff ch count-px) -> u8-vec.
% local
xa_air_rt_w1f_u8_deinterleave_routine() ->
    [
        routine,
        "rt_w1f_u8_deinterleave",
        [
            [dst, val],
            [doff_v, val],
            [dstr_v, val],
            [src, val],
            [soff_v, val],
            [ch_v, val],
            [cnt_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            ['if', ['!=', ['and', ['val->i64', ch_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', dstr_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [dstr, i64, [sar, ['val->i64', dstr_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [ch, i64, [sar, ['val->i64', ch_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', ch, 2],
                        ['>', ch, 4],
                        ['<', cnt, 0],
                        ['<', dstr, cnt],
                        ['u>', doff, dlen],
                        ['u>', soff, slen],
                        ['u>', cnt, [udiv, ['-', slen, soff], ch]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'if',
                    ['>', cnt, 0],
                    [
                        'if',
                        [
                            'or',
                            ['u>', cnt, ['-', dlen, doff]],
                            ['u>', ['-', ch, 1], [udiv, ['-', ['-', dlen, doff], cnt], dstr]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ]
                ],
                ['if', ['==', cnt, 0], [ret, dst]],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', ch, cnt], 6]]]],
                [
                    'let*',
                    [
                        [dspan, i64, ['+', ['*', ['-', ch, 1], dstr], cnt]],
                        [sspan, i64, ['*', ch, cnt]],
                        [
                            ov,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['==', dw, sw],
                                    ['if', ['u<', doff, soff], ['u<', ['-', soff, doff], dspan], ['u<', ['-', doff, soff], sspan]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['==', ov, 0],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                        [done, i64, 0]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                [
                                    progn,
                                    ['set!', done, ['and', cnt, -16]],
                                    [call, "rt_r4_deinterleave_hw", dp, dstr, sp, ch, done, 1]
                                ]
                            ]
                        ],
                        [windows, [progn]],
                        [
                            aarch64,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                [
                                    progn,
                                    ['set!', done, ['and', cnt, -16]],
                                    [call, "rt_r4_deinterleave_hw", dp, dstr, sp, ch, done, 1]
                                ]
                            ]
                        ],
                        [
                            portable,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 12], 0]],
                                [
                                    progn,
                                    ['set!', done, ['and', cnt, -16]],
                                    [call, "rt_r4_deinterleave_hw", dp, dstr, sp, ch, done, 1]
                                ]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['<', done, cnt],
                        [
                            'call-void',
                            "rt_w1f_u8_deinterleave_sw",
                            ['+', dp, done],
                            dstr,
                            ['+', sp, ['*', done, ch]],
                            ch,
                            ['-', cnt, done]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Checked interleave: (u8-vec-interleave dst doff src soff sstride ch count-px) -> u8-vec.
% local
xa_air_rt_w1f_u8_interleave_routine() ->
    [
        routine,
        "rt_w1f_u8_interleave",
        [
            [dst, val],
            [doff_v, val],
            [src, val],
            [soff_v, val],
            [sstr_v, val],
            [ch_v, val],
            [cnt_v, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [[dw, i64, ['val->i64', dst]], [sw, i64, ['val->i64', src]]],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            ['if', ['!=', ['and', ['val->i64', ch_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
            [
                'if',
                [
                    '!=',
                    [
                        'and',
                        [
                            'or',
                            ['val->i64', doff_v],
                            ['or', ['val->i64', soff_v], ['or', ['val->i64', sstr_v], ['val->i64', cnt_v]]]
                        ],
                        7
                    ],
                    0
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [sstr, i64, [sar, ['val->i64', sstr_v], 3]],
                    [ch, i64, [sar, ['val->i64', ch_v], 3]],
                    [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', ch, 2],
                        ['>', ch, 4],
                        ['<', cnt, 0],
                        ['<', sstr, cnt],
                        ['u>', doff, dlen],
                        ['u>', soff, slen],
                        ['u>', cnt, [udiv, ['-', dlen, doff], ch]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'if',
                    ['>', cnt, 0],
                    [
                        'if',
                        [
                            'or',
                            ['u>', cnt, ['-', slen, soff]],
                            ['u>', ['-', ch, 1], [udiv, ['-', ['-', slen, soff], cnt], sstr]]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ]
                ],
                ['if', ['==', cnt, 0], [ret, dst]],
                ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', ch, cnt], 6]]]],
                [
                    'let*',
                    [
                        [dspan, i64, ['*', ch, cnt]],
                        [sspan, i64, ['+', ['*', ['-', ch, 1], sstr], cnt]],
                        [
                            ov,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['==', dw, sw],
                                    ['if', ['u<', doff, soff], ['u<', ['-', soff, doff], dspan], ['u<', ['-', doff, soff], sspan]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            in_p,
                            i64,
                            [
                                'if',
                                [
                                    'and',
                                    ['!=', affine, 0],
                                    ['!=', sb, 2],
                                    ['==', ov, 0],
                                    ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                        [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                        [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                        [done, i64, 0]
                    ],
                    [
                        impl,
                        [
                            wasm32,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_interleave_hw", dp, sp, sstr, ch, done, 1]]
                            ]
                        ],
                        [windows, [progn]],
                        [
                            aarch64,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_interleave_hw", dp, sp, sstr, ch, done, 1]]
                            ]
                        ],
                        [
                            portable,
                            [
                                'if',
                                ['and', ['>=', cnt, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 12], 0]],
                                [progn, ['set!', done, ['and', cnt, -16]], [call, "rt_r4_interleave_hw", dp, sp, sstr, ch, done, 1]]
                            ]
                        ]
                    ],
                    [
                        'if',
                        ['<', done, cnt],
                        [
                            'call-void',
                            "rt_w1f_u8_interleave_sw",
                            ['+', dp, ['*', done, ch]],
                            ['+', sp, done],
                            sstr,
                            ch,
                            ['-', cnt, done]
                        ]
                    ],
                    [ret, out]
                ]
            ]
        ]
    ].

%% Portable scalar loop for u8-vec-macc-u8: exact signed 32-bit multiply-accumulate over 1..4 u8 lanes.
% local
xa_air_rt_w1f_u8_macc_sw_routine() ->
    [
        routine,
        "rt_w1f_u8_macc_sw",
        [[dp, i64], [ptrs, i64], [spec, i64], [start, i64], [cnt, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [nl, i64, [load, i64, ['i64->ptr', spec], 0]],
                [bias, i64, [load, i64, ['i64->ptr', spec], 80]],
                [sh, i64, [load, i64, ['i64->ptr', spec], 88]],
                [i, i64, start],
                ['end', i64, ['+', start, cnt]]
            ],
            [
                while,
                ['<', i, 'end'],
                [
                    'let',
                    [[acc, i64, bias], [k, i64, 0]],
                    [
                        while,
                        ['<', k, nl],
                        [
                            'let*',
                            [
                                [sp, i64, [load, i64, ['i64->ptr', ptrs], [shl, k, 3]]],
                                [ck, i64, [load, i64, ['i64->ptr', spec], [shl, ['+', 2, k], 3]]],
                                [stk, i64, [load, i64, ['i64->ptr', spec], [shl, ['+', 6, k], 3]]],
                                [
                                    idx,
                                    i64,
                                    [
                                        'if',
                                        ['==', stk, 0],
                                        0,
                                        ['if', ['>', stk, 0], ['*', stk, i], ['if', ['==', stk, -2], [shr, i, 1], [shl, [shr, i, 1], 1]]]
                                    ]
                                ],
                                [bv, i64, [zext, i64, [load, i8, ['i64->ptr', sp], idx]]]
                            ],
                            ['set!', acc, ['+', acc, ['*', ck, bv]]]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    [
                        'let*',
                        [[v, i64, [sar, acc, sh]], [cl, i64, ['if', ['<', v, 0], 0, ['if', ['>', v, 255], 255, v]]]],
                        [store, i8, ['i64->ptr', dp], i, [trunc, i8, cl]]
                    ]
                ],
                ['set!', i, ['+', i, 1]]
            ]
        ]
    ].

%% Validate one lane of u8-vec-macc-u8; returns required source span (>= 0) or -1 on error.
% local
xa_air_rt_w1f_u8_macc_lane_chk_routine() ->
    [
        routine,
        "rt_w1f_u8_macc_lane_chk",
        [[ck, i64], [stk, i64], [ok, i64], [slen, i64], [cnt, i64]],
        '->',
        [i64],
        [attrs, noguard],
        ['if', ['or', ['<', ck, -65535], ['>', ck, 65535], ['u>', ok, slen]], [ret, -1]],
        [
            'if',
            [
                'and',
                ['!=', stk, 0],
                ['!=', stk, 1],
                ['!=', stk, 2],
                ['!=', stk, 3],
                ['!=', stk, 4],
                ['!=', stk, -2],
                ['!=', stk, -4]
            ],
            [ret, -1]
        ],
        ['if', ['==', cnt, 0], [ret, 0]],
        [
            'let',
            [['rem', i64, ['-', slen, ok]]],
            ['if', ['==', stk, 0], [ret, ['if', ['u>=', 'rem', 1], 1, -1]]],
            [
                'if',
                ['>', stk, 0],
                [
                    'if',
                    ['or', ['==', 'rem', 0], ['u>', ['-', cnt, 1], [udiv, ['-', 'rem', 1], stk]]],
                    [ret, -1],
                    [ret, ['+', ['*', ['-', cnt, 1], stk], 1]]
                ]
            ],
            [
                'let',
                [
                    [
                        req,
                        i64,
                        [
                            'if',
                            ['==', stk, -2],
                            ['+', [shr, ['-', cnt, 1], 1], 1],
                            ['+', [shl, [shr, ['-', cnt, 1], 1], 1], 1]
                        ]
                    ]
                ],
                [ret, ['if', ['u<=', req, 'rem'], req, -1]]
            ]
        ]
    ].

%% Checked 1..4 lane u8 multiply-accumulate: (u8-vec-macc-u8 dst doff s0 s1 s2 s3 offs spec) -> u8-vec.
% local
xa_air_rt_w1f_u8_macc_routine() ->
    [
        routine,
        "rt_w1f_u8_macc",
        [
            [dst, val],
            [doff_v, val],
            [s0, val],
            [s1, val],
            [s2, val],
            [s3, val],
            [offs, val],
            [spec, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [
                [dw, i64, ['val->i64', dst]],
                [w0, i64, ['val->i64', s0]],
                [w1, i64, ['val->i64', s1]],
                [w2, i64, ['val->i64', s2]],
                [w3, i64, ['val->i64', s3]],
                [ow, i64, ['val->i64', offs]],
                [pw, i64, ['val->i64', spec]]
            ],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', w0, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w0], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", w0]
            ],
            [
                'if',
                ['or', ['!=', ['and', w1, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w1], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", w1]
            ],
            [
                'if',
                ['or', ['!=', ['and', w2, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w2], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", w2]
            ],
            [
                'if',
                ['or', ['!=', ['and', w3, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', w3], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", w3]
            ],
            [
                'if',
                ['or', ['!=', ['and', ow, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', ow], -5], 248], 136]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'if',
                ['or', ['!=', ['and', pw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 136]],
                [tailcall, "rt_err_type_val"]
            ],
            ['if', ['!=', ['and', ['val->i64', doff_v], 7], 0], [tailcall, "rt_prim_oob_val"]],
            [
                'if',
                ['or', ['!=', [load, i64, ['i64->ptr', ow], 3], 4], ['!=', [load, i64, ['i64->ptr', pw], 3], 12]],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [sp_p, i64, ['+', pw, 11]],
                    [op_p, i64, ['+', ow, 11]],
                    [nl, i64, [load, i64, ['i64->ptr', sp_p], 0]],
                    [cnt, i64, [load, i64, ['i64->ptr', sp_p], 8]],
                    [bias, i64, [load, i64, ['i64->ptr', sp_p], 80]],
                    [sh, i64, [load, i64, ['i64->ptr', sp_p], 88]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', nl, 1],
                        ['>', nl, 4],
                        ['<', cnt, 0],
                        ['<', bias, -536870912],
                        ['>', bias, 536870912],
                        ['<', sh, 0],
                        ['>', sh, 31],
                        ['u>', doff, dlen],
                        ['u>', cnt, ['-', dlen, doff]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let',
                    [[ov, i64, 0], [wide, i64, 0], [hw_done, i64, ['and', cnt, -16]], [k, i64, 0]],
                    [
                        while,
                        ['<', k, nl],
                        [
                            'let*',
                            [
                                [skw, i64, ['if', ['==', k, 0], w0, ['if', ['==', k, 1], w1, ['if', ['==', k, 2], w2, w3]]]],
                                [ck, i64, [load, i64, ['i64->ptr', sp_p], [shl, ['+', 2, k], 3]]],
                                [stk, i64, [load, i64, ['i64->ptr', sp_p], [shl, ['+', 6, k], 3]]],
                                [ok, i64, [load, i64, ['i64->ptr', op_p], [shl, k, 3]]],
                                [slen, i64, [load, i64, ['i64->ptr', skw], 3]],
                                [req, i64, [call, "rt_w1f_u8_macc_lane_chk", ck, stk, ok, slen, cnt]]
                            ],
                            ['if', ['<', req, 0], [tailcall, "rt_prim_oob_val"]],
                            ['if', ['or', ['<', ck, -32767], ['>', ck, 32767]], ['set!', wide, 1]],
                            [
                                'if',
                                ['and', ['>', hw_done, 0], ['or', ['==', stk, -4], ['>=', stk, 2]]],
                                [
                                    'let',
                                    [[need, i64, ['if', ['==', stk, -4], hw_done, ['*', hw_done, stk]]]],
                                    ['if', ['u<', ['-', slen, ok], need], ['set!', hw_done, ['and', ['-', cnt, 1], -16]]]
                                ]
                            ],
                            [
                                'if',
                                ['and', ['==', dw, skw], ['>', cnt, 0], ['or', ['!=', stk, 1], ['!=', doff, ok]]],
                                [
                                    'if',
                                    ['if', ['u<', doff, ok], ['u<', ['-', ok, doff], cnt], ['u<', ['-', doff, ok], req]],
                                    ['set!', ov, 1]
                                ]
                            ]
                        ],
                        ['set!', k, ['+', k, 1]]
                    ],
                    ['if', ['==', cnt, 0], [ret, dst]],
                    ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', nl, cnt], 6]]]],
                    [
                        'let*',
                        [
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', ov, 0],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', dw, 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                            [o2, i64, ['+', ['val->i64', offs], 11]],
                            [p2, i64, ['+', ['val->i64', spec], 11]],
                            [ptrs, i64, ['ptr->i64', [alloca, 32]]],
                            [done, i64, 0]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ptrs],
                            0,
                            ['+', ['+', ['val->i64', s0], 11], [load, i64, ['i64->ptr', o2], 0]]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ptrs],
                            8,
                            ['+', ['+', ['val->i64', s1], 11], [load, i64, ['i64->ptr', o2], 8]]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ptrs],
                            16,
                            ['+', ['+', ['val->i64', s2], 11], [load, i64, ['i64->ptr', o2], 16]]
                        ],
                        [
                            store,
                            i64,
                            ['i64->ptr', ptrs],
                            24,
                            ['+', ['+', ['val->i64', s3], 11], [load, i64, ['i64->ptr', o2], 24]]
                        ],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['and', ['>=', hw_done, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                    [progn, ['set!', done, hw_done], [call, "rt_r4_macc_u8_hw", dp, ptrs, p2, done, 1]]
                                ]
                            ],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['and', ['>=', hw_done, 16], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                    [progn, ['set!', done, hw_done], [call, "rt_r4_macc_u8_hw", dp, ptrs, p2, done, 1]]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'if',
                                    ['>=', hw_done, 16],
                                    [
                                        'let',
                                        [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                        [
                                            'if',
                                            ['!=', ['and', fl, 4], 0],
                                            [progn, ['set!', done, hw_done], [call, "rt_r4_macc_u8_hw", dp, ptrs, p2, done, 2]],
                                            [
                                                'if',
                                                ['and', ['!=', ['and', fl, 8], 0], ['==', wide, 0]],
                                                [progn, ['set!', done, hw_done], [call, "rt_r4_macc_u8_hw", dp, ptrs, p2, done, 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        ['if', ['<', done, cnt], ['call-void', "rt_w1f_u8_macc_sw", dp, ptrs, p2, done, ['-', cnt, done]]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Portable scalar horizontal resampler (64-bit exact accumulators, deterministic clamp_i32 store).
% local
xa_air_rt_w1f_resample_h_sw_routine() ->
    [
        routine,
        "rt_w1f_resample_h_sw",
        [[dp, i64], [sp, i64], [tidx, i64], [tw, i64], [toff, i64], [pp, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [ocnt, i64, [load, i64, ['i64->ptr', pp], 0]],
                [ch, i64, [load, i64, ['i64->ptr', pp], 8]],
                [mode, i64, [load, i64, ['i64->ptr', pp], 16]],
                [rbias, i64, [load, i64, ['i64->ptr', pp], 24]],
                [sdiv, i64, [load, i64, ['i64->ptr', pp], 32]],
                [d, i64, 0]
            ],
            [
                while,
                ['<', d, ocnt],
                [
                    'let',
                    [
                        [t0, i64, [load, i64, ['i64->ptr', toff], [shl, d, 3]]],
                        [t1, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', d, 1], 3]]],
                        [c, i64, 0]
                    ],
                    [
                        while,
                        ['<', c, ch],
                        [
                            'let',
                            [[sum, i64, 0], [true, i64, t0]],
                            [
                                while,
                                ['<', true, t1],
                                [
                                    'let*',
                                    [
                                        [ti, i64, [load, i64, ['i64->ptr', tidx], [shl, true, 3]]],
                                        [w, i64, [load, i64, ['i64->ptr', tw], [shl, true, 3]]],
                                        [px, i64, [zext, i64, [load, i8, ['i64->ptr', sp], ['+', ['*', ti, ch], c]]]]
                                    ],
                                    ['set!', sum, ['+', sum, ['*', w, px]]]
                                ],
                                ['set!', true, ['+', true, 1]]
                            ],
                            [
                                'let*',
                                [
                                    [
                                        res,
                                        i64,
                                        ['if', ['==', mode, 0], [sar, ['+', sum, rbias], sdiv], [udiv, ['+', [shl, sum, 8], rbias], sdiv]]
                                    ],
                                    [
                                        cl,
                                        i64,
                                        ['if', ['<', res, -2147483648], -2147483648, ['if', ['>', res, 2147483647], 2147483647, res]]
                                    ]
                                ],
                                [store, i32, ['i64->ptr', dp], [shl, ['+', ['*', d, ch], c], 2], [trunc, i32, cl]]
                            ]
                        ],
                        ['set!', c, ['+', c, 1]]
                    ]
                ],
                ['set!', d, ['+', d, 1]]
            ]
        ]
    ].

%% Metered tap-table validator for u8-vec-resample-h; returns saturated total_taps (>= 0) or -1 on error.
% local
xa_air_rt_w1f_resample_h_chk_routine() ->
    [
        routine,
        "rt_w1f_resample_h_chk",
        [
            [ocnt, i64],
            [mode, i64],
            [max_px, i64],
            [tidx, i64],
            [tw, i64],
            [toff, i64],
            [min_t, i64],
            [sb, i64]
        ],
        '->',
        [i64],
        ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', ocnt, 1], 6]]]],
        [
            'let',
            [[prev, i64, [load, i64, ['i64->ptr', toff], 0]], [tot, i64, 0], [d, i64, 0]],
            ['if', ['or', ['<', prev, 0], ['u>', prev, min_t]], [ret, -1]],
            [
                while,
                ['<', d, ocnt],
                [
                    'let',
                    [[nxt, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', d, 1], 3]]]],
                    ['if', ['or', ['<', nxt, prev], ['u>', nxt, min_t], ['u>', ['-', nxt, prev], 65536]], [ret, -1]],
                    [
                        'let',
                        [[nt, i64, ['-', nxt, prev]]],
                        [
                            'if',
                            ['u>', ['-', 4611686018427387903, tot], nt],
                            ['set!', tot, ['+', tot, nt]],
                            ['set!', tot, 4611686018427387903]
                        ]
                    ],
                    ['set!', prev, nxt]
                ],
                ['set!', d, ['+', d, 1]]
            ],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, tot, 6]]]],
            ['set!', d, 0],
            [
                while,
                ['<', d, ocnt],
                [
                    'let',
                    [
                        [true, i64, [load, i64, ['i64->ptr', toff], [shl, d, 3]]],
                        [t1, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', d, 1], 3]]],
                        [saw, i64, 0]
                    ],
                    [
                        while,
                        ['<', true, t1],
                        [
                            'let*',
                            [
                                [ti, i64, [load, i64, ['i64->ptr', tidx], [shl, true, 3]]],
                                [w, i64, [load, i64, ['i64->ptr', tw], [shl, true, 3]]],
                                [aw, i64, ['if', ['<', w, 0], ['-', 0, w], w]]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    ['<', ti, 0],
                                    ['u>=', ti, max_px],
                                    ['u>', aw, 1048576],
                                    ['and', ['==', mode, 1], ['<', w, 0]]
                                ],
                                [ret, -1]
                            ],
                            ['set!', saw, ['+', saw, aw]],
                            ['if', ['u>', saw, 1073741824], [ret, -1]]
                        ],
                        ['set!', true, ['+', true, 1]]
                    ]
                ],
                ['set!', d, ['+', d, 1]]
            ],
            [ret, tot]
        ]
    ].

%% Checked horizontal resampler: (u8-vec-resample-h dst16 doff16 src soff taps-idx taps-w taps-off params) -> i32-vec.
% local
xa_air_rt_w1f_resample_h_routine() ->
    [
        routine,
        "rt_w1f_resample_h",
        [
            [dst16, val],
            [doff_v, val],
            [src, val],
            [soff_v, val],
            [tidx, val],
            [tw, val],
            [toff, val],
            [params, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [
                [dw, i64, ['val->i64', dst16]],
                [sw, i64, ['val->i64', src]],
                [iw, i64, ['val->i64', tidx]],
                [ww, i64, ['val->i64', tw]],
                [ow, i64, ['val->i64', toff]],
                [pw, i64, ['val->i64', params]]
            ],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 184]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'if',
                ['or', ['!=', ['and', sw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', sw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", sw]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', iw, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', iw], -5], 248], 136],
                    ['!=', ['and', ww, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', ww], -5], 248], 136],
                    ['!=', ['and', ow, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', ow], -5], 248], 136],
                    ['!=', ['and', pw, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 136]
                ],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', doff_v], ['val->i64', soff_v]], 7], 0],
                [tailcall, "rt_prim_oob_val"]
            ],
            ['if', ['!=', [load, i64, ['i64->ptr', pw], 3], 5], [tailcall, "rt_prim_oob_val"]],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [soff, i64, [sar, ['val->i64', soff_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [slen, i64, [load, i64, ['i64->ptr', sw], 3]],
                    [pp, i64, ['+', pw, 11]],
                    [ocnt, i64, [load, i64, ['i64->ptr', pp], 0]],
                    [ch, i64, [load, i64, ['i64->ptr', pp], 8]],
                    [mode, i64, [load, i64, ['i64->ptr', pp], 16]],
                    [rbias, i64, [load, i64, ['i64->ptr', pp], 24]],
                    [sdiv, i64, [load, i64, ['i64->ptr', pp], 32]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', ch, 1],
                        ['>', ch, 4],
                        ['<', ocnt, 0],
                        ['<', mode, 0],
                        ['>', mode, 1],
                        ['u>', soff, slen],
                        ['u>', doff, dlen],
                        ['u>', ocnt, [udiv, ['-', dlen, doff], ch]],
                        ['<', rbias, -536870912],
                        ['>', rbias, 536870912],
                        [
                            'if',
                            ['==', mode, 0],
                            ['or', ['<', sdiv, 0], ['>', sdiv, 30]],
                            ['or', ['<', sdiv, 1], ['<', rbias, 0]]
                        ],
                        ['u>=', ocnt, [load, i64, ['i64->ptr', ow], 3]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let*',
                    [
                        [il, i64, [load, i64, ['i64->ptr', iw], 3]],
                        [wl, i64, [load, i64, ['i64->ptr', ww], 3]],
                        [min_t, i64, ['if', ['<', il, wl], il, wl]],
                        [
                            tot,
                            i64,
                            [
                                call,
                                "rt_w1f_resample_h_chk",
                                ocnt,
                                mode,
                                [udiv, ['-', slen, soff], ch],
                                ['+', iw, 11],
                                ['+', ww, 11],
                                ['+', ow, 11],
                                min_t,
                                sb
                            ]
                        ]
                    ],
                    ['if', ['<', tot, 0], [tailcall, "rt_prim_oob_val"]],
                    ['if', ['==', ocnt, 0], [ret, dst16]],
                    [
                        'if',
                        ['==', sb, 2],
                        [
                            'let',
                            [[m, i64, ['if', ['u>', tot, ocnt], tot, ocnt]]],
                            [
                                'if',
                                ['u>', m, [udiv, 72057594037927935, ch]],
                                ['call-void', "rt_w1d_sb_charge", 72057594037927935],
                                ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', ch, m], 6]]]
                            ]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [
                                in_p,
                                i64,
                                [
                                    'if',
                                    [
                                        'and',
                                        ['!=', affine, 0],
                                        ['!=', sb, 2],
                                        ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', dst16], 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [out, val, ['if', ['!=', in_p, 0], dst16, [call, "rt_w1f_clone_i32v", dst16, dlen, sb]]],
                            [dp, i64, ['+', ['+', ['val->i64', out], 11], [shl, doff, 2]]],
                            [sp, i64, ['+', ['+', ['val->i64', src], 11], soff]],
                            [ip2, i64, ['+', ['val->i64', tidx], 11]],
                            [wp2, i64, ['+', ['val->i64', tw], 11]],
                            [op2, i64, ['+', ['val->i64', toff], 11]],
                            [pp2, i64, ['+', ['val->i64', params], 11]],
                            [ran_hw, i64, 0]
                        ],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['and', ['==', ch, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                    [progn, [call, "rt_r4_resample_h_hw", dp, sp, ip2, wp2, op2, pp2], ['set!', ran_hw, 1]]
                                ]
                            ],
                            [windows, [progn]],
                            [
                                portable,
                                [
                                    'if',
                                    ['and', ['==', ch, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                    [progn, [call, "rt_r4_resample_h_hw", dp, sp, ip2, wp2, op2, pp2], ['set!', ran_hw, 1]]
                                ]
                            ]
                        ],
                        ['if', ['==', ran_hw, 0], ['call-void', "rt_w1f_resample_h_sw", dp, sp, ip2, wp2, op2, pp2]],
                        [ret, out]
                    ]
                ]
            ]
        ]
    ].

%% Portable scalar vertical resampler row loop (exact signed 64-bit accumulators for all i32 hbuf values).
% local
xa_air_rt_w1f_resample_v16_sw_routine() ->
    [
        routine,
        "rt_w1f_resample_v16_sw",
        [[dp, i64], [hp, i64], [hstr, i64], [tidx, i64], [tw, i64], [desc, i64]],
        '->',
        nil,
        [attrs, noguard],
        [
            'let*',
            [
                [k0, i64, [load, i64, ['i64->ptr', desc], 0]],
                [re, i64, [load, i64, ['i64->ptr', desc], 8]],
                [t0, i64, [load, i64, ['i64->ptr', desc], 16]],
                [t1, i64, [load, i64, ['i64->ptr', desc], 24]],
                [sy0, i64, [load, i64, ['i64->ptr', desc], 32]],
                [mode, i64, [load, i64, ['i64->ptr', desc], 40]],
                [rbias, i64, [load, i64, ['i64->ptr', desc], 48]],
                [sdiv, i64, [load, i64, ['i64->ptr', desc], 56]],
                [k, i64, k0]
            ],
            [
                while,
                ['<', k, re],
                [
                    'let',
                    [[sum, i64, 0], [true, i64, t0]],
                    [
                        while,
                        ['<', true, t1],
                        [
                            'let*',
                            [
                                [ty, i64, ['-', [load, i64, ['i64->ptr', tidx], [shl, true, 3]], sy0]],
                                [w, i64, [load, i64, ['i64->ptr', tw], [shl, true, 3]]],
                                [hv, i64, [sext, i64, [load, i32, ['i64->ptr', hp], [shl, ['+', ['*', ty, hstr], k], 2]]]]
                            ],
                            ['set!', sum, ['+', sum, ['*', w, hv]]]
                        ],
                        ['set!', true, ['+', true, 1]]
                    ],
                    [
                        'let*',
                        [
                            [num, i64, ['+', sum, rbias]],
                            [v, i64, ['if', ['==', mode, 0], [sar, num, sdiv], ['if', ['<=', num, 0], 0, [udiv, num, sdiv]]]],
                            [cl, i64, ['if', ['<', v, 0], 0, ['if', ['>', v, 255], 255, v]]]
                        ],
                        [store, i8, ['i64->ptr', dp], k, [trunc, i8, cl]]
                    ]
                ],
                ['set!', k, ['+', k, 1]]
            ]
        ]
    ].

%% Metered tap-table validator for u8-vec-resample-v16; returns saturated total_taps (>= 0) or -1 on error.
% local
xa_air_rt_w1f_resample_v16_chk_routine() ->
    [
        routine,
        "rt_w1f_resample_v16_chk",
        [
            [dh, i64],
            [dw_pos, i64],
            [sy0, i64],
            [y0, i64],
            [h_rows, i64],
            [tidx, i64],
            [tw, i64],
            [toff, i64],
            [min_t, i64],
            [sb, i64]
        ],
        '->',
        [i64],
        ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['+', dh, 1], 6]]]],
        [
            'let',
            [[prev, i64, [load, i64, ['i64->ptr', toff], [shl, y0, 3]]], [tot, i64, 0], [r, i64, 0]],
            ['if', ['or', ['<', prev, 0], ['u>', prev, min_t]], [ret, -1]],
            [
                while,
                ['<', r, dh],
                [
                    'let',
                    [[nxt, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', ['+', y0, r], 1], 3]]]],
                    ['if', ['or', ['<', nxt, prev], ['u>', nxt, min_t], ['u>', ['-', nxt, prev], 65536]], [ret, -1]],
                    [
                        'let',
                        [[nt, i64, ['-', nxt, prev]]],
                        [
                            'if',
                            ['u>', ['-', 4611686018427387903, tot], nt],
                            ['set!', tot, ['+', tot, nt]],
                            ['set!', tot, 4611686018427387903]
                        ]
                    ],
                    ['set!', prev, nxt]
                ],
                ['set!', r, ['+', r, 1]]
            ],
            ['if', ['==', sb, 2], ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, tot, 6]]]],
            ['set!', r, 0],
            [
                while,
                ['<', r, dh],
                [
                    'let',
                    [
                        [true, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', y0, r], 3]]],
                        [t1, i64, [load, i64, ['i64->ptr', toff], [shl, ['+', ['+', y0, r], 1], 3]]],
                        [saw, i64, 0]
                    ],
                    [
                        while,
                        ['<', true, t1],
                        [
                            'let*',
                            [
                                [ti, i64, [load, i64, ['i64->ptr', tidx], [shl, true, 3]]],
                                [w, i64, [load, i64, ['i64->ptr', tw], [shl, true, 3]]],
                                [aw, i64, ['if', ['<', w, 0], ['-', 0, w], w]]
                            ],
                            [
                                'if',
                                ['and', ['!=', dw_pos, 0], ['or', ['<', ti, sy0], ['u>=', ['-', ti, sy0], h_rows]]],
                                [ret, -1]
                            ],
                            ['if', ['u>', aw, 1048576], [ret, -1]],
                            ['set!', saw, ['+', saw, aw]],
                            ['if', ['u>', saw, 1073741824], [ret, -1]]
                        ],
                        ['set!', true, ['+', true, 1]]
                    ]
                ],
                ['set!', r, ['+', r, 1]]
            ],
            [ret, tot]
        ]
    ].

%% Checked vertical resampler: (u8-vec-resample-v16 dst doff hbuf hstride taps-idx taps-w taps-off params) -> u8-vec.
% local
xa_air_rt_w1f_resample_v16_routine() ->
    [
        routine,
        "rt_w1f_resample_v16",
        [
            [dst, val],
            [doff_v, val],
            [hbuf, val],
            [hstr_v, val],
            [tidx, val],
            [tw, val],
            [toff, val],
            [params, val],
            [affine, i64]
        ],
        '->',
        [val],
        [
            'let',
            [
                [dw, i64, ['val->i64', dst]],
                [hw, i64, ['val->i64', hbuf]],
                [iw, i64, ['val->i64', tidx]],
                [ww, i64, ['val->i64', tw]],
                [ow, i64, ['val->i64', toff]],
                [pw, i64, ['val->i64', params]]
            ],
            [
                'if',
                ['or', ['!=', ['and', dw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', dw], -5], 248], 248]],
                [tailcall, "rt_w1d_err_not_u8v_val", dw]
            ],
            [
                'if',
                ['or', ['!=', ['and', hw, 7], 5], ['!=', ['and', [load, i64, ['i64->ptr', hw], -5], 248], 184]],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'if',
                [
                    'or',
                    ['!=', ['and', iw, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', iw], -5], 248], 136],
                    ['!=', ['and', ww, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', ww], -5], 248], 136],
                    ['!=', ['and', ow, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', ow], -5], 248], 136],
                    ['!=', ['and', pw, 7], 5],
                    ['!=', ['and', [load, i64, ['i64->ptr', pw], -5], 248], 136]
                ],
                [tailcall, "rt_err_type_val"]
            ],
            [
                'if',
                ['!=', ['and', ['or', ['val->i64', doff_v], ['val->i64', hstr_v]], 7], 0],
                [tailcall, "rt_prim_oob_val"]
            ],
            ['if', ['!=', [load, i64, ['i64->ptr', pw], 3], 9], [tailcall, "rt_prim_oob_val"]],
            [
                'let*',
                [
                    [doff, i64, [sar, ['val->i64', doff_v], 3]],
                    [hstr, i64, [sar, ['val->i64', hstr_v], 3]],
                    [dlen, i64, [load, i64, ['i64->ptr', dw], 3]],
                    [hlen, i64, [load, i64, ['i64->ptr', hw], 3]],
                    [olen, i64, [load, i64, ['i64->ptr', ow], 3]],
                    [pp, i64, ['+', pw, 11]],
                    [dst_w, i64, [load, i64, ['i64->ptr', pp], 0]],
                    [dst_h, i64, [load, i64, ['i64->ptr', pp], 8]],
                    [ch, i64, [load, i64, ['i64->ptr', pp], 16]],
                    [sy0, i64, [load, i64, ['i64->ptr', pp], 24]],
                    [y0, i64, [load, i64, ['i64->ptr', pp], 32]],
                    [dstr, i64, [load, i64, ['i64->ptr', pp], 40]],
                    [mode, i64, [load, i64, ['i64->ptr', pp], 48]],
                    [rbias, i64, [load, i64, ['i64->ptr', pp], 56]],
                    [sdiv, i64, [load, i64, ['i64->ptr', pp], 64]],
                    [sb, i64, ['tc-load', sandbox]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', ch, 1],
                        ['>', ch, 4],
                        ['<', dst_w, 0],
                        ['<', dst_h, 0],
                        ['<', sy0, 0],
                        ['<', y0, 0],
                        ['<', mode, 0],
                        ['>', mode, 1],
                        ['u>', doff, dlen],
                        ['<', rbias, -536870912],
                        ['>', rbias, 536870912],
                        ['if', ['==', mode, 0], ['or', ['<', sdiv, 0], ['>', sdiv, 30]], ['<', sdiv, 1]],
                        ['and', ['>', dst_w, 0], ['u>', dst_w, [udiv, 268435456, ch]]],
                        ['u>=', y0, olen],
                        ['u>', dst_h, ['-', ['-', olen, 1], y0]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let',
                    [[re, i64, ['*', dst_w, ch]]],
                    ['if', ['or', ['<', hstr, re], ['<', dstr, re]], [tailcall, "rt_prim_oob_val"]],
                    [
                        'if',
                        ['and', ['>', dst_h, 0], ['>', dst_w, 0]],
                        [
                            'if',
                            [
                                'or',
                                ['u>', re, ['-', dlen, doff]],
                                ['u>', ['-', dst_h, 1], [udiv, ['-', ['-', dlen, doff], re], dstr]]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ]
                    ],
                    [
                        'let*',
                        [
                            [
                                h_rows,
                                i64,
                                [
                                    'if',
                                    ['or', ['==', dst_w, 0], ['u<', hlen, re]],
                                    0,
                                    ['+', 1, ['if', ['==', hstr, 0], 0, [udiv, ['-', hlen, re], hstr]]]
                                ]
                            ],
                            [il, i64, [load, i64, ['i64->ptr', iw], 3]],
                            [wl, i64, [load, i64, ['i64->ptr', ww], 3]],
                            [min_t, i64, ['if', ['<', il, wl], il, wl]],
                            [
                                tot,
                                i64,
                                [
                                    call,
                                    "rt_w1f_resample_v16_chk",
                                    dst_h,
                                    ['if', ['>', dst_w, 0], 1, 0],
                                    sy0,
                                    y0,
                                    h_rows,
                                    ['+', iw, 11],
                                    ['+', ww, 11],
                                    ['+', ow, 11],
                                    min_t,
                                    sb
                                ]
                            ]
                        ],
                        ['if', ['<', tot, 0], [tailcall, "rt_prim_oob_val"]],
                        ['if', ['or', ['==', dst_h, 0], ['==', dst_w, 0]], [ret, dst]],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                'let',
                                [[m, i64, ['if', ['u>', tot, dst_h], tot, dst_h]]],
                                [
                                    'if',
                                    ['u>', m, [udiv, 72057594037927935, re]],
                                    ['call-void', "rt_w1d_sb_charge", 72057594037927935],
                                    ['call-void', "rt_w1d_sb_charge", ['+', 1, [shr, ['*', re, m], 6]]]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [
                                [
                                    in_p,
                                    i64,
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', affine, 0],
                                            ['!=', sb, 2],
                                            ['==', [call, "rt_w1d_vec_writable", ['-', ['val->i64', dst], 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [out, val, ['if', ['!=', in_p, 0], dst, [call, "rt_w1f_clone_u8v", dst, dlen, sb]]],
                                [dp, i64, ['+', ['+', ['val->i64', out], 11], doff]],
                                [hp, i64, ['+', ['val->i64', hbuf], 11]],
                                [ip2, i64, ['+', ['val->i64', tidx], 11]],
                                [wp2, i64, ['+', ['val->i64', tw], 11]],
                                [op2, i64, ['+', ['val->i64', toff], 11]],
                                [desc, i64, ['ptr->i64', [alloca, 64]]],
                                [use_hw, i64, 0],
                                [r, i64, 0]
                            ],
                            [
                                impl,
                                [
                                    wasm32,
                                    [
                                        'if',
                                        ['and', ['>=', re, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                        ['set!', use_hw, 1]
                                    ]
                                ],
                                [windows, [progn]],
                                [
                                    portable,
                                    [
                                        'if',
                                        ['and', ['>=', re, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                        ['set!', use_hw, 1]
                                    ]
                                ]
                            ],
                            [store, i64, ['i64->ptr', desc], 32, sy0],
                            [store, i64, ['i64->ptr', desc], 40, mode],
                            [store, i64, ['i64->ptr', desc], 48, rbias],
                            [store, i64, ['i64->ptr', desc], 56, sdiv],
                            [
                                while,
                                ['<', r, dst_h],
                                [
                                    'let',
                                    [
                                        [t0, i64, [load, i64, ['i64->ptr', op2], [shl, ['+', y0, r], 3]]],
                                        [t1, i64, [load, i64, ['i64->ptr', op2], [shl, ['+', ['+', y0, r], 1], 3]]],
                                        [rdp, i64, ['+', dp, ['*', r, dstr]]],
                                        [done, i64, 0]
                                    ],
                                    [store, i64, ['i64->ptr', desc], 16, t0],
                                    [store, i64, ['i64->ptr', desc], 24, t1],
                                    [
                                        'if',
                                        ['!=', use_hw, 0],
                                        [
                                            progn,
                                            ['set!', done, ['and', re, -4]],
                                            [store, i64, ['i64->ptr', desc], 0, 0],
                                            [store, i64, ['i64->ptr', desc], 8, done],
                                            [call, "rt_r4_resample_v16_hw", rdp, hp, hstr, ip2, wp2, desc]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['<', done, re],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', desc], 0, done],
                                            [store, i64, ['i64->ptr', desc], 8, re],
                                            ['call-void', "rt_w1f_resample_v16_sw", rdp, hp, hstr, ip2, wp2, desc]
                                        ]
                                    ]
                                ],
                                ['set!', r, ['+', r, 1]]
                            ],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Shared and affine FBIP entrypoints for all 8 R4 byte-lane builtins.
% local
xa_air_rt_w1f_r4_entries() ->
    [
        [
            routine,
            "rt_b_u8_vec_byte_op",
            [[op, val], [dst, val], [doff, val], [a, val], [aoff, val], [b, val], [boff, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_byte_op", op, dst, doff, a, aoff, b, boff, cnt, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_byte_op",
            [[op, val], [dst, val], [doff, val], [a, val], [aoff, val], [b, val], [boff, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_byte_op", op, dst, doff, a, aoff, b, boff, cnt, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_lut256",
            [[dst, val], [doff, val], [src, val], [soff, val], [lut, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_lut256", dst, doff, src, soff, lut, cnt, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_lut256",
            [[dst, val], [doff, val], [src, val], [soff, val], [lut, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_lut256", dst, doff, src, soff, lut, cnt, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_swizzle4",
            [[dst, val], [doff, val], [src, val], [soff, val], [perm, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_swizzle4", dst, doff, src, soff, perm, cnt, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_swizzle4",
            [[dst, val], [doff, val], [src, val], [soff, val], [perm, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_swizzle4", dst, doff, src, soff, perm, cnt, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_deinterleave",
            [[dst, val], [doff, val], [dstr, val], [src, val], [soff, val], [ch, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_deinterleave", dst, doff, dstr, src, soff, ch, cnt, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_deinterleave",
            [[dst, val], [doff, val], [dstr, val], [src, val], [soff, val], [ch, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_deinterleave", dst, doff, dstr, src, soff, ch, cnt, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_interleave",
            [[dst, val], [doff, val], [src, val], [soff, val], [sstr, val], [ch, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_interleave", dst, doff, src, soff, sstr, ch, cnt, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_interleave",
            [[dst, val], [doff, val], [src, val], [soff, val], [sstr, val], [ch, val], [cnt, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_interleave", dst, doff, src, soff, sstr, ch, cnt, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_macc_u8",
            [[dst, val], [doff, val], [s0, val], [s1, val], [s2, val], [s3, val], [offs, val], [spec, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_macc", dst, doff, s0, s1, s2, s3, offs, spec, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_macc_u8",
            [[dst, val], [doff, val], [s0, val], [s1, val], [s2, val], [s3, val], [offs, val], [spec, val]],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_u8_macc", dst, doff, s0, s1, s2, s3, offs, spec, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_resample_h",
            [
                [dst16, val],
                [doff, val],
                [src, val],
                [soff, val],
                [tidx, val],
                [tw, val],
                [toff, val],
                [params, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_resample_h", dst16, doff, src, soff, tidx, tw, toff, params, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_resample_h",
            [
                [dst16, val],
                [doff, val],
                [src, val],
                [soff, val],
                [tidx, val],
                [tw, val],
                [toff, val],
                [params, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_resample_h", dst16, doff, src, soff, tidx, tw, toff, params, 1]
        ],
        [
            routine,
            "rt_b_u8_vec_resample_v16",
            [
                [dst, val],
                [doff, val],
                [hbuf, val],
                [hstr, val],
                [tidx, val],
                [tw, val],
                [toff, val],
                [params, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_resample_v16", dst, doff, hbuf, hstr, tidx, tw, toff, params, 0]
        ],
        [
            routine,
            "rt_fbip_u8_vec_resample_v16",
            [
                [dst, val],
                [doff, val],
                [hbuf, val],
                [hstr, val],
                [tidx, val],
                [tw, val],
                [toff, val],
                [params, val]
            ],
            '->',
            [val],
            [attrs, noguard],
            [tailcall, "rt_w1f_resample_v16", dst, doff, hbuf, hstr, tidx, tw, toff, params, 1]
        ]
    ].

%% Zero-copy SIMD pixel/codec output directly into borrowed `mut-bytes` (caller-owned C output slice).
%% Reuses the exact R4/R5 AVX2/SSSE3/NEON/SIMD128 + SW engines on raw `(dp, rp, pp)` with wrap-free bounds & overlap checks.
% local
xa_air_rt_w1f_mb_swizzle4_routine() ->
    [
        routine,
        "rt_mut_bytes_swizzle4",
        [[dst, val], [doff_v, val], [src, val], [soff_v, val], [perm_v, val], [cnt_v, val]],
        '->',
        [val],
        [attrs, noguard],
        ['if', ['!=', ['and', ['val->i64', perm_v], 7], 0], [tailcall, "rt_w1d_err_not_num_val"]],
        [
            'if',
            [
                '!=',
                ['and', ['or', ['val->i64', doff_v], ['or', ['val->i64', soff_v], ['val->i64', cnt_v]]], 7],
                0
            ],
            [tailcall, "rt_prim_oob_val"]
        ],
        [
            'let-mv',
            [[dbase, i64], [dlen, i64]],
            [call, "rt_mut_bytes_resolve", dst],
            [
                'let-mv',
                [[sbase, i64], [slen, i64]],
                [call, "rt_mut_bytes_src_resolve", src],
                [
                    'let*',
                    [
                        [doff, i64, [sar, ['val->i64', doff_v], 3]],
                        [soff, i64, [sar, ['val->i64', soff_v], 3]],
                        [perm, i64, [sar, ['val->i64', perm_v], 3]],
                        [cnt, i64, [sar, ['val->i64', cnt_v], 3]],
                        [nb, i64, [shl, cnt, 2]],
                        [dp, i64, ['+', dbase, doff]],
                        [sp, i64, ['+', sbase, soff]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [shr, perm, 12], 0],
                            ['u>', ['and', perm, 7], 5],
                            ['u>', ['and', [shr, perm, 3], 7], 5],
                            ['u>', ['and', [shr, perm, 6], 7], 5],
                            ['u>', ['and', [shr, perm, 9], 7], 5],
                            ['u>', doff, dlen],
                            ['u>', soff, slen],
                            ['u>', cnt, [shr, ['-', dlen, doff], 2]],
                            ['u>', cnt, [shr, ['-', slen, soff], 2]],
                            [
                                'and',
                                ['!=', dp, sp],
                                ['if', ['u<', dp, sp], ['u<', ['-', sp, dp], nb], ['u<', ['-', dp, sp], nb]]
                            ]
                        ],
                        [tailcall, "rt_prim_oob_val"]
                    ],
                    ['if', ['==', cnt, 0], [ret, dst]],
                    [
                        'let',
                        [[done, i64, 0]],
                        [
                            impl,
                            [
                                wasm32,
                                [
                                    'if',
                                    ['and', ['>=', cnt, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0]],
                                    [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                                ]
                            ],
                            [windows, [progn]],
                            [
                                aarch64,
                                [
                                    'if',
                                    ['and', ['>=', cnt, 4], ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0]],
                                    [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                                ]
                            ],
                            [
                                portable,
                                [
                                    'let',
                                    [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                    [
                                        'if',
                                        ['and', ['>=', cnt, 8], ['!=', ['and', fl, 4], 0]],
                                        [progn, ['set!', done, ['and', cnt, -8]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 2]],
                                        [
                                            'if',
                                            ['and', ['>=', cnt, 4], ['!=', ['and', fl, 8], 0]],
                                            [progn, ['set!', done, ['and', cnt, -4]], [call, "rt_r4_swizzle4_hw", dp, sp, perm, done, 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'if',
                            ['<', done, cnt],
                            [
                                'call-void',
                                "rt_w1f_u8_swizzle4_sw",
                                ['+', dp, [shl, done, 2]],
                                ['+', sp, [shl, done, 2]],
                                perm,
                                ['-', cnt, done]
                            ]
                        ],
                        [ret, dst]
                    ]
                ]
            ]
        ]
    ].

%% Zero-copy 16-row VP8 fancy/nearest YUV420->RGBA8 strip into `mut-bytes` (`flt=10, bpp=15`, bit 18 = no_fancy).
% local
xa_air_rt_w1f_mb_vp8_fancy_routine() ->
    [
        routine,
        "rt_mut_bytes_vp8_fancy_strip",
        [
            [dst, val],
            [dbase, i64],
            [dlen, i64],
            [doff, i64],
            [rbase, i64],
            [rlen, i64],
            [roff, i64],
            [pbase, i64],
            [plen, i64],
            [poff, i64],
            [rb, i64]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [slot, i64, ['and', roff, 255]],
                [rend, i64, ['and', [shr, roff, 8], 255]],
                [hnext, i64, ['and', [shr, roff, 16], 1]],
                [htop, i64, ['and', [shr, roff, 17], 1]],
                [nf, i64, ['and', [shr, roff, 18], 1]],
                [yst, i64, [shr, roff, 24]],
                [uvst, i64, poff]
            ],
            [
                'if',
                [
                    'or',
                    ['<', roff, 0],
                    ['<', rb, 1],
                    ['>', rb, 16384],
                    ['<', yst, rb],
                    ['>', yst, 32768],
                    ['<', uvst, [shr, ['+', rb, 1], 1]],
                    ['>', uvst, 16384],
                    ['<', slot, 0],
                    ['>', slot, 1],
                    ['<', rend, 1],
                    ['>', rend, 16],
                    ['u>', doff, dlen]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [dreq, i64, ['*', rend, [shl, rb, 2]]],
                    [rreq, i64, ['*', ['+', [shl, slot, 4], rend], yst]],
                    [preq, i64, ['*', 20, uvst]],
                    [dp_b, i64, ['+', dbase, doff]],
                    [yp_b, i64, ['+', rbase, ['*', [shl, slot, 4], yst]]],
                    [uv_b, i64, pbase]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', dreq, ['-', dlen, doff]],
                        ['u>', rreq, rlen],
                        ['u>', preq, plen],
                        ['if', ['u<', dp_b, rbase], ['u<', ['-', rbase, dp_b], dreq], ['u<', ['-', dp_b, rbase], rreq]],
                        ['if', ['u<', dp_b, uv_b], ['u<', ['-', uv_b, dp_b], dreq], ['u<', ['-', dp_b, uv_b], preq]]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let',
                    [[v_off, i64, ['*', 10, uvst]], [use_avx, i64, 0], [r, i64, 0]],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]],
                        [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]]
                    ],
                    [
                        while,
                        ['<', r, rend],
                        [
                            'let*',
                            [
                                [dp_r, i64, ['+', dp_b, ['*', r, [shl, rb, 2]]]],
                                [yp_r, i64, ['+', yp_b, ['*', r, yst]]],
                                [u0p, i64, ['+', uv_b, ['*', ['+', 1, [shr, r, 1]], uvst]]],
                                [
                                    dmode,
                                    i64,
                                    [
                                        'if',
                                        ['!=', nf, 0],
                                        3,
                                        [
                                            'if',
                                            ['==', ['and', r, 1], 0],
                                            ['if', ['or', ['>', r, 0], ['!=', htop, 0]], 2, 0],
                                            ['if', ['or', ['<', ['+', r, 1], rend], ['!=', hnext, 0]], 1, 0]
                                        ]
                                    ]
                                ],
                                [
                                    u1p,
                                    i64,
                                    ['if', ['==', dmode, 1], ['+', u0p, uvst], ['if', ['==', dmode, 2], ['-', u0p, uvst], u0p]]
                                ],
                                [v0p, i64, ['+', u0p, v_off]],
                                [v1p, i64, ['+', u1p, v_off]],
                                [done, i64, 0]
                            ],
                            [
                                'if',
                                ['==', use_avx, 1],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [
                                        aarch64,
                                        [
                                            'let*',
                                            [
                                                [fbm, i64, ['or', 10, ['or', [shl, 15, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, uvst, 16]]]]]],
                                                [hd, i64, [call, "rt_r5_color_hw", fbm, dp_r, yp_r, u0p, rb]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'let*',
                                            [
                                                [fbm, i64, ['or', 10, ['or', [shl, 15, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, uvst, 16]]]]]],
                                                [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp_r, yp_r, u0p, rb]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['>', done, 0],
                                [
                                    'let',
                                    [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                    ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, 0, 2, nf],
                                    [
                                        'if',
                                        ['<', ['+', d2, 2], rb],
                                        ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, ['+', d2, 2], rb, nf]
                                    ]
                                ],
                                ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, rb, 0, rb, nf]
                            ]
                        ],
                        ['set!', r, ['+', r, 1]]
                    ],
                    [ret, dst]
                ]
            ]
        ]
    ].

%% Zero-copy 16-row JPEG 4:2:0 YCbCr->RGB24 strip into `mut-bytes` (`flt=10, bpp=11`).
% local
xa_air_rt_w1f_mb_strip420_routine() ->
    [
        routine,
        "rt_mut_bytes_color_strip420",
        [
            [dst, val],
            [dbase, i64],
            [dlen, i64],
            [doff, i64],
            [rbase, i64],
            [rlen, i64],
            [roff, i64],
            [pbase, i64],
            [plen, i64],
            [poff, i64],
            [rb, i64]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'let*',
            [
                [r0, i64, ['and', roff, 255]],
                [r1, i64, ['and', [shr, roff, 8], 255]],
                [hprev, i64, ['and', [shr, roff, 16], 1]],
                [pw_s, i64, [shr, roff, 24]],
                [cw_s, i64, poff],
                [nr, i64, ['-', r1, r0]]
            ],
            [
                'if',
                [
                    'or',
                    ['<', roff, 0],
                    ['<', rb, 1],
                    ['>', rb, 65536],
                    ['<', pw_s, rb],
                    ['>', pw_s, 65536],
                    ['<', cw_s, [shr, ['+', rb, 1], 1]],
                    ['>', cw_s, 32768],
                    ['<', r0, 0],
                    ['>', r1, 16],
                    ['<', nr, 0],
                    ['u>', doff, dlen]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [dreq, i64, ['*', nr, ['*', rb, 3]]],
                    [rreq, i64, ['+', [shl, pw_s, 4], [shl, cw_s, 4]]],
                    [preq, i64, ['+', pw_s, [shl, cw_s, 1]]],
                    [dp_b, i64, ['+', dbase, doff]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['u>', dreq, ['-', dlen, doff]],
                        ['u>', rreq, rlen],
                        ['and', ['!=', hprev, 0], ['u>', preq, plen]],
                        [
                            'and',
                            ['>', nr, 0],
                            ['if', ['u<', dp_b, rbase], ['u<', ['-', rbase, dp_b], dreq], ['u<', ['-', dp_b, rbase], rreq]]
                        ],
                        [
                            'and',
                            ['>', nr, 0],
                            ['!=', hprev, 0],
                            ['if', ['u<', dp_b, pbase], ['u<', ['-', pbase, dp_b], dreq], ['u<', ['-', dp_b, pbase], preq]]
                        ]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                ['if', ['==', nr, 0], [ret, dst]],
                [
                    'let',
                    [
                        [cb_b, i64, ['+', rbase, [shl, pw_s, 4]]],
                        [cr_b, i64, ['+', ['+', rbase, [shl, pw_s, 4]], [shl, cw_s, 3]]],
                        [use_avx, i64, 0],
                        [r, i64, r0]
                    ],
                    [
                        impl,
                        [wasm32, [progn]],
                        [windows, [progn]],
                        [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]],
                        [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_avx, 1]]]
                    ],
                    [
                        while,
                        ['<', r, r1],
                        [
                            'let*',
                            [
                                [dp_r, i64, ['+', dp_b, ['*', ['-', r, r0], ['*', rb, 3]]]],
                                [yp_r, i64, ['+', rbase, ['*', r, pw_s]]],
                                [cb0p, i64, ['+', cb_b, ['*', [shr, r, 1], cw_s]]],
                                [cr0p, i64, ['+', cr_b, ['*', [shr, r, 1], cw_s]]],
                                [is_r0p, i64, ['if', ['and', ['==', r, 0], ['!=', hprev, 0]], 1, 0]],
                                [
                                    dmode,
                                    i64,
                                    [
                                        'if',
                                        ['!=', is_r0p, 0],
                                        3,
                                        ['if', ['==', ['and', r, 1], 0], ['if', ['>', r, 0], 2, 0], ['if', ['<', ['+', r, 1], r1], 1, 0]]
                                    ]
                                ],
                                [
                                    cb1p,
                                    i64,
                                    [
                                        'if',
                                        ['==', is_r0p, 1],
                                        ['+', pbase, pw_s],
                                        ['if', ['==', dmode, 1], ['+', cb0p, cw_s], ['if', ['==', dmode, 2], ['-', cb0p, cw_s], cb0p]]
                                    ]
                                ],
                                [
                                    cr1p,
                                    i64,
                                    [
                                        'if',
                                        ['==', is_r0p, 1],
                                        ['+', ['+', pbase, pw_s], cw_s],
                                        ['if', ['==', dmode, 1], ['+', cr0p, cw_s], ['if', ['==', dmode, 2], ['-', cr0p, cw_s], cr0p]]
                                    ]
                                ],
                                [done, i64, 0]
                            ],
                            [
                                'if',
                                ['and', ['==', use_avx, 1], ['<', dmode, 3]],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [
                                        aarch64,
                                        [
                                            'let*',
                                            [
                                                [fbm, i64, ['or', 10, ['or', [shl, 11, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, cw_s, 16]]]]]],
                                                [hd, i64, [call, "rt_r5_color_hw", fbm, dp_r, yp_r, cb0p, rb]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ],
                                    [
                                        portable,
                                        [
                                            'let*',
                                            [
                                                [fbm, i64, ['or', 10, ['or', [shl, 11, 4], ['or', 512, ['or', [shl, dmode, 12], [shl, cw_s, 16]]]]]],
                                                [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp_r, yp_r, cb0p, rb]]
                                            ],
                                            ['if', ['>', hd, 0], ['set!', done, hd]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['>', done, 0],
                                [
                                    'let',
                                    [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                    ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, 0, 2],
                                    [
                                        'if',
                                        ['<', ['+', d2, 2], rb],
                                        ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, ['+', d2, 2], rb]
                                    ]
                                ],
                                ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, cb0p, cb1p, cr0p, cr1p, rb, 0, rb]
                            ]
                        ],
                        ['set!', r, ['+', r, 1]]
                    ],
                    [ret, dst]
                ]
            ]
        ]
    ].

%% Zero-copy color conversion directly into `mut-bytes` (`flt` 9/10/11 row modes + strip420 + vp8_fancy_strip).
% local
xa_air_rt_w1f_mb_color_conv_routine() ->
    [
        routine,
        "rt_mut_bytes_color_conv",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
            [tailcall, "rt_w1d_err_not_num_val"]
        ],
        [
            'if',
            [
                '!=',
                [
                    'and',
                    [
                        'or',
                        ['val->i64', doff_v],
                        ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                    ],
                    7
                ],
                0
            ],
            [tailcall, "rt_prim_oob_val"]
        ],
        [
            'let-mv',
            [[dbase, i64], [dlen, i64]],
            [call, "rt_mut_bytes_resolve", dst],
            [
                'let-mv',
                [[rbase, i64], [rlen, i64]],
                [call, "rt_mut_bytes_src_resolve", raw],
                [
                    'let-mv',
                    [[pbase, i64], [plen, i64]],
                    [call, "rt_mut_bytes_src_resolve", prev],
                    [
                        'let*',
                        [
                            [flt, i64, [sar, ['val->i64', flt_v], 3]],
                            [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                            [doff, i64, [sar, ['val->i64', doff_v], 3]],
                            [roff, i64, [sar, ['val->i64', roff_v], 3]],
                            [poff, i64, [sar, ['val->i64', poff_v], 3]],
                            [rb, i64, [sar, ['val->i64', rb_v], 3]]
                        ],
                        [
                            'if',
                            ['and', ['==', flt, 10], ['==', bpp, 11]],
                            [
                                tailcall,
                                "rt_mut_bytes_color_strip420",
                                dst,
                                dbase,
                                dlen,
                                doff,
                                rbase,
                                rlen,
                                roff,
                                pbase,
                                plen,
                                poff,
                                rb
                            ]
                        ],
                        [
                            'if',
                            ['and', ['==', flt, 10], ['==', bpp, 15]],
                            [
                                tailcall,
                                "rt_mut_bytes_vp8_fancy_strip",
                                dst,
                                dbase,
                                dlen,
                                doff,
                                rbase,
                                rlen,
                                roff,
                                pbase,
                                plen,
                                poff,
                                rb
                            ]
                        ],
                        [
                            'if',
                            ['or', ['<', rb, 0], ['u>', doff, dlen], ['u>', roff, rlen], ['u>', poff, plen]],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        [
                            'let',
                            [[dreq, i64, 0], [rreq, i64, 0], [preq, i64, 0]],
                            [
                                'if',
                                ['==', flt, 9],
                                [
                                    progn,
                                    ['if', ['and', ['!=', bpp, 3], ['!=', bpp, 4], ['!=', bpp, 5]], [tailcall, "rt_prim_oob_val"]],
                                    [
                                        'let',
                                        [[db, i64, ['if', ['==', bpp, 3], 3, 4]]],
                                        [
                                            'if',
                                            [
                                                'or',
                                                ['u>', rb, [udiv, ['-', dlen, doff], db]],
                                                ['u>', rb, ['-', rlen, roff]],
                                                ['u>', rb, [shr, ['-', plen, poff], 1]]
                                            ],
                                            [tailcall, "rt_prim_oob_val"]
                                        ],
                                        ['set!', dreq, ['*', rb, db]],
                                        ['set!', rreq, rb],
                                        ['set!', preq, [shl, rb, 1]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', flt, 10],
                                    [
                                        progn,
                                        ['if', ['and', ['!=', bpp, 3], ['!=', bpp, 4], ['!=', bpp, 5]], [tailcall, "rt_prim_oob_val"]],
                                        [
                                            'let',
                                            [[cw, i64, [shr, ['+', rb, 1], 1]], [db, i64, ['if', ['==', bpp, 3], 3, 4]]],
                                            [
                                                'if',
                                                [
                                                    'or',
                                                    ['u>', rb, [udiv, ['-', dlen, doff], db]],
                                                    ['u>', rb, ['-', rlen, roff]],
                                                    ['u>', cw, [shr, ['-', plen, poff], 2]]
                                                ],
                                                [tailcall, "rt_prim_oob_val"]
                                            ],
                                            ['set!', dreq, ['*', rb, db]],
                                            ['set!', rreq, rb],
                                            ['set!', preq, [shl, cw, 2]]
                                        ]
                                    ],
                                    [
                                        'if',
                                        ['==', flt, 11],
                                        [
                                            progn,
                                            ['if', ['!=', bpp, 3], [tailcall, "rt_prim_oob_val"]],
                                            [
                                                'let',
                                                [[w2, i64, [shr, rb, 1]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['u>', rb, [udiv, ['-', rlen, roff], 3]],
                                                        ['u>', rb, [udiv, ['-', plen, poff], 3]],
                                                        ['u>', ['+', [shl, rb, 1], [shl, w2, 1]], ['-', dlen, doff]]
                                                    ],
                                                    [tailcall, "rt_prim_oob_val"]
                                                ],
                                                ['set!', dreq, ['+', [shl, rb, 1], [shl, w2, 1]]],
                                                ['set!', rreq, ['*', rb, 3]],
                                                ['set!', preq, ['*', rb, 3]]
                                            ]
                                        ],
                                        [tailcall, "rt_prim_oob_val"]
                                    ]
                                ]
                            ],
                            ['if', ['==', rb, 0], [ret, dst]],
                            [
                                'let',
                                [
                                    [dp, i64, ['+', dbase, doff]],
                                    [rp, i64, ['+', rbase, roff]],
                                    [pp, i64, ['+', pbase, poff]],
                                    [done, i64, 0]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['if', ['u<', dp, rp], ['u<', ['-', rp, dp], dreq], ['u<', ['-', dp, rp], rreq]],
                                        ['if', ['u<', dp, pp], ['u<', ['-', pp, dp], dreq], ['u<', ['-', dp, pp], preq]]
                                    ],
                                    [tailcall, "rt_prim_oob_val"]
                                ],
                                [
                                    impl,
                                    [wasm32, [progn]],
                                    [windows, [progn]],
                                    [aarch64, [progn]],
                                    [
                                        portable,
                                        [
                                            'let',
                                            [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                            [
                                                'if',
                                                ['!=', ['and', fl, 4], 0],
                                                [
                                                    'let*',
                                                    [
                                                        [fbm, i64, ['or', flt, ['or', [shl, bpp, 4], 512]]],
                                                        [hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp, rp, pp, rb]]
                                                    ],
                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'if',
                                    ['and', ['==', flt, 10], ['>', done, 0]],
                                    [
                                        'let',
                                        [[d2, i64, ['if', ['>', ['+', done, 2], rb], ['-', rb, 2], done]]],
                                        ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, 0, 2],
                                        [
                                            'if',
                                            ['<', ['+', d2, 2], rb],
                                            ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, ['+', d2, 2], rb]
                                        ]
                                    ],
                                    ['if', ['<', done, rb], ['call-void', "rt_w1r5_color_sw", flt, bpp, dp, rp, pp, rb, done, rb]]
                                ],
                                [ret, dst]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Zero-copy PNG row unfilter (`flt` 0..6) directly into `mut-bytes` (`prev` may alias non-overlapping row of `dst`).
% local
xa_air_rt_w1f_mb_png_unfilter_routine() ->
    [
        routine,
        "rt_mut_bytes_png_unfilter",
        [
            [flt_v, val],
            [bpp_v, val],
            [dst, val],
            [doff_v, val],
            [raw, val],
            [roff_v, val],
            [prev, val],
            [poff_v, val],
            [rb_v, val]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            ['!=', ['and', ['or', ['val->i64', flt_v], ['val->i64', bpp_v]], 7], 0],
            [tailcall, "rt_w1d_err_not_num_val"]
        ],
        [
            'if',
            [
                '!=',
                [
                    'and',
                    [
                        'or',
                        ['val->i64', doff_v],
                        ['or', ['val->i64', roff_v], ['or', ['val->i64', poff_v], ['val->i64', rb_v]]]
                    ],
                    7
                ],
                0
            ],
            [tailcall, "rt_prim_oob_val"]
        ],
        [
            'let-mv',
            [[dbase, i64], [dlen, i64]],
            [call, "rt_mut_bytes_resolve", dst],
            [
                'let-mv',
                [[rbase, i64], [rlen, i64]],
                [call, "rt_mut_bytes_src_resolve", raw],
                [
                    'let-mv',
                    [[pbase, i64], [plen, i64]],
                    [call, "rt_mut_bytes_src_resolve", prev],
                    [
                        'let*',
                        [
                            [flt, i64, [sar, ['val->i64', flt_v], 3]],
                            [bpp, i64, [sar, ['val->i64', bpp_v], 3]],
                            [doff, i64, [sar, ['val->i64', doff_v], 3]],
                            [roff, i64, [sar, ['val->i64', roff_v], 3]],
                            [poff, i64, [sar, ['val->i64', poff_v], 3]],
                            [rb, i64, [sar, ['val->i64', rb_v], 3]],
                            [
                                bpp_ok,
                                i64,
                                [
                                    'if',
                                    [
                                        'or',
                                        ['==', bpp, 1],
                                        ['==', bpp, 2],
                                        ['==', bpp, 3],
                                        ['==', bpp, 4],
                                        ['==', bpp, 6],
                                        ['==', bpp, 8]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [uprev, i64, ['if', ['and', ['>=', flt, 2], ['<=', flt, 4]], 1, 0]]
                        ],
                        [
                            'if',
                            [
                                'or',
                                ['u>', flt, 6],
                                ['==', bpp_ok, 0],
                                ['u>', doff, dlen],
                                ['u>', rb, ['-', dlen, doff]],
                                ['u>', roff, rlen],
                                ['u>', rb, ['-', rlen, roff]],
                                ['u>', poff, plen],
                                ['and', ['!=', uprev, 0], ['u>', rb, ['-', plen, poff]]]
                            ],
                            [tailcall, "rt_prim_oob_val"]
                        ],
                        ['if', ['==', rb, 0], [ret, dst]],
                        [
                            'let',
                            [
                                [dp, i64, ['+', dbase, doff]],
                                [rp, i64, ['+', rbase, roff]],
                                [pp, i64, ['+', pbase, poff]],
                                [done, i64, 0]
                            ],
                            [
                                'if',
                                [
                                    'or',
                                    [
                                        'and',
                                        ['!=', uprev, 0],
                                        ['if', ['u<', dp, pp], ['u<', ['-', pp, dp], rb], ['u<', ['-', dp, pp], rb]]
                                    ],
                                    [
                                        'and',
                                        ['!=', dp, rp],
                                        ['if', ['u<', dp, rp], ['u<', ['-', rp, dp], rb], ['u<', ['-', dp, rp], rb]]
                                    ]
                                ],
                                [tailcall, "rt_prim_oob_val"]
                            ],
                            [
                                'if',
                                ['==', flt, 0],
                                [
                                    'if',
                                    ['==', dp, rp],
                                    ['set!', done, rb],
                                    [
                                        'if',
                                        ['or', ['u<=', ['+', dp, rb], rp], ['u<=', ['+', rp, rb], dp]],
                                        [progn, [memcpy, ['i64->ptr', dp], ['i64->ptr', rp], rb], ['set!', done, rb]]
                                    ]
                                ],
                                [
                                    'let*',
                                    [
                                        [disj, i64, ['if', ['or', ['u<=', ['+', dp, rb], rp], ['u<=', ['+', rp, rb], dp]], 4096, 0]],
                                        [fb, i64, ['or', flt, ['or', [shl, bpp, 4], disj]]]
                                    ],
                                    [
                                        impl,
                                        [
                                            wasm32,
                                            [
                                                'if',
                                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 1], 0],
                                                [
                                                    'let',
                                                    [[hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, 256], dp, rp, pp, rb]]],
                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                ]
                                            ]
                                        ],
                                        [windows, [progn]],
                                        [
                                            aarch64,
                                            [
                                                'if',
                                                ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0],
                                                [
                                                    'let',
                                                    [[hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, 256], dp, rp, pp, rb]]],
                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                ]
                                            ]
                                        ],
                                        [
                                            portable,
                                            [
                                                'let',
                                                [[fl, i64, [call, "rt_w1f_media_hw_flags"]]],
                                                [
                                                    'if',
                                                    ['!=', ['and', fl, 12], 0],
                                                    [
                                                        'let*',
                                                        [
                                                            [hm, i64, ['if', ['!=', ['and', fl, 4], 0], 2, 1]],
                                                            [hd, i64, [call, "rt_r5_png_unfilter_hw", ['or', fb, [shl, hm, 8]], dp, rp, pp, rb]]
                                                        ],
                                                        ['if', ['>', hd, 0], ['set!', done, hd]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            ['if', ['<', done, rb], ['call-void', "rt_w1r5_png_unfilter_sw", flt, bpp, dp, rp, pp, rb, done]],
                            [ret, dst]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Whole-frame zero-copy strided planar I420 -> RGBA32 (mode 0, VP8 fancy) or RGB24 (mode 1, JPEG fancy) into `mut-bytes`.
%% yost = y_off | (y_stride << 30), uost = u_off | (uv_stride << 30), vods = v_off | (dst_stride << 30),
%% whm = w | (h << 16) | (mode << 32). Zero sub/pack copies, zero GC alloc, full NEON st4/st3 + AVX2 + SW parity!
% local
xa_air_rt_w1f_mb_yuv420_routine() ->
    [
        routine,
        "rt_mut_bytes_yuv420_to_rgba",
        [
            [dst, val],
            [doff_v, val],
            [y_v, val],
            [u_v, val],
            [v_v, val],
            [yost_v, val],
            [uost_v, val],
            [vods_v, val],
            [whm_v, val]
        ],
        '->',
        [val],
        [attrs, noguard],
        [
            'if',
            [
                '!=',
                [
                    'and',
                    [
                        'or',
                        ['val->i64', doff_v],
                        [
                            'or',
                            ['val->i64', yost_v],
                            ['or', ['val->i64', uost_v], ['or', ['val->i64', vods_v], ['val->i64', whm_v]]]
                        ]
                    ],
                    7
                ],
                0
            ],
            [tailcall, "rt_prim_oob_val"]
        ],
        [
            'let*',
            [
                [doff, i64, [sar, ['val->i64', doff_v], 3]],
                [yost, i64, [sar, ['val->i64', yost_v], 3]],
                [uost, i64, [sar, ['val->i64', uost_v], 3]],
                [vods, i64, [sar, ['val->i64', vods_v], 3]],
                [whm, i64, [sar, ['val->i64', whm_v], 3]],
                [w, i64, ['and', whm, 65535]],
                [h, i64, ['and', [shr, whm, 16], 65535]],
                [mode, i64, [shr, whm, 32]],
                [yoff, i64, ['and', yost, 1073741823]],
                [yst0, i64, [shr, yost, 30]],
                [uoff, i64, ['and', uost, 1073741823]],
                [uvst0, i64, [shr, uost, 30]],
                [voff, i64, ['and', vods, 1073741823]],
                [dst_st0, i64, [shr, vods, 30]]
            ],
            [
                'if',
                [
                    'or',
                    ['<', doff, 0],
                    ['<', yost, 0],
                    ['<', uost, 0],
                    ['<', vods, 0],
                    ['<', whm, 0],
                    ['u>', mode, 1],
                    ['<', w, 1],
                    ['>', w, 16384],
                    ['<', h, 1],
                    ['>', h, 16384]
                ],
                [tailcall, "rt_prim_oob_val"]
            ],
            [
                'let*',
                [
                    [dbpp, i64, ['if', ['==', mode, 0], 4, 3]],
                    [cw, i64, [shr, ['+', w, 1], 1]],
                    [ch, i64, [shr, ['+', h, 1], 1]],
                    [yst, i64, ['if', ['==', yst0, 0], w, yst0]],
                    [uvst, i64, ['if', ['==', uvst0, 0], cw, uvst0]],
                    [dst_st, i64, ['if', ['==', dst_st0, 0], ['*', w, dbpp], dst_st0]]
                ],
                [
                    'if',
                    [
                        'or',
                        ['<', yst, w],
                        ['>', yst, 65536],
                        ['<', uvst, cw],
                        ['>', uvst, 32768],
                        ['<', dst_st, ['*', w, dbpp]],
                        ['>', dst_st, 262144]
                    ],
                    [tailcall, "rt_prim_oob_val"]
                ],
                [
                    'let-mv',
                    [[dbase, i64], [dlen, i64]],
                    [call, "rt_mut_bytes_resolve", dst],
                    [
                        'let-mv',
                        [[ybase, i64], [ylen, i64]],
                        [call, "rt_mut_bytes_src_resolve", y_v],
                        [
                            'let-mv',
                            [[ubase, i64], [ulen, i64]],
                            [call, "rt_mut_bytes_src_resolve", u_v],
                            [
                                'let-mv',
                                [[vbase, i64], [vlen, i64]],
                                [call, "rt_mut_bytes_src_resolve", v_v],
                                [
                                    'let*',
                                    [
                                        [dreq, i64, ['+', ['*', ['-', h, 1], dst_st], ['*', w, dbpp]]],
                                        [yreq, i64, ['+', ['*', ['-', h, 1], yst], w]],
                                        [uvreq, i64, ['+', ['*', ['-', ch, 1], uvst], cw]],
                                        [dp, i64, ['+', dbase, doff]],
                                        [yp, i64, ['+', ybase, yoff]],
                                        [up, i64, ['+', ubase, uoff]],
                                        [vp, i64, ['+', vbase, voff]]
                                    ],
                                    [
                                        'if',
                                        [
                                            'or',
                                            ['u>', doff, dlen],
                                            ['u>', dreq, ['-', dlen, doff]],
                                            ['u>', yoff, ylen],
                                            ['u>', yreq, ['-', ylen, yoff]],
                                            ['u>', uoff, ulen],
                                            ['u>', uvreq, ['-', ulen, uoff]],
                                            ['u>', voff, vlen],
                                            ['u>', uvreq, ['-', vlen, voff]],
                                            ['if', ['u<', dp, yp], ['u<', ['-', yp, dp], dreq], ['u<', ['-', dp, yp], yreq]],
                                            ['if', ['u<', dp, up], ['u<', ['-', up, dp], dreq], ['u<', ['-', dp, up], uvreq]],
                                            ['if', ['u<', dp, vp], ['u<', ['-', vp, dp], dreq], ['u<', ['-', dp, vp], uvreq]]
                                        ],
                                        [tailcall, "rt_prim_oob_val"]
                                    ],
                                    [
                                        'let',
                                        [
                                            [ptrs, ptr, [alloca, 32]],
                                            [use_hw, i64, 0],
                                            [
                                                fbm,
                                                i64,
                                                [
                                                    'if',
                                                    ['==', mode, 0],
                                                    ['or', 10, ['or', [shl, 14, 4], 512]],
                                                    ['or', 10, ['or', [shl, 12, 4], 512]]
                                                ]
                                            ],
                                            [r, i64, 0]
                                        ],
                                        [
                                            impl,
                                            [wasm32, [progn]],
                                            [windows, [progn]],
                                            [aarch64, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_hw, 1]]],
                                            [portable, ['if', ['!=', ['and', [call, "rt_w1f_media_hw_flags"], 4], 0], ['set!', use_hw, 1]]]
                                        ],
                                        [
                                            while,
                                            ['<', r, h],
                                            [
                                                'let*',
                                                [
                                                    [cy, i64, [shr, r, 1]],
                                                    [
                                                        cy1,
                                                        i64,
                                                        [
                                                            'if',
                                                            ['==', ['and', r, 1], 0],
                                                            ['if', ['>', cy, 0], ['-', cy, 1], 0],
                                                            ['if', ['<', ['+', cy, 1], ch], ['+', cy, 1], cy]
                                                        ]
                                                    ],
                                                    [dp_r, i64, ['+', dp, ['*', r, dst_st]]],
                                                    [yp_r, i64, ['+', yp, ['*', r, yst]]],
                                                    [u0p, i64, ['+', up, ['*', cy, uvst]]],
                                                    [u1p, i64, ['+', up, ['*', cy1, uvst]]],
                                                    [v0p, i64, ['+', vp, ['*', cy, uvst]]],
                                                    [v1p, i64, ['+', vp, ['*', cy1, uvst]]],
                                                    [done, i64, 0]
                                                ],
                                                [
                                                    'if',
                                                    ['==', use_hw, 1],
                                                    [
                                                        progn,
                                                        [store, i64, ptrs, 0, u0p],
                                                        [store, i64, ptrs, 8, u1p],
                                                        [store, i64, ptrs, 16, v0p],
                                                        [store, i64, ptrs, 24, v1p],
                                                        [
                                                            impl,
                                                            [wasm32, [progn]],
                                                            [windows, [progn]],
                                                            [
                                                                aarch64,
                                                                [
                                                                    'let',
                                                                    [[hd, i64, [call, "rt_r5_color_hw", fbm, dp_r, yp_r, ['ptr->i64', ptrs], w]]],
                                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                                ]
                                                            ],
                                                            [
                                                                portable,
                                                                [
                                                                    'let',
                                                                    [[hd, i64, [call, "rt_r5_png_unfilter_hw", fbm, dp_r, yp_r, ['ptr->i64', ptrs], w]]],
                                                                    ['if', ['>', hd, 0], ['set!', done, hd]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'if',
                                                    ['>', done, 0],
                                                    [
                                                        'let',
                                                        [[d2, i64, ['if', ['>', ['+', done, 2], w], ['-', w, 2], done]]],
                                                        [
                                                            'if',
                                                            ['==', mode, 0],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, 0, 2, 0],
                                                                [
                                                                    'if',
                                                                    ['<', ['+', d2, 2], w],
                                                                    ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, ['+', d2, 2], w, 0]
                                                                ]
                                                            ],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, 0, 2],
                                                                [
                                                                    'if',
                                                                    ['<', ['+', d2, 2], w],
                                                                    ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, ['+', d2, 2], w]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        'if',
                                                        ['==', mode, 0],
                                                        ['call-void', "rt_w1r5_vp8_fancy_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, 0, w, 0],
                                                        ['call-void', "rt_w1r5_color420_dir_sw", dp_r, yp_r, u0p, u1p, v0p, v1p, w, 0, w]
                                                    ]
                                                ]
                                            ],
                                            ['set!', r, ['+', r, 1]]
                                        ],
                                        [ret, dst]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Assembles all fd I/O, CRC32C, IEEE CRC-32, Adler-32, u8-vec word/copy/fill, and R4 byte-lane routines into one flat list.
xa_air_rt_w1f_routines() ->
    ([
    xa_air_rt_w1f_open_flags_routine(),
    xa_air_rt_w1f_fd_open_routine(),
    xa_air_rt_w1f_fd_close_routine(),
    xa_air_rt_w1f_fd_size_routine(),
    xa_air_rt_w1f_fd_pread_routine(),
    xa_air_rt_w1f_fd_pwrite_routine(),
    xa_air_rt_w1f_fd_write_append_routine(),
    xa_air_rt_w1f_fd_pread_u8_routine(),
    xa_air_rt_w1f_fd_pwrite_u8_routine(),
    xa_air_rt_w1f_fd_fdatasync_routine(),
    xa_air_rt_w1f_fd_ftruncate_routine(),
    xa_air_rt_w1f_fd_fsync_dir_routine(),
    xa_air_rt_w1f_fd_flock_routine(),
    xa_air_rt_w1f_fallocate_routine(),
    xa_air_rt_w1f_fd_fallocate_routine(),
    xa_air_rt_w1f_fd_fallocate_keep_routine(),
    xa_air_rt_w1f_crc32c_sw_routine(),
    xa_air_rt_w1f_crc32c_raw_routine(),
    xa_air_rt_w1f_crc32c_u8_vec_routine(),
    xa_air_rt_w1f_crc32c_str_routine(),
    xa_air_rt_w1f_media_hw_probe_routine(),
    xa_air_rt_w1f_crc32_ieee_hw_routine(),
    xa_air_rt_w1f_adler32_hw_routine(),
    xa_air_rt_w1f_media_hw_flags_routine(),
    xa_air_rt_w1f_crc32_ieee_sw_routine(),
    xa_air_rt_w1f_crc32_ieee_raw_slow_routine(),
    xa_air_rt_w1f_crc32_ieee_raw_routine(),
    xa_air_rt_w1f_crc32_ieee_sb_routine(),
    xa_air_rt_w1f_crc32_ieee_u8_vec_routine(),
    xa_air_rt_w1f_crc32_ieee_str_routine(),
    xa_air_rt_w1f_adler32_sw_routine(),
    xa_air_rt_w1f_adler32_raw_routine(),
    xa_air_rt_w1f_adler32_update_routine(),
    xa_air_rt_w1f_adler32_combine_routine(),
    xa_air_rt_w1f_u8_vec_u16_at_routine(),
    xa_air_rt_w1f_u8_vec_u32_at_routine(),
    xa_air_rt_w1f_u8_vec_u56_at_routine(),
    xa_air_rt_w1f_u8_set_word_routine(),
    xa_air_rt_w1f_u8_vec_set_u16_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u16_routine(),
    xa_air_rt_w1f_u8_vec_set_u32_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u32_routine(),
    xa_air_rt_w1f_u8_vec_set_u56_routine(),
    xa_air_rt_w1f_fbip_u8_vec_set_u56_routine(),
    xa_air_rt_w1f_u8_copy_avx_routine(),
    xa_air_rt_w1f_u8_copy_avx_ret_routine(),
    xa_air_rt_w1f_u8_copy_short_routine(),
    xa_air_rt_w1f_blit2d_rows_avx_routine(),
    xa_air_rt_w1f_u8_fill_avx_routine(),
    xa_air_rt_w1f_u8_copy_overlap_routine(),
    xa_air_rt_w1f_u8_copy_slow_routine(),
    xa_air_rt_w1f_u8_vec_copy_routine(),
    xa_air_rt_w1f_fbip_u8_vec_copy_routine(),
    xa_air_rt_w1f_u8_fill_routine(),
    xa_air_rt_w1f_u8_vec_fill_routine(),
    xa_air_rt_w1f_fbip_u8_vec_fill_routine(),
    xa_air_rt_w1f_u8_eq_range_sb_routine(),
    xa_air_rt_w1f_u8_vec_eq_range_routine(),
    xa_air_rt_w1f_clone_u8v_routine(),
    xa_air_rt_w1f_clone_i32v_routine(),
    xa_air_rt_w1f_u8_byte_op_sw_routine(),
    xa_air_rt_w1f_u8_byte_op_routine(),
    xa_air_rt_w1f_u8_lut256_routine(),
    xa_air_rt_w1f_u8_swizzle4_sw_routine(),
    xa_air_rt_w1f_u8_swizzle4_routine(),
    xa_air_rt_w1f_mb_swizzle4_routine(),
    xa_air_rt_w1f_mb_vp8_fancy_routine(),
    xa_air_rt_w1f_mb_strip420_routine(),
    xa_air_rt_w1f_mb_color_conv_routine(),
    xa_air_rt_w1f_mb_png_unfilter_routine(),
    xa_air_rt_w1f_mb_yuv420_routine(),
    xa_air_rt_w1f_u8_deinterleave_routine(),
    xa_air_rt_w1f_u8_interleave_routine(),
    xa_air_rt_w1f_u8_macc_sw_routine(),
    xa_air_rt_w1f_u8_macc_lane_chk_routine(),
    xa_air_rt_w1f_u8_macc_routine(),
    xa_air_rt_w1f_resample_h_sw_routine(),
    xa_air_rt_w1f_resample_h_chk_routine(),
    xa_air_rt_w1f_resample_h_routine(),
    xa_air_rt_w1f_resample_v16_sw_routine(),
    xa_air_rt_w1f_resample_v16_chk_routine(),
    xa_air_rt_w1f_resample_v16_routine()
] ++ (xa_air_rt_w1f_r4_hw_stubs() ++ (xa_air_rt_w1f_u8_interleave_sw_routines() ++ (xa_air_rt_w1f_r4_entries() ++ xa_air_rt_w1r5_routines())))).

%% Alien semantics helpers

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

