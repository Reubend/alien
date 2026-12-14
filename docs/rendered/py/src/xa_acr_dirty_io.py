# [Alien pure view (python) | 23 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Tail-recursively reverse-prepend elements of rxs onto acc.
# local
def xa_acr_dio_rev_prepend(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_acr_dio_rev_prepend(tail(rxs), cons(head(rxs), acc))

# Tail-recursively fold a list of form groups into a single reversed accumulator.
# local
def xa_acr_dio_concat_rev(groups, acc):
    if (groups is None):
        return acc
    else:
        return xa_acr_dio_concat_rev(tail(groups), xa_acr_dio_rev_prepend(head(groups), acc))

# Flatten a list of Alien-S v2 form groups preserving declaration order.
# local
def xa_acr_dio_concat(groups):
    return reverse(xa_acr_dio_concat_rev(groups, None))

# Emit forward normalized .data IR for dirty I/O pool state and first-class builtin closures.
def xa_acr_dio_data_ir():
    return reverse(
        (
            lambda __th_1:
                (
                    lambda __th_2:
                        (
                            lambda __th_3:
                                (
                                    lambda __th_4:
                                        (
                                            lambda __th_5:
                                                (
                                                    lambda __th_6:
                                                        (
                                                            lambda __th_7:
                                                                (
                                                                    lambda __th_8:
                                                                        (
                                                                            lambda __th_9:
                                                                                (
                                                                                    lambda __th_10:
                                                                                        (
                                                                                            lambda __th_11:
                                                                                                (
                                                                                                    lambda __th_12:
                                                                                                        (
                                                                                                            lambda __th_13:
                                                                                                                (
                                                                                                                    lambda __th_14:
                                                                                                                        (
                                                                                                                            lambda __th_15:
                                                                                                                                (
                                                                                                                                    lambda __th_16:
                                                                                                                                        (
                                                                                                                                            lambda __th_17:
                                                                                                                                                (
                                                                                                                                                    lambda __th_18:
                                                                                                                                                        (
                                                                                                                                                            lambda __th_19:
                                                                                                                                                                (
                                                                                                                                                                    lambda __th_20:
                                                                                                                                                                        (
                                                                                                                                                                            lambda __th_21:
                                                                                                                                                                                (
                                                                                                                                                                                    lambda __th_22:
                                                                                                                                                                                        xa_rt_data_bclo("rt_acr_clo_io_fd_fsync_dir", "rt_acr_io_fd_fsync_dir", 1, __th_22)
                                                                                                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_fd_fdatasync", "rt_acr_io_fd_fdatasync", 1, __th_21))
                                                                                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_fd_flock", "rt_acr_io_fd_flock", 2, __th_20))
                                                                                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_shm_ring_call", "rt_acr_io_shm_ring_call", 3, __th_19))
                                                                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_sys_readdir", "rt_acr_io_sys_readdir", 1, __th_18))
                                                                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_sys_getcwd", "rt_acr_io_sys_getcwd", 0, __th_17))
                                                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_sys_readlink", "rt_acr_io_sys_readlink", 1, __th_16))
                                                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_sys_lstat", "rt_acr_io_sys_lstat", 1, __th_15))
                                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_proc_wait", "rt_acr_io_proc_wait", 1, __th_14))
                                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_proc_read_line", "rt_acr_io_proc_read_line", 1, __th_13))
                                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_proc_write", "rt_acr_io_proc_write", 2, __th_12))
                                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_proc_spawn", "rt_acr_io_proc_spawn", 1, __th_11))
                                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_sys_exec", "rt_acr_io_sys_exec", 2, __th_10))
                                                                                )(xa_rt_data_bclo("rt_acr_clo_io_read_line", "rt_acr_io_read_line", 0, __th_9))
                                                                        )(xa_rt_data_bclo("rt_acr_clo_io_sys_unlink", "rt_acr_io_sys_unlink", 1, __th_8))
                                                                )(xa_rt_data_bclo("rt_acr_clo_io_sys_rename", "rt_acr_io_sys_rename", 2, __th_7))
                                                        )(xa_rt_data_bclo("rt_acr_clo_io_sys_mkdir", "rt_acr_io_sys_mkdir", 1, __th_6))
                                                )(xa_rt_data_bclo("rt_acr_clo_io_sys_stat", "rt_acr_io_sys_stat", 1, __th_5))
                                        )(xa_rt_data_bclo("rt_acr_clo_io_bytes_write_file", "rt_acr_io_bytes_write_file", 3, __th_4))
                                )(xa_rt_data_bclo("rt_acr_clo_io_append_file", "rt_acr_io_append_file", 2, __th_3))
                        )(xa_rt_data_bclo("rt_acr_clo_io_write_file", "rt_acr_io_write_file", 2, __th_2))
                )(xa_rt_data_bclo("rt_acr_clo_io_read_file", "rt_acr_io_read_file", 1, __th_1))
        )(xa_asm(
                None,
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
            ))
    )

# Return the exact list of static .data labels defined by xa-acr-dio-data-ir.
def xa_acr_dio_data_labels():
    return [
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
    ]

# Return the exact quad-label relocation targets referenced by xa-acr-dio-data-ir.
def xa_acr_dio_reloc_targets():
    return [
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
    ]

# Return static AIR (data ...) forms for dirty I/O env key, empty string, and errors.
# local
def xa_acr_dio_data_forms():
    return [
        [sym("data"), "acr_d_env_dirty_workers", "raw", "ALIEN_ACR_DIRTY_WORKERS="],
        [sym("data"), "acr_d_dio_empty", "string", ""],
        [sym("data"), "acr_d_dio_stdin_path", "raw", "/proc/self/fd/0"],
        [sym("data"), "acr_d_msg_dio_init_err", "string", "ACR dirty I/O pool initialization error\n"],
        [sym("data"), "acr_d_dio_usrbin", "string", "/usr/bin/"],
        [sym("data"), "acr_d_dio_bin", "string", "/bin/"],
        [sym("data"), "acr_d_dio_usrlocbin", "string", "/usr/local/bin/"],
        [sym("data"), "acr_d_dio_sexec_pre", "string", "sys-exec: cannot execute '"],
        [sym("data"), "acr_d_dio_pspawn_pre", "string", "proc-spawn: cannot execute '"],
        [
            sym("data"),
            "acr_d_dio_sexec_post",
            "string",
            "' (bare names resolve only in /usr/bin:/bin:/usr/local/bin; use ./x or an absolute path)"
        ],
        [sym("data"), "acr_d_dio_sexec_post2", "string", "'"],
        [sym("data"), "acr_d_dio_nl", "string", "\n"],
        [sym("data"), "acr_d_dio_rl_toolarge", "string", "read-line exceeded 16 MiB limit\n"],
        [sym("data"), "acr_d_dio_proc_handle", "string", "proc: invalid or closed handle\n"],
        [sym("data"), "acr_d_dio_proc_full", "string", "proc-spawn: process table full\n"],
        [sym("data"), "acr_d_dio_argv_big", "string", "sys-exec/proc-spawn: argv exceeds 1048576 entries\n"],
        [
            sym("data"),
            "acr_d_dio_argv_bytes",
            "string",
            "sys-exec/proc-spawn: argv exceeds 16777216 bytes\n"
        ]
    ]

# Emit the actor-side read-file wrapper that parks the caller during blocking reads.
# local
def xa_acr_dio_abi_read():
    return [
        [
            sym("routine"),
            "rt_acr_io_read_file",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("rstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("pbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("rstack")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("sb")],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 7],
                        [
                            sym("let"),
                            [[sym("sfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("sfd")],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 21],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("sfd")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("rstack")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("sb")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                            [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                            [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rlen"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                                [sym("ret"), [sym("data"), "acr_d_dio_empty"]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("let*"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("rlen"), 24], -8]],
                                    [
                                        sym("used_sb"),
                                        sym("i64"),
                                        [
                                            sym("-"),
                                            [sym("hp-get")],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    [
                                        sym("mlft"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("used_sb"), sym("mlft")],
                                        [sym("u>"), sym("totb"), [sym("-"), sym("mlft"), sym("used_sb")]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                                        [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("rlen"), 0]],
                                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                            ],
                            [sym("call-void"), "rt_acr_dio_memcpy", [sym("+"), sym("oo"), 16], sym("rbuf"), sym("rlen")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8, sym("rlen")],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                sym("rlen"),
                                [sym("trunc"), sym("i8"), 0]
                            ],
                            [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the shared slow-lane handoff and the write/append wrappers.
# local
def xa_acr_dio_abi_write():
    return [
        [
            sym("routine"),
            "rt_acr_dio_finish_write_handoff",
            [
                [sym("act"), sym("i64")],
                [sym("job"), sym("i64")],
                [sym("pbuf"), sym("i64")],
                [sym("dbuf"), sym("i64")],
                [sym("dlen"), sym("i64")],
                [sym("mflags"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sfd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                    [sym("soff"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                    [sym("oflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                        [
                            sym("progn"),
                            [sym("if"), [sym(">="), sym("sfd"), 0], [sym("sys-void"), sym("close"), sym("sfd")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                            [sym("ret")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 22],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("sfd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, [sym("+"), sym("dbuf"), sym("soff")]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, [sym("-"), sym("dlen"), sym("soff")]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("mflags")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, -1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, sym("oflags")],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [
                        sym("let"),
                        [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                        [sym("if"), [sym("!="), sym("err"), 8], [sym("ret")]],
                        [sym("set!"), sym("sfd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                        [
                            sym("set!"),
                            sym("soff"),
                            [sym("+"), sym("soff"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_write_file",
            [[sym("path"), sym("val")], [sym("content"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2]],
                    [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("pbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                        [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("co"), 16], sym("clen"), sym("dstack")],
                        [
                            sym("if"),
                            [sym("=="), sym("dbuf"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 2],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("clen")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("sb")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 7],
                            [
                                sym("call-void"),
                                "rt_acr_dio_finish_write_handoff",
                                sym("act"),
                                sym("job"),
                                sym("pbuf"),
                                sym("dbuf"),
                                sym("clen"),
                                420
                            ]
                        ],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), [sym("true")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_append_file",
            [[sym("path"), sym("val")], [sym("content"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("content")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2]],
                    [sym("clen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("pbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                        [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("co"), 16], sym("clen"), sym("dstack")],
                        [
                            sym("if"),
                            [sym("=="), sym("dbuf"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 3],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("clen")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("sb")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 7],
                            [
                                sym("call-void"),
                                "rt_acr_dio_finish_write_handoff",
                                sym("act"),
                                sym("job"),
                                sym("pbuf"),
                                sym("dbuf"),
                                sym("clen"),
                                420
                            ]
                        ],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), [sym("true")]]
                    ]
                ]
            ]
        ]
    ]

# Emit the bytes-write-file wrapper, which preserves the requested file mode.
# local
def xa_acr_dio_abi_bytes_write():
    return [
        [
            sym("routine"),
            "rt_acr_io_bytes_write_file",
            [[sym("data_v"), sym("val")], [sym("path"), sym("val")], [sym("mode"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_sb_chk_cap", 4],
            [
                sym("let"),
                [
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("path")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("data_v")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("mode")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wp"), 7], 2], [sym("!="), [sym("and"), sym("wd"), 7], 2]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("po"), sym("i64"), [sym("-"), sym("wp"), 2]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("plen")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("po"), 16]], sym("i")]
                                ],
                                0
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_nul"], [sym("ret"), [None]]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [sym("do_"), sym("i64"), [sym("-"), sym("wd"), 2]],
                            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("do_")], 8]],
                            [sym("m"), sym("i64"), [sym("and"), [sym("sar"), sym("wm"), 3], 4095]],
                            [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                            [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                            [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                            [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                            [
                                sym("if"),
                                [sym("=="), sym("pbuf"), 0],
                                [sym("progn"), [sym("call-void"), "rt_err_io"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                                [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("do_"), 16], sym("dlen"), sym("dstack")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dbuf"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                                        [sym("call-void"), "rt_err_io"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 4],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dbuf")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("dlen")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("job")],
                                    48,
                                    [sym("or"), sym("m"), [sym("shl"), sym("sb"), 16]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 7],
                                    [
                                        sym("call-void"),
                                        "rt_acr_dio_finish_write_handoff",
                                        sym("act"),
                                        sym("job"),
                                        sym("pbuf"),
                                        sym("dbuf"),
                                        sym("dlen"),
                                        [sym("or"), sym("m"), 65536]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 0],
                                    [sym("progn"), [sym("call-void"), "rt_err_io"], [sym("ret"), [None]]]
                                ],
                                [sym("ret"), [sym("true")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the stat, mkdir, rename, and unlink wrappers.
# local
def xa_acr_dio_abi_metadata():
    return [
        [
            sym("routine"),
            "rt_acr_io_sys_stat",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("pbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 5],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("rc"), -2], [sym("=="), sym("rc"), -20], [sym("=="), sym("rc"), -36]],
                                [sym("ret"), [None]],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                                [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]],
                                [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80]],
                                [
                                    sym("dir_v"),
                                    sym("val"),
                                    [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440], 16384], [sym("true")], [None]]
                                ],
                                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [None]]],
                                [
                                    sym("l2"),
                                    sym("val"),
                                    [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3]], sym("l1")]
                                ],
                                [sym("mt_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("mtime")]],
                                [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                                [sym("sz_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("fsize")]]
                            ],
                            [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_sys_mkdir",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [sym("if"), [sym("=="), sym("pbuf"), 0], [sym("ret"), [None]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 6],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("rc"), 0], [sym("=="), sym("rc"), -17]],
                                [sym("true")],
                                [None]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_sys_rename",
            [[sym("src"), sym("val")], [sym("dst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("src")],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("dst")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("src")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                    [sym("do_"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 2]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("do_")], 8]],
                    [sym("sstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("sbuf"), sym("i64")], [sym("scap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("so"), 16], sym("slen"), sym("sstack")],
                    [sym("if"), [sym("=="), sym("sbuf"), 0], [sym("ret"), [None]]],
                    [
                        sym("let-mv"),
                        [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                        [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("do_"), 16], sym("dlen"), sym("dstack")],
                        [
                            sym("if"),
                            [sym("=="), sym("dbuf"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("sbuf"), sym("scap")],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 7],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("sbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dbuf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("sbuf"), sym("scap")],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], 0],
                                [sym("true")],
                                [None]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_sys_unlink",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [sym("if"), [sym("=="), sym("pbuf"), 0], [sym("ret"), [None]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 8],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], 0],
                            [sym("true")],
                            [None]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the lstat, readlink, and getcwd wrappers.
# local
def xa_acr_dio_abi_paths():
    return [
        [
            sym("routine"),
            "rt_acr_io_sys_lstat",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("pbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 10],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("rc"), -2], [sym("=="), sym("rc"), -20], [sym("=="), sym("rc"), -36]],
                                [sym("ret"), [None]],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                                [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]],
                                [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80]],
                                [
                                    sym("dir_v"),
                                    sym("val"),
                                    [sym("if"), [sym("=="), [sym("and"), sym("mode"), 61440], 16384], [sym("true")], [None]]
                                ],
                                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("dir_v"), [None]]],
                                [
                                    sym("l2"),
                                    sym("val"),
                                    [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("mode"), 3]], sym("l1")]
                                ],
                                [sym("mt_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("mtime")]],
                                [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                                [sym("sz_v"), sym("val"), [sym("call"), "rt_i64_to_val", sym("fsize")]]
                            ],
                            [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_sys_readlink",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [sym("if"), [sym("=="), sym("pbuf"), 0], [sym("ret"), [None]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 11],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("ostack")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("rc"), 0], [sym(">="), sym("rc"), 4096]],
                            [sym("ret"), [None]]
                        ],
                        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("ostack"), sym("rc")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_sys_getcwd",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 12],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("ostack")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("rc"), 2],
                            [
                                sym("!="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ostack")], 0]],
                                47
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("ostack"), [sym("-"), sym("rc"), 1]]]
                ]
            ]
        ]
    ]

# Emit the readdir wrapper that unpacks names on the actor heap.
# local
def xa_acr_dio_abi_directory():
    return [
        [
            sym("routine"),
            "rt_acr_io_sys_readdir",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("pstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("ostack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("pbuf"), sym("i64")], [sym("pcap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_cstr", [sym("+"), sym("po"), 16], sym("plen"), sym("pstack")],
                    [sym("if"), [sym("=="), sym("pbuf"), 0], [sym("ret"), [None]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 13],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("pbuf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("ostack")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("pbuf"), sym("pcap")],
                    [
                        sym("let"),
                        [
                            [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]],
                            [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                            [sym("rused"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                            [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("err"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("acc"), sym("val"), [None]], [sym("off"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("off"), sym("rused")],
                                [
                                    sym("let"),
                                    [[sym("nlen"), sym("i64"), 0], [sym("np"), sym("i64"), [sym("+"), sym("rbuf"), sym("off")]]],
                                    [
                                        sym("while"),
                                        [
                                            sym("!="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("np")], sym("nlen")]],
                                            0
                                        ],
                                        [sym("set!"), sym("nlen"), [sym("+"), sym("nlen"), 1]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("np"), sym("nlen")]]],
                                        [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]]
                                    ],
                                    [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("nlen")], 1]]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_dio_free_buf", sym("rbuf"), sym("rcap")],
                            [sym("ret"), sym("acc")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit stdin read-line and the shared result conversion for subprocess pipes.
# local
def xa_acr_dio_abi_read_line():
    return [
        [
            sym("routine"),
            "rt_acr_dio_finish_read_line",
            [[sym("job"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]],
                    [sym("buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]],
                    [sym("got"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("err"), 5],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("err"), 3],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_rl_toolarge"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("err"), 2],
                    [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("err"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("got"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("n"), 0], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [
                                sym("used_sb"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("hp-get")],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                                ]
                            ],
                            [
                                sym("mlft"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("used_sb"), sym("mlft")],
                                [
                                    sym("u>"),
                                    [sym("+"), sym("cap"), [sym("and"), [sym("+"), sym("n"), 24], -8]],
                                    [sym("-"), sym("mlft"), sym("used_sb")]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                                [sym("call-void"), "rt_sandbox_mem_err"],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("s"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), sym("n"), 0],
                                [sym("data"), "acr_d_dio_empty"],
                                [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                    [sym("ret"), sym("s")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_read_line",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0],
                    0
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_rl_toolarge"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 14],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("sb_rem")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [sym("ret"), [sym("call"), "rt_acr_dio_finish_read_line", sym("job")]]
            ]
        ]
    ]

# Emit the sys-exec wrapper that marshals input and reconstructs the result.
# local
def xa_acr_dio_abi_exec():
    return [
        [
            sym("routine"),
            "rt_acr_io_sys_exec",
            [[sym("argv"), sym("val")], [sym("stdin_str"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("stdin_str")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2]],
                    [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                    [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
                    [sym("avstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("instack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("av_buf"), sym("i64")], [sym("av_cap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_argv", sym("argv"), sym("avstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("av_buf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("in_buf"), sym("i64")], [sym("in_cap"), sym("i64")]],
                        [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("so"), 16], sym("sin_len"), sym("instack")],
                        [
                            sym("if"),
                            [sym("=="), sym("in_buf"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 15],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("av_buf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("in_buf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("sin_len")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("sb_rem")],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("in_buf"), sym("in_cap")],
                        [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
                        [
                            sym("let"),
                            [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                            [
                                sym("if"),
                                [sym("=="), sym("err"), 2],
                                [sym("progn"), [sym("call-void"), "rt_w1s_fatal_sb_mem"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("err"), 0],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("code"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                                    [sym("out_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 64]],
                                    [sym("out_used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]],
                                    [sym("out_cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 80]],
                                    [sym("err_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 96]],
                                    [sym("err_used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104]],
                                    [sym("err_cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 112]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u>"), sym("out_used"), 536870880], [sym("u>"), sym("err_used"), 536870880]],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                                        [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                                        [sym("call-void"), "rt_prim_oob"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                            [sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("out_used"), sym("err_used")], 256]],
                                            [
                                                sym("used_sb"),
                                                sym("i64"),
                                                [
                                                    sym("-"),
                                                    [sym("hp-get")],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                                                ]
                                            ],
                                            [
                                                sym("mlft"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("u>"), sym("used_sb"), sym("mlft")],
                                                [sym("u>"), sym("need"), [sym("-"), sym("mlft"), sym("used_sb")]]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                                                [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                                                [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                                [sym("ret"), [None]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("out_s"),
                                            sym("val"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("out_used"), 0],
                                                [sym("data"), "acr_d_dio_empty"],
                                                [sym("call"), "rt_w1s_str_from_buf", sym("out_buf"), sym("out_used")]
                                            ]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_dio_free_buf", sym("out_buf"), sym("out_cap")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("err_s"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("err_used"), 0],
                                                    [sym("data"), "acr_d_dio_empty"],
                                                    [sym("call"), "rt_w1s_str_from_buf", sym("err_buf"), sym("err_used")]
                                                ]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_acr_dio_free_buf", sym("err_buf"), sym("err_cap")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("err_s"), [None]]],
                                                [sym("l2"), sym("val"), [sym("call"), "rt_b_cons", sym("out_s"), sym("l1")]]
                                            ],
                                            [sym("tailcall"), "rt_b_cons", [sym("fix-word"), [sym("shl"), sym("code"), 3]], sym("l2")]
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

# Emit the proc-spawn and proc-write wrappers.
# local
def xa_acr_dio_abi_proc_input():
    return [
        [
            sym("routine"),
            "rt_acr_io_proc_spawn",
            [[sym("argv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [sym("avstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                ],
                [
                    sym("let-mv"),
                    [[sym("av_buf"), sym("i64")], [sym("av_cap"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_detach_argv", sym("argv"), sym("avstack")],
                    [
                        sym("if"),
                        [sym("=="), sym("av_buf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 16],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("av_buf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                    [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                    [sym("call-void"), "rt_acr_dio_free_buf", sym("av_buf"), sym("av_cap")],
                    [
                        sym("let"),
                        [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                        [
                            sym("if"),
                            [sym("=="), sym("err"), 4],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_full"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("err"), 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("ret"),
                            [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], 3]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_proc_write",
            [[sym("h"), sym("val")], [sym("data"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("data")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("dw"), 7],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 17],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("hi")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, -1],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                                [
                                    sym("let"),
                                    [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("err"), 5],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("err"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                    ],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("dw"), 7], 2],
                            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("so"), sym("i64"), [sym("-"), sym("dw"), 2]],
                                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                                [sym("dstack"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("dbuf"), sym("i64")], [sym("dcap"), sym("i64")]],
                                [sym("call"), "rt_acr_dio_detach_bytes", [sym("+"), sym("so"), 16], sym("slen"), sym("dstack")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dbuf"), 0],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 17],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("hi")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dbuf")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("slen")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                                [sym("call-void"), "rt_acr_dio_free_buf", sym("dbuf"), sym("dcap")],
                                [
                                    sym("let"),
                                    [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("err"), 5],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("err"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                    ],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the proc-read-line and proc-wait wrappers.
# local
def xa_acr_dio_abi_proc_output():
    return [
        [
            sym("routine"),
            "rt_acr_io_proc_read_line",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [sym("sb_rem"), sym("i64"), [sym("call"), "rt_acr_dio_sb_rem"]],
                            [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 18],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("hi")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("sb_rem")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [sym("ret"), [sym("call"), "rt_acr_dio_finish_read_line", sym("job")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_proc_wait",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 16],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [
                        sym("if"),
                        [sym("<"), sym("hi"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                            [sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 19],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("hi")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                        [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                        [
                            sym("let"),
                            [[sym("err"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]],
                            [
                                sym("if"),
                                [sym("=="), sym("err"), 5],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_proc_handle"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("err"), 0],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("ret"),
                                [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], 3]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the SHM call wrapper that parks the actor only for a pending response.
# local
def xa_acr_dio_abi_shm():
    return [
        [
            sym("routine"),
            "rt_acr_io_shm_ring_call",
            [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                    [
                        sym("idx"),
                        sym("i64"),
                        [sym("call"), "rt_w1s_shm_call_begin", sym("h"), sym("req"), sym("timeout_ms")]
                    ]
                ],
                [sym("if"), [sym("<"), sym("idx"), 0], [sym("ret"), [None]]],
                [
                    sym("let*"),
                    [
                        [
                            sym("dl"),
                            sym("i64"),
                            [sym("call"), "rt_w1s_shm_deadline", [sym("sar"), [sym("val->i64"), sym("timeout_ms")], 3]]
                        ],
                        [sym("wst"), sym("i64"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 256, -1]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("wst"), 0], [sym(">="), sym("dl"), 0]],
                        [
                            sym("let"),
                            [[sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 20],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("idx")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("dl")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                            [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                            [sym("set!"), sym("wst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1s_shm_call_finish",
                        [sym("sar"), [sym("val->i64"), sym("h")], 3],
                        sym("idx"),
                        sym("wst")
                    ]
                ]
            ]
        ]
    ]

# Emit the fd job submission helper and actor-side fast paths.
# local
def xa_acr_dio_abi_fd():
    return [
        [
            sym("routine"),
            "rt_acr_dio_fd_job",
            [
                [sym("act"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("arg0"), sym("i64")],
                [sym("arg1"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("job"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, sym("op")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("arg0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 32, sym("arg1")],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 23],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_dio_flock_identity", sym("job"), sym("arg0"), 1], 0],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, 0]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, 0]
                    ]
                ],
                [sym("call-void"), "rt_acr_dio_submit_and_wait", sym("act"), sym("job")],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("op"), 23],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2]
                    ],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_killed"]]
                ],
                [
                    sym("ret"),
                    [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], 3]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_fd_flock",
            [[sym("fd_v"), sym("val")], [sym("op_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                    ],
                    [sym("opw"), sym("i64"), [sym("val->i64"), sym("op_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("act"), 0],
                        [sym("and"), [sym("!="), sym("opw"), 8], [sym("!="), sym("opw"), 16]]
                    ],
                    [sym("tailcall"), "rt_b_fd_flock", sym("fd_v"), sym("op_v")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("nb"), sym("i64"), [sym("or"), sym("opw"), 32]],
                        [
                            sym("probe"),
                            sym("val"),
                            [sym("call"), "rt_b_fd_flock", sym("fd_v"), [sym("fix-word"), sym("nb")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("val->i64"), sym("probe")], [sym("shl"), -11, 3]],
                        [sym("ret"), sym("probe")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_acr_dio_fd_job",
                        sym("act"),
                        23,
                        [sym("sar"), [sym("val->i64"), sym("fd_v")], 3],
                        [sym("sar"), sym("nb"), 3]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_fd_fdatasync",
            [[sym("fd_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [sym("apple"), [sym("tailcall"), "rt_b_fd_fdatasync", sym("fd_v")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("act"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("act"), 0], [sym("tailcall"), "rt_b_fd_fdatasync", sym("fd_v")]],
                        [sym("call-void"), "rt_w1s_chk_cap", 4],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("fd"), 2147483647],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
                            ],
                            [sym("tailcall"), "rt_acr_dio_fd_job", sym("act"), 24, sym("fd"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_io_fd_fsync_dir",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [sym("apple"), [sym("tailcall"), "rt_b_fd_fsync_dir", sym("path")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("act"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("act"), 0], [sym("tailcall"), "rt_b_fd_fsync_dir", sym("path")]],
                        [sym("call-void"), "rt_w1s_chk_cap", 4],
                        [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                        [
                            sym("let*"),
                            [
                                [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                                [sym("scratch"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]
                            ],
                            [
                                sym("let-mv"),
                                [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")]],
                                [
                                    sym("call"),
                                    "rt_acr_dio_detach_cstr",
                                    [sym("+"), sym("obj"), 16],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8],
                                    sym("scratch")
                                ],
                                [sym("if"), [sym("=="), sym("buf"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), -12, 3]]]],
                                [
                                    sym("let"),
                                    [[sym("res"), sym("val"), [sym("call"), "rt_acr_dio_fd_job", sym("act"), 25, sym("buf"), 0]]],
                                    [sym("call-void"), "rt_acr_dio_free_buf", sym("buf"), sym("cap")],
                                    [sym("ret"), sym("res")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Collect actor-side wrappers in declaration order for both runtime manifests.
# local
def xa_acr_dio_abi_routines():
    return xa_acr_dio_concat([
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
    ])

# Return the complete list of trusted Alien-S v2 forms for the ACR dirty I/O module.
def xa_acr_dio_forms():
    return xa_acr_dio_concat([xa_acr_dio_data_forms(), xa_acr_dio_pool_routines(), xa_acr_dio_abi_routines()])

# Return the exact signature allowlist matching every (routine ...) in xa-acr-dio-forms.
def xa_acr_dio_expected_sigs():
    return [
        ["rt_acr_dio_memcpy", ["i64", "i64", "i64"], None],
        ["rt_acr_dio_detach_cstr", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_detach_bytes", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_free_buf", ["i64", "i64"], None],
        ["rt_acr_dio_read_stream", ["i64", "i64"], ["i64", "i64", "i64", "i64"]],
        ["rt_acr_dio_read_stream_slow", ["i64", "i64", "i64"], ["i64", "i64", "i64", "i64"]],
        ["rt_acr_dio_stat_at", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_stat_fd", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_stat_path", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_sb_rem", None, ["i64"]],
        ["rt_acr_dio_detach_argv", ["val", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_grow_buf", ["i64", "i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_wait_fd", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_rl_lookahead", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_stdin_mode", None, ["i64"]],
        ["rt_acr_dio_stdin_read1", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_rl_poison", ["i64"], None],
        ["rt_acr_dio_fd_read_line", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_dio_exec_readdir", ["i64", "i64", "i64"], None],
        ["rt_acr_dio_exec_fail_job", ["i64", "i64", "i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_dio_exec_sys_exec", ["i64"], None],
        ["rt_acr_dio_publish_child", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_cancelled", ["i64"], ["i64"]],
        ["rt_acr_dio_unpublish_child", ["i64"], None],
        ["rt_acr_dio_reap_child", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_write_nonblock", ["i64", "i64", "i64"], ["i64", "i64"]],
        ["rt_acr_dio_write_all", ["i64", "i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_cancel_proc", ["i64", "i64"], None],
        ["rt_acr_dio_exec_proc_spawn", ["i64"], None],
        ["rt_acr_dio_exec_proc_write", ["i64"], None],
        ["rt_acr_dio_exec_proc_read_line", ["i64"], None],
        ["rt_acr_dio_exec_proc_wait", ["i64"], None],
        ["rt_acr_dio_exec_write_slow", ["i64"], None],
        ["rt_acr_dio_flock_identity", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_flock_wait", ["i64", "i64", "i64"], ["i64"]],
        ["rt_acr_dio_sync_dir", ["i64"], ["i64"]],
        ["rt_acr_dio_exec_fd", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_dio_exec_job", ["i64"], None],
        ["rt_acr_dio_op_is_fast", ["i64"], ["i64"]],
        ["rt_acr_dio_spawn_worker", ["i64", "i64"], ["i64"]],
        ["rt_acr_dio_maybe_grow", None, None],
        ["rt_acr_dio_blocked_maybe_grow", None, None],
        ["rt_acr_dio_fast_maybe_grow", None, None],
        ["rt_acr_dio_job_blocking", ["i64"], ["i64"]],
        ["rt_acr_dio_cancel_job", ["i64"], None],
        ["rt_acr_dio_append_locked", ["i64", "i64", "i64"], None],
        ["rt_acr_dio_unlink_locked", ["i64", "i64", "i64", "i64"], None],
        ["rt_acr_dio_retry_head_locked", None, ["i64", "i64", "i64"]],
        ["rt_acr_dio_defer_flock", ["i64"], ["i64"]],
        ["rt_acr_dio_worker_loop", ["i64", "i64"], None],
        ["rt_acr_dio_worker_entry", ["i64"], None],
        ["rt_acr_dio_fast_worker_entry", ["i64"], None],
        ["rt_acr_dio_ensure", None, None],
        ["rt_acr_dio_fast_ensure", None, None],
        ["rt_acr_dio_enqueue", ["i64", "i64"], None],
        ["rt_acr_dio_submit_and_wait", ["i64", "i64"], None],
        ["rt_acr_io_read_file", ["val"], ["val"]],
        ["rt_acr_dio_finish_write_handoff", ["i64", "i64", "i64", "i64", "i64", "i64"], None],
        ["rt_acr_io_write_file", ["val", "val"], ["val"]],
        ["rt_acr_io_append_file", ["val", "val"], ["val"]],
        ["rt_acr_io_bytes_write_file", ["val", "val", "val"], ["val"]],
        ["rt_acr_io_sys_stat", ["val"], ["val"]],
        ["rt_acr_io_sys_mkdir", ["val"], ["val"]],
        ["rt_acr_io_sys_rename", ["val", "val"], ["val"]],
        ["rt_acr_io_sys_unlink", ["val"], ["val"]],
        ["rt_acr_io_sys_lstat", ["val"], ["val"]],
        ["rt_acr_io_sys_readlink", ["val"], ["val"]],
        ["rt_acr_io_sys_getcwd", None, ["val"]],
        ["rt_acr_io_sys_readdir", ["val"], ["val"]],
        ["rt_acr_dio_finish_read_line", ["i64"], ["val"]],
        ["rt_acr_io_read_line", None, ["val"]],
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
    ]

# Extend fn-lbl-map with first-class ACR dirty I/O builtin closure mappings.
def xa_acr_dio_bclo_fn_lbls(fn_lbl_map):
    __th_1 = fn_lbl_map
    __th_2 = xa_sb_put("__acr_b_read_file", ["rt_acr_io_read_file", "rt_acr_clo_io_read_file", 1], __th_1)
    __th_3 = xa_sb_put("__acr_b_write_file", ["rt_acr_io_write_file", "rt_acr_clo_io_write_file", 2], __th_2)
    __th_4 = xa_sb_put("__acr_b_append_file", ["rt_acr_io_append_file", "rt_acr_clo_io_append_file", 2], __th_3)
    __th_5 = xa_sb_put(
        "__acr_b_bytes_write_file",
        ["rt_acr_io_bytes_write_file", "rt_acr_clo_io_bytes_write_file", 3],
        __th_4
    )
    __th_6 = xa_sb_put("__acr_b_sys_stat", ["rt_acr_io_sys_stat", "rt_acr_clo_io_sys_stat", 1], __th_5)
    __th_7 = xa_sb_put("__acr_b_sys_mkdir", ["rt_acr_io_sys_mkdir", "rt_acr_clo_io_sys_mkdir", 1], __th_6)
    __th_8 = xa_sb_put("__acr_b_sys_rename", ["rt_acr_io_sys_rename", "rt_acr_clo_io_sys_rename", 2], __th_7)
    __th_9 = xa_sb_put("__acr_b_sys_unlink", ["rt_acr_io_sys_unlink", "rt_acr_clo_io_sys_unlink", 1], __th_8)
    __th_10 = xa_sb_put("__acr_b_read_line", ["rt_acr_io_read_line", "rt_acr_clo_io_read_line", 0], __th_9)
    __th_11 = xa_sb_put("__acr_b_sys_exec", ["rt_acr_io_sys_exec", "rt_acr_clo_io_sys_exec", 2], __th_10)
    __th_12 = xa_sb_put("__acr_b_proc_spawn", ["rt_acr_io_proc_spawn", "rt_acr_clo_io_proc_spawn", 1], __th_11)
    __th_13 = xa_sb_put("__acr_b_proc_write", ["rt_acr_io_proc_write", "rt_acr_clo_io_proc_write", 2], __th_12)
    __th_14 = xa_sb_put(
        "__acr_b_proc_read_line",
        ["rt_acr_io_proc_read_line", "rt_acr_clo_io_proc_read_line", 1],
        __th_13
    )
    __th_15 = xa_sb_put("__acr_b_proc_wait", ["rt_acr_io_proc_wait", "rt_acr_clo_io_proc_wait", 1], __th_14)
    __th_16 = xa_sb_put("__acr_b_sys_lstat", ["rt_acr_io_sys_lstat", "rt_acr_clo_io_sys_lstat", 1], __th_15)
    __th_17 = xa_sb_put(
        "__acr_b_sys_readlink",
        ["rt_acr_io_sys_readlink", "rt_acr_clo_io_sys_readlink", 1],
        __th_16
    )
    __th_18 = xa_sb_put("__acr_b_sys_getcwd", ["rt_acr_io_sys_getcwd", "rt_acr_clo_io_sys_getcwd", 0], __th_17)
    __th_19 = xa_sb_put("__acr_b_sys_readdir", ["rt_acr_io_sys_readdir", "rt_acr_clo_io_sys_readdir", 1], __th_18)
    __th_20 = xa_sb_put(
        "__acr_b_shm_ring_call",
        ["rt_acr_io_shm_ring_call", "rt_acr_clo_io_shm_ring_call", 3],
        __th_19
    )
    __th_21 = xa_sb_put("__acr_b_fd_flock", ["rt_acr_io_fd_flock", "rt_acr_clo_io_fd_flock", 2], __th_20)
    __th_22 = xa_sb_put(
        "__acr_b_fd_fdatasync",
        ["rt_acr_io_fd_fdatasync", "rt_acr_clo_io_fd_fdatasync", 1],
        __th_21
    )
    return xa_sb_put(
        "__acr_b_fd_fsync_dir",
        ["rt_acr_io_fd_fsync_dir", "rt_acr_clo_io_fd_fsync_dir", 1],
        __th_22
    )

