% [Alien pure view (erlang) | 23 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_acr_dio_data_ir/0, xa_acr_dio_data_labels/0, xa_acr_dio_reloc_targets/0, xa_acr_dio_forms/0, xa_acr_dio_expected_sigs/0, xa_acr_dio_bclo_fn_lbls/1]).

%% Tail-recursively reverse-prepend elements of rxs onto acc.
% local
xa_acr_dio_rev_prepend(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_acr_dio_rev_prepend(al_cdr(Rxs), al_cons(al_car(Rxs), Acc))
    end.

%% Tail-recursively fold a list of form groups into a single reversed accumulator.
% local
xa_acr_dio_concat_rev(Groups, Acc) ->
    case (Groups =:= nil orelse Groups =:= []) of
        true -> Acc;
        false -> xa_acr_dio_concat_rev(al_cdr(Groups), xa_acr_dio_rev_prepend(al_car(Groups), Acc))
    end.

%% Flatten a list of Alien-S v2 form groups preserving declaration order.
% local
xa_acr_dio_concat(Groups) ->
    lists:reverse(xa_acr_dio_concat_rev(Groups, nil)).

%% Emit forward normalized .data IR for dirty I/O pool state and first-class builtin closures.
xa_acr_dio_data_ir() ->
    lists:reverse(begin
    _Th1 = xa_asm(
        nil,
        align8(),
        label("acr_dio_inited"),
        quad_data(0),
        label("acr_dio_init_lock"),
        quad_data(0),
        label("acr_dio_nworkers"),
        quad_data(0),
        label("acr_dio_q_lock"),
        quad_data(0),
        label("acr_dio_q_head"),
        quad_data(0),
        label("acr_dio_q_tail"),
        quad_data(0),
        label("acr_dio_q_futex"),
        quad_data(0),
        label("acr_dio_d_head"),
        quad_data(0),
        label("acr_dio_d_tail"),
        quad_data(0),
        label("acr_dio_d_backoff_head"),
        quad_data(0),
        label("acr_dio_d_backoff_tail"),
        quad_data(0),
        label("acr_dio_deferred"),
        quad_data(0),
        label("acr_dio_retry_owner"),
        quad_data(0),
        label("acr_dio_base"),
        quad_data(0),
        label("acr_dio_queued"),
        quad_data(0),
        label("acr_dio_running"),
        quad_data(0),
        label("acr_dio_slow"),
        quad_data(0),
        label("acr_dio_readers"),
        quad_data(0),
        label("acr_dio_stdin_mode"),
        quad_data(0),
        label("acr_dio_proc_refs"),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        quad_data(0),
        label("acr_dio_fast_inited"),
        quad_data(0),
        label("acr_dio_fast_init_lock"),
        quad_data(0),
        label("acr_dio_fast_nworkers"),
        quad_data(0),
        label("acr_dio_fast_q_lock"),
        quad_data(0),
        label("acr_dio_fast_q_head"),
        quad_data(0),
        label("acr_dio_fast_q_tail"),
        quad_data(0),
        label("acr_dio_fast_q_futex"),
        quad_data(0),
        label("acr_dio_fast_base"),
        quad_data(0),
        label("acr_dio_fast_queued"),
        quad_data(0),
        label("acr_dio_fast_running"),
        quad_data(0),
        label("acr_dio_fast_slow"),
        quad_data(0),
        label("acr_dio_fast_readers"),
        quad_data(0)
    ),
    _Th2 = xa_rt_data_bclo("rt_acr_clo_io_read_file", "rt_acr_io_read_file", 1, _Th1),
    _Th3 = xa_rt_data_bclo("rt_acr_clo_io_write_file", "rt_acr_io_write_file", 2, _Th2),
    _Th4 = xa_rt_data_bclo("rt_acr_clo_io_append_file", "rt_acr_io_append_file", 2, _Th3),
    _Th5 = xa_rt_data_bclo("rt_acr_clo_io_bytes_write_file", "rt_acr_io_bytes_write_file", 3, _Th4),
    _Th6 = xa_rt_data_bclo("rt_acr_clo_io_sys_stat", "rt_acr_io_sys_stat", 1, _Th5),
    _Th7 = xa_rt_data_bclo("rt_acr_clo_io_sys_mkdir", "rt_acr_io_sys_mkdir", 1, _Th6),
    _Th8 = xa_rt_data_bclo("rt_acr_clo_io_sys_rename", "rt_acr_io_sys_rename", 2, _Th7),
    _Th9 = xa_rt_data_bclo("rt_acr_clo_io_sys_unlink", "rt_acr_io_sys_unlink", 1, _Th8),
    _Th10 = xa_rt_data_bclo("rt_acr_clo_io_read_line", "rt_acr_io_read_line", 0, _Th9),
    _Th11 = xa_rt_data_bclo("rt_acr_clo_io_sys_exec", "rt_acr_io_sys_exec", 2, _Th10),
    _Th12 = xa_rt_data_bclo("rt_acr_clo_io_proc_spawn", "rt_acr_io_proc_spawn", 1, _Th11),
    _Th13 = xa_rt_data_bclo("rt_acr_clo_io_proc_write", "rt_acr_io_proc_write", 2, _Th12),
    _Th14 = xa_rt_data_bclo("rt_acr_clo_io_proc_read_line", "rt_acr_io_proc_read_line", 1, _Th13),
    _Th15 = xa_rt_data_bclo("rt_acr_clo_io_proc_wait", "rt_acr_io_proc_wait", 1, _Th14),
    _Th16 = xa_rt_data_bclo("rt_acr_clo_io_sys_lstat", "rt_acr_io_sys_lstat", 1, _Th15),
    _Th17 = xa_rt_data_bclo("rt_acr_clo_io_sys_readlink", "rt_acr_io_sys_readlink", 1, _Th16),
    _Th18 = xa_rt_data_bclo("rt_acr_clo_io_sys_getcwd", "rt_acr_io_sys_getcwd", 0, _Th17),
    _Th19 = xa_rt_data_bclo("rt_acr_clo_io_sys_readdir", "rt_acr_io_sys_readdir", 1, _Th18),
    _Th20 = xa_rt_data_bclo("rt_acr_clo_io_shm_ring_call", "rt_acr_io_shm_ring_call", 3, _Th19),
    _Th21 = xa_rt_data_bclo("rt_acr_clo_io_fd_flock", "rt_acr_io_fd_flock", 2, _Th20),
    _Th22 = xa_rt_data_bclo("rt_acr_clo_io_fd_fdatasync", "rt_acr_io_fd_fdatasync", 1, _Th21),
    xa_rt_data_bclo("rt_acr_clo_io_fd_fsync_dir", "rt_acr_io_fd_fsync_dir", 1, _Th22)
end).

%% Return the exact list of static .data labels defined by xa-acr-dio-data-ir.
xa_acr_dio_data_labels() ->
    [
        "acr_dio_inited",
        "acr_dio_init_lock",
        "acr_dio_nworkers",
        "acr_dio_q_lock",
        "acr_dio_q_head",
        "acr_dio_q_tail",
        "acr_dio_q_futex",
        "acr_dio_d_head",
        "acr_dio_d_tail",
        "acr_dio_d_backoff_head",
        "acr_dio_d_backoff_tail",
        "acr_dio_deferred",
        "acr_dio_retry_owner",
        "acr_dio_base",
        "acr_dio_queued",
        "acr_dio_running",
        "acr_dio_slow",
        "acr_dio_readers",
        "acr_dio_stdin_mode",
        "acr_dio_proc_refs",
        "acr_dio_fast_inited",
        "acr_dio_fast_init_lock",
        "acr_dio_fast_nworkers",
        "acr_dio_fast_q_lock",
        "acr_dio_fast_q_head",
        "acr_dio_fast_q_tail",
        "acr_dio_fast_q_futex",
        "acr_dio_fast_base",
        "acr_dio_fast_queued",
        "acr_dio_fast_running",
        "acr_dio_fast_slow",
        "acr_dio_fast_readers",
        "rt_acr_clo_io_read_file",
        "rt_acr_clo_io_write_file",
        "rt_acr_clo_io_append_file",
        "rt_acr_clo_io_bytes_write_file",
        "rt_acr_clo_io_sys_stat",
        "rt_acr_clo_io_sys_mkdir",
        "rt_acr_clo_io_sys_rename",
        "rt_acr_clo_io_sys_unlink",
        "rt_acr_clo_io_read_line",
        "rt_acr_clo_io_sys_exec",
        "rt_acr_clo_io_proc_spawn",
        "rt_acr_clo_io_proc_write",
        "rt_acr_clo_io_proc_read_line",
        "rt_acr_clo_io_proc_wait",
        "rt_acr_clo_io_sys_lstat",
        "rt_acr_clo_io_sys_readlink",
        "rt_acr_clo_io_sys_getcwd",
        "rt_acr_clo_io_sys_readdir",
        "rt_acr_clo_io_shm_ring_call",
        "rt_acr_clo_io_fd_flock",
        "rt_acr_clo_io_fd_fdatasync",
        "rt_acr_clo_io_fd_fsync_dir"
    ].

%% Return the exact quad-label relocation targets referenced by xa-acr-dio-data-ir.
xa_acr_dio_reloc_targets() ->
    [
        "rt_acr_io_read_file",
        "rt_acr_io_write_file",
        "rt_acr_io_append_file",
        "rt_acr_io_bytes_write_file",
        "rt_acr_io_sys_stat",
        "rt_acr_io_sys_mkdir",
        "rt_acr_io_sys_rename",
        "rt_acr_io_sys_unlink",
        "rt_acr_io_read_line",
        "rt_acr_io_sys_exec",
        "rt_acr_io_proc_spawn",
        "rt_acr_io_proc_write",
        "rt_acr_io_proc_read_line",
        "rt_acr_io_proc_wait",
        "rt_acr_io_sys_lstat",
        "rt_acr_io_sys_readlink",
        "rt_acr_io_sys_getcwd",
        "rt_acr_io_sys_readdir",
        "rt_acr_io_shm_ring_call",
        "rt_acr_io_fd_flock",
        "rt_acr_io_fd_fdatasync",
        "rt_acr_io_fd_fsync_dir"
    ].

%% Return static AIR (data ...) forms for dirty I/O env key, empty string, and errors.
% local
xa_acr_dio_data_forms() ->
    [
        [data, "acr_d_env_dirty_workers", "raw", "ALIEN_ACR_DIRTY_WORKERS="],
        [data, "acr_d_dio_empty", "string", ""],
        [data, "acr_d_dio_stdin_path", "raw", "/proc/self/fd/0"],
        [data, "acr_d_msg_dio_init_err", "string", "ACR dirty I/O pool initialization error\n"],
        [data, "acr_d_dio_usrbin", "string", "/usr/bin/"],
        [data, "acr_d_dio_bin", "string", "/bin/"],
        [data, "acr_d_dio_usrlocbin", "string", "/usr/local/bin/"],
        [data, "acr_d_dio_sexec_pre", "string", "sys-exec: cannot execute '"],
        [data, "acr_d_dio_pspawn_pre", "string", "proc-spawn: cannot execute '"],
        [
            data,
            "acr_d_dio_sexec_post",
            "string",
            "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
        ],
        [data, "acr_d_dio_sexec_post2", "string", "'"],
        [data, "acr_d_dio_nl", "string", "\n"],
        [data, "acr_d_dio_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
        [data, "acr_d_dio_proc_handle", "string", "proc: invalid or closed handle\n"],
        [data, "acr_d_dio_proc_full", "string", "proc-spawn: process table full\n"],
        [data, "acr_d_dio_argv_big", "string", "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"],
        [data, "acr_d_dio_argv_bytes", "string", "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"]
    ].

%% Emit the actor-side read-file wrapper that parks the caller during blocking reads.
% local
xa_acr_dio_abi_read() ->
    [
        [
            routine,
            "rt_acr_io_read_file",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [sb, i64, ['tc-load', sandbox]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [rstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [store, i64, ['i64->ptr', job], 16, 1],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, rstack],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, sb],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'if',
                        ['==', [load, i64, ['i64->ptr', job], 88], 7],
                        [
                            'let',
                            [[sfd, i64, [load, i64, ['i64->ptr', job], 56]]],
                            [
                                'if',
                                ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                                [progn, ['sys-void', close, sfd], ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                            ],
                            [store, i64, ['i64->ptr', job], 16, 21],
                            [store, i64, ['i64->ptr', job], 24, sfd],
                            [store, i64, ['i64->ptr', job], 32, rstack],
                            [store, i64, ['i64->ptr', job], 40, 0],
                            [store, i64, ['i64->ptr', job], 48, sb],
                            [store, i64, ['i64->ptr', job], 56, 0],
                            [store, i64, ['i64->ptr', job], 64, 0],
                            [store, i64, ['i64->ptr', job], 72, 0],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            ['call-void', "rt_acr_dio_submit_and_wait", act, job]
                        ]
                    ],
                    [
                        'if',
                        ['!=', [load, i64, ['i64->ptr', job], 88], 0],
                        [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ],
                    [
                        'let',
                        [
                            [rbuf, i64, [load, i64, ['i64->ptr', job], 56]],
                            [rlen, i64, [load, i64, ['i64->ptr', job], 64]],
                            [rcap, i64, [load, i64, ['i64->ptr', job], 72]]
                        ],
                        [
                            'if',
                            ['==', rlen, 0],
                            [progn, ['call-void', "rt_acr_dio_free_buf", rbuf, rcap], [ret, [data, "acr_d_dio_empty"]]]
                        ],
                        [
                            'if',
                            ['==', sb, 2],
                            [
                                'let*',
                                [
                                    [tc, i64, ['tc-load', base]],
                                    [totb, i64, ['and', ['+', rlen, 24], -8]],
                                    [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                    [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', used_sb, mlft], ['u>', totb, ['-', mlft, used_sb]]],
                                    [
                                        progn,
                                        ['call-void', "rt_acr_dio_free_buf", rbuf, rcap],
                                        ['call-void', "rt_w1s_fatal_sb_mem"],
                                        [ret, [nil]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            'let*',
                            [[out, val, [call, "rt_w1s_str_alloc_large", rlen, 0]], [oo, i64, ['-', ['val->i64', out], 2]]],
                            ['call-void', "rt_acr_dio_memcpy", ['+', oo, 16], rbuf, rlen],
                            [store, i64, ['i64->ptr', oo], 8, rlen],
                            [store, i8, ['i64->ptr', ['+', oo, 16]], rlen, [trunc, i8, 0]],
                            ['call-void', "rt_acr_dio_free_buf", rbuf, rcap],
                            [ret, out]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the shared slow-lane handoff and the write/append wrappers.
% local
xa_acr_dio_abi_write() ->
    [
        [
            routine,
            "rt_acr_dio_finish_write_handoff",
            [[act, i64], [job, i64], [pbuf, i64], [dbuf, i64], [dlen, i64], [mflags, i64]],
            '->',
            nil,
            [attrs, noguard],
            [
                'let',
                [
                    [sfd, i64, [load, i64, ['i64->ptr', job], 56]],
                    [soff, i64, [load, i64, ['i64->ptr', job], 64]],
                    [oflags, i64, [load, i64, ['i64->ptr', job], 104]]
                ],
                [
                    while,
                    ['==', 1, 1],
                    [
                        'if',
                        ['!=', [call, "rt_acr_dio_cancelled", job], 0],
                        [
                            progn,
                            ['if', ['>=', sfd, 0], ['sys-void', close, sfd]],
                            [store, i64, ['i64->ptr', job], 88, 1],
                            [ret]
                        ]
                    ],
                    [store, i64, ['i64->ptr', job], 16, 22],
                    [store, i64, ['i64->ptr', job], 24, sfd],
                    [store, i64, ['i64->ptr', job], 32, ['+', dbuf, soff]],
                    [store, i64, ['i64->ptr', job], 40, ['-', dlen, soff]],
                    [store, i64, ['i64->ptr', job], 48, mflags],
                    [store, i64, ['i64->ptr', job], 56, -1],
                    [store, i64, ['i64->ptr', job], 64, 0],
                    [store, i64, ['i64->ptr', job], 88, 0],
                    [store, i64, ['i64->ptr', job], 96, pbuf],
                    [store, i64, ['i64->ptr', job], 104, oflags],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    [
                        'let',
                        [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                        ['if', ['!=', err, 8], [ret]],
                        ['set!', sfd, [load, i64, ['i64->ptr', job], 56]],
                        ['set!', soff, ['+', soff, [load, i64, ['i64->ptr', job], 64]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_write_file",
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
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [co, i64, ['-', ['val->i64', content], 2]],
                    [clen, i64, [load, i64, ['i64->ptr', co], 8]],
                    [sb, i64, ['tc-load', sandbox]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [dstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let-mv',
                        [[dbuf, i64], [dcap, i64]],
                        [call, "rt_acr_dio_detach_bytes", ['+', co, 16], clen, dstack],
                        [
                            'if',
                            ['==', dbuf, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', job], 16, 2],
                        [store, i64, ['i64->ptr', job], 24, pbuf],
                        [store, i64, ['i64->ptr', job], 32, dbuf],
                        [store, i64, ['i64->ptr', job], 40, clen],
                        [store, i64, ['i64->ptr', job], 48, sb],
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 64, 0],
                        [store, i64, ['i64->ptr', job], 88, 0],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', job], 88], 7],
                            ['call-void', "rt_acr_dio_finish_write_handoff", act, job, pbuf, dbuf, clen, 420]
                        ],
                        ['call-void', "rt_acr_dio_free_buf", dbuf, dcap],
                        ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', job], 88], 0],
                            [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ],
                        [ret, ['$alien:sym:true']]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_append_file",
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
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [co, i64, ['-', ['val->i64', content], 2]],
                    [clen, i64, [load, i64, ['i64->ptr', co], 8]],
                    [sb, i64, ['tc-load', sandbox]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [dstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let-mv',
                        [[dbuf, i64], [dcap, i64]],
                        [call, "rt_acr_dio_detach_bytes", ['+', co, 16], clen, dstack],
                        [
                            'if',
                            ['==', dbuf, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', job], 16, 3],
                        [store, i64, ['i64->ptr', job], 24, pbuf],
                        [store, i64, ['i64->ptr', job], 32, dbuf],
                        [store, i64, ['i64->ptr', job], 40, clen],
                        [store, i64, ['i64->ptr', job], 48, sb],
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 64, 0],
                        [store, i64, ['i64->ptr', job], 88, 0],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        [
                            'if',
                            ['==', [load, i64, ['i64->ptr', job], 88], 7],
                            ['call-void', "rt_acr_dio_finish_write_handoff", act, job, pbuf, dbuf, clen, 420]
                        ],
                        ['call-void', "rt_acr_dio_free_buf", dbuf, dcap],
                        ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                        [
                            'if',
                            ['!=', [load, i64, ['i64->ptr', job], 88], 0],
                            [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                        ],
                        [ret, ['$alien:sym:true']]
                    ]
                ]
            ]
        ]
    ].

%% Emit the bytes-write-file wrapper, which preserves the requested file mode.
% local
xa_acr_dio_abi_bytes_write() ->
    [
        [
            routine,
            "rt_acr_io_bytes_write_file",
            [[data_v, val], [path, val], [mode, val]],
            '->',
            [val],
            ['call-void', "rt_sb_chk_cap", 4],
            [
                'let',
                [
                    [sb, i64, ['tc-load', sandbox]],
                    [wp, i64, ['val->i64', path]],
                    [wd, i64, ['val->i64', data_v]],
                    [wm, i64, ['val->i64', mode]]
                ],
                [
                    'if',
                    ['or', ['!=', ['and', wp, 7], 2], ['!=', ['and', wd, 7], 2]],
                    [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
                ],
                ['if', ['!=', ['and', wm, 7], 0], [progn, ['call-void', "rt_prim_oob"], [ret, [nil]]]],
                [
                    'let*',
                    [[po, i64, ['-', wp, 2]], [plen, i64, [load, i64, ['i64->ptr', po], 8]], [i, i64, 0]],
                    [
                        while,
                        ['<', i, plen],
                        [
                            'if',
                            ['==', [zext, i64, [load, i8, ['i64->ptr', ['+', po, 16]], i]], 0],
                            [progn, ['call-void', "rt_err_nul"], [ret, [nil]]]
                        ],
                        ['set!', i, ['+', i, 1]]
                    ],
                    [
                        'let*',
                        [
                            [act, i64, [call, "rt_acr_current_actor"]],
                            [do_, i64, ['-', wd, 2]],
                            [dlen, i64, [load, i64, ['i64->ptr', do_], 8]],
                            [m, i64, ['and', [sar, wm, 3], 4095]],
                            [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                            [dstack, i64, ['ptr->i64', [alloca, 4096]]],
                            [job, i64, ['ptr->i64', [alloca, 128]]]
                        ],
                        [
                            'let-mv',
                            [[pbuf, i64], [pcap, i64]],
                            [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                            ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_err_io"], [ret, [nil]]]],
                            [
                                'let-mv',
                                [[dbuf, i64], [dcap, i64]],
                                [call, "rt_acr_dio_detach_bytes", ['+', do_, 16], dlen, dstack],
                                [
                                    'if',
                                    ['==', dbuf, 0],
                                    [progn, ['call-void', "rt_acr_dio_free_buf", pbuf, pcap], ['call-void', "rt_err_io"], [ret, [nil]]]
                                ],
                                [store, i64, ['i64->ptr', job], 16, 4],
                                [store, i64, ['i64->ptr', job], 24, pbuf],
                                [store, i64, ['i64->ptr', job], 32, dbuf],
                                [store, i64, ['i64->ptr', job], 40, dlen],
                                [store, i64, ['i64->ptr', job], 48, ['or', m, [shl, sb, 16]]],
                                [store, i64, ['i64->ptr', job], 56, 0],
                                [store, i64, ['i64->ptr', job], 64, 0],
                                [store, i64, ['i64->ptr', job], 88, 0],
                                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                                [
                                    'if',
                                    ['==', [load, i64, ['i64->ptr', job], 88], 7],
                                    ['call-void', "rt_acr_dio_finish_write_handoff", act, job, pbuf, dbuf, dlen, ['or', m, 65536]]
                                ],
                                ['call-void', "rt_acr_dio_free_buf", dbuf, dcap],
                                ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                                [
                                    'if',
                                    ['!=', [load, i64, ['i64->ptr', job], 88], 0],
                                    [progn, ['call-void', "rt_err_io"], [ret, [nil]]]
                                ],
                                [ret, ['$alien:sym:true']]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the stat, mkdir, rename, and unlink wrappers.
% local
xa_acr_dio_abi_metadata() ->
    [
        [
            routine,
            "rt_acr_io_sys_stat",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [store, i64, ['i64->ptr', job], 16, 5],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, 0],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'let',
                        [[rc, i64, [load, i64, ['i64->ptr', job], 56]]],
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
                                [mode, i64, [load, i64, ['i64->ptr', job], 64]],
                                [fsize, i64, [load, i64, ['i64->ptr', job], 72]],
                                [mtime, i64, [load, i64, ['i64->ptr', job], 80]],
                                [dir_v, val, ['if', ['==', ['and', mode, 61440], 16384], ['$alien:sym:true'], [nil]]],
                                [l1, val, [call, "rt_b_cons", dir_v, [nil]]],
                                [l2, val, [call, "rt_b_cons", ['fix-word', [shl, mode, 3]], l1]],
                                [mt_v, val, [call, "rt_i64_to_val", mtime]],
                                [l3, val, [call, "rt_b_cons", mt_v, l2]],
                                [sz_v, val, [call, "rt_i64_to_val", fsize]]
                            ],
                            [tailcall, "rt_b_cons", sz_v, l3]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_sys_mkdir",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [ret, [nil]]],
                    [store, i64, ['i64->ptr', job], 16, 6],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, 0],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'let',
                        [[rc, i64, [load, i64, ['i64->ptr', job], 56]]],
                        [ret, ['if', ['or', ['==', rc, 0], ['==', rc, -17]], ['$alien:sym:true'], [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_sys_rename",
            [[src, val], [dst, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", src],
            ['call-void', "rt_w1s_str_check_no_nul", dst],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [so, i64, ['-', ['val->i64', src], 2]],
                    [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                    [do_, i64, ['-', ['val->i64', dst], 2]],
                    [dlen, i64, [load, i64, ['i64->ptr', do_], 8]],
                    [sstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [dstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[sbuf, i64], [scap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', so, 16], slen, sstack],
                    ['if', ['==', sbuf, 0], [ret, [nil]]],
                    [
                        'let-mv',
                        [[dbuf, i64], [dcap, i64]],
                        [call, "rt_acr_dio_detach_cstr", ['+', do_, 16], dlen, dstack],
                        ['if', ['==', dbuf, 0], [progn, ['call-void', "rt_acr_dio_free_buf", sbuf, scap], [ret, [nil]]]],
                        [store, i64, ['i64->ptr', job], 16, 7],
                        [store, i64, ['i64->ptr', job], 24, sbuf],
                        [store, i64, ['i64->ptr', job], 32, dbuf],
                        [store, i64, ['i64->ptr', job], 40, 0],
                        [store, i64, ['i64->ptr', job], 48, 0],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        ['call-void', "rt_acr_dio_free_buf", dbuf, dcap],
                        ['call-void', "rt_acr_dio_free_buf", sbuf, scap],
                        [ret, ['if', ['==', [load, i64, ['i64->ptr', job], 56], 0], ['$alien:sym:true'], [nil]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_sys_unlink",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 4],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [ret, [nil]]],
                    [store, i64, ['i64->ptr', job], 16, 8],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, 0],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [ret, ['if', ['==', [load, i64, ['i64->ptr', job], 56], 0], ['$alien:sym:true'], [nil]]]
                ]
            ]
        ]
    ].

%% Emit the lstat, readlink, and getcwd wrappers.
% local
xa_acr_dio_abi_paths() ->
    [
        [
            routine,
            "rt_acr_io_sys_lstat",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [store, i64, ['i64->ptr', job], 16, 10],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, 0],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'let',
                        [[rc, i64, [load, i64, ['i64->ptr', job], 56]]],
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
                                [mode, i64, [load, i64, ['i64->ptr', job], 64]],
                                [fsize, i64, [load, i64, ['i64->ptr', job], 72]],
                                [mtime, i64, [load, i64, ['i64->ptr', job], 80]],
                                [dir_v, val, ['if', ['==', ['and', mode, 61440], 16384], ['$alien:sym:true'], [nil]]],
                                [l1, val, [call, "rt_b_cons", dir_v, [nil]]],
                                [l2, val, [call, "rt_b_cons", ['fix-word', [shl, mode, 3]], l1]],
                                [mt_v, val, [call, "rt_i64_to_val", mtime]],
                                [l3, val, [call, "rt_b_cons", mt_v, l2]],
                                [sz_v, val, [call, "rt_i64_to_val", fsize]]
                            ],
                            [tailcall, "rt_b_cons", sz_v, l3]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_sys_readlink",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [ostack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [ret, [nil]]],
                    [store, i64, ['i64->ptr', job], 16, 11],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, ostack],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'let',
                        [[rc, i64, [load, i64, ['i64->ptr', job], 56]]],
                        ['if', ['or', ['<', rc, 0], ['>=', rc, 4096]], [ret, [nil]]],
                        [ret, [call, "rt_w1s_str_from_buf", ostack, rc]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_sys_getcwd",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [ostack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [store, i64, ['i64->ptr', job], 16, 12],
                [store, i64, ['i64->ptr', job], 24, ostack],
                [store, i64, ['i64->ptr', job], 32, 0],
                [store, i64, ['i64->ptr', job], 40, 0],
                [store, i64, ['i64->ptr', job], 48, 0],
                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                [
                    'let',
                    [[rc, i64, [load, i64, ['i64->ptr', job], 56]]],
                    [
                        'if',
                        ['or', ['<', rc, 2], ['!=', [zext, i64, [load, i8, ['i64->ptr', ostack], 0]], 47]],
                        [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]
                    ],
                    [ret, [call, "rt_w1s_str_from_buf", ostack, ['-', rc, 1]]]
                ]
            ]
        ]
    ].

%% Emit the readdir wrapper that unpacks names on the actor heap.
% local
xa_acr_dio_abi_directory() ->
    [
        [
            routine,
            "rt_acr_io_sys_readdir",
            [[path, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 2],
            ['call-void', "rt_w1s_str_check_no_nul", path],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [po, i64, ['-', ['val->i64', path], 2]],
                    [plen, i64, [load, i64, ['i64->ptr', po], 8]],
                    [pstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [ostack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[pbuf, i64], [pcap, i64]],
                    [call, "rt_acr_dio_detach_cstr", ['+', po, 16], plen, pstack],
                    ['if', ['==', pbuf, 0], [ret, [nil]]],
                    [store, i64, ['i64->ptr', job], 16, 13],
                    [store, i64, ['i64->ptr', job], 24, pbuf],
                    [store, i64, ['i64->ptr', job], 32, ostack],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", pbuf, pcap],
                    [
                        'let',
                        [
                            [err, i64, [load, i64, ['i64->ptr', job], 88]],
                            [rbuf, i64, [load, i64, ['i64->ptr', job], 56]],
                            [rused, i64, [load, i64, ['i64->ptr', job], 64]],
                            [rcap, i64, [load, i64, ['i64->ptr', job], 72]]
                        ],
                        ['if', ['!=', err, 0], [progn, ['call-void', "rt_acr_dio_free_buf", rbuf, rcap], [ret, [nil]]]],
                        [
                            'let',
                            [[acc, val, [nil]], [off, i64, 0]],
                            [
                                while,
                                ['<', off, rused],
                                [
                                    'let',
                                    [[nlen, i64, 0], [np, i64, ['+', rbuf, off]]],
                                    [while, ['!=', [zext, i64, [load, i8, ['i64->ptr', np], nlen]], 0], ['set!', nlen, ['+', nlen, 1]]],
                                    [
                                        'let',
                                        [[s, val, [call, "rt_w1s_str_from_buf", np, nlen]]],
                                        ['set!', acc, [call, "rt_b_cons", s, acc]]
                                    ],
                                    ['set!', off, ['+', ['+', off, nlen], 1]]
                                ]
                            ],
                            ['call-void', "rt_acr_dio_free_buf", rbuf, rcap],
                            [ret, acc]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit stdin read-line and the shared result conversion for subprocess pipes.
% local
xa_acr_dio_abi_read_line() ->
    [
        [
            routine,
            "rt_acr_dio_finish_read_line",
            [[job, i64]],
            '->',
            [val],
            [
                'let',
                [
                    [err, i64, [load, i64, ['i64->ptr', job], 88]],
                    [buf, i64, [load, i64, ['i64->ptr', job], 56]],
                    [n, i64, [load, i64, ['i64->ptr', job], 64]],
                    [cap, i64, [load, i64, ['i64->ptr', job], 72]],
                    [got, i64, [load, i64, ['i64->ptr', job], 80]]
                ],
                [
                    'if',
                    ['==', err, 5],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'if',
                    ['==', err, 3],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_rl_toolarge"]], [ret, [nil]]]
                ],
                ['if', ['==', err, 2], [progn, ['call-void', "rt_sandbox_mem_err"], [ret, [nil]]]],
                ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                ['if', ['==', got, 0], [progn, ['call-void', "rt_acr_dio_free_buf", buf, cap], [ret, [nil]]]],
                [
                    'if',
                    ['and', ['>', n, 0], ['==', ['tc-load', sandbox], 2]],
                    [
                        'let*',
                        [
                            [tc, i64, ['tc-load', base]],
                            [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                        ],
                        [
                            'if',
                            ['or', ['u>', used_sb, mlft], ['u>', ['+', cap, ['and', ['+', n, 24], -8]], ['-', mlft, used_sb]]],
                            [
                                progn,
                                ['call-void', "rt_acr_dio_free_buf", buf, cap],
                                ['call-void', "rt_sandbox_mem_err"],
                                [ret, [nil]]
                            ]
                        ]
                    ]
                ],
                [
                    'let',
                    [[s, val, ['if', ['==', n, 0], [data, "acr_d_dio_empty"], [call, "rt_w1s_str_from_buf", buf, n]]]],
                    ['call-void', "rt_acr_dio_free_buf", buf, cap],
                    [ret, s]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_read_line",
            nil,
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 1],
            [
                'if',
                ['!=', [load, i64, ['i64->ptr', ['sym-addr', "rt_rl_stdin_poison"]], 0], 0],
                [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_rl_toolarge"]], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [sb_rem, i64, [call, "rt_acr_dio_sb_rem"]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [store, i64, ['i64->ptr', job], 16, 14],
                [store, i64, ['i64->ptr', job], 24, sb_rem],
                [store, i64, ['i64->ptr', job], 32, 0],
                [store, i64, ['i64->ptr', job], 40, 0],
                [store, i64, ['i64->ptr', job], 48, 0],
                [store, i64, ['i64->ptr', job], 56, 0],
                [store, i64, ['i64->ptr', job], 64, 0],
                [store, i64, ['i64->ptr', job], 72, 0],
                [store, i64, ['i64->ptr', job], 80, 0],
                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                [ret, [call, "rt_acr_dio_finish_read_line", job]]
            ]
        ]
    ].

%% Emit the sys-exec wrapper that marshals input and reconstructs the result.
% local
xa_acr_dio_abi_exec() ->
    [
        [
            routine,
            "rt_acr_io_sys_exec",
            [[argv, val], [stdin_str, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'if',
                ['!=', ['and', ['val->i64', stdin_str], 7], 2],
                [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]
            ],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [so, i64, ['-', ['val->i64', stdin_str], 2]],
                    [sin_len, i64, [load, i64, ['i64->ptr', so], 8]],
                    [sb_rem, i64, [call, "rt_acr_dio_sb_rem"]],
                    [avstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [instack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[av_buf, i64], [av_cap, i64]],
                    [call, "rt_acr_dio_detach_argv", argv, avstack],
                    ['if', ['==', av_buf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [
                        'let-mv',
                        [[in_buf, i64], [in_cap, i64]],
                        [call, "rt_acr_dio_detach_bytes", ['+', so, 16], sin_len, instack],
                        [
                            'if',
                            ['==', in_buf, 0],
                            [
                                progn,
                                ['call-void', "rt_acr_dio_free_buf", av_buf, av_cap],
                                ['call-void', "rt_w1s_io_err"],
                                [ret, [nil]]
                            ]
                        ],
                        [store, i64, ['i64->ptr', job], 16, 15],
                        [store, i64, ['i64->ptr', job], 24, av_buf],
                        [store, i64, ['i64->ptr', job], 32, in_buf],
                        [store, i64, ['i64->ptr', job], 40, sin_len],
                        [store, i64, ['i64->ptr', job], 48, sb_rem],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        ['call-void', "rt_acr_dio_free_buf", in_buf, in_cap],
                        ['call-void', "rt_acr_dio_free_buf", av_buf, av_cap],
                        [
                            'let',
                            [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                            ['if', ['==', err, 2], [progn, ['call-void', "rt_w1s_fatal_sb_mem"], [ret, [nil]]]],
                            ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                            [
                                'let',
                                [
                                    [code, i64, [load, i64, ['i64->ptr', job], 56]],
                                    [out_buf, i64, [load, i64, ['i64->ptr', job], 64]],
                                    [out_used, i64, [load, i64, ['i64->ptr', job], 72]],
                                    [out_cap, i64, [load, i64, ['i64->ptr', job], 80]],
                                    [err_buf, i64, [load, i64, ['i64->ptr', job], 96]],
                                    [err_used, i64, [load, i64, ['i64->ptr', job], 104]],
                                    [err_cap, i64, [load, i64, ['i64->ptr', job], 112]]
                                ],
                                [
                                    'if',
                                    ['or', ['u>', out_used, 536870880], ['u>', err_used, 536870880]],
                                    [
                                        progn,
                                        ['call-void', "rt_acr_dio_free_buf", out_buf, out_cap],
                                        ['call-void', "rt_acr_dio_free_buf", err_buf, err_cap],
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
                                            [need, i64, ['+', ['+', out_used, err_used], 256]],
                                            [used_sb, i64, ['-', ['hp-get'], [load, i64, ['i64->ptr', ['+', tc, 408]], 0]]],
                                            [mlft, i64, [load, i64, ['i64->ptr', ['+', tc, 336]], 0]]
                                        ],
                                        [
                                            'if',
                                            ['or', ['u>', used_sb, mlft], ['u>', need, ['-', mlft, used_sb]]],
                                            [
                                                progn,
                                                ['call-void', "rt_acr_dio_free_buf", out_buf, out_cap],
                                                ['call-void', "rt_acr_dio_free_buf", err_buf, err_cap],
                                                ['call-void', "rt_w1s_fatal_sb_mem"],
                                                [ret, [nil]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    'let',
                                    [
                                        [
                                            out_s,
                                            val,
                                            [
                                                'if',
                                                ['==', out_used, 0],
                                                [data, "acr_d_dio_empty"],
                                                [call, "rt_w1s_str_from_buf", out_buf, out_used]
                                            ]
                                        ]
                                    ],
                                    ['call-void', "rt_acr_dio_free_buf", out_buf, out_cap],
                                    [
                                        'let',
                                        [
                                            [
                                                err_s,
                                                val,
                                                [
                                                    'if',
                                                    ['==', err_used, 0],
                                                    [data, "acr_d_dio_empty"],
                                                    [call, "rt_w1s_str_from_buf", err_buf, err_used]
                                                ]
                                            ]
                                        ],
                                        ['call-void', "rt_acr_dio_free_buf", err_buf, err_cap],
                                        [
                                            'let*',
                                            [[l1, val, [call, "rt_b_cons", err_s, [nil]]], [l2, val, [call, "rt_b_cons", out_s, l1]]],
                                            [tailcall, "rt_b_cons", ['fix-word', [shl, code, 3]], l2]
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

%% Emit the proc-spawn and proc-write wrappers.
% local
xa_acr_dio_abi_proc_input() ->
    [
        [
            routine,
            "rt_acr_io_proc_spawn",
            [[argv, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [avstack, i64, ['ptr->i64', [alloca, 4096]]],
                    [job, i64, ['ptr->i64', [alloca, 128]]]
                ],
                [
                    'let-mv',
                    [[av_buf, i64], [av_cap, i64]],
                    [call, "rt_acr_dio_detach_argv", argv, avstack],
                    ['if', ['==', av_buf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                    [store, i64, ['i64->ptr', job], 16, 16],
                    [store, i64, ['i64->ptr', job], 24, av_buf],
                    [store, i64, ['i64->ptr', job], 32, 0],
                    [store, i64, ['i64->ptr', job], 40, 0],
                    [store, i64, ['i64->ptr', job], 48, 0],
                    ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                    ['call-void', "rt_acr_dio_free_buf", av_buf, av_cap],
                    [
                        'let',
                        [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                        [
                            'if',
                            ['==', err, 4],
                            [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_full"]], [ret, [nil]]]
                        ],
                        ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                        [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', job], 56], 3]]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_proc_write",
            [[h, val], [data, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]], [dw, i64, ['val->i64', data]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[act, i64, [call, "rt_acr_current_actor"]], [job, i64, ['ptr->i64', [alloca, 128]]]],
                        [
                            'if',
                            ['==', dw, 7],
                            [
                                progn,
                                [store, i64, ['i64->ptr', job], 16, 17],
                                [store, i64, ['i64->ptr', job], 24, hi],
                                [store, i64, ['i64->ptr', job], 32, 0],
                                [store, i64, ['i64->ptr', job], 40, -1],
                                [store, i64, ['i64->ptr', job], 48, 0],
                                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                                [
                                    'let',
                                    [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                                    [
                                        'if',
                                        ['==', err, 5],
                                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                                    ],
                                    ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ],
                        ['if', ['!=', ['and', dw, 7], 2], [progn, ['call-void', "rt_err_not_str"], [ret, [nil]]]],
                        [
                            'let*',
                            [
                                [so, i64, ['-', dw, 2]],
                                [slen, i64, [load, i64, ['i64->ptr', so], 8]],
                                [dstack, i64, ['ptr->i64', [alloca, 4096]]]
                            ],
                            [
                                'let-mv',
                                [[dbuf, i64], [dcap, i64]],
                                [call, "rt_acr_dio_detach_bytes", ['+', so, 16], slen, dstack],
                                ['if', ['==', dbuf, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                [store, i64, ['i64->ptr', job], 16, 17],
                                [store, i64, ['i64->ptr', job], 24, hi],
                                [store, i64, ['i64->ptr', job], 32, dbuf],
                                [store, i64, ['i64->ptr', job], 40, slen],
                                [store, i64, ['i64->ptr', job], 48, 0],
                                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                                ['call-void', "rt_acr_dio_free_buf", dbuf, dcap],
                                [
                                    'let',
                                    [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                                    [
                                        'if',
                                        ['==', err, 5],
                                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                                    ],
                                    ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                                    [ret, ['$alien:sym:true']]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the proc-read-line and proc-wait wrappers.
% local
xa_acr_dio_abi_proc_output() ->
    [
        [
            routine,
            "rt_acr_io_proc_read_line",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [
                            [act, i64, [call, "rt_acr_current_actor"]],
                            [sb_rem, i64, [call, "rt_acr_dio_sb_rem"]],
                            [job, i64, ['ptr->i64', [alloca, 128]]]
                        ],
                        [store, i64, ['i64->ptr', job], 16, 18],
                        [store, i64, ['i64->ptr', job], 24, hi],
                        [store, i64, ['i64->ptr', job], 32, sb_rem],
                        [store, i64, ['i64->ptr', job], 40, 0],
                        [store, i64, ['i64->ptr', job], 48, 0],
                        [store, i64, ['i64->ptr', job], 56, 0],
                        [store, i64, ['i64->ptr', job], 64, 0],
                        [store, i64, ['i64->ptr', job], 72, 0],
                        [store, i64, ['i64->ptr', job], 80, 0],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        [ret, [call, "rt_acr_dio_finish_read_line", job]]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_proc_wait",
            [[h, val]],
            '->',
            [val],
            ['call-void', "rt_w1s_chk_cap", 16],
            [
                'let',
                [[hw, i64, ['val->i64', h]]],
                [
                    'if',
                    ['!=', ['and', hw, 7], 0],
                    [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                ],
                [
                    'let',
                    [[hi, i64, [sar, hw, 3]]],
                    [
                        'if',
                        ['<', hi, 64],
                        [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                    ],
                    [
                        'let*',
                        [[act, i64, [call, "rt_acr_current_actor"]], [job, i64, ['ptr->i64', [alloca, 128]]]],
                        [store, i64, ['i64->ptr', job], 16, 19],
                        [store, i64, ['i64->ptr', job], 24, hi],
                        [store, i64, ['i64->ptr', job], 32, 0],
                        [store, i64, ['i64->ptr', job], 40, 0],
                        [store, i64, ['i64->ptr', job], 48, 0],
                        ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                        [
                            'let',
                            [[err, i64, [load, i64, ['i64->ptr', job], 88]]],
                            [
                                'if',
                                ['==', err, 5],
                                [progn, ['call-void', "rt_fatal_str", [data, "acr_d_dio_proc_handle"]], [ret, [nil]]]
                            ],
                            ['if', ['!=', err, 0], [progn, ['call-void', "rt_w1s_io_err"], [ret, [nil]]]],
                            [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', job], 56], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Emit the SHM call wrapper that parks the actor only for a pending response.
% local
xa_acr_dio_abi_shm() ->
    [
        [
            routine,
            "rt_acr_io_shm_ring_call",
            [[h, val], [req, val], [timeout_ms, val]],
            '->',
            [val],
            [
                'let*',
                [
                    [act, i64, [call, "rt_acr_current_actor"]],
                    [idx, i64, [call, "rt_w1s_shm_call_begin", h, req, timeout_ms]]
                ],
                ['if', ['<', idx, 0], [ret, [nil]]],
                [
                    'let*',
                    [
                        [dl, i64, [call, "rt_w1s_shm_deadline", [sar, ['val->i64', timeout_ms], 3]]],
                        [wst, i64, [call, "rt_w1s_shm_call_wait", idx, 256, -1]]
                    ],
                    [
                        'if',
                        ['and', ['==', wst, 0], ['>=', dl, 0]],
                        [
                            'let',
                            [[job, i64, ['ptr->i64', [alloca, 128]]]],
                            [store, i64, ['i64->ptr', job], 16, 20],
                            [store, i64, ['i64->ptr', job], 24, idx],
                            [store, i64, ['i64->ptr', job], 32, dl],
                            [store, i64, ['i64->ptr', job], 40, 0],
                            [store, i64, ['i64->ptr', job], 48, 0],
                            [store, i64, ['i64->ptr', job], 56, 0],
                            [store, i64, ['i64->ptr', job], 88, 0],
                            ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                            ['set!', wst, [load, i64, ['i64->ptr', job], 56]]
                        ]
                    ],
                    [tailcall, "rt_w1s_shm_call_finish", [sar, ['val->i64', h], 3], idx, wst]
                ]
            ]
        ]
    ].

%% Emit the fd job submission helper and actor-side fast paths.
% local
xa_acr_dio_abi_fd() ->
    [
        [
            routine,
            "rt_acr_dio_fd_job",
            [[act, i64], [op, i64], [arg0, i64], [arg1, i64]],
            '->',
            [val],
            [
                'let',
                [[job, i64, ['ptr->i64', [alloca, 128]]]],
                [store, i64, ['i64->ptr', job], 16, op],
                [store, i64, ['i64->ptr', job], 24, arg0],
                [store, i64, ['i64->ptr', job], 32, arg1],
                [
                    'if',
                    ['==', op, 23],
                    [
                        progn,
                        [
                            'if',
                            ['!=', [call, "rt_acr_dio_flock_identity", job, arg0, 1], 0],
                            [ret, ['fix-word', [shl, -9, 3]]]
                        ],
                        [store, i64, ['i64->ptr', job], 104, 0]
                    ],
                    [progn, [store, i64, ['i64->ptr', job], 40, 0], [store, i64, ['i64->ptr', job], 48, 0]]
                ],
                ['call-void', "rt_acr_dio_submit_and_wait", act, job],
                [
                    'if',
                    ['and', ['==', op, 23], ['==', ['load-acq', i64, ['i64->ptr', act], 192], 2]],
                    ['call-void', "rt_fatal_str", [data, "acr_d_msg_killed"]]
                ],
                [ret, ['fix-word', [shl, [load, i64, ['i64->ptr', job], 56], 3]]]
            ]
        ],
        [
            routine,
            "rt_acr_io_fd_flock",
            [[fd_v, val], [op_v, val]],
            '->',
            [val],
            [
                'let',
                [
                    [act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]],
                    [opw, i64, ['val->i64', op_v]]
                ],
                [
                    'if',
                    ['or', ['==', act, 0], ['and', ['!=', opw, 8], ['!=', opw, 16]]],
                    [tailcall, "rt_b_fd_flock", fd_v, op_v]
                ],
                [
                    'let*',
                    [[nb, i64, ['or', opw, 32]], [probe, val, [call, "rt_b_fd_flock", fd_v, ['fix-word', nb]]]],
                    ['if', ['!=', ['val->i64', probe], [shl, -11, 3]], [ret, probe]],
                    [tailcall, "rt_acr_dio_fd_job", act, 23, [sar, ['val->i64', fd_v], 3], [sar, nb, 3]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_fd_fdatasync",
            [[fd_v, val]],
            '->',
            [val],
            [
                impl,
                [apple, [tailcall, "rt_b_fd_fdatasync", fd_v]],
                [
                    portable,
                    [
                        'let',
                        [[act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                        ['if', ['==', act, 0], [tailcall, "rt_b_fd_fdatasync", fd_v]],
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
                            [tailcall, "rt_acr_dio_fd_job", act, 24, fd, 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_io_fd_fsync_dir",
            [[path, val]],
            '->',
            [val],
            [
                impl,
                [apple, [tailcall, "rt_b_fd_fsync_dir", path]],
                [
                    portable,
                    [
                        'let',
                        [[act, i64, [load, i64, ['i64->ptr', ['+', ['tc-load', base], 122888]], 0]]],
                        ['if', ['==', act, 0], [tailcall, "rt_b_fd_fsync_dir", path]],
                        ['call-void', "rt_w1s_chk_cap", 4],
                        ['call-void', "rt_w1s_str_check_no_nul", path],
                        [
                            'let*',
                            [[obj, i64, ['-', ['val->i64', path], 2]], [scratch, i64, ['ptr->i64', [alloca, 4096]]]],
                            [
                                'let-mv',
                                [[buf, i64], [cap, i64]],
                                [call, "rt_acr_dio_detach_cstr", ['+', obj, 16], [load, i64, ['i64->ptr', obj], 8], scratch],
                                ['if', ['==', buf, 0], [ret, ['fix-word', [shl, -12, 3]]]],
                                [
                                    'let',
                                    [[res, val, [call, "rt_acr_dio_fd_job", act, 25, buf, 0]]],
                                    ['call-void', "rt_acr_dio_free_buf", buf, cap],
                                    [ret, res]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ].

%% Collect actor-side wrappers in declaration order for both runtime manifests.
% local
xa_acr_dio_abi_routines() ->
    xa_acr_dio_concat(
        [
            xa_acr_dio_abi_read(),
            xa_acr_dio_abi_write(),
            xa_acr_dio_abi_bytes_write(),
            xa_acr_dio_abi_metadata(),
            xa_acr_dio_abi_paths(),
            xa_acr_dio_abi_directory(),
            xa_acr_dio_abi_read_line(),
            xa_acr_dio_abi_exec(),
            xa_acr_dio_abi_proc_input(),
            xa_acr_dio_abi_proc_output(),
            xa_acr_dio_abi_shm(),
            xa_acr_dio_abi_fd()
        ]
    ).

%% Return the complete list of trusted Alien-S v2 forms for the ACR dirty I/O module.
xa_acr_dio_forms() ->
    xa_acr_dio_concat([xa_acr_dio_data_forms(), xa_acr_dio_pool_routines(), xa_acr_dio_abi_routines()]).

%% Return the exact signature allowlist matching every (routine ...) in xa-acr-dio-forms.
xa_acr_dio_expected_sigs() ->
    [
        ["rt_acr_dio_memcpy", ["i64", "i64", "i64"], nil],
        ["rt_acr_dio_detach_cstr", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_detach_bytes", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_free_buf", ["i64", "i64"], nil],
        ["rt_acr_dio_read_stream", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
        ["rt_acr_dio_read_stream_slow", ["i64", "i64", "i64"], ["i64", "i64", "i64", "i64"]],
        ["rt_acr_dio_stat_at", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_stat_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_stat_path", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_sb_rem", nil, ["i64"]],
        ["rt_acr_dio_detach_argv", ["val", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_grow_buf", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_wait_fd", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_rl_lookahead", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_stdin_mode", nil, ["i64"]],
        ["rt_acr_dio_stdin_read1", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_rl_poison", ["i64"], nil],
        ["rt_acr_dio_fd_read_line", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_dio_exec_readdir", ["i64", "i64", "i64"], nil],
        ["rt_acr_dio_exec_fail_job", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_dio_exec_sys_exec", ["i64"], nil],
        ["rt_acr_dio_publish_child", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_cancelled", ["i64"], ["i64"]],
        ["rt_acr_dio_unpublish_child", ["i64"], nil],
        ["rt_acr_dio_reap_child", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_write_nonblock", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_write_all", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_cancel_proc", ["i64", "i64"], nil],
        ["rt_acr_dio_exec_proc_spawn", ["i64"], nil],
        ["rt_acr_dio_exec_proc_write", ["i64"], nil],
        ["rt_acr_dio_exec_proc_read_line", ["i64"], nil],
        ["rt_acr_dio_exec_proc_wait", ["i64"], nil],
        ["rt_acr_dio_exec_write_slow", ["i64"], nil],
        ["rt_acr_dio_flock_identity", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_flock_wait", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_sync_dir", ["i64"], ["i64"]],
        ["rt_acr_dio_exec_fd", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_dio_exec_job", ["i64"], nil],
        ["rt_acr_dio_op_is_fast", ["i64"], ["i64"]],
        ["rt_acr_dio_spawn_worker", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_maybe_grow", nil, nil],
        ["rt_acr_dio_blocked_maybe_grow", nil, nil],
        ["rt_acr_dio_fast_maybe_grow", nil, nil],
        ["rt_acr_dio_job_blocking", ["i64"], ["i64"]],
        ["rt_acr_dio_cancel_job", ["i64"], nil],
        ["rt_acr_dio_append_locked", ["i64", "i64", "i64"], nil],
        ["rt_acr_dio_unlink_locked", ["i64", "i64", "i64", "i64"], nil],
        ["rt_acr_dio_retry_head_locked", nil, ["i64", "i64", "i64"]],
        ["rt_acr_dio_defer_flock", ["i64"], ["i64"]],
        ["rt_acr_dio_worker_loop", ["i64", "i64"], nil],
        ["rt_acr_dio_worker_entry", ["i64"], nil],
        ["rt_acr_dio_fast_worker_entry", ["i64"], nil],
        ["rt_acr_dio_ensure", nil, nil],
        ["rt_acr_dio_fast_ensure", nil, nil],
        ["rt_acr_dio_enqueue", ["i64", "i64"], nil],
        ["rt_acr_dio_submit_and_wait", ["i64", "i64"], nil],
        ["rt_acr_io_read_file", ["val"], ["val"]],
        ["rt_acr_dio_finish_write_handoff", ["i64", "i64", "i64", "i64", "i64", "i64"], nil],
        ["rt_acr_io_write_file", ["val", "val"], ["val"]],
        ["rt_acr_io_append_file", ["val", "val"], ["val"]],
        ["rt_acr_io_bytes_write_file", ["val", "val", "val"], ["val"]],
        ["rt_acr_io_sys_stat", ["val"], ["val"]],
        ["rt_acr_io_sys_mkdir", ["val"], ["val"]],
        ["rt_acr_io_sys_rename", ["val", "val"], ["val"]],
        ["rt_acr_io_sys_unlink", ["val"], ["val"]],
        ["rt_acr_io_sys_lstat", ["val"], ["val"]],
        ["rt_acr_io_sys_readlink", ["val"], ["val"]],
        ["rt_acr_io_sys_getcwd", nil, ["val"]],
        ["rt_acr_io_sys_readdir", ["val"], ["val"]],
        ["rt_acr_dio_finish_read_line", ["i64"], ["val"]],
        ["rt_acr_io_read_line", nil, ["val"]],
        ["rt_acr_io_sys_exec", ["val", "val"], ["val"]],
        ["rt_acr_io_proc_spawn", ["val"], ["val"]],
        ["rt_acr_io_proc_write", ["val", "val"], ["val"]],
        ["rt_acr_io_proc_read_line", ["val"], ["val"]],
        ["rt_acr_io_proc_wait", ["val"], ["val"]],
        ["rt_acr_io_shm_ring_call", ["val", "val", "val"], ["val"]],
        ["rt_acr_dio_fd_job", ["i64", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_io_fd_flock", ["val", "val"], ["val"]],
        ["rt_acr_io_fd_fdatasync", ["val"], ["val"]],
        ["rt_acr_io_fd_fsync_dir", ["val"], ["val"]]
    ].

%% Extend fn-lbl-map with first-class ACR dirty I/O builtin closure mappings.
xa_acr_dio_bclo_fn_lbls(FnLblMap) ->
    _Th1 = FnLblMap,
    _Th2 = xa_sb_put("__acr_b_read_file", ["rt_acr_io_read_file", "rt_acr_clo_io_read_file", 1], _Th1),
    _Th3 = xa_sb_put("__acr_b_write_file", ["rt_acr_io_write_file", "rt_acr_clo_io_write_file", 2], _Th2),
    _Th4 = xa_sb_put("__acr_b_append_file", ["rt_acr_io_append_file", "rt_acr_clo_io_append_file", 2], _Th3),
    _Th5 = xa_sb_put(
        "__acr_b_bytes_write_file",
        ["rt_acr_io_bytes_write_file", "rt_acr_clo_io_bytes_write_file", 3],
        _Th4
    ),
    _Th6 = xa_sb_put("__acr_b_sys_stat", ["rt_acr_io_sys_stat", "rt_acr_clo_io_sys_stat", 1], _Th5),
    _Th7 = xa_sb_put("__acr_b_sys_mkdir", ["rt_acr_io_sys_mkdir", "rt_acr_clo_io_sys_mkdir", 1], _Th6),
    _Th8 = xa_sb_put("__acr_b_sys_rename", ["rt_acr_io_sys_rename", "rt_acr_clo_io_sys_rename", 2], _Th7),
    _Th9 = xa_sb_put("__acr_b_sys_unlink", ["rt_acr_io_sys_unlink", "rt_acr_clo_io_sys_unlink", 1], _Th8),
    _Th10 = xa_sb_put("__acr_b_read_line", ["rt_acr_io_read_line", "rt_acr_clo_io_read_line", 0], _Th9),
    _Th11 = xa_sb_put("__acr_b_sys_exec", ["rt_acr_io_sys_exec", "rt_acr_clo_io_sys_exec", 2], _Th10),
    _Th12 = xa_sb_put("__acr_b_proc_spawn", ["rt_acr_io_proc_spawn", "rt_acr_clo_io_proc_spawn", 1], _Th11),
    _Th13 = xa_sb_put("__acr_b_proc_write", ["rt_acr_io_proc_write", "rt_acr_clo_io_proc_write", 2], _Th12),
    _Th14 = xa_sb_put(
        "__acr_b_proc_read_line",
        ["rt_acr_io_proc_read_line", "rt_acr_clo_io_proc_read_line", 1],
        _Th13
    ),
    _Th15 = xa_sb_put("__acr_b_proc_wait", ["rt_acr_io_proc_wait", "rt_acr_clo_io_proc_wait", 1], _Th14),
    _Th16 = xa_sb_put("__acr_b_sys_lstat", ["rt_acr_io_sys_lstat", "rt_acr_clo_io_sys_lstat", 1], _Th15),
    _Th17 = xa_sb_put(
        "__acr_b_sys_readlink",
        ["rt_acr_io_sys_readlink", "rt_acr_clo_io_sys_readlink", 1],
        _Th16
    ),
    _Th18 = xa_sb_put("__acr_b_sys_getcwd", ["rt_acr_io_sys_getcwd", "rt_acr_clo_io_sys_getcwd", 0], _Th17),
    _Th19 = xa_sb_put("__acr_b_sys_readdir", ["rt_acr_io_sys_readdir", "rt_acr_clo_io_sys_readdir", 1], _Th18),
    _Th20 = xa_sb_put(
        "__acr_b_shm_ring_call",
        ["rt_acr_io_shm_ring_call", "rt_acr_clo_io_shm_ring_call", 3],
        _Th19
    ),
    _Th21 = xa_sb_put("__acr_b_fd_flock", ["rt_acr_io_fd_flock", "rt_acr_clo_io_fd_flock", 2], _Th20),
    _Th22 = xa_sb_put(
        "__acr_b_fd_fdatasync",
        ["rt_acr_io_fd_fdatasync", "rt_acr_clo_io_fd_fdatasync", 1],
        _Th21
    ),
    xa_sb_put(
        "__acr_b_fd_fsync_dir",
        ["rt_acr_io_fd_fsync_dir", "rt_acr_clo_io_fd_fsync_dir", 1],
        _Th22
    ).

%% Alien semantics helpers

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

