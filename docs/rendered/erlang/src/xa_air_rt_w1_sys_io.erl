% [Alien pure view (erlang) | 30 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_w1s_os_io_routines/0, xa_air_rt_w1s_unix_routines/0]).

%% Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form.
% local
xa_air_rt_w1s_rt_b_sys_exec_piece_1() ->
    [
        ['call-void', "rt_w1s_chk_cap", 16],
        [
            'if',
            ['!=', ['and', ['val->i64', stdin_str], 7], 2],
            [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
        ],
        [
            'if',
            ['!=', ['and', ['val->i64', argv], 7], 1],
            [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
        ]
    ].

%% Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC.
% local
xa_air_rt_w1s_rt_b_sys_exec_piece_2() ->
    [
        [
            'let*',
            [
                [av_stk, i64, ['ptr->i64', [alloca, 2064]]],
                [av_buf, i64, [call, "rt_w1s_argv_build", argv, av_stk]]
            ],
            xa_air_rt_w1s_rt_b_sys_exec_pipes_form()
        ]
    ].

%% `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`.
% local
xa_air_rt_w1s_rt_b_sys_exec_pipes_form() ->
    [
        'let*',
        [
            [p1, i64, ['ptr->i64', [alloca, 8]]],
            [p2, i64, ['ptr->i64', [alloca, 8]]],
            [p3, i64, ['ptr->i64', [alloca, 8]]],
            [r1, i64, [sys, pipe2, p1, 524288]]
        ],
        ['if', ['<', r1, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
        [
            'let',
            [[r2, i64, [sys, pipe2, p2, 524288]]],
            [
                'if',
                ['<', r2, 0],
                [
                    progn,
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]],
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]],
                    ['call-void', "rt_w1s_io_err"],
                    [ret, [nil]]
                ]
            ]
        ],
        [
            'let',
            [[r3, i64, [sys, pipe2, p3, 524288]]],
            [
                'if',
                ['<', r3, 0],
                [
                    progn,
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]],
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]],
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p2], 0]]],
                    ['sys-void', close, [sext, i64, [load, i32, ['i64->ptr', p2], 4]]],
                    ['call-void', "rt_w1s_io_err"],
                    [ret, [nil]]
                ]
            ]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_fd_form()
    ].

%% `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`.
% local
xa_air_rt_w1s_rt_b_sys_exec_fd_form() ->
    [
        'let*',
        [
            [in_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 0]]],
            [in_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p1], 4]]],
            [out_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p2], 0]]],
            [out_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p2], 4]]],
            [err_rd, i64, [sext, i64, [load, i32, ['i64->ptr', p3], 0]]],
            [err_wr, i64, [sext, i64, [load, i32, ['i64->ptr', p3], 4]]],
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
                        [load, i64, ['i64->ptr', ['sym-addr', "rt_cli_envp"]], 0],
                        in_rd,
                        out_wr,
                        err_wr
                    ]
                ],
                [
                    'if',
                    ['!=', [call, "rt_w1s_exec_fail_p", pid], 0],
                    [
                        'let*',
                        [
                            [mb, i64, ['ptr->i64', [alloca, 4608]]],
                            [ml, i64, [call, "rt_w1s_exec_fail_text", mb, 4608, [load, i64, ['i64->ptr', av_buf], 0]]]
                        ],
                        ['sys-void', close, in_rd],
                        ['sys-void', close, in_wr],
                        ['sys-void', close, out_rd],
                        ['sys-void', close, out_wr],
                        ['sys-void', close, err_rd],
                        ['sys-void', close, err_wr],
                        [
                            'let*',
                            [
                                [err_s, val, [call, "rt_w1s_str_from_buf", mb, ml]],
                                [l1, val, [call, "rt_b_cons", err_s, [nil]]],
                                [l2, val, [call, "rt_b_cons", [data, "rt_d_empty"], l1]]
                            ],
                            [ret, [call, "rt_b_cons", ['fix-word', [shl, 127, 3]], l2]]
                        ]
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
                ['sys-void', close, err_rd],
                ['sys-void', close, err_wr],
                ['call-void', "rt_w1s_io_err"],
                [ret, [nil]]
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
                [
                    'if',
                    ['==', in_rd, 0],
                    ['sys-void', fcntl, 0, 2, 0],
                    [while, ['==', [sys, dup3, in_rd, 0, 0], -4], ['set!', in_rd, in_rd]]
                ],
                [
                    'if',
                    ['==', out_wr, 1],
                    ['sys-void', fcntl, 1, 2, 0],
                    [while, ['==', [sys, dup3, out_wr, 1, 0], -4], ['set!', out_wr, out_wr]]
                ],
                [
                    'if',
                    ['==', err_wr, 2],
                    ['sys-void', fcntl, 2, 2, 0],
                    [while, ['==', [sys, dup3, err_wr, 2, 0], -4], ['set!', err_wr, err_wr]]
                ],
                ['call-void', "rt_w1s_close_gt2", in_rd],
                ['call-void', "rt_w1s_close_gt2", in_wr],
                ['call-void', "rt_w1s_close_gt2", out_rd],
                ['call-void', "rt_w1s_close_gt2", out_wr],
                ['call-void', "rt_w1s_close_gt2", err_rd],
                ['call-void', "rt_w1s_close_gt2", err_wr],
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
                                ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_usrbin"], cmd0, pbuf, av_buf, envp],
                                ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_bin"], cmd0, pbuf, av_buf, envp],
                                ['call-void', "rt_w1s_exec_try_pfx", [data, "rt_d_w1s_usrlocbin"], cmd0, pbuf, av_buf, envp]
                            ]
                        ]
                    ],
                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_sexec_pre"]],
                    ['call-void', "rt_write_all", 2, cmd0, clen],
                    [
                        'if',
                        ['!=', has_slash, 0],
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_sexec_post2"]],
                        ['call-void', "rt_write_cstr", 2, [data, "rt_d_w1s_sexec_post"]]
                    ],
                    ['call-void', "rt_write_cstr", 2, [data, "rt_d_nl"]],
                    ['sys-void', exit_group, 127]
                ]
            ]
        ],
        ['sys-void', close, in_rd],
        ['sys-void', close, out_wr],
        ['sys-void', close, err_wr],
        xa_air_rt_w1s_rt_b_sys_exec_parent_state_form()
    ].

%% `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`.
% local
xa_air_rt_w1s_rt_b_sys_exec_parent_state_form() ->
    [
        'let*',
        [
            [sobj0, i64, ['-', ['val->i64', stdin_str], 2]],
            [sin_len, i64, [load, i64, ['i64->ptr', sobj0], 8]],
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
            [pfd, i64, ['ptr->i64', [alloca, 24]]],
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
            xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form()
        ],
        ['if', ['!=', in_open, 0], ['sys-void', close, in_wr]],
        ['if', ['!=', out_open, 0], ['sys-void', close, out_rd]],
        ['if', ['!=', err_open, 0], ['sys-void', close, err_rd]],
        [
            'if',
            ['<', grow_rc, 0],
            [
                progn,
                ['sys-void', kill, pid, 9],
                [while, ['==', [sys, wait4, pid, wst, 0, 0], -4], ['set!', grow_rc, grow_rc]],
                ['if', ['>', out_buf, 0], ['sys-void', munmap, out_buf, out_cap]],
                ['if', ['>', err_buf, 0], ['sys-void', munmap, err_buf, err_cap]],
                ['if', ['==', grow_rc, -2], ['call-void', "rt_w1s_fatal_sb_mem"], ['call-void', "rt_w1s_io_err"]],
                [ret, [nil]]
            ]
        ],
        [store, i64, ['i64->ptr', wst], 0, 0],
        [while, ['==', [sys, wait4, pid, wst, 0, 0], -4], ['set!', pid, pid]],
        xa_air_rt_w1s_rt_b_sys_exec_result_form()
    ].

%% `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure.
% local
xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form() ->
    [
        while,
        ['!=', ['or', out_open, err_open, in_open], 0],
        [store, i32, ['i64->ptr', pfd], 0, [trunc, i32, ['if', ['!=', out_open, 0], out_rd, -1]]],
        [store, i16, ['i64->ptr', pfd], 4, [trunc, i16, ['if', ['!=', out_open, 0], 1, 0]]],
        [store, i16, ['i64->ptr', pfd], 6, [trunc, i16, 0]],
        [store, i32, ['i64->ptr', pfd], 8, [trunc, i32, ['if', ['!=', err_open, 0], err_rd, -1]]],
        [store, i16, ['i64->ptr', pfd], 12, [trunc, i16, ['if', ['!=', err_open, 0], 1, 0]]],
        [store, i16, ['i64->ptr', pfd], 14, [trunc, i16, 0]],
        [store, i32, ['i64->ptr', pfd], 16, [trunc, i32, ['if', ['!=', in_open, 0], in_wr, -1]]],
        [store, i16, ['i64->ptr', pfd], 20, [trunc, i16, ['if', ['!=', in_open, 0], 4, 0]]],
        [store, i16, ['i64->ptr', pfd], 22, [trunc, i16, 0]],
        [
            'let',
            [[prc, i64, [sys, ppoll, pfd, 3, 0, 0, 8]]],
            ['if', ['==', prc, -4], [continue]],
            ['if', ['<', prc, 0], [break]],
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
                            [[wrc, i64, [sys, write, in_wr, ['+', ['-', ['val->i64', stdin_str], 2], 16, sin_off], rem_in]]],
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
                            [[nb, i64, [call, "rt_w1s_grow_buf", out_buf, out_used, out_cap, err_cap]]],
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
                            [[nb, i64, [call, "rt_w1s_grow_buf", err_buf, err_used, err_cap, out_cap]]],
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
    ].

%% `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`.
% local
xa_air_rt_w1s_rt_b_sys_exec_result_form() ->
    [
        'let*',
        [
            [status, i64, ['and', [sext, i64, [load, i32, ['i64->ptr', wst], 0]], 65535]],
            [sig, i64, ['and', status, 127]],
            [code, i64, ['if', ['==', sig, 0], ['and', [shr, status, 8], 255], ['-', 0, sig]]]
        ],
        [
            'if',
            ['or', ['u>', out_used, 536870880], ['u>', err_used, 536870880]],
            [
                progn,
                ['if', ['>', out_buf, 0], ['sys-void', munmap, out_buf, out_cap]],
                ['if', ['>', err_buf, 0], ['sys-void', munmap, err_buf, err_cap]],
                ['call-void', "rt_prim_oob"],
                [ret, [nil]]
            ]
        ],
        [
            'if',
            ['==', ['tc-load', sandbox], 2],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [need, i64, ['+', out_used, err_used, 256]],
                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                ],
                [
                    'if',
                    ['or', ['u>', used_sb, mlft], ['u>', need, ['-', mlft, used_sb]]],
                    [
                        progn,
                        ['if', ['>', out_buf, 0], ['sys-void', munmap, out_buf, out_cap]],
                        ['if', ['>', err_buf, 0], ['sys-void', munmap, err_buf, err_cap]],
                        ['call-void', "rt_w1s_fatal_sb_mem"],
                        [ret, [nil]]
                    ]
                ]
            ]
        ],
        [
            'let',
            [[tc, i64, ['tc-load', base]]],
            [
                'if',
                ['and', ['==', err_used, 0], ['>', err_buf, 0]],
                [progn, ['sys-void', munmap, err_buf, err_cap], ['set!', err_buf, 0]]
            ],
            [
                'if',
                ['>', out_buf, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, out_buf],
                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, out_cap]
                ]
            ],
            [
                'if',
                ['>', err_buf, 0],
                [
                    progn,
                    [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, err_buf],
                    [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, err_cap]
                ]
            ],
            [
                'let',
                [[out_s, val, [call, "rt_w1s_str_from_buf", out_buf, out_used]]],
                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                ['if', ['>', out_buf, 0], ['sys-void', munmap, out_buf, out_cap]],
                [
                    'let',
                    [
                        [
                            err_s,
                            val,
                            ['if', ['==', err_used, 0], [data, "rt_d_empty"], [call, "rt_w1s_str_from_buf", err_buf, err_used]]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 65504]], 0, 0],
                    [store, i64, ['i64->ptr', ['+', tc, 65512]], 0, 0],
                    ['if', ['>', err_buf, 0], ['sys-void', munmap, err_buf, err_cap]],
                    [
                        'let*',
                        [[l1, val, [call, "rt_b_cons", err_s, [nil]]], [l2, val, [call, "rt_b_cons", out_s, l1]]],
                        [tailcall, "rt_b_cons", ['fix-word', [shl, code, 3]], l2]
                    ]
                ]
            ]
        ]
    ].

%% Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
% local
xa_air_rt_w1s_rt_b_sys_exec_form() ->
    append(
        [routine, "rt_b_sys_exec", [[argv, val], [stdin_str, val]], '->', [val]],
        xa_air_rt_w1s_rt_b_sys_exec_piece_1(),
        xa_air_rt_w1s_rt_b_sys_exec_piece_2()
    ).

%% Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines.
% local
xa_air_rt_w1s_os_io_routines_part_01() ->
    [
        [
            routine,
            "rt_w1s_io_err",
            nil,
            '->',
            nil,
            [attrs, noguard, noreturn],
            [tailcall, "rt_fatal_str", [data, "rt_d_w1s_io"]]
        ],
        [
            routine,
            "rt_w1s_chk_cap",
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
        ],
        [routine, "rt_w1s_sb_tick", nil, '->', nil, [attrs, noguard], [tailcall, "rt_sandbox_tick"]],
        [
            routine,
            "rt_w1s_str_check_no_nul",
            [[s, val]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[w, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret]]],
                [
                    'let*',
                    [
                        [obj, i64, ['-', w, 2]],
                        [slen, i64, [load, i64, ['i64->ptr', obj], 8]],
                        [base, i64, ['+', obj, 16]],
                        [i, i64, 0]
                    ],
                    [
                        while,
                        ['<=', ['+', i, 8], slen],
                        [
                            'let',
                            [[q, i64, [load, i64, ['i64->ptr', ['+', base, i]], 0]]],
                            [
                                'if',
                                ['!=', ['and', ['and', ['-', q, 72340172838076673], ['xor', q, -1]], -9187201950435737472], 0],
                                [progn, ['call-void', "rt_w1s_io_err"], [ret]]
                            ]
                        ],
                        ['set!', i, ['+', i, 8]]
                    ],
                    [
                        while,
                        ['<', i, slen],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', base], i]], 0],
                            [progn, ['call-void', "rt_w1s_io_err"], [ret]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_file_str_storage",
            [[sz, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [tailcall, "rt_w1s_pfree_large_alloc", sz]
        ],
        [
            routine,
            "rt_w1s_str_alloc_large",
            [[nbytes, i64], [file_snapshot, i64]],
            '->',
            [val],
            [
                'if',
                ['or', ['<', nbytes, 0], ['u>', nbytes, 536870888]],
                [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
            ],
            ['if', ['==', nbytes, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let*',
                [
                    [totb, i64, ['and', ['+', nbytes, 24], -8]],
                    [
                        p,
                        i64,
                        ['if', ['!=', file_snapshot, 0], [call, "rt_w1s_file_str_storage", totb], [call, "rt_alloc", totb]]
                    ],
                    [pp, ptr, ['i64->ptr', p]]
                ],
                [store, i64, pp, 0, ['or', [shl, totb, 8], 16]],
                [store, i64, pp, 8, nbytes],
                [store, i8, pp, ['+', 16, nbytes], [trunc, i8, 0]],
                [ret, ['i64->val', ['or', p, 2]]]
            ]
        ],
        [
            routine,
            "rt_w1s_str_from_buf",
            [[buf, i64], [n, i64]],
            '->',
            [val],
            ['if', ['<=', n, 0], [ret, [data, "rt_d_empty"]]],
            [
                'let',
                [
                    [
                        out,
                        val,
                        ['if', ['u>', n, 67108864], [call, "rt_w1s_str_alloc_large", n, 0], [call, "rt_str_alloc", n]]
                    ]
                ],
                [memcpy, ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]], ['i64->ptr', buf], n],
                [ret, out]
            ]
        ],
        [
            routine,
            "rt_w1s_str_from_cstr",
            [[p, i64]],
            '->',
            [val],
            [
                'let',
                [[n, i64, 0]],
                [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', p], n]], 0], ['set!', n, ['+', n, 1]]],
                [tailcall, "rt_w1s_str_from_buf", p, n]
            ]
        ],
        [
            routine,
            "rt_w1s_write_all_chk",
            [[fd, i64], [buf, i64], [n, i64]],
            '->',
            [i64],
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
                        ['if', ['<=', rc, 0], [ret, -1]],
                        ['set!', off, ['+', off, rc]]
                    ]
                ],
                [ret, 0]
            ]
        ],
        [
            routine,
            "rt_w1s_out_oflags",
            [[sb, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', sb, 2], [ret, 526913]],
            [impl, ['linux-kernel', [ret, 524353]], [portable, [ret, 524865]]]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_os_io_routines_part_02() ->
    [
        [
            routine,
            "rt_w1s_trunc_tail",
            [[fd, i64], [n, i64], [wrc, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    'linux-kernel',
                    [
                        'if',
                        ['!=', wrc, 0],
                        [
                            'let',
                            [[zrc, i64, -4]],
                            [while, ['==', zrc, -4], ['set!', zrc, [sys, ftruncate, fd, 0]]],
                            [ret, wrc]
                        ]
                    ],
                    [
                        'let',
                        [[rc, i64, -4]],
                        [while, ['==', rc, -4], ['set!', rc, [sys, ftruncate, fd, n]]],
                        ['if', ['==', rc, 0], [ret, 0]]
                    ],
                    [
                        'let*',
                        [[st, ptr, [alloca, 48]], [src, i64, [call, "rt_w1s_stat_fd", fd, st]]],
                        ['if', ['and', ['>=', src, 0], ['!=', ['and', [load, i64, st, 0], 61440], 32768]], [ret, 0]],
                        [ret, -1]
                    ]
                ],
                [portable, [ret, wrc]]
            ]
        ],
        [
            routine,
            "rt_w1s_mmap_anon",
            [[nbytes, i64], [noreserve, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [flags, i64, ['if', ['!=', noreserve, 0], 16418, 34]],
                    [m, i64, [sys, mmap, 0, nbytes, 3, flags, -1, 0]]
                ],
                ['if', ['or', ['<=', m, 0], ['u>', m, -4096]], [ret, -1]],
                [ret, m]
            ]
        ],
        [
            routine,
            "rt_w1s_grow_buf",
            [[old_p, i64], [used, i64], [cap, i64], [other_cap, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[ncap, i64, [shl, cap, 1]]],
                ['if', ['<=', ncap, 0], [ret, -1]],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                        ],
                        ['if', ['u>', used_sb, mlft], [ret, -2]],
                        [
                            'let',
                            [['rem', i64, ['-', mlft, used_sb]]],
                            [
                                'if',
                                ['or', ['u>', ncap, 'rem'], ['u>', other_cap, 'rem'], ['u>', ['+', ncap, other_cap], 'rem']],
                                [ret, -2]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[nbuf, i64, [call, "rt_w1s_mmap_anon", ncap, 0]]],
                    ['if', ['<=', nbuf, 0], [ret, -1]],
                    ['if', ['>', used, 0], [memcpy, ['i64->ptr', nbuf], ['i64->ptr', old_p], used]],
                    ['sys-void', munmap, old_p, cap],
                    [ret, nbuf]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_read_stream",
            [[fd, i64]],
            '->',
            [val],
            [
                'let',
                [[tc, i64, ['tc-load', base]], [sbuf, ptr, [alloca, 4096]], [off, i64, 0]],
                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                [
                    'let',
                    [[sb_i, i64, ['ptr->i64', sbuf]]],
                    [
                        while,
                        ['<', off, 4096],
                        [
                            'let',
                            [[rc, i64, [sys, read, fd, ['+', sb_i, off], ['-', 4096, off]]]],
                            ['if', ['==', rc, -4], [continue]],
                            [
                                'if',
                                ['<', rc, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                    ['sys-void', close, fd],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'if',
                                ['==', rc, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                    ['sys-void', close, fd],
                                    ['if', ['==', off, 0], [ret, [data, "rt_d_empty"]], [ret, [call, "rt_w1s_str_from_buf", sb_i, off]]]
                                ]
                            ],
                            ['set!', off, ['+', off, rc]]
                        ]
                    ],
                    [
                        'let',
                        [[m, i64, [call, "rt_w1s_mmap_anon", 67112960, 1]]],
                        [
                            'if',
                            ['<=', m, 0],
                            [
                                progn,
                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                ['sys-void', close, fd],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, m],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 67112960],
                        [memcpy, ['i64->ptr', m], sbuf, off],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'let*',
                                [
                                    ['rem', i64, ['-', 67108865, off]],
                                    [chunk, i64, ['if', ['>', 'rem', 65536], 65536, 'rem']],
                                    [rc, i64, [sys, read, fd, ['+', m, off], chunk]]
                                ],
                                ['if', ['==', rc, -4], [continue]],
                                [
                                    'if',
                                    ['<', rc, 0],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                        ['sys-void', munmap, m, 67112960],
                                        ['sys-void', close, fd],
                                        ['call-void', "rt_w1s_io_err"],
                                        [ret, [nil]]
                                    ]
                                ],
                                ['if', ['==', rc, 0], [break]],
                                ['set!', off, ['+', off, rc]],
                                [
                                    'if',
                                    ['>', off, 67108864],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                        ['sys-void', munmap, m, 67112960],
                                        ['sys-void', close, fd],
                                        ['call-void', "rt_fatal_str", [data, "rt_d_w1s_rf_toolarge"]],
                                        [ret, [nil]]
                                    ]
                                ]
                            ]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                        ['sys-void', close, fd],
                        [
                            'let',
                            [[s, val, [call, "rt_w1s_str_from_buf", m, off]]],
                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                            ['sys-void', munmap, m, 67112960],
                            [ret, s]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_os_io_routines_part_03() ->
    [
        [
            routine,
            "rt_w1s_stat_at",
            [[dirfd, i64], [cpath, i64], [stx_flags, i64], [fstat_flags, i64], [out, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [android, [tailcall, "rt_w1s_fstatat_out", dirfd, cpath, fstat_flags, out]],
                [
                    portable,
                    [
                        'let*',
                        [
                            [buf, ptr, [alloca, 256]],
                            [rc, i64, [sys, statx, dirfd, cpath, stx_flags, 2047, ['ptr->i64', buf]]]
                        ],
                        [
                            'if',
                            ['==', rc, 0],
                            [
                                progn,
                                [store, i64, out, 0, ['and', [zext, i64, [load, i16, buf, 28]], 65535]],
                                [store, i64, out, 8, [load, i64, buf, 40]],
                                [store, i64, out, 16, [load, i64, buf, 112]],
                                [store, i64, out, 24, [load, i64, buf, 32]],
                                [
                                    store,
                                    i64,
                                    out,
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
                            [tailcall, "rt_w1s_fstatat_out", dirfd, cpath, fstat_flags, out]
                        ],
                        [ret, rc]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fstatat_out",
            [[dirfd, i64], [cpath, i64], [fstat_flags, i64], [out, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [buf, ptr, [alloca, 256]],
                    [rc, i64, [sys, newfstatat, dirfd, cpath, ['ptr->i64', buf], fstat_flags]]
                ],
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
                    [store, i64, out, 0, mode],
                    [store, i64, out, 8, [load, i64, buf, 48]],
                    [store, i64, out, 16, [load, i64, buf, 88]],
                    [store, i64, out, 24, [load, i64, buf, 8]],
                    [store, i64, out, 32, ['or', [shl, maj, 32], min]],
                    [ret, 0]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_stat_fd",
            [[fd, i64], [out, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [[ps, ptr, [alloca, 48]], [rc, i64, [call, "rt_pal_fstat", fd, ['ptr->i64', ps]]]],
                        ['if', ['!=', rc, 0], [ret, rc]],
                        [store, i64, out, 0, [zext, i64, [load, i32, ps, 0]]],
                        [store, i64, out, 8, [load, i64, ps, 8]],
                        [store, i64, out, 16, [load, i64, ps, 16]],
                        [store, i64, out, 24, [load, i64, ps, 32]],
                        [store, i64, out, 32, [load, i64, ps, 40]],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [[emp_c, i64, ['+', ['-', ['val->i64', [data, "rt_d_empty"]], 2], 16]]],
                        [tailcall, "rt_w1s_stat_at", fd, emp_c, 4096, 4096, out]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_stat_path",
            [[cpath, i64], [nofollow, i64], [out, ptr]],
            '->',
            [i64],
            [attrs, noguard],
            [
                impl,
                [
                    apple,
                    [
                        'let*',
                        [[ps, ptr, [alloca, 48]], [rc, i64, [call, "rt_pal_stat", cpath, nofollow, ['ptr->i64', ps]]]],
                        ['if', ['!=', rc, 0], [ret, rc]],
                        [store, i64, out, 0, [zext, i64, [load, i32, ps, 0]]],
                        [store, i64, out, 8, [load, i64, ps, 8]],
                        [store, i64, out, 16, [load, i64, ps, 16]],
                        [store, i64, out, 24, [load, i64, ps, 32]],
                        [store, i64, out, 32, [load, i64, ps, 40]],
                        [ret, 0]
                    ]
                ],
                [
                    portable,
                    [
                        'let',
                        [
                            [stx_fl, i64, ['if', ['!=', nofollow, 0], 2304, 2048]],
                            [fstat_fl, i64, ['if', ['!=', nofollow, 0], 256, 0]]
                        ],
                        [tailcall, "rt_w1s_stat_at", -100, cpath, stx_fl, fstat_fl, out]
                    ]
                ]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_os_io_routines_part_04() ->
    [
        [
            routine,
            "rt_b_read_file",
            [[path, val]],
            '->',
            [val],
            [
                'let',
                [[sb, i64, ['tc-load', sandbox]]],
                [
                    'if',
                    ['==', sb, 2],
                    ['if', ['!=', ['and', ['tc-load', 'caps-mask'], 2], 2], ['call-void', "rt_sb_cap_err"]]
                ],
                ['call-void', "rt_w1s_str_check_no_nul", path],
                [
                    'let*',
                    [
                        [oflags, i64, ['+', 524288, ['if', ['==', sb, 2], 2048, 0]]],
                        [fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], oflags, 0]]
                    ],
                    ['if', ['<', fd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let*',
                        [
                            [st, ptr, [alloca, 48]],
                            [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                            [mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]],
                            [fsize, i64, ['if', ['<', src, 0], 0, [load, i64, st, 8]]]
                        ],
                        [
                            'if',
                            ['or', ['<', src, 0], ['==', ['and', mode, 61440], 16384]],
                            [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['!=', ['and', mode, 61440], 32768],
                            [
                                progn,
                                [
                                    'if',
                                    ['==', sb, 2],
                                    [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                                ],
                                [tailcall, "rt_w1s_read_stream", fd]
                            ]
                        ],
                        [
                            'if',
                            ['==', fsize, 0],
                            [
                                progn,
                                ['if', ['==', sb, 2], [progn, ['sys-void', close, fd], [ret, [data, "rt_d_empty"]]]],
                                [tailcall, "rt_w1s_read_stream", fd]
                            ]
                        ],
                        [
                            'if',
                            ['u>', fsize, 268435456],
                            [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [totb, i64, ['and', ['+', fsize, 24], -8]],
                                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', used_sb, mlft], ['u>', totb, ['-', mlft, used_sb]]],
                                    [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_fatal_sb_mem"], [ret, [nil]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[tc, i64, ['tc-load', base]]],
                            [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                            [
                                'let',
                                [[out, val, [call, "rt_w1s_str_alloc_large", fsize, 1]], [off, i64, 0]],
                                [
                                    while,
                                    ['<', off, fsize],
                                    [
                                        'let*',
                                        [
                                            [buf, i64, ['+', ['-', ['val->i64', out], 2], 16, off]],
                                            [rc, i64, [sys, read, fd, buf, ['-', fsize, off]]]
                                        ],
                                        ['if', ['==', rc, -4], [continue]],
                                        [
                                            'if',
                                            ['<', rc, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                                ['sys-void', close, fd],
                                                ['call-void', "rt_w1s_io_err"],
                                                [ret, [nil]]
                                            ]
                                        ],
                                        ['if', ['==', rc, 0], [break]],
                                        ['set!', off, ['+', off, rc]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['!=', off, fsize],
                                    [
                                        'let',
                                        [[oo, i64, ['-', ['val->i64', out], 2]]],
                                        [store, i64, ['i64->ptr', oo], 8, off],
                                        [store, i8, ['i64->ptr', ['+', oo, 16]], off, [trunc, i8, 0]]
                                    ]
                                ],
                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                ['sys-void', close, fd],
                                [ret, out]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_write_file",
            [[path, val], [content, val]],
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
                ['!=', ['and', ['val->i64', content], 7], 2],
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            ],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [sb, i64, ['tc-load', sandbox]],
                    [oflags, i64, ['+', 524865, ['if', ['==', sb, 2], 2048, 0]]],
                    [fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], oflags, 420]]
                ],
                ['if', ['<', fd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [st, ptr, [alloca, 48]],
                            [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                            [mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<', src, 0], ['!=', ['and', mode, 61440], 32768]],
                            [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [co, i64, ['-', ['val->i64', content], 2]],
                        [slen, i64, [load, i64, ['i64->ptr', co], 8]],
                        [wrc, i64, [call, "rt_w1s_write_all_chk", fd, ['+', co, 16], slen]]
                    ],
                    ['sys-void', close, fd],
                    ['if', ['<', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ],
        [
            routine,
            "rt_b_append_file",
            [[path, val], [content, val]],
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
                ['!=', ['and', ['val->i64', content], 7], 2],
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            ],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [sb, i64, ['tc-load', sandbox]],
                    [base_flags, i64, ['if', ['==', ['arch-id'], 0], 656449, 558145]],
                    [oflags, i64, ['+', base_flags, ['if', ['==', sb, 2], 2048, 0]]],
                    [fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], oflags, 420]]
                ],
                ['if', ['<', fd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                [
                    'if',
                    ['==', sb, 2],
                    [
                        'let*',
                        [
                            [st, ptr, [alloca, 48]],
                            [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                            [mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]]
                        ],
                        [
                            'if',
                            ['or', ['<', src, 0], ['!=', ['and', mode, 61440], 32768]],
                            [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [
                        [co, i64, ['-', ['val->i64', content], 2]],
                        [slen, i64, [load, i64, ['i64->ptr', co], 8]],
                        [wrc, i64, [call, "rt_w1s_write_all_chk", fd, ['+', co, 16], slen]]
                    ],
                    ['sys-void', close, fd],
                    ['if', ['<', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_os_io_routines_part_05() ->
    [
        [
            routine,
            "rt_b_mmap_file",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_sb_mmap"]], [ret, [nil]]]
            ],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let',
                [[fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], 526336, 0]]],
                ['if', ['<', fd, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [st, ptr, [alloca, 48]],
                        [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                        [mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]],
                        [fsize, i64, ['if', ['<', src, 0], 0, [load, i64, st, 8]]]
                    ],
                    [
                        'if',
                        ['<', src, 0],
                        [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ],
                    [
                        'if',
                        ['!=', ['and', mode, 61440], 32768],
                        [
                            progn,
                            ['sys-void', close, fd],
                            ['call-void', "rt_fatal_str", [data, "rt_d_w1s_mmf_notreg"]],
                            [ret, [nil]]
                        ]
                    ],
                    [
                        'if',
                        ['u>', fsize, 536870888],
                        [progn, ['sys-void', close, fd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ],
                    ['if', ['==', fsize, 0], [tailcall, "rt_w1s_read_stream", fd]],
                    [
                        'let',
                        [[tc, i64, ['tc-load', base]]],
                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                        [
                            'let',
                            [[out, val, [call, "rt_w1s_str_alloc_large", fsize, 1]], [off, i64, 0]],
                            [
                                while,
                                ['<', off, fsize],
                                [
                                    'let*',
                                    [
                                        [buf, i64, ['+', ['-', ['val->i64', out], 2], 16, off]],
                                        [rc, i64, [sys, read, fd, buf, ['-', fsize, off]]]
                                    ],
                                    ['if', ['==', rc, -4], [continue]],
                                    [
                                        'if',
                                        ['<', rc, 0],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                            ['sys-void', close, fd],
                                            ['call-void', "rt_w1s_io_err"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    ['if', ['==', rc, 0], [break]],
                                    ['set!', off, ['+', off, rc]]
                                ]
                            ],
                            [
                                'let',
                                [[oo, i64, ['-', ['val->i64', out], 2]]],
                                [store, i64, ['i64->ptr', oo], 8, off],
                                [store, i8, ['i64->ptr', ['+', oo, 16]], off, [trunc, i8, 0]]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                            ['sys-void', close, fd],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_rl_lookahead",
            [[fd, i64]],
            '->',
            [i64],
            [
                'let',
                [[bp, i64, ['ptr->i64', [alloca, 8]]], [seen_cr, i64, 0]],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'let',
                        [[rc, i64, [sys, read, fd, bp, 1]]],
                        ['if', ['==', rc, -4], [continue]],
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
            "rt_w1s_rl_poison",
            [[ctx, i64]],
            '->',
            nil,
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
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_os_io_routines_part_06() ->
    [
        [
            routine,
            "rt_w1s_fd_read_line",
            [[fd, i64], [ctx, i64]],
            '->',
            [val],
            [
                'let',
                [[tc, i64, ['tc-load', base]]],
                [
                    'if',
                    ['and', ['==', ctx, 0], ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_rl_stdin_poison"]], 0], 0]],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_rl_toolarge"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', ['tc-load', sandbox], 2],
                    [
                        'let*',
                        [
                            [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                        ],
                        [
                            'if',
                            ['or', ['u>', used_sb, mlft], ['u>', 65536, ['-', mlft, used_sb]]],
                            [progn, ['call-void', "rt_sandbox_mem_err"], [ret, [nil]]]
                        ]
                    ]
                ],
                [
                    'let',
                    [[buf, i64, [call, "rt_w1s_mmap_anon", 65536, 0]]],
                    ['if', ['<=', buf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let',
                        [[cap, i64, 65536], [n, i64, 0], [got, i64, 0], [lim, i64, 0]],
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, cap],
                        [
                            while,
                            ['==', 1, 1],
                            [
                                'if',
                                ['==', n, cap],
                                [
                                    progn,
                                    ['if', ['u>=', cap, 16777216], [progn, ['set!', lim, [call, "rt_w1s_rl_lookahead", fd]], [break]]],
                                    [
                                        'let',
                                        [[ncap, i64, [shl, cap, 1]]],
                                        [
                                            'if',
                                            ['==', ['tc-load', sandbox], 2],
                                            [
                                                'let*',
                                                [
                                                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                                ],
                                                [
                                                    'if',
                                                    ['or', ['u>', used_sb, mlft], ['u>', ['+', cap, ncap], ['-', mlft, used_sb]]],
                                                    [
                                                        progn,
                                                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                        ['sys-void', munmap, buf, cap],
                                                        ['call-void', "rt_sandbox_mem_err"],
                                                        [ret, [nil]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            'let',
                                            [[nbuf, i64, [call, "rt_w1s_mmap_anon", ncap, 0]]],
                                            [
                                                'if',
                                                ['<=', nbuf, 0],
                                                [
                                                    progn,
                                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                    ['sys-void', munmap, buf, cap],
                                                    ['call-void', "rt_w1s_io_err"],
                                                    [ret, [nil]]
                                                ]
                                            ],
                                            [memcpy, ['i64->ptr', nbuf], ['i64->ptr', buf], n],
                                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, nbuf],
                                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, ncap],
                                            ['sys-void', munmap, buf, cap],
                                            ['set!', buf, nbuf],
                                            ['set!', cap, ncap]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'let',
                                [[rc, i64, [sys, read, fd, ['+', buf, n], 1]]],
                                ['if', ['==', rc, -4], [continue]],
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
                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                ['sys-void', munmap, buf, cap],
                                ['call-void', "rt_w1s_rl_poison", ctx],
                                ['call-void', "rt_fatal_str", [data, "rt_d_w1s_rl_toolarge"]],
                                [ret, [nil]]
                            ]
                        ],
                        ['if', ['==', lim, 4], ['set!', got, 0]],
                        [
                            'if',
                            ['==', got, 0],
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
                            [
                                'and',
                                ['!=', lim, 2],
                                ['and', ['>', n, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', buf], ['-', n, 1]]], 13]]
                            ],
                            ['set!', n, ['-', n, 1]]
                        ],
                        [
                            'if',
                            ['and', ['>', n, 0], ['==', ['tc-load', sandbox], 2]],
                            [
                                'let*',
                                [
                                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', used_sb, mlft], ['u>', ['+', cap, ['and', ['+', n, 24], -8]], ['-', mlft, used_sb]]],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                        ['sys-void', munmap, buf, cap],
                                        ['call-void', "rt_sandbox_mem_err"],
                                        [ret, [nil]]
                                    ]
                                ]
                            ]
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
            ]
        ],
        [
            routine,
            "rt_b_read_line",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [tailcall, "rt_w1s_fd_read_line", 0, 0]
        ]
    ].

%% Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_os_io_routines_part_07() ->
    [
        [
            routine,
            "rt_w1s_unpack_i64pair",
            [[p_in, i64], [dst_end, i64], [pobj, i64], [robj, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[plen, i64, [load, i64, ['i64->ptr', pobj], 8]], [rlen, i64, [load, i64, ['i64->ptr', robj], 8]]],
                [
                    'if',
                    [
                        'or',
                        ['<', plen, 0],
                        ['<', rlen, 0],
                        ['!=', ['and', rlen, 1], 0],
                        ['u>', plen, 67108864],
                        ['u>', rlen, 67108864]
                    ],
                    [ret, -1]
                ],
                [
                    'let',
                    [
                        [p, i64, p_in],
                        [pi, i64, 0],
                        [ri, i64, 0],
                        [next_rel, i64, ['if', ['<', 0, rlen], [load, i64, ['i64->ptr', robj], 16], -1]],
                        [pp, ptr, ['i64->ptr', ['+', pobj, 16]]],
                        [rp, ptr, ['i64->ptr', ['+', robj, 16]]]
                    ],
                    [
                        while,
                        ['<', pi, plen],
                        [
                            'let',
                            [[v, i64, 0]],
                            [
                                'if',
                                ['==', pi, next_rel],
                                [
                                    progn,
                                    ['set!', v, [loadx, i64, rp, ['+', ri, 1], 8, 0]],
                                    ['set!', ri, ['+', ri, 2]],
                                    ['set!', next_rel, ['if', ['<', ri, rlen], [loadx, i64, rp, ri, 8, 0], -1]]
                                ],
                                ['set!', v, [loadx, i64, pp, pi, 8, 0]]
                            ],
                            ['set!', pi, ['+', pi, 1]],
                            [
                                'if',
                                ['<', v, 0],
                                [
                                    'let',
                                    [[zc, i64, ['-', 0, v]]],
                                    ['if', ['u>', zc, ['-', dst_end, p]], [ret, -1]],
                                    ['set!', p, ['+', p, zc]]
                                ],
                                [
                                    'let',
                                    [[cnt, i64, [shr, v, 56]]],
                                    ['if', ['or', ['u>', cnt, 7], ['u>', cnt, ['-', dst_end, p]]], [ret, -1]],
                                    [
                                        'let',
                                        [[val_u, i64, ['and', v, ['-', [shl, 1, [shl, cnt, 3]], 1]]]],
                                        [
                                            'if',
                                            ['>=', ['-', dst_end, p], 8],
                                            [progn, [store, i64, ['i64->ptr', p], 0, val_u], ['set!', p, ['+', p, cnt]]],
                                            [
                                                'let',
                                                [[k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, cnt],
                                                    [store, i8, ['i64->ptr', p], 0, [trunc, i8, val_u]],
                                                    ['set!', val_u, [shr, val_u, 8]],
                                                    ['set!', p, ['+', p, 1]],
                                                    ['set!', k, ['+', k, 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    ['if', ['!=', ri, rlen], [ret, -1]],
                    [ret, p]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_unpack_chunks",
            [[dst_start, i64], [chunks, val], [dst_end, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[p, i64, dst_start], [cur, i64, ['val->i64', chunks]]],
                [
                    while,
                    ['==', ['and', cur, 7], 1],
                    [
                        'let',
                        [[el, i64, [load, i64, ['i64->ptr', cur], 7]]],
                        ['set!', cur, [load, i64, ['i64->ptr', cur], 15]],
                        [
                            'if',
                            ['==', ['and', el, 7], 0],
                            [
                                'let',
                                [[v, i64, [sar, el, 3]]],
                                [
                                    'if',
                                    ['<', v, 0],
                                    [
                                        'let',
                                        [[zc, i64, ['-', 0, v]]],
                                        ['if', ['u>', zc, ['-', dst_end, p]], [ret, -1]],
                                        ['set!', p, ['+', p, zc]]
                                    ],
                                    [
                                        'let',
                                        [[cnt, i64, [shr, v, 56]]],
                                        ['if', ['or', ['u>', cnt, 7], ['u>', cnt, ['-', dst_end, p]]], [ret, -1]],
                                        [
                                            'let',
                                            [[val_u, i64, ['and', v, ['-', [shl, 1, [shl, cnt, 3]], 1]]]],
                                            [
                                                'if',
                                                ['>=', ['-', dst_end, p], 8],
                                                [progn, [store, i64, ['i64->ptr', p], 0, val_u], ['set!', p, ['+', p, cnt]]],
                                                [
                                                    'let',
                                                    [[k, i64, 0]],
                                                    [
                                                        while,
                                                        ['<', k, cnt],
                                                        [store, i8, ['i64->ptr', p], 0, [trunc, i8, val_u]],
                                                        ['set!', val_u, [shr, val_u, 8]],
                                                        ['set!', p, ['+', p, 1]],
                                                        ['set!', k, ['+', k, 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                'if',
                                ['==', ['and', el, 7], 2],
                                [
                                    'let*',
                                    [[sobj, i64, ['-', el, 2]], [slen, i64, [load, i64, ['i64->ptr', sobj], 8]]],
                                    ['if', ['u>', slen, ['-', dst_end, p]], [ret, -1]],
                                    ['if', ['>', slen, 0], [memcpy, ['i64->ptr', p], ['i64->ptr', ['+', sobj, 16]], slen]],
                                    ['set!', p, ['+', p, slen]]
                                ],
                                [
                                    'if',
                                    ['==', ['and', el, 7], 5],
                                    [
                                        'let',
                                        [[vobj, i64, ['-', el, 5]]],
                                        ['if', ['!=', ['and', [load, i64, ['i64->ptr', vobj], 0], 248], 104], [ret, -1]],
                                        ['if', ['!=', [load, i64, ['i64->ptr', vobj], 8], 2], [ret, -1]],
                                        [
                                            'let',
                                            [[pv, i64, [load, i64, ['i64->ptr', vobj], 16]], [rv, i64, [load, i64, ['i64->ptr', vobj], 24]]],
                                            ['if', ['or', ['!=', ['and', pv, 7], 5], ['!=', ['and', rv, 7], 5]], [ret, -1]],
                                            [
                                                'let',
                                                [[pobj, i64, ['-', pv, 5]], [robj, i64, ['-', rv, 5]]],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['!=', ['and', [load, i64, ['i64->ptr', pobj], 0], 248], 136],
                                                        ['!=', ['and', [load, i64, ['i64->ptr', robj], 0], 248], 136]
                                                    ],
                                                    [ret, -1]
                                                ],
                                                [
                                                    'let',
                                                    [[np, i64, [call, "rt_w1s_unpack_i64pair", p, dst_end, pobj, robj]]],
                                                    ['if', ['<', np, 0], [ret, -1]],
                                                    ['set!', p, np]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [ret, -1]
                                ]
                            ]
                        ]
                    ]
                ],
                ['if', ['!=', cur, 7], [ret, -1]],
                [ret, 0]
            ]
        ]
    ].

%% Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_os_io_routines_part_08() ->
    [
        [
            routine,
            "rt_b_write_elf_raw",
            [[path, val], [chunks, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'if',
                ['!=', ['and', ['val->i64', chunks], 7], 1],
                [progn, ['call-void', "rt_err_pair"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [co, i64, ['-', ['val->i64', chunks], 1]],
                    [hdr_w, i64, [load, i64, ['i64->ptr', co], 8]],
                    [tail, val, [load, val, ['i64->ptr', co], 16]]
                ],
                ['if', ['!=', ['and', hdr_w, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[tsz, i64, [sar, hdr_w, 3]]],
                    [
                        'if',
                        ['or', ['<', tsz, 0], ['u>', tsz, 268435456]],
                        [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[msz, i64, ['+', tsz, 4096]], [tc, i64, ['tc-load', base]]],
                        [
                            'if',
                            ['==', ['tc-load', sandbox], 2],
                            [
                                'let*',
                                [
                                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', used_sb, mlft], ['u>', msz, ['-', mlft, used_sb]]],
                                    [progn, ['call-void', "rt_sandbox_mem_err"], [ret, [nil]]]
                                ]
                            ]
                        ],
                        [
                            'let',
                            [[buf, i64, [call, "rt_w1s_mmap_anon", msz, 0]]],
                            ['if', ['<=', buf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, msz],
                            [
                                'if',
                                ['!=', [call, "rt_w1s_unpack_chunks", buf, tail, ['+', buf, tsz]], 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                    ['sys-void', munmap, buf, msz],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let*',
                                [
                                    [sb, i64, ['tc-load', sandbox]],
                                    [oflags, i64, [call, "rt_w1s_out_oflags", sb]],
                                    [fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], oflags, 493]]
                                ],
                                [
                                    'if',
                                    ['<', fd, 0],
                                    [
                                        progn,
                                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                        ['sys-void', munmap, buf, msz],
                                        ['call-void', "rt_w1s_io_err"],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'if',
                                    ['==', sb, 2],
                                    [
                                        'let*',
                                        [
                                            [st, ptr, [alloca, 48]],
                                            [src, i64, [call, "rt_w1s_stat_fd", fd, st]],
                                            [mode, i64, ['if', ['<', src, 0], 0, [load, i64, st, 0]]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['<', src, 0], ['!=', ['and', mode, 61440], 32768]],
                                            [
                                                progn,
                                                ['sys-void', close, fd],
                                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                ['sys-void', munmap, buf, msz],
                                                ['call-void', "rt_w1s_io_err"],
                                                [ret, [nil]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [[wrc, i64, [call, "rt_w1s_write_all_chk", fd, buf, tsz]]],
                                    [
                                        'if',
                                        ['==', ['and', oflags, 512], 0],
                                        ['set!', wrc, [call, "rt_w1s_trunc_tail", fd, ['if', ['==', wrc, 0], tsz, 0], wrc]]
                                    ],
                                    ['if', ['==', wrc, 0], ['sys-void', fchmod, fd, 493]],
                                    ['sys-void', close, fd],
                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                    ['sys-void', munmap, buf, msz],
                                    ['if', ['<', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_stat",
            [[path, val]],
            '->',
            [val],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                ['if', ['!=', ['and', ['tc-load', 'caps-mask'], 2], 2], ['call-void', "rt_sb_cap_err"]]
            ],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [st, ptr, [alloca, 48]],
                    [cpath, i64, ['+', ['-', ['val->i64', path], 2], 16]],
                    [rc, i64, [call, "rt_w1s_stat_path", cpath, 0, st]]
                ],
                [
                    'if',
                    ['<', rc, 0],
                    [
                        'if',
                        ['or', ['==', rc, -2], ['==', rc, -20], ['==', rc, -36]],
                        [ret, [nil]],
                        [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [mode, i64, [load, i64, st, 0]],
                        [fsize, i64, [load, i64, st, 8]],
                        [mtime, i64, [load, i64, st, 16]],
                        [dir_v, val, ['if', ['==', ['and', mode, 61440], 16384], ['$alien:sym:true'], [nil]]],
                        [l1, val, [call, "rt_b_cons", dir_v, [nil]]],
                        [l2, val, [call, "rt_b_cons", ['fix-word', [shl, mode, 3]], l1]],
                        [
                            mt_v,
                            val,
                            [
                                'if',
                                ['and', ['>=', mtime, -1152921504606846976], ['<=', mtime, 1152921504606846975]],
                                ['fix-word', [shl, mtime, 3]],
                                [call, "rt_i64_to_val", mtime]
                            ]
                        ],
                        [l3, val, [call, "rt_b_cons", mt_v, l2]],
                        [
                            sz_v,
                            val,
                            [
                                'if',
                                ['and', ['>=', fsize, -1152921504606846976], ['<=', fsize, 1152921504606846975]],
                                ['fix-word', [shl, fsize, 3]],
                                [call, "rt_i64_to_val", fsize]
                            ]
                        ]
                    ],
                    [tailcall, "rt_b_cons", sz_v, l3]
                ]
            ]
        ]
    ].

%% Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_os_io_routines_part_09() ->
    [
        [
            routine,
            "rt_b_sys_lstat",
            [[path, val]],
            '->',
            [val],
            [
                'if',
                ['==', ['tc-load', sandbox], 2],
                ['if', ['!=', ['and', ['tc-load', 'caps-mask'], 2], 2], ['call-void', "rt_sb_cap_err"]]
            ],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [st, ptr, [alloca, 48]],
                    [cpath, i64, ['+', ['-', ['val->i64', path], 2], 16]],
                    [rc, i64, [call, "rt_w1s_stat_path", cpath, 1, st]]
                ],
                [
                    'if',
                    ['<', rc, 0],
                    [
                        'if',
                        ['or', ['==', rc, -2], ['==', rc, -20], ['==', rc, -36]],
                        [ret, [nil]],
                        [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ]
                ],
                [
                    'let*',
                    [
                        [mode, i64, [load, i64, st, 0]],
                        [fsize, i64, [load, i64, st, 8]],
                        [mtime, i64, [load, i64, st, 16]],
                        [dir_v, val, ['if', ['==', ['and', mode, 61440], 16384], ['$alien:sym:true'], [nil]]],
                        [l1, val, [call, "rt_b_cons", dir_v, [nil]]],
                        [l2, val, [call, "rt_b_cons", ['fix-word', [shl, mode, 3]], l1]],
                        [
                            mt_v,
                            val,
                            [
                                'if',
                                ['and', ['>=', mtime, -1152921504606846976], ['<=', mtime, 1152921504606846975]],
                                ['fix-word', [shl, mtime, 3]],
                                [call, "rt_i64_to_val", mtime]
                            ]
                        ],
                        [l3, val, [call, "rt_b_cons", mt_v, l2]],
                        [
                            sz_v,
                            val,
                            [
                                'if',
                                ['and', ['>=', fsize, -1152921504606846976], ['<=', fsize, 1152921504606846975]],
                                ['fix-word', [shl, fsize, 3]],
                                [call, "rt_i64_to_val", fsize]
                            ]
                        ]
                    ],
                    [tailcall, "rt_b_cons", sz_v, l3]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_readlink",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [buf, ptr, [alloca, 4096]],
                    [buf_i, i64, ['ptr->i64', buf]],
                    [rc, i64, [sys, readlinkat, -100, ['+', ['-', ['val->i64', path], 2], 16], buf_i, 4096]]
                ],
                ['if', ['or', ['<', rc, 0], ['>=', rc, 4096]], [ret, [nil]]],
                [ret, [call, "rt_w1s_str_from_buf", buf_i, rc]]
            ]
        ],
        [
            routine,
            "rt_b_sys_getcwd",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'let*',
                [[buf, ptr, [alloca, 4096]], [buf_i, i64, ['ptr->i64', buf]], [rc, i64, [sys, getcwd, buf_i, 4096]]],
                [
                    'if',
                    ['or', ['<', rc, 2], ['!=', [zext, i64, [load, i8, buf, 0]], 47]],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [ret, [call, "rt_w1s_str_from_buf", buf_i, ['-', rc, 1]]]
            ]
        ],
        [
            routine,
            "rt_b_write_stdout",
            [[s, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'let',
                [[ws, i64, ['val->i64', s]]],
                ['if', ['!=', ['and', ws, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let*',
                    [
                        [so, i64, ['-', ws, 2]],
                        [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                        [wrc, i64, [call, "rt_w1s_write_all_chk", 1, ['+', so, 16], slen]]
                    ],
                    ['if', ['<', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ]
    ].

%% Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_os_io_routines_part_10() ->
    [
        [
            routine,
            "rt_b_sys_fd_read_bytes",
            [[fdv, val], [nv, val]],
            '->',
            [val],
            [
                'let*',
                [[fd, i64, [call, "rt_val_to_raw_i64", fdv]], [max_n, i64, [call, "rt_val_to_raw_i64", nv]]],
                ['call-void', "rt_w1s_chk_cap", ['if', ['u<=', fd, 2], 1, 3]],
                [
                    'if',
                    ['or', ['<', fd, 0], ['>', fd, 2147483647]],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['or', ['<', max_n, 0], ['u>', max_n, 268435456]],
                    [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', max_n, 0],
                    [
                        'let*',
                        [[raw, i64, [call, "rt_alloc", 16]], [pp, ptr, ['i64->ptr', raw]]],
                        [store, i64, pp, 0, ['or', [shl, 16, 8], 248]],
                        [store, i64, pp, 8, 0],
                        [ret, ['i64->val', ['or', raw, 5]]]
                    ]
                ],
                [
                    'if',
                    ['<=', max_n, 4096],
                    [
                        'let',
                        [[sbuf, i64, ['ptr->i64', [alloca, 4096]]], [r, i64, -4]],
                        [while, ['==', r, -4], ['set!', r, [call, "rt_pal_read", fd, sbuf, max_n]]],
                        ['if', ['<', r, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                        [
                            'let*',
                            [
                                [totb, i64, ['and', ['+', ['+', 16, r], 7], -8]],
                                [raw, i64, [call, "rt_alloc", totb]],
                                [pp, ptr, ['i64->ptr', raw]]
                            ],
                            [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                            [store, i64, pp, 8, r],
                            [
                                'if',
                                ['>', r, 0],
                                [
                                    progn,
                                    [store, i64, pp, ['-', totb, 8], 0],
                                    [memcpy, ['i64->ptr', ['+', raw, 16]], ['i64->ptr', sbuf], r]
                                ]
                            ],
                            [ret, ['i64->val', ['or', raw, 5]]]
                        ]
                    ]
                ],
                [
                    'let*',
                    [[sz, i64, ['and', ['+', max_n, 4095], -4096]], [tc, i64, ['tc-load', base]]],
                    [
                        'if',
                        ['==', ['tc-load', sandbox], 2],
                        [
                            'let*',
                            [
                                [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                            ],
                            [
                                'if',
                                ['or', ['u>', used_sb, mlft], ['u>', sz, ['-', mlft, used_sb]]],
                                [progn, ['call-void', "rt_sandbox_mem_err"], [ret, [nil]]]
                            ]
                        ]
                    ],
                    [
                        'let',
                        [[buf, i64, [call, "rt_pal_mmap_anon", sz]]],
                        [
                            'if',
                            ['or', ['<=', buf, 0], ['u>', buf, -4096]],
                            [progn, ['call-void', "rt_gc_oom"], [ret, [nil]]]
                        ],
                        [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
                        [store, i64, ['i64->ptr', ['+', tc, 312]], 0, sz],
                        [
                            'let',
                            [[r, i64, -4]],
                            [while, ['==', r, -4], ['set!', r, [call, "rt_pal_read", fd, buf, max_n]]],
                            [
                                'if',
                                ['<', r, 0],
                                [
                                    progn,
                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                    [call, "rt_pal_munmap", buf, sz],
                                    ['call-void', "rt_w1s_io_err"],
                                    [ret, [nil]]
                                ]
                            ],
                            [
                                'let',
                                [[totb, i64, ['and', ['+', ['+', 16, r], 7], -8]]],
                                [
                                    'if',
                                    ['==', ['tc-load', sandbox], 2],
                                    [
                                        'let*',
                                        [
                                            [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['u>', used_sb, mlft], ['u>', ['+', sz, totb], ['-', mlft, used_sb]]],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                [call, "rt_pal_munmap", buf, sz],
                                                ['call-void', "rt_sandbox_mem_err"],
                                                [ret, [nil]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let*',
                                    [[raw, i64, [call, "rt_alloc", totb]], [pp, ptr, ['i64->ptr', raw]]],
                                    [store, i64, pp, 0, ['or', [shl, totb, 8], 248]],
                                    [store, i64, pp, 8, r],
                                    [
                                        'if',
                                        ['>', r, 0],
                                        [
                                            progn,
                                            [store, i64, pp, ['-', totb, 8], 0],
                                            [memcpy, ['i64->ptr', ['+', raw, 16]], ['i64->ptr', buf], r]
                                        ]
                                    ],
                                    [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                    [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                    [call, "rt_pal_munmap", buf, sz],
                                    [ret, ['i64->val', ['or', raw, 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_fd_write_bytes",
            [[fdv, val], [buf, val], [offv, val], [lenv, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [fd, i64, [call, "rt_val_to_raw_i64", fdv]],
                    [off, i64, [call, "rt_val_to_raw_i64", offv]],
                    [n, i64, [call, "rt_val_to_raw_i64", lenv]]
                ],
                ['call-void', "rt_w1s_chk_cap", ['if', ['u<=', fd, 2], 1, 5]],
                [
                    'if',
                    ['or', ['<', fd, 0], ['>', fd, 2147483647]],
                    [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                ],
                [
                    'let*',
                    [[w, i64, ['val->i64', buf]], [tg, i64, ['and', w, 7]], [obj, i64, 0]],
                    [
                        'if',
                        ['==', tg, 2],
                        ['set!', obj, ['-', w, 2]],
                        [
                            'if',
                            ['==', tg, 5],
                            [
                                'let',
                                [[o5, i64, ['-', w, 5]]],
                                [
                                    'if',
                                    ['==', ['and', [load, i64, ['i64->ptr', o5], 0], 248], 248],
                                    ['set!', obj, o5],
                                    [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                                ]
                            ],
                            [progn, ['call-void', "rt_err_type"], [ret, [nil]]]
                        ]
                    ],
                    [
                        'let',
                        [[blen, i64, [load, i64, ['i64->ptr', obj], 8]]],
                        [
                            'if',
                            ['or', ['<', off, 0], ['<', n, 0], ['>', off, blen], ['>', n, ['-', blen, off]]],
                            [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]
                        ],
                        [
                            'let',
                            [[sent, i64, 0]],
                            [
                                while,
                                ['<', sent, n],
                                [
                                    'let',
                                    [[wrc, i64, [call, "rt_pal_write", fd, ['+', ['+', obj, 16], ['+', off, sent]], ['-', n, sent]]]],
                                    ['if', ['==', wrc, -4], [continue]],
                                    ['if', ['<=', wrc, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                    ['set!', sent, ['+', sent, wrc]]
                                ]
                            ],
                            [tailcall, "rt_i64_to_val", sent]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_sys_mkdir",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let',
                [[rc, i64, [sys, mkdirat, -100, ['+', ['-', ['val->i64', path], 2], 16], 493]]],
                [ret, ['if', ['or', ['==', rc, 0], ['==', rc, -17]], ['$alien:sym:true'], [nil]]]
            ]
        ]
    ].

%% Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines.
% local
xa_air_rt_w1s_os_io_routines_part_11() ->
    [
        [
            routine,
            "rt_b_sys_rename",
            [[src, val], [dst, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", src],
            ['call-void', "rt_w1s_str_check_no_nul", dst],
            [
                'let',
                [
                    [
                        rc,
                        i64,
                        [
                            sys,
                            renameat,
                            -100,
                            ['+', ['-', ['val->i64', src], 2], 16],
                            -100,
                            ['+', ['-', ['val->i64', dst], 2], 16]
                        ]
                    ]
                ],
                [ret, ['if', ['==', rc, 0], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_sys_unlink",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let',
                [[rc, i64, [sys, unlinkat, -100, ['+', ['-', ['val->i64', path], 2], 16], 0]]],
                [ret, ['if', ['==', rc, 0], ['$alien:sym:true'], [nil]]]
            ]
        ],
        [
            routine,
            "rt_b_sys_readdir",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [impl, [apple, [tailcall, "rt_pal_dir_list", ['+', ['-', ['val->i64', path], 2], 16]]], [portable]],
            [
                'let*',
                [
                    [oflags, i64, ['if', ['==', ['arch-id'], 1], 540672, 589824]],
                    [fd, i64, [sys, openat, -100, ['+', ['-', ['val->i64', path], 2], 16], oflags, 0]]
                ],
                ['if', ['<', fd, 0], [ret, [nil]]],
                [
                    'let',
                    [[tc, i64, ['tc-load', base]], [buf_i, i64, ['ptr->i64', [alloca, 4096]]], [acc, val, [nil]]],
                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                    [
                        while,
                        ['==', 1, 1],
                        [
                            'let',
                            [[nread, i64, [sys, getdents64, fd, buf_i, 4096]]],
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
                                            [ent, i64, ['+', buf_i, pos]],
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
                                                    [[s, val, [call, "rt_w1s_str_from_cstr", name_p]]],
                                                    ['set!', acc, [call, "rt_b_cons", s, acc]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                    ['sys-void', close, fd],
                    [ret, acc]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_close_gt2",
            [[fd, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['>', fd, 2], ['sys-void', close, fd]]
        ],
        [
            routine,
            "rt_w1s_exec_fail_p",
            [[rc, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'if',
                ['or', ['==', rc, -2], ['==', rc, -13], ['==', rc, -8], ['==', rc, -20], ['==', rc, -40]],
                [ret, 1]
            ],
            [
                'if',
                ['or', ['==', rc, -36], ['==', rc, -21], ['==', rc, -7], ['==', rc, -26], ['==', rc, -5]],
                [ret, 1]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_w1s_exec_fail_text",
            [[buf, i64], [cap, i64], [cmd0, i64]],
            '->',
            [i64],
            [attrs, noguard, 'no-tc'],
            [
                'let',
                [[clen, i64, 0], [has_slash, i64, 0], [n, i64, 0]],
                [
                    while,
                    ['<', clen, 4096],
                    [
                        'let',
                        [[c, i64, [zext, i64, [load, i8, ['i64->ptr', cmd0], clen]]]],
                        ['if', ['==', c, 0], [break]],
                        ['if', ['==', c, 47], ['set!', has_slash, 1]]
                    ],
                    ['set!', clen, ['+', clen, 1]]
                ],
                [
                    'let*',
                    [
                        [pre, i64, ['-', ['val->i64', [data, "rt_d_w1s_sexec_pre"]], 2]],
                        [
                            post,
                            i64,
                            [
                                '-',
                                [
                                    'val->i64',
                                    ['if', ['!=', has_slash, 0], [data, "rt_d_w1s_sexec_post2"], [data, "rt_d_w1s_sexec_post"]]
                                ],
                                2
                            ]
                        ],
                        [prel, i64, [load, i64, ['i64->ptr', pre], 8]],
                        [postl, i64, [load, i64, ['i64->ptr', post], 8]]
                    ],
                    ['if', ['>', ['+', ['+', prel, clen], ['+', postl, 1]], cap], [ret, 0]],
                    [memcpy, ['i64->ptr', buf], ['i64->ptr', ['+', pre, 16]], prel],
                    ['set!', n, prel],
                    [memcpy, ['i64->ptr', ['+', buf, n]], ['i64->ptr', cmd0], clen],
                    ['set!', n, ['+', n, clen]],
                    [memcpy, ['i64->ptr', ['+', buf, n]], ['i64->ptr', ['+', post, 16]], postl],
                    ['set!', n, ['+', n, postl]],
                    [store, i8, ['i64->ptr', ['+', buf, n]], 0, [trunc, i8, 10]],
                    [ret, ['+', n, 1]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_exec_try_pfx",
            [[pfx, val], [cmd_cstr, i64], [pbuf, i64], [av_ptr, i64], [envp, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let*',
                [
                    [po, i64, ['-', ['val->i64', pfx], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [clen, i64, 0]
                ],
                [
                    while,
                    ['!=', [zext, i64, [load, i8, ['i64->ptr', cmd_cstr], clen]], 0],
                    ['set!', clen, ['+', clen, 1]]
                ],
                ['if', ['u>=', ['+', plen, clen, 1], 512], [ret]],
                [memcpy, ['i64->ptr', pbuf], ['i64->ptr', ['+', po, 16]], plen],
                [memcpy, ['i64->ptr', ['+', pbuf, plen]], ['i64->ptr', cmd_cstr], ['+', clen, 1]],
                ['sys-void', execve, pbuf, av_ptr, envp]
            ]
        ]
    ].

%% Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
%% proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
% local
xa_air_rt_w1s_os_io_routines_part_12() ->
    [[
    routine,
    "rt_w1s_argv_build",
    [[argv, val], [stk, i64]],
    '->',
    [i64],
    [
        'let',
        [[cur, val, argv], [argc, i64, 0], [tot, i64, 0]],
        [
            while,
            ['==', ['and', ['val->i64', cur], 7], 1],
            [
                'if',
                ['>=', argc, 1048576],
                [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_argv_big"]], [ret, 0]]
            ],
            [
                'let',
                [[elem, val, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 8]]],
                ['call-void', "rt_w1s_str_check_no_nul", elem],
                ['set!', tot, ['+', ['+', tot, [load, i64, ['i64->ptr', ['-', ['val->i64', elem], 2]], 8]], 1]],
                [
                    'if',
                    ['>', tot, 16777216],
                    [progn, ['call-void', "rt_fatal_str", [data, "rt_d_w1s_argv_bytes"]], [ret, 0]]
                ]
            ],
            ['set!', argc, ['+', argc, 1]],
            ['set!', cur, [load, val, ['i64->ptr', ['-', ['val->i64', cur], 1]], 16]]
        ],
        ['if', ['!=', ['val->i64', cur], 7], [progn, ['call-void', "rt_err_pair"], [ret, 0]]],
        [
            'let',
            [[buf, i64, stk]],
            [
                'if',
                ['>', argc, 256],
                [
                    'let',
                    [[hb, val, [call, "rt_str_alloc", [shl, ['+', argc, 1], 3]]]],
                    ['set!', buf, ['+', ['-', ['val->i64', hb], 2], 16]]
                ]
            ],
            [
                'let',
                [[c2, val, argv], [i, i64, 0]],
                [
                    while,
                    ['<', i, argc],
                    [
                        storex,
                        i64,
                        ['i64->ptr', buf],
                        i,
                        8,
                        0,
                        ['+', ['-', ['val->i64', [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 8]], 2], 16]
                    ],
                    ['set!', c2, [load, val, ['i64->ptr', ['-', ['val->i64', c2], 1]], 16]],
                    ['set!', i, ['+', i, 1]]
                ]
            ],
            [storex, i64, ['i64->ptr', buf], argc, 8, 0, 0],
            [ret, buf]
        ]
    ]
] | [xa_air_rt_w1s_rt_b_sys_exec_form()]].

%% Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
xa_air_rt_w1s_os_io_routines() ->
    append(
        xa_air_rt_w1s_os_io_routines_part_01(),
        xa_air_rt_w1s_os_io_routines_part_02(),
        xa_air_rt_w1s_os_io_routines_part_03(),
        xa_air_rt_w1s_os_io_routines_part_04(),
        xa_air_rt_w1s_os_io_routines_part_05(),
        xa_air_rt_w1s_os_io_routines_part_06(),
        xa_air_rt_w1s_os_io_routines_part_07(),
        xa_air_rt_w1s_os_io_routines_part_08(),
        xa_air_rt_w1s_os_io_routines_part_09(),
        xa_air_rt_w1s_os_io_routines_part_10(),
        xa_air_rt_w1s_os_io_routines_part_11(),
        xa_air_rt_w1s_os_io_routines_part_12()
    ).

%% Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines.
% local
xa_air_rt_w1s_unix_routines_part_01() ->
    [
        [routine, "rt_w1s_ux_sb_chk", nil, '->', nil, [attrs, noguard], [tailcall, "rt_w1s_chk_cap", 8]],
        [
            routine,
            "rt_w1s_sb_fits",
            [[need, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['!=', ['tc-load', sandbox], 2], [ret, 1]],
            [
                'let*',
                [
                    [tc, i64, ['tc-load', base]],
                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                ],
                [ret, ['if', ['or', ['u>', used_sb, mlft], ['u>', need, ['-', mlft, used_sb]]], 0, 1]]
            ]
        ],
        [
            routine,
            "rt_w1s_ux_lock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [lp, ptr, ['i64->ptr', ['sym-addr', "rt_ux_fd_lock"]]],
                    [lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    ['let-mv', [[old, i64], [ok, b1]], [cas, i64, lp, 0, 0, 1], ['if', ok, [break]]],
                    ['spin-hint']
                ],
                [store, i64, lkp, 0, ['or', [load, i64, lkp, 0], 16]]
            ]
        ],
        [
            routine,
            "rt_w1s_ux_unlock",
            nil,
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [[lkp, ptr, ['i64->ptr', ['+', ['tc-load', base], 432]]]],
                [store, i64, lkp, 0, ['and', [load, i64, lkp, 0], -17]],
                ['store-rel', i64, ['i64->ptr', ['sym-addr', "rt_ux_fd_lock"]], 0, 0]
            ]
        ],
        [
            routine,
            "rt_w1s_ux_fd_publish",
            [[fd, i64]],
            '->',
            [val],
            [attrs, noguard],
            [
                'if',
                ['or', ['<', fd, 0], ['u>=', fd, 4096]],
                [progn, ['if', ['>=', fd, 0], ['sys-void', close, fd]], [ret, [nil]]]
            ],
            ['call-void', "rt_w1s_ux_lock"],
            [
                'let*',
                [[gp, ptr, ['i64->ptr', ['sym-addr', "rt_ux_fd_generation"]]], [gen, i64, [load, i64, gp, 0]]],
                [
                    'if',
                    ['u>=', gen, 281474976710655],
                    [progn, ['call-void', "rt_w1s_ux_unlock"], ['sys-void', close, fd], [ret, [nil]]]
                ],
                ['set!', gen, ['+', gen, 1]],
                [store, i64, gp, 0, gen],
                [
                    'let',
                    [[handle, i64, ['or', [shl, gen, 12], fd]]],
                    [storex, i64, ['i64->ptr', ['sym-addr', "rt_unix_fd_tab"]], fd, 8, 0, handle],
                    ['call-void', "rt_w1s_ux_unlock"],
                    [ret, ['fix-word', [shl, handle, 3]]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_ux_fd_get",
            [[handle_i, i64], [remove_p, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<', handle_i, 4096], [ret, -1]],
            [
                'let',
                [[fd, i64, ['and', handle_i, 4095]]],
                ['call-void', "rt_w1s_ux_lock"],
                [
                    'let*',
                    [[tab, ptr, ['i64->ptr', ['sym-addr', "rt_unix_fd_tab"]]], [cur, i64, [loadx, i64, tab, fd, 8, 0]]],
                    ['if', ['!=', cur, handle_i], [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, -1]]],
                    [
                        'if',
                        ['!=', remove_p, 0],
                        [progn, [storex, i64, tab, fd, 8, 0, 0], ['call-void', "rt_w1s_ux_unlock"], [ret, fd]],
                        ['let', [[dupfd, i64, [sys, fcntl, fd, 1030, 0]]], ['call-void', "rt_w1s_ux_unlock"], [ret, dupfd]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_fill_sockaddr",
            [[addr, i64], [path, val]],
            '->',
            nil,
            [attrs, noguard],
            [memset, ['i64->ptr', addr], 0, 112],
            [store, i16, ['i64->ptr', addr], 0, [trunc, i16, 1]],
            [
                'let*',
                [[po, i64, ['-', ['val->i64', path], 2]], [slen, i64, [load, i64, ['i64->ptr', po], 8]]],
                ['if', ['>', slen, 0], [memcpy, ['i64->ptr', ['+', addr, 2]], ['i64->ptr', ['+', po, 16]], slen]]
            ]
        ],
        [
            routine,
            "rt_w1s_now_ns",
            nil,
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [[ts, ptr, [alloca, 16]], [rc, i64, [sys, clock_gettime, 1, ['ptr->i64', ts]]]],
                ['if', ['<', rc, 0], [ret, rc]],
                [ret, ['+', ['*', [load, i64, ts, 0], 1000000000], [load, i64, ts, 8]]]
            ]
        ],
        [
            routine,
            "rt_w1s_ppoll_fd",
            [[fd, i64], [events, i64], [tmo_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let',
                [[pfd, ptr, [alloca, 8]], [ts, ptr, [alloca, 16]]],
                [store, i32, pfd, 0, [trunc, i32, fd]],
                [store, i16, pfd, 4, [trunc, i16, events]],
                [store, i16, pfd, 6, [trunc, i16, 0]],
                [store, i64, ts, 0, [sdiv, tmo_ns, 1000000000]],
                [store, i64, ts, 8, [srem, tmo_ns, 1000000000]],
                [ret, [sys, ppoll, ['ptr->i64', pfd], 1, ['ptr->i64', ts], 0, 8]]
            ]
        ]
    ].

%% Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_unix_routines_part_02() ->
    [
        [
            routine,
            "rt_b_unix_listen",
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
                        [[sfd, i64, [sys, socket, 1, 524289, 0]]],
                        ['if', ['<', sfd, 0], [ret, [nil]]],
                        ['if', ['u>=', sfd, 4096], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                        [
                            'let',
                            [
                                [sa, i64, ['ptr->i64', [alloca, 112]]],
                                [st, ptr, [alloca, 48]],
                                [path_cstr, i64, ['+', ['-', ['val->i64', path], 2], 16]]
                            ],
                            ['call-void', "rt_w1s_fill_sockaddr", sa, path],
                            ['if', ['<', [sys, bind, sfd, sa, 110], 0], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                            [
                                'if',
                                ['<', [call, "rt_w1s_stat_path", path_cstr, 1, st], 0],
                                [progn, ['sys-void', close, sfd], [ret, [nil]]]
                            ],
                            [
                                'let*',
                                [[mode, i64, [load, i64, st, 0]], [ino, i64, [load, i64, st, 24]], [dev, i64, [load, i64, st, 32]]],
                                ['if', ['!=', ['and', mode, 61440], 49152], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                                [
                                    'if',
                                    ['or', ['<', [sys, fchmodat, -100, path_cstr, 384, 0], 0], ['<', [sys, listen, sfd, 16], 0]],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['==', [call, "rt_w1s_stat_path", path_cstr, 1, st], 0],
                                            [
                                                'let',
                                                [
                                                    [cur_mode, i64, [load, i64, st, 0]],
                                                    [cur_ino, i64, [load, i64, st, 24]],
                                                    [cur_dev, i64, [load, i64, st, 32]]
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
                                            'let',
                                            [[pc2, i64, ['+', ['-', ['val->i64', path], 2], 16]]],
                                            [
                                                'if',
                                                ['==', [call, "rt_w1s_stat_path", pc2, 1, st], 0],
                                                [
                                                    'let',
                                                    [
                                                        [cur_mode, i64, [load, i64, st, 0]],
                                                        [cur_ino, i64, [load, i64, st, 24]],
                                                        [cur_dev, i64, [load, i64, st, 32]]
                                                    ],
                                                    [
                                                        'if',
                                                        ['and', ['==', ['and', cur_mode, 61440], 49152], ['==', cur_ino, ino], ['==', cur_dev, dev]],
                                                        ['sys-void', unlinkat, -100, pc2, 0]
                                                    ]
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
        ],
        [
            routine,
            "rt_b_unix_connect",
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
                        [[sfd, i64, [sys, socket, 1, 524289, 0]]],
                        ['if', ['<', sfd, 0], [ret, [nil]]],
                        ['if', ['u>=', sfd, 4096], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                        [
                            'let',
                            [[sa, i64, ['ptr->i64', [alloca, 112]]], [rc, i64, -4]],
                            ['call-void', "rt_w1s_fill_sockaddr", sa, path],
                            [while, ['==', rc, -4], ['set!', rc, [sys, connect, sfd, sa, 110]]],
                            ['if', ['<', rc, 0], [progn, ['sys-void', close, sfd], [ret, [nil]]]],
                            [tailcall, "rt_w1s_ux_fd_publish", sfd]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_unix_accept",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            ['call-void', "rt_w1s_helper_reap", 100],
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
                        [[cfd, i64, -4]],
                        [while, ['==', cfd, -4], ['set!', cfd, [sys, accept4, lfd, 0, 0, 524288]]],
                        ['sys-void', close, lfd],
                        ['if', ['<', cfd, 0], [ret, [nil]]],
                        [tailcall, "rt_w1s_ux_fd_publish", cfd]
                    ]
                ]
            ]
        ]
    ].

%% Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_unix_routines_part_03() ->
    [
        [
            routine,
            "rt_w1s_ux_read_line_impl",
            [[h, val], [max_b, i64], [tmo_ms, i64]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[fd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 0]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    [
                        'let',
                        [[tc, i64, ['tc-load', base]], [deadline, i64, -1]],
                        [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, ['+', fd, 1]],
                        [
                            'if',
                            ['>=', tmo_ms, 0],
                            [
                                'let',
                                [[now, i64, [call, "rt_w1s_now_ns"]]],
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
                                [buf, i64, 0],
                                [sbuf, i64, ['ptr->i64', [alloca, 4096]]]
                            ],
                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                            [
                                'let',
                                [
                                    [n, i64, 0],
                                    [got, i64, 0],
                                    [failed, i64, 0],
                                    [peek_buf, i64, ['ptr->i64', [alloca, 4096]]],
                                    [pflags, i64, ['if', ['>=', deadline, 0], 66, 2]]
                                ],
                                [
                                    while,
                                    ['==', 1, 1],
                                    [
                                        'if',
                                        ['>=', deadline, 0],
                                        [
                                            'let',
                                            [[left, i64, ['-', deadline, [call, "rt_w1s_now_ns"]]]],
                                            ['if', ['<=', left, 0], [progn, ['set!', failed, 1], [break]]]
                                        ]
                                    ],
                                    ['if', ['u>=', n, cap], [progn, ['set!', failed, 1], [break]]],
                                    [
                                        'let*',
                                        [
                                            [rem_cap, i64, ['-', cap, n]],
                                            [want, i64, ['if', ['>', rem_cap, 4096], 4096, rem_cap]],
                                            [rc, i64, [sys, recvfrom, fd, peek_buf, want, pflags, 0, 0]]
                                        ],
                                        ['if', ['==', rc, -4], [continue]],
                                        [
                                            'if',
                                            ['and', ['>=', deadline, 0], ['==', rc, -11]],
                                            [
                                                'let',
                                                [[left, i64, ['-', deadline, [call, "rt_w1s_now_ns"]]]],
                                                ['if', ['<=', left, 0], [progn, ['set!', failed, 1], [break]]],
                                                [
                                                    'let',
                                                    [[prc, i64, [call, "rt_w1s_ppoll_fd", fd, 1, left]]],
                                                    ['if', ['or', ['==', prc, -4], ['>', prc, 0]], [continue]],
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
                                                [
                                                    [consume, i64, ['if', ['!=', found_nl, 0], ['+', j, 1], rc]],
                                                    [cflags, i64, ['if', ['>=', deadline, 0], 64, 0]],
                                                    [off, i64, 0],
                                                    [c_err, i64, 0]
                                                ],
                                                [
                                                    'if',
                                                    ['and', ['==', buf, 0], ['>', ['+', n, consume], 4096]],
                                                    [
                                                        progn,
                                                        [
                                                            'if',
                                                            ['==', [call, "rt_w1s_sb_fits", cap], 0],
                                                            [
                                                                progn,
                                                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                                                ['sys-void', close, fd],
                                                                ['call-void', "rt_sandbox_mem_err"],
                                                                [ret, [nil]]
                                                            ]
                                                        ],
                                                        [
                                                            'let',
                                                            [[mb, i64, [call, "rt_w1s_mmap_anon", cap, 0]]],
                                                            ['if', ['<=', mb, 0], [progn, ['set!', failed, 1], [break]]],
                                                            ['set!', buf, mb],
                                                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, buf],
                                                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, cap],
                                                            [
                                                                'let',
                                                                [[ci, i64, 0]],
                                                                [
                                                                    while,
                                                                    ['<', ci, n],
                                                                    [store, i8, ['i64->ptr', buf], ci, [load, i8, ['i64->ptr', sbuf], ci]],
                                                                    ['set!', ci, ['+', ci, 1]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    'let',
                                                    [[dst, i64, ['if', ['!=', buf, 0], buf, sbuf]]],
                                                    [
                                                        while,
                                                        ['<', off, consume],
                                                        [
                                                            'let',
                                                            [[crc, i64, [sys, recvfrom, fd, ['+', ['+', dst, n], off], ['-', consume, off], cflags, 0, 0]]],
                                                            [
                                                                'if',
                                                                ['==', crc, -4],
                                                                [
                                                                    progn,
                                                                    [
                                                                        'if',
                                                                        ['and', ['>=', deadline, 0], ['<=', ['-', deadline, [call, "rt_w1s_now_ns"]], 0]],
                                                                        [progn, ['set!', c_err, 1], [break]]
                                                                    ],
                                                                    [continue]
                                                                ]
                                                            ],
                                                            [
                                                                'if',
                                                                ['and', ['>=', deadline, 0], ['==', crc, -11]],
                                                                [
                                                                    'let',
                                                                    [[left, i64, ['-', deadline, [call, "rt_w1s_now_ns"]]]],
                                                                    ['if', ['<=', left, 0], [progn, ['set!', c_err, 1], [break]]],
                                                                    [
                                                                        'let',
                                                                        [[prc, i64, [call, "rt_w1s_ppoll_fd", fd, 1, left]]],
                                                                        ['if', ['or', ['==', prc, -4], ['>', prc, 0]], [continue]],
                                                                        ['set!', c_err, 1],
                                                                        [break]
                                                                    ]
                                                                ]
                                                            ],
                                                            ['if', ['<=', crc, 0], [progn, ['set!', c_err, 1], [break]]],
                                                            ['set!', off, ['+', off, crc]]
                                                        ]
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
                                [store, i64, ['i64->ptr', ['+', tc, 65520]], 0, 0],
                                ['sys-void', close, fd],
                                [
                                    'if',
                                    ['or', ['!=', failed, 0], ['==', got, 0]],
                                    [
                                        progn,
                                        [
                                            'if',
                                            ['!=', buf, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                ['sys-void', munmap, buf, cap]
                                            ]
                                        ],
                                        [ret, [nil]]
                                    ]
                                ],
                                [
                                    'let',
                                    [[src, i64, ['if', ['!=', buf, 0], buf, sbuf]]],
                                    [
                                        'if',
                                        ['and', ['>', n, 0], ['==', [zext, i64, [load, i8, ['i64->ptr', src], ['-', n, 1]]], 13]],
                                        ['set!', n, ['-', n, 1]]
                                    ],
                                    [
                                        'if',
                                        [
                                            'and',
                                            ['!=', buf, 0],
                                            ['>', n, 0],
                                            ['==', [call, "rt_w1s_sb_fits", ['+', cap, ['and', ['+', n, 24], -8]]], 0]
                                        ],
                                        [
                                            progn,
                                            [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                            [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                            ['sys-void', munmap, buf, cap],
                                            ['call-void', "rt_sandbox_mem_err"],
                                            [ret, [nil]]
                                        ]
                                    ],
                                    [
                                        'let',
                                        [[s, val, [call, "rt_w1s_str_from_buf", src, n]]],
                                        [
                                            'if',
                                            ['!=', buf, 0],
                                            [
                                                progn,
                                                [store, i64, ['i64->ptr', ['+', tc, 88]], 0, 0],
                                                [store, i64, ['i64->ptr', ['+', tc, 312]], 0, 0],
                                                ['sys-void', munmap, buf, cap]
                                            ]
                                        ],
                                        [ret, s]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines.
% local
xa_air_rt_w1s_unix_routines_part_04() ->
    [
        [
            routine,
            "rt_b_unix_read_line",
            [[h, val]],
            '->',
            [val],
            [tailcall, "rt_w1s_ux_read_line_impl", h, 16777216, -1]
        ],
        [
            routine,
            "rt_b_unix_read_line_bounded",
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
                    [tailcall, "rt_w1s_ux_read_line_impl", h, mb, tm]
                ]
            ]
        ],
        [
            routine,
            "rt_b_unix_write",
            [[h, val], [s, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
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
                        'let*',
                        [
                            [so, i64, ['-', sw, 2]],
                            [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                            [p, i64, ['+', so, 16]],
                            ['rem', i64, slen],
                            [ok, i64, 1]
                        ],
                        [
                            while,
                            ['>', 'rem', 0],
                            [
                                'let',
                                [[rc, i64, [sys, sendto, fd, p, 'rem', 16384, 0, 0]]],
                                ['if', ['==', rc, -4], [continue]],
                                ['if', ['<=', rc, 0], [progn, ['set!', ok, 0], [break]]],
                                ['set!', p, ['+', p, rc]],
                                ['set!', 'rem', ['-', 'rem', rc]]
                            ]
                        ],
                        ['sys-void', close, fd],
                        [ret, ['if', ['!=', ok, 0], ['$alien:sym:true'], [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_unix_write_bounded",
            [[h, val], [s, val], [timeout_ms, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_ux_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]], [sw, i64, ['val->i64', s]], [tw, i64, ['val->i64', timeout_ms]]],
                [
                    'if',
                    ['or', ['!=', ['and', hw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', sw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[tm, i64, [sar, tw, 3]]],
                    ['if', ['or', ['<', tm, 1], ['>', tm, 60000]], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                    [
                        'let',
                        [[fd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 0]]],
                        ['if', ['<', fd, 0], [ret, [nil]]],
                        [
                            'let',
                            [[now, i64, [call, "rt_w1s_now_ns"]]],
                            ['if', ['<', now, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                            [
                                'let',
                                [[deadline, i64, 0]],
                                [
                                    'let-mv',
                                    [[dl, i64], [ovf, b1]],
                                    ['add-ovf', now, ['*', tm, 1000000]],
                                    ['if', ovf, [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                    ['set!', deadline, dl]
                                ],
                                [
                                    'let*',
                                    [
                                        [so, i64, ['-', sw, 2]],
                                        ['rem', i64, [load, i64, ['i64->ptr', so], 8]],
                                        [p, i64, ['+', so, 16]],
                                        [ok, i64, 1]
                                    ],
                                    [
                                        while,
                                        ['>', 'rem', 0],
                                        [
                                            'let',
                                            [[left, i64, ['-', deadline, [call, "rt_w1s_now_ns"]]]],
                                            ['if', ['<=', left, 0], [progn, ['set!', ok, 0], [break]]]
                                        ],
                                        [
                                            'let',
                                            [[rc, i64, [sys, sendto, fd, p, 'rem', 16448, 0, 0]]],
                                            ['if', ['==', rc, -4], [continue]],
                                            [
                                                'if',
                                                ['==', rc, -11],
                                                [
                                                    'let',
                                                    [[left, i64, ['-', deadline, [call, "rt_w1s_now_ns"]]]],
                                                    ['if', ['<=', left, 0], [progn, ['set!', ok, 0], [break]]],
                                                    [
                                                        'let',
                                                        [[prc, i64, [call, "rt_w1s_ppoll_fd", fd, 4, left]]],
                                                        ['if', ['or', ['==', prc, -4], ['>', prc, 0]], [continue]],
                                                        ['set!', ok, 0],
                                                        [break]
                                                    ]
                                                ]
                                            ],
                                            ['if', ['<=', rc, 0], [progn, ['set!', ok, 0], [break]]],
                                            ['set!', p, ['+', p, rc]],
                                            ['set!', 'rem', ['-', 'rem', rc]]
                                        ]
                                    ],
                                    ['sys-void', close, fd],
                                    [ret, ['if', ['!=', ok, 0], ['$alien:sym:true'], [nil]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_b_unix_close",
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
                    [[fd, i64, [call, "rt_w1s_ux_fd_get", [sar, hw, 3], 1]]],
                    ['if', ['<', fd, 0], [ret, [nil]]],
                    ['sys-void', close, fd],
                    [ret, ['$alien:sym:true']]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_shm_sb_chk",
            nil,
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1s_chk_cap", 8],
            ['if', ['==', ['tc-load', sandbox], 2], ['call-void', "rt_sb_cap_err"]]
        ],
        [
            routine,
            "rt_w1s_shm_unmap",
            [[base, i64], [sz, i64], [fd1, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['if', ['and', ['>', base, 0], ['>', sz, 0]], ['sys-void', munmap, base, sz]],
            ['if', ['>', fd1, 0], ['sys-void', close, ['-', fd1, 1]]]
        ]
    ].

%% Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines.
% local
xa_air_rt_w1s_unix_routines_part_05() ->
    [
        [
            routine,
            "rt_w1s_shm_peer_dead",
            [[fd1, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', fd1, 0], [ret, 0]],
            [
                impl,
                [apple, [ret, 0]],
                [
                    portable,
                    [
                        'let',
                        [[rc, i64, [sys, flock, ['-', fd1, 1], 5]]],
                        ['if', ['==', rc, 0], [progn, ['sys-void', flock, ['-', fd1, 1], 8], [ret, 1]]],
                        [ret, 0]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_shm_release",
            [[idx, i64], [poison, i64]],
            '->',
            nil,
            [attrs, noguard],
            ['call-void', "rt_w1s_ux_lock"],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_shm_tab"], [shl, idx, 6]]]],
                    [st, i64, [load, i64, sp, 24]]
                ],
                [
                    'if',
                    ['!=', ['and', st, 1], 0],
                    [
                        'let',
                        [[base, i64, [load, i64, sp, 8]], [sz, i64, [load, i64, sp, 16]], [fd1, i64, [load, i64, sp, 48]]],
                        [memset, sp, 0, 64],
                        ['call-void', "rt_w1s_ux_unlock"],
                        ['call-void', "rt_w1s_shm_unmap", base, sz, fd1]
                    ],
                    [progn, [store, i64, sp, 24, ['if', ['!=', poison, 0], 4, 0]], ['call-void', "rt_w1s_ux_unlock"]]
                ]
            ]
        ]
    ].

%% Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
% local
xa_air_rt_w1s_unix_routines_part_06() ->
    [
        [
            routine,
            "rt_b_shm_ring_attach",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_shm_sb_chk"],
            [
                'let',
                [[w, i64, ['val->i64', path]]],
                ['if', ['!=', ['and', w, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                [
                    'let',
                    [[slen, i64, [load, i64, ['i64->ptr', ['-', w, 2]], 8]]],
                    ['if', ['<', slen, 1], [ret, [nil]]],
                    ['call-void', "rt_w1s_str_check_no_nul", path],
                    [
                        impl,
                        [apple, [ret, [nil]]],
                        [
                            portable,
                            [
                                'let',
                                [
                                    [oflags, i64, ['if', ['==', ['arch-id'], 0], 655362, 557058]],
                                    [p_cstr, i64, ['+', ['-', ['val->i64', path], 2], 16]],
                                    [fd, i64, -4]
                                ],
                                [while, ['==', fd, -4], ['set!', fd, [sys, openat, -100, p_cstr, oflags, 0]]],
                                ['if', ['<', fd, 0], [ret, [nil]]],
                                [
                                    'let*',
                                    [[stb, ptr, [alloca, 48]], [src, i64, [call, "rt_w1s_stat_fd", fd, stb]]],
                                    ['if', ['<', src, 0], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                    [
                                        'let',
                                        [[mode, i64, [load, i64, stb, 0]], [fsize, i64, [load, i64, stb, 8]]],
                                        [
                                            'if',
                                            ['or', ['!=', ['and', mode, 61440], 32768], ['<', fsize, 65536], ['>', fsize, 268435456]],
                                            [progn, ['sys-void', close, fd], [ret, [nil]]]
                                        ],
                                        [
                                            'let',
                                            [[base, i64, [sys, mmap, 0, fsize, 3, 1, fd, 0]]],
                                            ['if', ['or', ['<=', base, 0], ['u>', base, -4096]], [progn, ['sys-void', close, fd], [ret, [nil]]]],
                                            [
                                                'let*',
                                                [
                                                    [bp, ptr, ['i64->ptr', base]],
                                                    [m_lo, i64, [zext, i64, [load, i32, bp, 0]]],
                                                    [m_hi, i64, [zext, i64, [load, i32, bp, 4]]],
                                                    [ver, i64, [zext, i64, [load, i32, bp, 8]]],
                                                    [hflags, i64, [zext, i64, ['load-acq', i32, bp, 12]]],
                                                    [req_off, i64, [zext, i64, [load, i32, bp, 16]]],
                                                    [req_cap, i64, [zext, i64, [load, i32, bp, 20]]],
                                                    [resp_off, i64, [zext, i64, [load, i32, bp, 24]]],
                                                    [resp_cap, i64, [zext, i64, [load, i32, bp, 28]]],
                                                    [rq_seq, i64, [zext, i64, ['load-acq', i32, bp, 32]]],
                                                    [rs_seq, i64, [zext, i64, ['load-acq', i32, bp, 44]]],
                                                    [req_end, i64, ['+', req_off, req_cap]],
                                                    [resp_end, i64, ['+', resp_off, resp_cap]]
                                                ],
                                                [
                                                    'if',
                                                    [
                                                        'or',
                                                        ['!=', m_lo, 1313620312],
                                                        ['!=', m_hi, 827148371],
                                                        ['!=', ver, 2],
                                                        ['!=', ['and', hflags, 1], 0],
                                                        ['!=', rs_seq, rq_seq],
                                                        ['u>', rq_seq, 2147483647],
                                                        ['<', req_off, 64],
                                                        ['!=', ['and', req_off, 63], 0],
                                                        ['<', req_cap, 4096],
                                                        ['>', req_end, fsize],
                                                        ['<', resp_off, 64],
                                                        ['!=', ['and', resp_off, 63], 0],
                                                        ['<', resp_cap, 4096],
                                                        ['>', resp_end, fsize],
                                                        ['and', ['>', req_end, resp_off], ['>', resp_end, req_off]]
                                                    ],
                                                    [progn, ['sys-void', munmap, base, fsize], ['sys-void', close, fd], [ret, [nil]]]
                                                ],
                                                [
                                                    'let',
                                                    [[fd1, i64, 0]],
                                                    ['if', ['!=', ['and', hflags, 2], 0], ['set!', fd1, ['+', fd, 1]], ['sys-void', close, fd]],
                                                    [
                                                        'if',
                                                        ['!=', [call, "rt_w1s_shm_peer_dead", fd1], 0],
                                                        [progn, ['call-void', "rt_w1s_shm_unmap", base, fsize, fd1], [ret, [nil]]]
                                                    ],
                                                    ['call-void', "rt_w1s_ux_lock"],
                                                    [
                                                        'let',
                                                        [[tab, i64, ['sym-addr', "rt_shm_tab"]], [idx, i64, -1], [i, i64, 0]],
                                                        [
                                                            while,
                                                            ['<', i, 32],
                                                            [
                                                                'let',
                                                                [[ep, ptr, ['i64->ptr', ['+', tab, [shl, i, 6]]]]],
                                                                [
                                                                    'if',
                                                                    ['and', ['==', [load, i64, ep, 0], 0], ['==', [load, i64, ep, 24], 0]],
                                                                    [progn, ['set!', idx, i], [break]]
                                                                ]
                                                            ],
                                                            ['set!', i, ['+', i, 1]]
                                                        ],
                                                        [
                                                            'if',
                                                            ['<', idx, 0],
                                                            [
                                                                progn,
                                                                ['call-void', "rt_w1s_ux_unlock"],
                                                                ['call-void', "rt_w1s_shm_unmap", base, fsize, fd1],
                                                                [ret, [nil]]
                                                            ]
                                                        ],
                                                        [
                                                            'let*',
                                                            [[gp, ptr, ['i64->ptr', ['sym-addr', "rt_shm_generation"]]], [gen, i64, [load, i64, gp, 0]]],
                                                            [
                                                                'if',
                                                                ['u>=', gen, 18014398509481983],
                                                                [
                                                                    progn,
                                                                    ['call-void', "rt_w1s_ux_unlock"],
                                                                    ['call-void', "rt_w1s_shm_unmap", base, fsize, fd1],
                                                                    [ret, [nil]]
                                                                ]
                                                            ],
                                                            ['set!', gen, ['+', gen, 1]],
                                                            [store, i64, gp, 0, gen],
                                                            [
                                                                'let',
                                                                [[handle, i64, ['or', [shl, gen, 5], idx]], [sp, ptr, ['i64->ptr', ['+', tab, [shl, idx, 6]]]]],
                                                                [store, i64, sp, 0, handle],
                                                                [store, i64, sp, 8, base],
                                                                [store, i64, sp, 16, fsize],
                                                                [store, i64, sp, 24, 0],
                                                                [store, i64, sp, 32, ['or', req_off, [shl, req_cap, 32]]],
                                                                [store, i64, sp, 40, ['or', resp_off, [shl, resp_cap, 32]]],
                                                                [store, i64, sp, 48, fd1],
                                                                [store, i64, sp, 56, 0],
                                                                ['call-void', "rt_w1s_ux_unlock"],
                                                                [ret, ['fix-word', [shl, handle, 3]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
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

%% Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines.
% local
xa_air_rt_w1s_unix_routines_part_07() ->
    [
        [
            routine,
            "rt_w1s_shm_classify",
            [[bp, ptr], [want, i64], [rs, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['==', ['and', rs, 2147483647], want], [ret, 1]],
            ['if', ['!=', ['and', rs, 2147483648], 0], [ret, 2]],
            [
                'if',
                ['!=', ['and', [zext, i64, ['load-acq', i32, bp, 12]], 1], 0],
                [
                    'if',
                    ['==', ['and', [zext, i64, ['load-acq', i32, bp, 44]], 2147483647], want],
                    [ret, 1],
                    [ret, 2]
                ]
            ],
            [ret, 0]
        ],
        [
            routine,
            "rt_w1s_shm_deadline",
            [[tmo, i64]],
            '->',
            [i64],
            [attrs, noguard],
            ['if', ['<=', tmo, 0], [ret, -1]],
            [
                'let',
                [[now, i64, [call, "rt_w1s_now_ns"]]],
                ['if', ['<', now, 0], [ret, -1]],
                [
                    'let-mv',
                    [[dl, i64], [ovf, b1]],
                    ['add-ovf', now, ['*', tmo, 1000000]],
                    [ret, ['if', ovf, 9223372036854775807, dl]]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_shm_call_begin",
            [[h, val], [req, val], [timeout_ms, val]],
            '->',
            [i64],
            ['call-void', "rt_w1s_shm_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]], [rw, i64, ['val->i64', req]], [tw, i64, ['val->i64', timeout_ms]]],
                [
                    'if',
                    ['or', ['!=', ['and', hw, 7], 0], ['!=', ['and', tw, 7], 0]],
                    [progn, ['call-void', "rt_err_not_num"], [ret, -1]]
                ],
                ['if', ['!=', ['and', rw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, -1]]],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]], [tmo, i64, [sar, tw, 3]], [ro, i64, ['-', rw, 2]]],
                    ['if', ['or', ['<', hi, 32], ['<', tmo, 0], ['>', tmo, 3600000]], [ret, -1]],
                    [
                        'let',
                        [
                            [idx, i64, ['and', hi, 31]],
                            [rlen, i64, [load, i64, ['i64->ptr', ro], 8]],
                            [base, i64, 0],
                            [reqw, i64, 0]
                        ],
                        ['call-void', "rt_w1s_ux_lock"],
                        [
                            'let',
                            [[sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_shm_tab"], [shl, idx, 6]]]]],
                            [
                                'if',
                                ['or', ['!=', [load, i64, sp, 0], hi], ['!=', [load, i64, sp, 24], 0]],
                                [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, -1]]
                            ],
                            ['set!', reqw, [load, i64, sp, 32]],
                            ['if', ['u>', rlen, [shr, reqw, 32]], [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, -1]]],
                            [store, i64, sp, 24, 2],
                            ['set!', base, [load, i64, sp, 8]],
                            ['call-void', "rt_w1s_ux_unlock"],
                            [
                                'let*',
                                [
                                    [bp, ptr, ['i64->ptr', base]],
                                    [cur_req, i64, [zext, i64, ['load-acq', i32, bp, 32]]],
                                    [rs, i64, [zext, i64, ['load-acq', i32, bp, 44]]]
                                ],
                                [
                                    'if',
                                    [
                                        'or',
                                        ['!=', ['and', [zext, i64, ['load-acq', i32, bp, 12]], 1], 0],
                                        ['u>', cur_req, 2147483647],
                                        ['!=', rs, cur_req]
                                    ],
                                    [progn, ['call-void', "rt_w1s_shm_release", idx, 1], [ret, -1]]
                                ],
                                [
                                    'if',
                                    ['>', rlen, 0],
                                    [memcpy, ['i64->ptr', ['+', base, ['and', reqw, 4294967295]]], ['i64->ptr', ['+', ro, 16]], rlen]
                                ],
                                ['store-rel', i32, bp, 36, [trunc, i32, rlen]],
                                [
                                    'let',
                                    [[new_req, i64, ['and', ['+', cur_req, 1], 2147483647]]],
                                    [store, i64, sp, 56, new_req],
                                    ['store-rel', i32, bp, 32, [trunc, i32, new_req]],
                                    [fence],
                                    [
                                        'if',
                                        ['!=', [zext, i64, ['load-acq', i32, bp, 40]], 0],
                                        ['sys-void', futex, ['+', base, 32], 1, 1, 0, 0, 0]
                                    ],
                                    [ret, idx]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_w1s_shm_call_wait",
            [[idx, i64], [spin_iters, i64], [deadline_ns, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_shm_tab"], [shl, idx, 6]]]],
                    [base, i64, [load, i64, sp, 8]],
                    [fd1, i64, [load, i64, sp, 48]],
                    [want, i64, [load, i64, sp, 56]],
                    [bp, ptr, ['i64->ptr', base]],
                    [ts, ptr, [alloca, 16]],
                    [fast_lim, i64, ['if', ['and', ['>=', deadline_ns, 0], ['>', spin_iters, 1024]], 1024, spin_iters]],
                    [spin, i64, 0]
                ],
                [
                    while,
                    ['<', spin, fast_lim],
                    [
                        'let',
                        [[s0, i64, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]]],
                        ['if', ['!=', s0, 0], [ret, s0]]
                    ],
                    ['spin-hint'],
                    ['set!', spin, ['+', spin, 1]]
                ],
                [
                    'let',
                    [[s1, i64, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]]],
                    ['if', ['or', ['!=', s1, 0], ['<', deadline_ns, 0]], [ret, s1]]
                ],
                [
                    'if',
                    ['>=', spin_iters, 4000],
                    [
                        'let',
                        [[t0, i64, [call, "rt_w1s_now_ns"]]],
                        [
                            'if',
                            ['>=', t0, 0],
                            [
                                'if',
                                ['>=', t0, deadline_ns],
                                [ret, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]],
                                [
                                    'let-mv',
                                    [[spin_dl, i64], [ovf, b1]],
                                    ['add-ovf', t0, 4000000],
                                    [
                                        'let',
                                        [
                                            [cap_dl, i64, ['if', ['or', ovf, ['>=', spin_dl, deadline_ns]], deadline_ns, spin_dl]],
                                            [keep, i64, 1]
                                        ],
                                        [
                                            while,
                                            ['==', keep, 1],
                                            [
                                                'let',
                                                [[k, i64, 0]],
                                                [
                                                    while,
                                                    ['<', k, 1024],
                                                    [
                                                        'let',
                                                        [[sk, i64, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]]],
                                                        ['if', ['!=', sk, 0], [ret, sk]]
                                                    ],
                                                    ['spin-hint'],
                                                    ['set!', k, ['+', k, 1]]
                                                ]
                                            ],
                                            [
                                                'let',
                                                [[tn, i64, [call, "rt_w1s_now_ns"]]],
                                                [
                                                    'if',
                                                    ['<', tn, 0],
                                                    ['set!', keep, 0],
                                                    [
                                                        'if',
                                                        ['>=', tn, deadline_ns],
                                                        [ret, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]],
                                                        ['if', ['>=', tn, cap_dl], ['set!', keep, 0]]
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
                    while,
                    ['==', 1, 1],
                    ['store-rel', i32, bp, 52, [trunc, i32, 1]],
                    [fence],
                    [
                        'let*',
                        [
                            [rs, i64, [zext, i64, ['load-acq', i32, bp, 44]]],
                            [s2, i64, [call, "rt_w1s_shm_classify", bp, want, rs]]
                        ],
                        ['if', ['!=', s2, 0], [progn, ['store-rel', i32, bp, 52, [trunc, i32, 0]], [ret, s2]]],
                        [
                            'let',
                            [[now, i64, [call, "rt_w1s_now_ns"]]],
                            [
                                'if',
                                ['or', ['<', now, 0], ['>=', now, deadline_ns]],
                                [
                                    progn,
                                    ['store-rel', i32, bp, 52, [trunc, i32, 0]],
                                    [ret, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]]
                                ]
                            ],
                            [
                                'let',
                                [[slice, i64, ['-', deadline_ns, now]]],
                                ['if', ['>', slice, 100000000], ['set!', slice, 100000000]],
                                [store, i64, ts, 0, [sdiv, slice, 1000000000]],
                                [store, i64, ts, 8, [srem, slice, 1000000000]],
                                ['sys-void', futex, ['+', base, 44], 0, rs, ['ptr->i64', ts], 0, 0],
                                ['store-rel', i32, bp, 52, [trunc, i32, 0]],
                                [
                                    'let',
                                    [[s3, i64, [call, "rt_w1s_shm_classify", bp, want, [zext, i64, ['load-acq', i32, bp, 44]]]]],
                                    ['if', ['!=', s3, 0], [ret, s3]]
                                ],
                                ['if', ['!=', [call, "rt_w1s_shm_peer_dead", fd1], 0], [ret, 3]]
                            ]
                        ]
                    ]
                ],
                [ret, 0]
            ]
        ]
    ].

%% Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
% local
xa_air_rt_w1s_unix_routines_part_08() ->
    [
        [
            routine,
            "rt_w1s_shm_call_finish",
            [[hi, i64], [idx, i64], [st, i64]],
            '->',
            [val],
            [attrs, noguard],
            ['if', ['!=', st, 1], [progn, ['call-void', "rt_w1s_shm_release", idx, 1], [ret, [nil]]]],
            [
                'let*',
                [
                    [ent, i64, ['+', ['sym-addr', "rt_shm_tab"], [shl, idx, 6]]],
                    [base, i64, [load, i64, ['i64->ptr', ent], 8]],
                    [want, i64, [load, i64, ['i64->ptr', ent], 56]],
                    [respw, i64, [load, i64, ['i64->ptr', ent], 40]],
                    [rlen, i64, [zext, i64, ['load-acq', i32, ['i64->ptr', base], 48]]]
                ],
                [
                    'if',
                    ['u>', rlen, [shr, respw, 32]],
                    [progn, ['call-void', "rt_w1s_shm_release", idx, 1], [ret, [nil]]]
                ],
                ['call-void', "rt_w1s_shm_release", idx, 0],
                ['if', ['==', rlen, 0], [ret, [data, "rt_d_empty"]]],
                [
                    'let*',
                    [
                        [
                            out,
                            val,
                            [
                                'if',
                                ['u>', rlen, 67108864],
                                [call, "rt_w1s_str_alloc_large", rlen, 0],
                                [call, "rt_str_alloc", rlen]
                            ]
                        ],
                        [sp, ptr, ['i64->ptr', ent]],
                        [bp, ptr, ['i64->ptr', base]]
                    ],
                    ['call-void', "rt_w1s_ux_lock"],
                    [
                        'if',
                        ['or', ['!=', [load, i64, sp, 0], hi], ['!=', [load, i64, sp, 24], 0]],
                        [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, [nil]]]
                    ],
                    [
                        'if',
                        [
                            'or',
                            ['!=', [zext, i64, ['load-acq', i32, bp, 32]], want],
                            ['!=', ['and', [zext, i64, ['load-acq', i32, bp, 44]], 2147483647], want]
                        ],
                        [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, [nil]]]
                    ],
                    [store, i64, sp, 24, 2],
                    ['call-void', "rt_w1s_ux_unlock"],
                    [
                        memcpy,
                        ['i64->ptr', ['+', ['-', ['val->i64', out], 2], 16]],
                        ['i64->ptr', ['+', base, ['and', respw, 4294967295]]],
                        rlen
                    ],
                    ['call-void', "rt_w1s_shm_release", idx, 0],
                    [ret, out]
                ]
            ]
        ],
        [
            routine,
            "rt_b_shm_ring_call",
            [[h, val], [req, val], [timeout_ms, val]],
            '->',
            [val],
            [
                'let',
                [[idx, i64, [call, "rt_w1s_shm_call_begin", h, req, timeout_ms]]],
                ['if', ['<', idx, 0], [ret, [nil]]],
                [
                    'let',
                    [[st, i64, [call, "rt_w1s_shm_call_wait", idx, 256, -1]]],
                    [
                        'if',
                        ['==', st, 0],
                        [
                            'let',
                            [[tmo, i64, [sar, ['val->i64', timeout_ms], 3]]],
                            [
                                'if',
                                ['<=', tmo, 0],
                                ['set!', st, [call, "rt_w1s_shm_call_wait", idx, 3744, -1]],
                                [
                                    'let',
                                    [[dl, i64, [call, "rt_w1s_shm_deadline", tmo]]],
                                    ['set!', st, [call, "rt_w1s_shm_call_wait", idx, 4000, dl]]
                                ]
                            ]
                        ]
                    ],
                    [tailcall, "rt_w1s_shm_call_finish", [sar, ['val->i64', h], 3], idx, st]
                ]
            ]
        ],
        [
            routine,
            "rt_b_shm_ring_close",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_shm_sb_chk"],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                ['if', ['!=', ['and', hw, 7], 0], [progn, ['call-void', "rt_err_not_num"], [ret, [nil]]]],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    ['if', ['<', hi, 32], [ret, [nil]]],
                    [
                        'let',
                        [[idx, i64, ['and', hi, 31]]],
                        ['call-void', "rt_w1s_ux_lock"],
                        [
                            'let*',
                            [
                                [sp, ptr, ['i64->ptr', ['+', ['sym-addr', "rt_shm_tab"], [shl, idx, 6]]]],
                                [cur, i64, [load, i64, sp, 0]],
                                [st, i64, [load, i64, sp, 24]]
                            ],
                            [
                                'if',
                                ['or', ['!=', cur, hi], ['!=', ['and', st, 1], 0]],
                                [progn, ['call-void', "rt_w1s_ux_unlock"], [ret, [nil]]]
                            ],
                            [
                                'if',
                                ['!=', ['and', st, 2], 0],
                                [
                                    progn,
                                    [store, i64, sp, 0, 0],
                                    [store, i64, sp, 24, ['or', st, 1]],
                                    ['call-void', "rt_w1s_ux_unlock"],
                                    [ret, ['$alien:sym:true']]
                                ],
                                [
                                    'let',
                                    [[base, i64, [load, i64, sp, 8]], [sz, i64, [load, i64, sp, 16]], [fd1, i64, [load, i64, sp, 48]]],
                                    [memset, sp, 0, 64],
                                    ['call-void', "rt_w1s_ux_unlock"],
                                    ['call-void', "rt_w1s_shm_unmap", base, sz, fd1],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts.
xa_air_rt_w1s_unix_routines() ->
    append(
        xa_air_rt_w1s_unix_routines_part_01(),
        xa_air_rt_w1s_unix_routines_part_02(),
        xa_air_rt_w1s_unix_routines_part_03(),
        xa_air_rt_w1s_unix_routines_part_04(),
        xa_air_rt_w1s_unix_routines_part_05(),
        xa_air_rt_w1s_unix_routines_part_06(),
        xa_air_rt_w1s_unix_routines_part_07(),
        xa_air_rt_w1s_unix_routines_part_08()
    ).

