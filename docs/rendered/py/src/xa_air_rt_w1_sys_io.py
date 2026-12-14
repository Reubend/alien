# [Alien pure view (python) | 30 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form.
# local
def xa_air_rt_w1s_rt_b_sys_exec_piece_1():
    return [
        [sym("call-void"), "rt_w1s_chk_cap", 16],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("stdin_str")], 7], 2],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7], 1],
            [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
        ]
    ]

# Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC.
# local
def xa_air_rt_w1s_rt_b_sys_exec_piece_2():
    return [
        [
            sym("let*"),
            [
                [sym("av_stk"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2064]]],
                [sym("av_buf"), sym("i64"), [sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
            ],
            xa_air_rt_w1s_rt_b_sys_exec_pipes_form()
        ]
    ]

# `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`.
# local
def xa_air_rt_w1s_rt_b_sys_exec_pipes_form():
    return [
        sym("let*"),
        [
            [sym("p1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("p2"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("p3"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p1"), 524288]]
        ],
        [
            sym("if"),
            [sym("<"), sym("r1"), 0],
            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
        ],
        [
            sym("let"),
            [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p2"), 524288]]],
            [
                sym("if"),
                [sym("<"), sym("r2"), 0],
                [
                    sym("progn"),
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]
                    ],
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]
                    ],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("r3"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p3"), 524288]]],
            [
                sym("if"),
                [sym("<"), sym("r3"), 0],
                [
                    sym("progn"),
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]
                    ],
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]
                    ],
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0]]
                    ],
                    [
                        sym("sys-void"),
                        sym("close"),
                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4]]
                    ],
                    [sym("call-void"), "rt_w1s_io_err"],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_fd_form()
    ]

# `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`.
# local
def xa_air_rt_w1s_rt_b_sys_exec_fd_form():
    return [
        sym("let*"),
        [
            [
                sym("in_rd"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]
            ],
            [
                sym("in_wr"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]
            ],
            [
                sym("out_rd"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0]]
            ],
            [
                sym("out_wr"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4]]
            ],
            [
                sym("err_rd"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 0]]
            ],
            [
                sym("err_wr"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 4]]
            ],
            [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]
        ],
        [
            sym("impl"),
            [
                sym("darwin"),
                [
                    sym("set!"),
                    sym("pid"),
                    [
                        sym("call"),
                        "rt_pal_spawn_exec_search",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0],
                        sym("av_buf"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0],
                        sym("in_rd"),
                        sym("out_wr"),
                        sym("err_wr")
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w1s_exec_fail_p", sym("pid")], 0],
                    [
                        sym("let*"),
                        [
                            [sym("mb"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4608]]],
                            [
                                sym("ml"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1s_exec_fail_text",
                                    sym("mb"),
                                    4608,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0]
                                ]
                            ]
                        ],
                        [sym("sys-void"), sym("close"), sym("in_rd")],
                        [sym("sys-void"), sym("close"), sym("in_wr")],
                        [sym("sys-void"), sym("close"), sym("out_rd")],
                        [sym("sys-void"), sym("close"), sym("out_wr")],
                        [sym("sys-void"), sym("close"), sym("err_rd")],
                        [sym("sys-void"), sym("close"), sym("err_wr")],
                        [
                            sym("let*"),
                            [
                                [sym("err_s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("mb"), sym("ml")]],
                                [sym("l1"), sym("val"), [sym("call"), "rt_b_cons", sym("err_s"), [None]]],
                                [sym("l2"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_empty"], sym("l1")]]
                            ],
                            [sym("ret"), [sym("call"), "rt_b_cons", [sym("fix-word"), [sym("shl"), 127, 3]], sym("l2")]]
                        ]
                    ]
                ]
            ],
            [sym("portable")]
        ],
        [
            sym("if"),
            [sym("<"), sym("pid"), 0],
            [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("in_rd")],
                [sym("sys-void"), sym("close"), sym("in_wr")],
                [sym("sys-void"), sym("close"), sym("out_rd")],
                [sym("sys-void"), sym("close"), sym("out_wr")],
                [sym("sys-void"), sym("close"), sym("err_rd")],
                [sym("sys-void"), sym("close"), sym("err_wr")],
                [sym("call-void"), "rt_w1s_io_err"],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("pid"), 0],
            [
                sym("let"),
                [
                    [sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0]],
                    [
                        sym("envp"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]]
                ],
                [sym("call-void"), "rt_w1s_sig_dfl_child"],
                [
                    sym("if"),
                    [sym("=="), sym("in_rd"), 0],
                    [sym("sys-void"), sym("fcntl"), 0, 2, 0],
                    [
                        sym("while"),
                        [sym("=="), [sym("sys"), sym("dup3"), sym("in_rd"), 0, 0], -4],
                        [sym("set!"), sym("in_rd"), sym("in_rd")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("out_wr"), 1],
                    [sym("sys-void"), sym("fcntl"), 1, 2, 0],
                    [
                        sym("while"),
                        [sym("=="), [sym("sys"), sym("dup3"), sym("out_wr"), 1, 0], -4],
                        [sym("set!"), sym("out_wr"), sym("out_wr")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("err_wr"), 2],
                    [sym("sys-void"), sym("fcntl"), 2, 2, 0],
                    [
                        sym("while"),
                        [sym("=="), [sym("sys"), sym("dup3"), sym("err_wr"), 2, 0], -4],
                        [sym("set!"), sym("err_wr"), sym("err_wr")]
                    ]
                ],
                [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("err_rd")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("err_wr")],
                [
                    sym("let"),
                    [[sym("has_slash"), sym("i64"), 0], [sym("clen"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [
                            sym("and"),
                            [sym("<"), sym("clen"), 480],
                            [
                                sym("!="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                                0
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]],
                                47
                            ],
                            [sym("set!"), sym("has_slash"), 1]
                        ],
                        [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("has_slash"), 0],
                        [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
                        [
                            sym("if"),
                            [sym(">"), sym("clen"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    [sym("data"), "rt_d_w1s_usrbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    [sym("data"), "rt_d_w1s_bin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    [sym("data"), "rt_d_w1s_usrlocbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_sexec_pre"]],
                    [sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")],
                    [
                        sym("if"),
                        [sym("!="), sym("has_slash"), 0],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_sexec_post2"]],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_w1s_sexec_post"]]
                    ],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
                    [sym("sys-void"), sym("exit_group"), 127]
                ]
            ]
        ],
        [sym("sys-void"), sym("close"), sym("in_rd")],
        [sym("sys-void"), sym("close"), sym("out_wr")],
        [sym("sys-void"), sym("close"), sym("err_wr")],
        xa_air_rt_w1s_rt_b_sys_exec_parent_state_form()
    ]

# `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`.
# local
def xa_air_rt_w1s_rt_b_sys_exec_parent_state_form():
    return [
        sym("let*"),
        [
            [sym("sobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2]],
            [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj0")], 8]],
            [sym("sin_off"), sym("i64"), 0],
            [sym("in_open"), sym("i64"), 0],
            [sym("out_open"), sym("i64"), 1],
            [sym("err_open"), sym("i64"), 1],
            [sym("out_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
            [sym("out_used"), sym("i64"), 0],
            [sym("out_cap"), sym("i64"), 65536],
            [sym("err_buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
            [sym("err_used"), sym("i64"), 0],
            [sym("err_cap"), sym("i64"), 65536],
            [sym("grow_rc"), sym("i64"), 0],
            [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
            [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
        ],
        [
            sym("if"),
            [sym(">"), sym("sin_len"), 0],
            [
                sym("progn"),
                [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4, 2048],
                [sym("set!"), sym("in_open"), 1]
            ],
            [sym("sys-void"), sym("close"), sym("in_wr")]
        ],
        [
            sym("if"),
            [sym("or"), [sym("<="), sym("out_buf"), 0], [sym("<="), sym("err_buf"), 0]],
            [sym("set!"), sym("grow_rc"), -1],
            xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form()
        ],
        [sym("if"), [sym("!="), sym("in_open"), 0], [sym("sys-void"), sym("close"), sym("in_wr")]],
        [sym("if"), [sym("!="), sym("out_open"), 0], [sym("sys-void"), sym("close"), sym("out_rd")]],
        [sym("if"), [sym("!="), sym("err_open"), 0], [sym("sys-void"), sym("close"), sym("err_rd")]],
        [
            sym("if"),
            [sym("<"), sym("grow_rc"), 0],
            [
                sym("progn"),
                [sym("sys-void"), sym("kill"), sym("pid"), 9],
                [
                    sym("while"),
                    [sym("=="), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0], -4],
                    [sym("set!"), sym("grow_rc"), sym("grow_rc")]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("out_buf"), 0],
                    [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("err_buf"), 0],
                    [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("grow_rc"), -2],
                    [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                    [sym("call-void"), "rt_w1s_io_err"]
                ],
                [sym("ret"), [None]]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0, 0],
        [
            sym("while"),
            [sym("=="), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0], -4],
            [sym("set!"), sym("pid"), sym("pid")]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_result_form()
    ]

# `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure.
# local
def xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form():
    return [
        sym("while"),
        [sym("!="), [sym("or"), sym("out_open"), sym("err_open"), sym("in_open")], 0],
        [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("pfd")],
            0,
            [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("out_open"), 0], sym("out_rd"), -1]]
        ],
        [
            sym("store"),
            sym("i16"),
            [sym("i64->ptr"), sym("pfd")],
            4,
            [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("out_open"), 0], 1, 0]]
        ],
        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6, [sym("trunc"), sym("i16"), 0]],
        [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("pfd")],
            8,
            [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("err_open"), 0], sym("err_rd"), -1]]
        ],
        [
            sym("store"),
            sym("i16"),
            [sym("i64->ptr"), sym("pfd")],
            12,
            [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("err_open"), 0], 1, 0]]
        ],
        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 14, [sym("trunc"), sym("i16"), 0]],
        [
            sym("store"),
            sym("i32"),
            [sym("i64->ptr"), sym("pfd")],
            16,
            [sym("trunc"), sym("i32"), [sym("if"), [sym("!="), sym("in_open"), 0], sym("in_wr"), -1]]
        ],
        [
            sym("store"),
            sym("i16"),
            [sym("i64->ptr"), sym("pfd")],
            20,
            [sym("trunc"), sym("i16"), [sym("if"), [sym("!="), sym("in_open"), 0], 4, 0]]
        ],
        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 22, [sym("trunc"), sym("i16"), 0]],
        [
            sym("let"),
            [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 3, 0, 0, 8]]],
            [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
            [sym("if"), [sym("<"), sym("prc"), 0], [sym("break")]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("in_open"), 0],
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 22]],
                            65535
                        ],
                        0
                    ]
                ],
                [
                    sym("let"),
                    [[sym("rem_in"), sym("i64"), [sym("-"), sym("sin_len"), sym("sin_off")]]],
                    [
                        sym("if"),
                        [sym("<="), sym("rem_in"), 0],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("wrc"),
                                    sym("i64"),
                                    [
                                        sym("sys"),
                                        sym("write"),
                                        sym("in_wr"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("stdin_str")], 2], 16, sym("sin_off")],
                                        sym("rem_in")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("wrc"), -4], [sym("!="), sym("wrc"), -11]],
                                [
                                    sym("if"),
                                    [sym("<="), sym("wrc"), 0],
                                    [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("sin_off"), [sym("+"), sym("sin_off"), sym("wrc")]],
                                        [
                                            sym("if"),
                                            [sym("u>="), sym("sin_off"), sym("sin_len")],
                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("in_wr")], [sym("set!"), sym("in_open"), 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("out_open"), 0],
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6]],
                            65535
                        ],
                        0
                    ]
                ],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("u>"), [sym("+"), sym("out_used"), 4096], sym("out_cap")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nb"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1s_grow_buf", sym("out_buf"), sym("out_used"), sym("out_cap"), sym("err_cap")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("nb"), 0],
                                [sym("progn"), [sym("set!"), sym("grow_rc"), sym("nb")], [sym("break")]]
                            ],
                            [sym("set!"), sym("out_buf"), sym("nb")],
                            [sym("set!"), sym("out_cap"), [sym("shl"), sym("out_cap"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("rrc"),
                                sym("i64"),
                                [sym("sys"), sym("read"), sym("out_rd"), [sym("+"), sym("out_buf"), sym("out_used")], 4096]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rrc"), -4],
                            [
                                sym("if"),
                                [sym("<="), sym("rrc"), 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("out_rd")], [sym("set!"), sym("out_open"), 0]],
                                [sym("set!"), sym("out_used"), [sym("+"), sym("out_used"), sym("rrc")]]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("err_open"), 0],
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 14]],
                            65535
                        ],
                        0
                    ]
                ],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("u>"), [sym("+"), sym("err_used"), 4096], sym("err_cap")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nb"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1s_grow_buf", sym("err_buf"), sym("err_used"), sym("err_cap"), sym("out_cap")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("nb"), 0],
                                [sym("progn"), [sym("set!"), sym("grow_rc"), sym("nb")], [sym("break")]]
                            ],
                            [sym("set!"), sym("err_buf"), sym("nb")],
                            [sym("set!"), sym("err_cap"), [sym("shl"), sym("err_cap"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("rrc"),
                                sym("i64"),
                                [sym("sys"), sym("read"), sym("err_rd"), [sym("+"), sym("err_buf"), sym("err_used")], 4096]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rrc"), -4],
                            [
                                sym("if"),
                                [sym("<="), sym("rrc"), 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("err_rd")], [sym("set!"), sym("err_open"), 0]],
                                [sym("set!"), sym("err_used"), [sym("+"), sym("err_used"), sym("rrc")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`.
# local
def xa_air_rt_w1s_rt_b_sys_exec_result_form():
    return [
        sym("let*"),
        [
            [
                sym("status"),
                sym("i64"),
                [
                    sym("and"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wst")], 0]],
                    65535
                ]
            ],
            [sym("sig"), sym("i64"), [sym("and"), sym("status"), 127]],
            [
                sym("code"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), sym("sig"), 0],
                    [sym("and"), [sym("shr"), sym("status"), 8], 255],
                    [sym("-"), 0, sym("sig")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("or"), [sym("u>"), sym("out_used"), 536870880], [sym("u>"), sym("err_used"), 536870880]],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym(">"), sym("out_buf"), 0],
                    [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("err_buf"), 0],
                    [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                ],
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
                    [sym("need"), sym("i64"), [sym("+"), sym("out_used"), sym("err_used"), 256]],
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
                        [
                            sym("if"),
                            [sym(">"), sym("out_buf"), 0],
                            [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("err_buf"), 0],
                            [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                        ],
                        [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("err_used"), 0], [sym(">"), sym("err_buf"), 0]],
                [
                    sym("progn"),
                    [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")],
                    [sym("set!"), sym("err_buf"), 0]
                ]
            ],
            [
                sym("if"),
                [sym(">"), sym("out_buf"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("out_buf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("out_cap")]
                ]
            ],
            [
                sym("if"),
                [sym(">"), sym("err_buf"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, sym("err_buf")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, sym("err_cap")]
                ]
            ],
            [
                sym("let"),
                [[sym("out_s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("out_buf"), sym("out_used")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                [
                    sym("if"),
                    [sym(">"), sym("out_buf"), 0],
                    [sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("err_s"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), sym("err_used"), 0],
                                [sym("data"), "rt_d_empty"],
                                [sym("call"), "rt_w1s_str_from_buf", sym("err_buf"), sym("err_used")]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, 0],
                    [
                        sym("if"),
                        [sym(">"), sym("err_buf"), 0],
                        [sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                    ],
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

# Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
# local
def xa_air_rt_w1s_rt_b_sys_exec_form():
    return append(
        [
            sym("routine"),
            "rt_b_sys_exec",
            [[sym("argv"), sym("val")], [sym("stdin_str"), sym("val")]],
            sym("->"),
            [sym("val")]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_piece_1(),
        xa_air_rt_w1s_rt_b_sys_exec_piece_2()
    )

# Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_01():
    return [
        [
            sym("routine"),
            "rt_w1s_io_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w1s_io"]]
        ],
        [
            sym("routine"),
            "rt_w1s_chk_cap",
            [[sym("need"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("need"), 0],
                        [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], sym("need")], sym("need")]
                    ],
                    [sym("call-void"), "rt_sb_cap_err"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_sb_tick",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_sandbox_tick"]
        ],
        [
            sym("routine"),
            "rt_w1s_str_check_no_nul",
            [[sym("s"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("base"), sym("i64"), [sym("+"), sym("obj"), 16]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("i"), 8], sym("slen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("q"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("and"),
                                        [sym("and"), [sym("-"), sym("q"), 72340172838076673], [sym("xor"), sym("q"), -1]],
                                        -9187201950435737472
                                    ],
                                    0
                                ],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base")], sym("i")]],
                                0
                            ],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_file_str_storage",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1s_pfree_large_alloc", sym("sz")]
        ],
        [
            sym("routine"),
            "rt_w1s_str_alloc_large",
            [[sym("nbytes"), sym("i64")], [sym("file_snapshot"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("nbytes"), 0], [sym("u>"), sym("nbytes"), 536870888]],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
            ],
            [sym("if"), [sym("=="), sym("nbytes"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("nbytes"), 24], -8]],
                    [
                        sym("p"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("file_snapshot"), 0],
                            [sym("call"), "rt_w1s_file_str_storage", sym("totb")],
                            [sym("call"), "rt_alloc", sym("totb")]
                        ]
                    ],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("nbytes")],
                [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16, sym("nbytes")], [sym("trunc"), sym("i8"), 0]],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_str_from_buf",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("if"), [sym("<="), sym("n"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("let"),
                [
                    [
                        sym("out"),
                        sym("val"),
                        [
                            sym("if"),
                            [sym("u>"), sym("n"), 67108864],
                            [sym("call"), "rt_w1s_str_alloc_large", sym("n"), 0],
                            [sym("call"), "rt_str_alloc", sym("n")]
                        ]
                    ]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                    [sym("i64->ptr"), sym("buf")],
                    sym("n")
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_str_from_cstr",
            [[sym("p"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("n")]],
                        0
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                ],
                [sym("tailcall"), "rt_w1s_str_from_buf", sym("p"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_write_all_chk",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("write"),
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), -1]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_out_oflags",
            [[sym("sb"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("sb"), 2], [sym("ret"), 526913]],
            [sym("impl"), [sym("linux-kernel"), [sym("ret"), 524353]], [sym("portable"), [sym("ret"), 524865]]]
        ]
    ]

# Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_02():
    return [
        [
            sym("routine"),
            "rt_w1s_trunc_tail",
            [[sym("fd"), sym("i64")], [sym("n"), sym("i64")], [sym("wrc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("linux-kernel"),
                    [
                        sym("if"),
                        [sym("!="), sym("wrc"), 0],
                        [
                            sym("let"),
                            [[sym("zrc"), sym("i64"), -4]],
                            [
                                sym("while"),
                                [sym("=="), sym("zrc"), -4],
                                [sym("set!"), sym("zrc"), [sym("sys"), sym("ftruncate"), sym("fd"), 0]]
                            ],
                            [sym("ret"), sym("wrc")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("rc"), -4],
                            [sym("set!"), sym("rc"), [sym("sys"), sym("ftruncate"), sym("fd"), sym("n")]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("ret"), 0]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("src"), 0],
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("st"), 0], 61440], 32768]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("ret"), -1]
                    ]
                ],
                [sym("portable"), [sym("ret"), sym("wrc")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_mmap_anon",
            [[sym("nbytes"), sym("i64")], [sym("noreserve"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("flags"), sym("i64"), [sym("if"), [sym("!="), sym("noreserve"), 0], 16418, 34]],
                    [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, sym("flags"), -1, 0]]
                ],
                [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), -1]],
                [sym("ret"), sym("m")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_grow_buf",
            [
                [sym("old_p"), sym("i64")],
                [sym("used"), sym("i64")],
                [sym("cap"), sym("i64")],
                [sym("other_cap"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                [sym("if"), [sym("<="), sym("ncap"), 0], [sym("ret"), -1]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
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
                        [sym("if"), [sym("u>"), sym("used_sb"), sym("mlft")], [sym("ret"), -2]],
                        [
                            sym("let"),
                            [[sym("rem"), sym("i64"), [sym("-"), sym("mlft"), sym("used_sb")]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u>"), sym("ncap"), sym("rem")],
                                    [sym("u>"), sym("other_cap"), sym("rem")],
                                    [sym("u>"), [sym("+"), sym("ncap"), sym("other_cap")], sym("rem")]
                                ],
                                [sym("ret"), -2]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0]]],
                    [sym("if"), [sym("<="), sym("nbuf"), 0], [sym("ret"), -1]],
                    [
                        sym("if"),
                        [sym(">"), sym("used"), 0],
                        [sym("memcpy"), [sym("i64->ptr"), sym("nbuf")], [sym("i64->ptr"), sym("old_p")], sym("used")]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("old_p"), sym("cap")],
                    [sym("ret"), sym("nbuf")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_read_stream",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("sbuf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("off"), sym("i64"), 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                    0,
                    [sym("+"), sym("fd"), 1]
                ],
                [
                    sym("let"),
                    [[sym("sb_i"), sym("i64"), [sym("ptr->i64"), sym("sbuf")]]],
                    [
                        sym("while"),
                        [sym("<"), sym("off"), 4096],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sys"),
                                        sym("read"),
                                        sym("fd"),
                                        [sym("+"), sym("sb_i"), sym("off")],
                                        [sym("-"), 4096, sym("off")]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("off"), 0],
                                        [sym("ret"), [sym("data"), "rt_d_empty"]],
                                        [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("sb_i"), sym("off")]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 67112960, 1]]],
                        [
                            sym("if"),
                            [sym("<="), sym("m"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("m")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 67112960],
                        [sym("memcpy"), [sym("i64->ptr"), sym("m")], sym("sbuf"), sym("off")],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let*"),
                                [
                                    [sym("rem"), sym("i64"), [sym("-"), 67108865, sym("off")]],
                                    [sym("chunk"), sym("i64"), [sym("if"), [sym(">"), sym("rem"), 65536], 65536, sym("rem")]],
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("m"), sym("off")], sym("chunk")]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("rc"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                        [sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_w1s_io_err"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("off"), 67108864],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                        [sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rf_toolarge"]],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [
                            sym("let"),
                            [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("m"), sym("off")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                            [sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                            [sym("ret"), sym("s")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_03():
    return [
        [
            sym("routine"),
            "rt_w1s_stat_at",
            [
                [sym("dirfd"), sym("i64")],
                [sym("cpath"), sym("i64")],
                [sym("stx_flags"), sym("i64")],
                [sym("fstat_flags"), sym("i64")],
                [sym("out"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("android"),
                    [sym("tailcall"), "rt_w1s_fstatat_out", sym("dirfd"), sym("cpath"), sym("fstat_flags"), sym("out")]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("buf"), sym("ptr"), [sym("alloca"), 256]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("statx"),
                                    sym("dirfd"),
                                    sym("cpath"),
                                    sym("stx_flags"),
                                    2047,
                                    [sym("ptr->i64"), sym("buf")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("out"),
                                    0,
                                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28]], 65535]
                                ],
                                [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("buf"), 40]],
                                [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("buf"), 112]],
                                [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("buf"), 32]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("out"),
                                    32,
                                    [
                                        sym("or"),
                                        [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 136]], 32],
                                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 140]], 4294967295]
                                    ]
                                ],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("rc"), -38], [sym("=="), sym("rc"), -1]],
                            [sym("tailcall"), "rt_w1s_fstatat_out", sym("dirfd"), sym("cpath"), sym("fstat_flags"), sym("out")]
                        ],
                        [sym("ret"), sym("rc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_fstatat_out",
            [
                [sym("dirfd"), sym("i64")],
                [sym("cpath"), sym("i64")],
                [sym("fstat_flags"), sym("i64")],
                [sym("out"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 256]],
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("newfstatat"),
                            sym("dirfd"),
                            sym("cpath"),
                            [sym("ptr->i64"), sym("buf")],
                            sym("fstat_flags")
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                [
                    sym("let*"),
                    [
                        [sym("st_dev"), sym("i64"), [sym("load"), sym("i64"), sym("buf"), 0]],
                        [
                            sym("maj"),
                            sym("i64"),
                            [
                                sym("or"),
                                [sym("and"), [sym("shr"), sym("st_dev"), 8], 4095],
                                [sym("and"), [sym("shr"), sym("st_dev"), 32], 4294963200]
                            ]
                        ],
                        [
                            sym("min"),
                            sym("i64"),
                            [
                                sym("or"),
                                [sym("and"), sym("st_dev"), 255],
                                [sym("and"), [sym("shr"), sym("st_dev"), 12], 4294967040]
                            ]
                        ],
                        [
                            sym("mode"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), [sym("arch-id")], 0],
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 24]], 4294967295],
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("buf"), 16]], 4294967295]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), sym("out"), 0, sym("mode")],
                    [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("buf"), 48]],
                    [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("buf"), 88]],
                    [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("buf"), 8]],
                    [sym("store"), sym("i64"), sym("out"), 32, [sym("or"), [sym("shl"), sym("maj"), 32], sym("min")]],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_stat_fd",
            [[sym("fd"), sym("i64")], [sym("out"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("ps"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("rc"), sym("i64"), [sym("call"), "rt_pal_fstat", sym("fd"), [sym("ptr->i64"), sym("ps")]]]
                        ],
                        [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("out"),
                            0,
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ps"), 0]]
                        ],
                        [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("ps"), 8]],
                        [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("ps"), 16]],
                        [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("ps"), 32]],
                        [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("ps"), 40]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("emp_c"),
                                sym("i64"),
                                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_empty"]], 2], 16]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1s_stat_at", sym("fd"), sym("emp_c"), 4096, 4096, sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_stat_path",
            [[sym("cpath"), sym("i64")], [sym("nofollow"), sym("i64")], [sym("out"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("ps"), sym("ptr"), [sym("alloca"), 48]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("call"), "rt_pal_stat", sym("cpath"), sym("nofollow"), [sym("ptr->i64"), sym("ps")]]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("out"),
                            0,
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("ps"), 0]]
                        ],
                        [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("ps"), 8]],
                        [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("ps"), 16]],
                        [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("ps"), 32]],
                        [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("ps"), 40]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("stx_fl"), sym("i64"), [sym("if"), [sym("!="), sym("nofollow"), 0], 2304, 2048]],
                            [sym("fstat_fl"), sym("i64"), [sym("if"), [sym("!="), sym("nofollow"), 0], 256, 0]]
                        ],
                        [sym("tailcall"), "rt_w1s_stat_at", -100, sym("cpath"), sym("stx_fl"), sym("fstat_fl"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_04():
    return [
        [
            sym("routine"),
            "rt_b_read_file",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2], 2],
                        [sym("call-void"), "rt_sb_cap_err"]
                    ]
                ],
                [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                [
                    sym("let*"),
                    [
                        [sym("oflags"), sym("i64"), [sym("+"), 524288, [sym("if"), [sym("=="), sym("sb"), 2], 2048, 0]]],
                        [
                            sym("fd"),
                            sym("i64"),
                            [
                                sym("sys"),
                                sym("openat"),
                                -100,
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                                sym("oflags"),
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("fd"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            [
                                sym("mode"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                            ],
                            [
                                sym("fsize"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 8]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("src"), 0], [sym("=="), [sym("and"), sym("mode"), 61440], 16384]],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("mode"), 61440], 32768],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sb"), 2],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_w1s_io_err"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("fsize"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sb"), 2],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("ret"), [sym("data"), "rt_d_empty"]]
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("fsize"), 268435456],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("let*"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("fsize"), 24], -8]],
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
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                                0,
                                [sym("+"), sym("fd"), 1]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1]],
                                    [sym("off"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("off"), sym("fsize")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16, sym("off")]],
                                            [
                                                sym("rc"),
                                                sym("i64"),
                                                [sym("sys"), sym("read"), sym("fd"), sym("buf"), [sym("-"), sym("fsize"), sym("off")]]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("rc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                [sym("call-void"), "rt_w1s_io_err"],
                                                [sym("ret"), [None]]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("off"), sym("fsize")],
                                    [
                                        sym("let"),
                                        [[sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8, sym("off")],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                            sym("off"),
                                            [sym("trunc"), sym("i8"), 0]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_write_file",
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
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("oflags"), sym("i64"), [sym("+"), 524865, [sym("if"), [sym("=="), sym("sb"), 2], 2048, 0]]],
                    [
                        sym("fd"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("openat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            420
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            [
                                sym("mode"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("mode"), 61440], 32768]],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                        [
                            sym("wrc"),
                            sym("i64"),
                            [sym("call"), "rt_w1s_write_all_chk", sym("fd"), [sym("+"), sym("co"), 16], sym("slen")]
                        ]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [
                        sym("if"),
                        [sym("<"), sym("wrc"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_append_file",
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
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("base_flags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 656449, 558145]],
                    [
                        sym("oflags"),
                        sym("i64"),
                        [sym("+"), sym("base_flags"), [sym("if"), [sym("=="), sym("sb"), 2], 2048, 0]]
                    ],
                    [
                        sym("fd"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("openat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            420
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            [
                                sym("mode"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("mode"), 61440], 32768]],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("call-void"), "rt_w1s_io_err"],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("content")], 2]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                        [
                            sym("wrc"),
                            sym("i64"),
                            [sym("call"), "rt_w1s_write_all_chk", sym("fd"), [sym("+"), sym("co"), 16], sym("slen")]
                        ]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [
                        sym("if"),
                        [sym("<"), sym("wrc"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]

# Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_05():
    return [
        [
            sym("routine"),
            "rt_b_mmap_file",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_sb_mmap"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let"),
                [
                    [
                        sym("fd"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("openat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            526336,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                        [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                        [
                            sym("mode"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                        ],
                        [
                            sym("fsize"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 8]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("src"), 0],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_w1s_io_err"],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("mode"), 61440], 32768],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_mmf_notreg"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("fsize"), 536870888],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_w1s_io_err"],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("fsize"), 0], [sym("tailcall"), "rt_w1s_read_stream", sym("fd")]],
                    [
                        sym("let"),
                        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                            0,
                            [sym("+"), sym("fd"), 1]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1]],
                                [sym("off"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("off"), sym("fsize")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16, sym("off")]],
                                        [
                                            sym("rc"),
                                            sym("i64"),
                                            [sym("sys"), sym("read"), sym("fd"), sym("buf"), [sym("-"), sym("fsize"), sym("off")]]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("rc"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                            [sym("sys-void"), sym("close"), sym("fd")],
                                            [sym("call-void"), "rt_w1s_io_err"],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8, sym("off")],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                    sym("off"),
                                    [sym("trunc"), sym("i8"), 0]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_rl_lookahead",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("bp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("seen_cr"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1]]],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), 0],
                            [sym("ret"), [sym("if"), [sym("!="), sym("seen_cr"), 0], 2, 1]]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), 4]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("b"), 10],
                                [sym("ret"), [sym("if"), [sym("!="), sym("seen_cr"), 0], 2, 1]]
                            ],
                            [sym("if"), [sym("or"), [sym("!="), sym("b"), 13], [sym("!="), sym("seen_cr"), 0]], [sym("ret"), 3]],
                            [sym("set!"), sym("seen_cr"), 1]
                        ]
                    ]
                ],
                [sym("ret"), 3]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_rl_poison",
            [[sym("ctx"), sym("i64")]],
            sym("->"),
            None,
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
                sym("if"),
                [sym("=="), sym("ctx"), 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0, 1],
                [
                    sym("let"),
                    [
                        [
                            sym("sp"),
                            sym("ptr"),
                            [
                                sym("i64->ptr"),
                                [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), [sym("and"), sym("ctx"), 63], 5]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("ctx")],
                        [
                            sym("let"),
                            [[sym("ofd"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]],
                            [
                                sym("if"),
                                [sym(">="), sym("ofd"), 0],
                                [sym("store"), sym("i64"), sym("sp"), 24, [sym("or"), sym("ofd"), 4294967296]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("call-void"), "rt_w1s_proc_unlock"]
        ]
    ]

# Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_06():
    return [
        [
            sym("routine"),
            "rt_w1s_fd_read_line",
            [[sym("fd"), sym("i64")], [sym("ctx"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("ctx"), 0],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_rl_stdin_poison"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let*"),
                        [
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
                                [sym("u>"), 65536, [sym("-"), sym("mlft"), sym("used_sb")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [None]]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]]],
                    [
                        sym("if"),
                        [sym("<="), sym("buf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("cap"), sym("i64"), 65536],
                            [sym("n"), sym("i64"), 0],
                            [sym("got"), sym("i64"), 0],
                            [sym("lim"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("cap")],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("if"),
                                [sym("=="), sym("n"), sym("cap")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("cap"), 16777216],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("lim"), [sym("call"), "rt_w1s_rl_lookahead", sym("fd")]],
                                            [sym("break")]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                            [
                                                sym("let*"),
                                                [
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
                                                        [sym("u>"), [sym("+"), sym("cap"), sym("ncap")], [sym("-"), sym("mlft"), sym("used_sb")]]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                        [sym("call-void"), "rt_sandbox_mem_err"],
                                                        [sym("ret"), [None]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0]]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("nbuf"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                    [sym("call-void"), "rt_w1s_io_err"],
                                                    [sym("ret"), [None]]
                                                ]
                                            ],
                                            [sym("memcpy"), [sym("i64->ptr"), sym("nbuf")], [sym("i64->ptr"), sym("buf")], sym("n")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("nbuf")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("ncap")],
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                            [sym("set!"), sym("buf"), sym("nbuf")],
                                            [sym("set!"), sym("cap"), sym("ncap")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("buf"), sym("n")], 1]]],
                                [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("got"), 0], [sym("break")]]],
                                [sym("set!"), sym("got"), 1],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("n")]],
                                        10
                                    ],
                                    [sym("break")]
                                ],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("lim"), 3],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                [sym("call-void"), "rt_w1s_rl_poison", sym("ctx")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_rl_toolarge"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("lim"), 4], [sym("set!"), sym("got"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("got"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("lim"), 2],
                                [
                                    sym("and"),
                                    [sym(">"), sym("n"), 0],
                                    [
                                        sym("=="),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], [sym("-"), sym("n"), 1]]
                                        ],
                                        13
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("n"), [sym("-"), sym("n"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym(">"), sym("n"), 0], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]],
                            [
                                sym("let*"),
                                [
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
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                        [sym("call-void"), "rt_sandbox_mem_err"],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                            [sym("ret"), sym("s")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_read_line",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [sym("tailcall"), "rt_w1s_fd_read_line", 0, 0]
        ]
    ]

# Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_07():
    return [
        [
            sym("routine"),
            "rt_w1s_unpack_i64pair",
            [
                [sym("p_in"), sym("i64")],
                [sym("dst_end"), sym("i64")],
                [sym("pobj"), sym("i64")],
                [sym("robj"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pobj")], 8]],
                    [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("plen"), 0],
                        [sym("<"), sym("rlen"), 0],
                        [sym("!="), [sym("and"), sym("rlen"), 1], 0],
                        [sym("u>"), sym("plen"), 67108864],
                        [sym("u>"), sym("rlen"), 67108864]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [sym("p"), sym("i64"), sym("p_in")],
                        [sym("pi"), sym("i64"), 0],
                        [sym("ri"), sym("i64"), 0],
                        [
                            sym("next_rel"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<"), 0, sym("rlen")],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 16],
                                -1
                            ]
                        ],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("pobj"), 16]]],
                        [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("robj"), 16]]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pi"), sym("plen")],
                        [
                            sym("let"),
                            [[sym("v"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("pi"), sym("next_rel")],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("v"), [sym("loadx"), sym("i64"), sym("rp"), [sym("+"), sym("ri"), 1], 8, 0]],
                                    [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 2]],
                                    [
                                        sym("set!"),
                                        sym("next_rel"),
                                        [
                                            sym("if"),
                                            [sym("<"), sym("ri"), sym("rlen")],
                                            [sym("loadx"), sym("i64"), sym("rp"), sym("ri"), 8, 0],
                                            -1
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("v"), [sym("loadx"), sym("i64"), sym("pp"), sym("pi"), 8, 0]]
                            ],
                            [sym("set!"), sym("pi"), [sym("+"), sym("pi"), 1]],
                            [
                                sym("if"),
                                [sym("<"), sym("v"), 0],
                                [
                                    sym("let"),
                                    [[sym("zc"), sym("i64"), [sym("-"), 0, sym("v")]]],
                                    [sym("if"), [sym("u>"), sym("zc"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1]],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("zc")]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("cnt"), sym("i64"), [sym("shr"), sym("v"), 56]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("u>"), sym("cnt"), 7],
                                            [sym("u>"), sym("cnt"), [sym("-"), sym("dst_end"), sym("p")]]
                                        ],
                                        [sym("ret"), -1]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("val_u"),
                                                sym("i64"),
                                                [sym("and"), sym("v"), [sym("-"), [sym("shl"), 1, [sym("shl"), sym("cnt"), 3]], 1]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), [sym("-"), sym("dst_end"), sym("p")], 8],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("val_u")],
                                                [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("cnt")]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("k"), sym("i64"), 0]],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("k"), sym("cnt")],
                                                    [sym("store"), sym("i8"), [sym("i64->ptr"), sym("p")], 0, [sym("trunc"), sym("i8"), sym("val_u")]],
                                                    [sym("set!"), sym("val_u"), [sym("shr"), sym("val_u"), 8]],
                                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("!="), sym("ri"), sym("rlen")], [sym("ret"), -1]],
                    [sym("ret"), sym("p")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_unpack_chunks",
            [[sym("dst_start"), sym("i64")], [sym("chunks"), sym("val")], [sym("dst_end"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("i64"), sym("dst_start")],
                    [sym("cur"), sym("i64"), [sym("val->i64"), sym("chunks")]]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), sym("cur"), 7], 1],
                    [
                        sym("let"),
                        [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 7]]],
                        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 15]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("el"), 7], 0],
                            [
                                sym("let"),
                                [[sym("v"), sym("i64"), [sym("sar"), sym("el"), 3]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("v"), 0],
                                    [
                                        sym("let"),
                                        [[sym("zc"), sym("i64"), [sym("-"), 0, sym("v")]]],
                                        [sym("if"), [sym("u>"), sym("zc"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1]],
                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("zc")]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("cnt"), sym("i64"), [sym("shr"), sym("v"), 56]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("u>"), sym("cnt"), 7],
                                                [sym("u>"), sym("cnt"), [sym("-"), sym("dst_end"), sym("p")]]
                                            ],
                                            [sym("ret"), -1]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("val_u"),
                                                    sym("i64"),
                                                    [sym("and"), sym("v"), [sym("-"), [sym("shl"), 1, [sym("shl"), sym("cnt"), 3]], 1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">="), [sym("-"), sym("dst_end"), sym("p")], 8],
                                                [
                                                    sym("progn"),
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("val_u")],
                                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("cnt")]]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("k"), sym("i64"), 0]],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("k"), sym("cnt")],
                                                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("p")], 0, [sym("trunc"), sym("i8"), sym("val_u")]],
                                                        [sym("set!"), sym("val_u"), [sym("shr"), sym("val_u"), 8]],
                                                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("el"), 7], 2],
                                [
                                    sym("let*"),
                                    [
                                        [sym("sobj"), sym("i64"), [sym("-"), sym("el"), 2]],
                                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sobj")], 8]]
                                    ],
                                    [sym("if"), [sym("u>"), sym("slen"), [sym("-"), sym("dst_end"), sym("p")]], [sym("ret"), -1]],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("slen"), 0],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), sym("p")],
                                            [sym("i64->ptr"), [sym("+"), sym("sobj"), 16]],
                                            sym("slen")
                                        ]
                                    ],
                                    [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("slen")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("el"), 7], 5],
                                    [
                                        sym("let"),
                                        [[sym("vobj"), sym("i64"), [sym("-"), sym("el"), 5]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 0], 248], 104],
                                            [sym("ret"), -1]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 8], 2],
                                            [sym("ret"), -1]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 16]],
                                                [sym("rv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 24]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("!="), [sym("and"), sym("pv"), 7], 5], [sym("!="), [sym("and"), sym("rv"), 7], 5]],
                                                [sym("ret"), -1]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("pobj"), sym("i64"), [sym("-"), sym("pv"), 5]],
                                                    [sym("robj"), sym("i64"), [sym("-"), sym("rv"), 5]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pobj")], 0], 248], 136],
                                                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("robj")], 0], 248], 136]
                                                    ],
                                                    [sym("ret"), -1]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("np"),
                                                            sym("i64"),
                                                            [sym("call"), "rt_w1s_unpack_i64pair", sym("p"), sym("dst_end"), sym("pobj"), sym("robj")]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym("<"), sym("np"), 0], [sym("ret"), -1]],
                                                    [sym("set!"), sym("p"), sym("np")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), -1]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("cur"), 7], [sym("ret"), -1]],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_08():
    return [
        [
            sym("routine"),
            "rt_b_write_elf_raw",
            [[sym("path"), sym("val")], [sym("chunks"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("chunks")], 7], 1],
                [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("chunks")], 1]],
                    [sym("hdr_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                    [sym("tail"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("co")], 16]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hdr_w"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("tsz"), sym("i64"), [sym("sar"), sym("hdr_w"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("tsz"), 0], [sym("u>"), sym("tsz"), 268435456]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("msz"), sym("i64"), [sym("+"), sym("tsz"), 4096]],
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("let*"),
                                [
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
                                        [sym("u>"), sym("msz"), [sym("-"), sym("mlft"), sym("used_sb")]]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [None]]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("msz"), 0]]],
                            [
                                sym("if"),
                                [sym("<="), sym("buf"), 0],
                                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("msz")],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("call"), "rt_w1s_unpack_chunks", sym("buf"), sym("tail"), [sym("+"), sym("buf"), sym("tsz")]],
                                    0
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                                    [sym("oflags"), sym("i64"), [sym("call"), "rt_w1s_out_oflags", sym("sb")]],
                                    [
                                        sym("fd"),
                                        sym("i64"),
                                        [
                                            sym("sys"),
                                            sym("openat"),
                                            -100,
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                                            sym("oflags"),
                                            493
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("fd"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                        [sym("call-void"), "rt_w1s_io_err"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sb"), 2],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                                            [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                                            [
                                                sym("mode"),
                                                sym("i64"),
                                                [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("mode"), 61440], 32768]],
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                                [sym("call-void"), "rt_w1s_io_err"],
                                                [sym("ret"), [None]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("wrc"), sym("i64"), [sym("call"), "rt_w1s_write_all_chk", sym("fd"), sym("buf"), sym("tsz")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("oflags"), 512], 0],
                                        [
                                            sym("set!"),
                                            sym("wrc"),
                                            [
                                                sym("call"),
                                                "rt_w1s_trunc_tail",
                                                sym("fd"),
                                                [sym("if"), [sym("=="), sym("wrc"), 0], sym("tsz"), 0],
                                                sym("wrc")
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("wrc"), 0], [sym("sys-void"), sym("fchmod"), sym("fd"), 493]],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("wrc"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                    ],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_stat",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2], 2],
                    [sym("call-void"), "rt_sb_cap_err"]
                ]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]],
                    [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("cpath"), 0, sym("st")]]
                ],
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
                        [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                        [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                        [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]],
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
                        [
                            sym("mt_v"),
                            sym("val"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("mtime"), -1152921504606846976],
                                    [sym("<="), sym("mtime"), 1152921504606846975]
                                ],
                                [sym("fix-word"), [sym("shl"), sym("mtime"), 3]],
                                [sym("call"), "rt_i64_to_val", sym("mtime")]
                            ]
                        ],
                        [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                        [
                            sym("sz_v"),
                            sym("val"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("fsize"), -1152921504606846976],
                                    [sym("<="), sym("fsize"), 1152921504606846975]
                                ],
                                [sym("fix-word"), [sym("shl"), sym("fsize"), 3]],
                                [sym("call"), "rt_i64_to_val", sym("fsize")]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                ]
            ]
        ]
    ]

# Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_09():
    return [
        [
            sym("routine"),
            "rt_b_sys_lstat",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 2], 2],
                    [sym("call-void"), "rt_sb_cap_err"]
                ]
            ],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]],
                    [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("cpath"), 1, sym("st")]]
                ],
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
                        [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                        [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                        [sym("mtime"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]],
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
                        [
                            sym("mt_v"),
                            sym("val"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("mtime"), -1152921504606846976],
                                    [sym("<="), sym("mtime"), 1152921504606846975]
                                ],
                                [sym("fix-word"), [sym("shl"), sym("mtime"), 3]],
                                [sym("call"), "rt_i64_to_val", sym("mtime")]
                            ]
                        ],
                        [sym("l3"), sym("val"), [sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                        [
                            sym("sz_v"),
                            sym("val"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("fsize"), -1152921504606846976],
                                    [sym("<="), sym("fsize"), 1152921504606846975]
                                ],
                                [sym("fix-word"), [sym("shl"), sym("fsize"), 3]],
                                [sym("call"), "rt_i64_to_val", sym("fsize")]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_readlink",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("readlinkat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            sym("buf_i"),
                            4096
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("rc"), 0], [sym(">="), sym("rc"), 4096]],
                    [sym("ret"), [None]]
                ],
                [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), sym("rc")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_getcwd",
            None,
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
                    [sym("rc"), sym("i64"), [sym("sys"), sym("getcwd"), sym("buf_i"), 4096]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("rc"), 2],
                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), 0]], 47]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), [sym("-"), sym("rc"), 1]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_write_stdout",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 1],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("so"), sym("i64"), [sym("-"), sym("ws"), 2]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                        [
                            sym("wrc"),
                            sym("i64"),
                            [sym("call"), "rt_w1s_write_all_chk", 1, [sym("+"), sym("so"), 16], sym("slen")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("wrc"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                    ],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ]
    ]

# Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_10():
    return [
        [
            sym("routine"),
            "rt_b_sys_fd_read_bytes",
            [[sym("fdv"), sym("val")], [sym("nv"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
                    [sym("max_n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("nv")]]
                ],
                [sym("call-void"), "rt_w1s_chk_cap", [sym("if"), [sym("u<="), sym("fd"), 2], 1, 3]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("fd"), 0], [sym(">"), sym("fd"), 2147483647]],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("max_n"), 0], [sym("u>"), sym("max_n"), 268435456]],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("max_n"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", 16]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), 16, 8], 248]],
                        [sym("store"), sym("i64"), sym("pp"), 8, 0],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("max_n"), 4096],
                    [
                        sym("let"),
                        [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]], [sym("r"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("r"), -4],
                            [sym("set!"), sym("r"), [sym("call"), "rt_pal_read", sym("fd"), sym("sbuf"), sym("max_n")]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("r"), 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("r")], 7], -8]],
                                [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                            ],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("r")],
                            [
                                sym("if"),
                                [sym(">"), sym("r"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                                        [sym("i64->ptr"), sym("sbuf")],
                                        sym("r")
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("max_n"), 4095], -4096]],
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("let*"),
                            [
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
                                    [sym("u>"), sym("sz"), [sym("-"), sym("mlft"), sym("used_sb")]]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), [None]]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("buf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon", sym("sz")]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("sz")],
                        [
                            sym("let"),
                            [[sym("r"), sym("i64"), -4]],
                            [
                                sym("while"),
                                [sym("=="), sym("r"), -4],
                                [sym("set!"), sym("r"), [sym("call"), "rt_pal_read", sym("fd"), sym("buf"), sym("max_n")]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("r"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                    [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                    [sym("call-void"), "rt_w1s_io_err"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("r")], 7], -8]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [
                                        sym("let*"),
                                        [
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
                                                [sym("u>"), [sym("+"), sym("sz"), sym("totb")], [sym("-"), sym("mlft"), sym("used_sb")]]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                                [sym("call-void"), "rt_sandbox_mem_err"],
                                                [sym("ret"), [None]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("raw"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("raw")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, sym("r")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("r"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), sym("raw"), 16]],
                                                [sym("i64->ptr"), sym("buf")],
                                                sym("r")
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                    [sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("raw"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_fd_write_bytes",
            [
                [sym("fdv"), sym("val")],
                [sym("buf"), sym("val")],
                [sym("offv"), sym("val")],
                [sym("lenv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("fd"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("offv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_val_to_raw_i64", sym("lenv")]]
                ],
                [sym("call-void"), "rt_w1s_chk_cap", [sym("if"), [sym("u<="), sym("fd"), 2], 1, 5]],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("fd"), 0], [sym(">"), sym("fd"), 2147483647]],
                    [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("w"), sym("i64"), [sym("val->i64"), sym("buf")]],
                        [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]],
                        [sym("obj"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 2],
                        [sym("set!"), sym("obj"), [sym("-"), sym("w"), 2]],
                        [
                            sym("if"),
                            [sym("=="), sym("tg"), 5],
                            [
                                sym("let"),
                                [[sym("o5"), sym("i64"), [sym("-"), sym("w"), 5]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o5")], 0], 248], 248],
                                    [sym("set!"), sym("obj"), sym("o5")],
                                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                                ]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("off"), 0],
                                [sym("<"), sym("n"), 0],
                                [sym(">"), sym("off"), sym("blen")],
                                [sym(">"), sym("n"), [sym("-"), sym("blen"), sym("off")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("sent"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("sent"), sym("n")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("wrc"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_pal_write",
                                                sym("fd"),
                                                [sym("+"), [sym("+"), sym("obj"), 16], [sym("+"), sym("off"), sym("sent")]],
                                                [sym("-"), sym("n"), sym("sent")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("wrc"), -4], [sym("continue")]],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("wrc"), 0],
                                        [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                                    ],
                                    [sym("set!"), sym("sent"), [sym("+"), sym("sent"), sym("wrc")]]
                                ]
                            ],
                            [sym("tailcall"), "rt_i64_to_val", sym("sent")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_mkdir",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let"),
                [
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("mkdirat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            493
                        ]
                    ]
                ],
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

# Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines.
# local
def xa_air_rt_w1s_os_io_routines_part_11():
    return [
        [
            sym("routine"),
            "rt_b_sys_rename",
            [[sym("src"), sym("val")], [sym("dst"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("src")],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("dst")],
            [
                sym("let"),
                [
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("renameat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("src")], 2], 16],
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("dst")], 2], 16]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_unlink",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 4],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("let"),
                [
                    [
                        sym("rc"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("unlinkat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            0
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], [sym("true")], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sys_readdir",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_chk_cap", 2],
            [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [sym("tailcall"), "rt_pal_dir_list", [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]]
                ],
                [sym("portable")]
            ],
            [
                sym("let*"),
                [
                    [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 540672, 589824]],
                    [
                        sym("fd"),
                        sym("i64"),
                        [
                            sym("sys"),
                            sym("openat"),
                            -100,
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            0
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("buf_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                        [sym("acc"), sym("val"), [None]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                        0,
                        [sym("+"), sym("fd"), 1]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("nread"), sym("i64"), [sym("sys"), sym("getdents64"), sym("fd"), sym("buf_i"), 4096]]],
                            [sym("if"), [sym("=="), sym("nread"), -4], [sym("continue")]],
                            [sym("if"), [sym("<="), sym("nread"), 0], [sym("break")]],
                            [
                                sym("let"),
                                [[sym("pos"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("nread")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("ent"), sym("i64"), [sym("+"), sym("buf_i"), sym("pos")]],
                                            [
                                                sym("b0"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], 16]]
                                            ],
                                            [
                                                sym("b1"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], 17]]
                                            ],
                                            [sym("reclen"), sym("i64"), [sym("or"), sym("b0"), [sym("shl"), sym("b1"), 8]]]
                                        ],
                                        [sym("if"), [sym("<="), sym("reclen"), 0], [sym("break")]],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("reclen")]],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 19]],
                                                [
                                                    sym("c0"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0]]
                                                ],
                                                [sym("skip"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("c0"), 46],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("c1"),
                                                            sym("i64"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 1]]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("c1"), 0],
                                                        [sym("set!"), sym("skip"), 1],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("and"),
                                                                [sym("=="), sym("c1"), 46],
                                                                [
                                                                    sym("=="),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 2]],
                                                                    0
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("skip"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("skip"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_cstr", sym("name_p")]]],
                                                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), sym("acc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_close_gt2",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym(">"), sym("fd"), 2], [sym("sys-void"), sym("close"), sym("fd")]]
        ],
        [
            sym("routine"),
            "rt_w1s_exec_fail_p",
            [[sym("rc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("rc"), -2],
                    [sym("=="), sym("rc"), -13],
                    [sym("=="), sym("rc"), -8],
                    [sym("=="), sym("rc"), -20],
                    [sym("=="), sym("rc"), -40]
                ],
                [sym("ret"), 1]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("rc"), -36],
                    [sym("=="), sym("rc"), -21],
                    [sym("=="), sym("rc"), -7],
                    [sym("=="), sym("rc"), -26],
                    [sym("=="), sym("rc"), -5]
                ],
                [sym("ret"), 1]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_exec_fail_text",
            [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")], [sym("cmd0"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("clen"), sym("i64"), 0], [sym("has_slash"), sym("i64"), 0], [sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("clen"), 4096],
                    [
                        sym("let"),
                        [
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("c"), 0], [sym("break")]],
                        [sym("if"), [sym("=="), sym("c"), 47], [sym("set!"), sym("has_slash"), 1]]
                    ],
                    [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("pre"), sym("i64"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w1s_sexec_pre"]], 2]],
                        [
                            sym("post"),
                            sym("i64"),
                            [
                                sym("-"),
                                [
                                    sym("val->i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("has_slash"), 0],
                                        [sym("data"), "rt_d_w1s_sexec_post2"],
                                        [sym("data"), "rt_d_w1s_sexec_post"]
                                    ]
                                ],
                                2
                            ]
                        ],
                        [sym("prel"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pre")], 8]],
                        [sym("postl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("post")], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym(">"),
                            [sym("+"), [sym("+"), sym("prel"), sym("clen")], [sym("+"), sym("postl"), 1]],
                            sym("cap")
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("buf")],
                        [sym("i64->ptr"), [sym("+"), sym("pre"), 16]],
                        sym("prel")
                    ],
                    [sym("set!"), sym("n"), sym("prel")],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
                        [sym("i64->ptr"), sym("cmd0")],
                        sym("clen")
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("clen")]],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
                        [sym("i64->ptr"), [sym("+"), sym("post"), 16]],
                        sym("postl")
                    ],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("postl")]],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]],
                        0,
                        [sym("trunc"), sym("i8"), 10]
                    ],
                    [sym("ret"), [sym("+"), sym("n"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_exec_try_pfx",
            [
                [sym("pfx"), sym("val")],
                [sym("cmd_cstr"), sym("i64")],
                [sym("pbuf"), sym("i64")],
                [sym("av_ptr"), sym("i64")],
                [sym("envp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pfx")], 2]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]],
                    [sym("clen"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd_cstr")], sym("clen")]],
                        0
                    ],
                    [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]
                ],
                [sym("if"), [sym("u>="), [sym("+"), sym("plen"), sym("clen"), 1], 512], [sym("ret")]],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("pbuf")],
                    [sym("i64->ptr"), [sym("+"), sym("po"), 16]],
                    sym("plen")
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("pbuf"), sym("plen")]],
                    [sym("i64->ptr"), sym("cmd_cstr")],
                    [sym("+"), sym("clen"), 1]
                ],
                [sym("sys-void"), sym("execve"), sym("pbuf"), sym("av_ptr"), sym("envp")]
            ]
        ]
    ]

# Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
# proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
# local
def xa_air_rt_w1s_os_io_routines_part_12():
    return cons(
        [
            sym("routine"),
            "rt_w1s_argv_build",
            [[sym("argv"), sym("val")], [sym("stk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("cur"), sym("val"), sym("argv")], [sym("argc"), sym("i64"), 0], [sym("tot"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [
                        sym("if"),
                        [sym(">="), sym("argc"), 1048576],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_argv_big"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("elem"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                            ]
                        ],
                        [sym("call-void"), "rt_w1s_str_check_no_nul", sym("elem")],
                        [
                            sym("set!"),
                            sym("tot"),
                            [
                                sym("+"),
                                [
                                    sym("+"),
                                    sym("tot"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("elem")], 2]], 8]
                                ],
                                1
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("tot"), 16777216],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1s_argv_bytes"]],
                                [sym("ret"), 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("argc"), [sym("+"), sym("argc"), 1]],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("buf"), sym("i64"), sym("stk")]],
                    [
                        sym("if"),
                        [sym(">"), sym("argc"), 256],
                        [
                            sym("let"),
                            [[sym("hb"), sym("val"), [sym("call"), "rt_str_alloc", [sym("shl"), [sym("+"), sym("argc"), 1], 3]]]],
                            [sym("set!"), sym("buf"), [sym("+"), [sym("-"), [sym("val->i64"), sym("hb")], 2], 16]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("c2"), sym("val"), sym("argv")], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("argc")],
                            [
                                sym("storex"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("buf")],
                                sym("i"),
                                8,
                                0,
                                [
                                    sym("+"),
                                    [
                                        sym("-"),
                                        [
                                            sym("val->i64"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 8]
                                        ],
                                        2
                                    ],
                                    16
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("c2"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 16]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("argc"), 8, 0, 0],
                    [sym("ret"), sym("buf")]
                ]
            ]
        ],
        [xa_air_rt_w1s_rt_b_sys_exec_form()]
    )

# Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
def xa_air_rt_w1s_os_io_routines():
    return append(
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
    )

# Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines.
# local
def xa_air_rt_w1s_unix_routines_part_01():
    return [
        [
            sym("routine"),
            "rt_w1s_ux_sb_chk",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1s_chk_cap", 8]
        ],
        [
            sym("routine"),
            "rt_w1s_sb_fits",
            [[sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2], [sym("ret"), 1]],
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
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("used_sb"), sym("mlft")],
                            [sym("u>"), sym("need"), [sym("-"), sym("mlft"), sym("used_sb")]]
                        ],
                        0,
                        1
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_ux_lock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]]],
                    [sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432]]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                        [sym("if"), sym("ok"), [sym("break")]]
                    ],
                    [sym("spin-hint")]
                ],
                [sym("store"), sym("i64"), sym("lkp"), 0, [sym("or"), [sym("load"), sym("i64"), sym("lkp"), 0], 16]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_ux_unlock",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432]]]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("lkp"),
                    0,
                    [sym("and"), [sym("load"), sym("i64"), sym("lkp"), 0], -17]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_ux_fd_publish",
            [[sym("fd"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("fd"), 0], [sym("u>="), sym("fd"), 4096]],
                [
                    sym("progn"),
                    [sym("if"), [sym(">="), sym("fd"), 0], [sym("sys-void"), sym("close"), sym("fd")]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("call-void"), "rt_w1s_ux_lock"],
            [
                sym("let*"),
                [
                    [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_generation"]]],
                    [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("gen"), 281474976710655],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_ux_unlock"],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1]],
                [sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                [
                    sym("let"),
                    [[sym("handle"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 12], sym("fd")]]],
                    [
                        sym("storex"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_unix_fd_tab"]],
                        sym("fd"),
                        8,
                        0,
                        sym("handle")
                    ],
                    [sym("call-void"), "rt_w1s_ux_unlock"],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_ux_fd_get",
            [[sym("handle_i"), sym("i64")], [sym("remove_p"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("handle_i"), 4096], [sym("ret"), -1]],
            [
                sym("let"),
                [[sym("fd"), sym("i64"), [sym("and"), sym("handle_i"), 4095]]],
                [sym("call-void"), "rt_w1s_ux_lock"],
                [
                    sym("let*"),
                    [
                        [sym("tab"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_unix_fd_tab"]]],
                        [sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), sym("tab"), sym("fd"), 8, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cur"), sym("handle_i")],
                        [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("remove_p"), 0],
                        [
                            sym("progn"),
                            [sym("storex"), sym("i64"), sym("tab"), sym("fd"), 8, 0, 0],
                            [sym("call-void"), "rt_w1s_ux_unlock"],
                            [sym("ret"), sym("fd")]
                        ],
                        [
                            sym("let"),
                            [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                            [sym("call-void"), "rt_w1s_ux_unlock"],
                            [sym("ret"), sym("dupfd")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_fill_sockaddr",
            [[sym("addr"), sym("i64")], [sym("path"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("memset"), [sym("i64->ptr"), sym("addr")], 0, 112],
            [sym("store"), sym("i16"), [sym("i64->ptr"), sym("addr")], 0, [sym("trunc"), sym("i16"), 1]],
            [
                sym("let*"),
                [
                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("path")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("slen"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("addr"), 2]],
                        [sym("i64->ptr"), [sym("+"), sym("po"), 16]],
                        sym("slen")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_now_ns",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1, [sym("ptr->i64"), sym("ts")]]]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), sym("rc")]],
                [
                    sym("ret"),
                    [
                        sym("+"),
                        [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                        [sym("load"), sym("i64"), sym("ts"), 8]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_ppoll_fd",
            [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("tmo_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pfd"), sym("ptr"), [sym("alloca"), 8]], [sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                [sym("store"), sym("i32"), sym("pfd"), 0, [sym("trunc"), sym("i32"), sym("fd")]],
                [sym("store"), sym("i16"), sym("pfd"), 4, [sym("trunc"), sym("i16"), sym("events")]],
                [sym("store"), sym("i16"), sym("pfd"), 6, [sym("trunc"), sym("i16"), 0]],
                [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("tmo_ns"), 1000000000]],
                [sym("store"), sym("i64"), sym("ts"), 8, [sym("srem"), sym("tmo_ns"), 1000000000]],
                [
                    sym("ret"),
                    [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1, [sym("ptr->i64"), sym("ts")], 0, 8]
                ]
            ]
        ]
    ]

# Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_unix_routines_part_02():
    return [
        [
            sym("routine"),
            "rt_b_unix_listen",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("slen"), 1], [sym(">"), sym("slen"), 107]],
                        [sym("ret"), [None]]
                    ],
                    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    [
                        sym("let"),
                        [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1, 524289, 0]]],
                        [sym("if"), [sym("<"), sym("sfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("if"),
                            [sym("u>="), sym("sfd"), 4096],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112]]],
                                [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                                [sym("path_cstr"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]]
                            ],
                            [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            [
                                sym("if"),
                                [sym("<"), [sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), [sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1, sym("st")], 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                                    [sym("ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                                    [sym("dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("mode"), 61440], 49152],
                                    [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), [sym("sys"), sym("fchmodat"), -100, sym("path_cstr"), 384, 0], 0],
                                        [sym("<"), [sym("sys"), sym("listen"), sym("sfd"), 16], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1, sym("st")], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                                                    [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                                                    [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("and"), sym("cur_mode"), 61440], 49152],
                                                        [sym("=="), sym("cur_ino"), sym("ino")],
                                                        [sym("=="), sym("cur_dev"), sym("dev")]
                                                    ],
                                                    [sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
                                                ]
                                            ]
                                        ],
                                        [sym("sys-void"), sym("close"), sym("sfd")],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pub"), sym("val"), [sym("call"), "rt_w1s_ux_fd_publish", sym("sfd")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("val->i64"), sym("pub")], 7],
                                        [
                                            sym("let"),
                                            [[sym("pc2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]]],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_w1s_stat_path", sym("pc2"), 1, sym("st")], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("cur_mode"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                                                        [sym("cur_ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                                                        [sym("cur_dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("and"),
                                                            [sym("=="), [sym("and"), sym("cur_mode"), 61440], 49152],
                                                            [sym("=="), sym("cur_ino"), sym("ino")],
                                                            [sym("=="), sym("cur_dev"), sym("dev")]
                                                        ],
                                                        [sym("sys-void"), sym("unlinkat"), -100, sym("pc2"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), sym("pub")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_unix_connect",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("slen"), 1], [sym(">"), sym("slen"), 107]],
                        [sym("ret"), [None]]
                    ],
                    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    [
                        sym("let"),
                        [[sym("sfd"), sym("i64"), [sym("sys"), sym("socket"), 1, 524289, 0]]],
                        [sym("if"), [sym("<"), sym("sfd"), 0], [sym("ret"), [None]]],
                        [
                            sym("if"),
                            [sym("u>="), sym("sfd"), 4096],
                            [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("sa"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 112]]], [sym("rc"), sym("i64"), -4]],
                            [sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            [
                                sym("while"),
                                [sym("=="), sym("rc"), -4],
                                [sym("set!"), sym("rc"), [sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("sfd")], [sym("ret"), [None]]]
                            ],
                            [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("sfd")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_unix_accept",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [sym("call-void"), "rt_w1s_helper_reap", 100],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("lfd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                    [sym("if"), [sym("<"), sym("lfd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("cfd"), sym("i64"), -4]],
                        [
                            sym("while"),
                            [sym("=="), sym("cfd"), -4],
                            [sym("set!"), sym("cfd"), [sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]
                        ],
                        [sym("sys-void"), sym("close"), sym("lfd")],
                        [sym("if"), [sym("<"), sym("cfd"), 0], [sym("ret"), [None]]],
                        [sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
                    ]
                ]
            ]
        ]
    ]

# Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_unix_routines_part_03():
    return [
        [
            sym("routine"),
            "rt_w1s_ux_read_line_impl",
            [[sym("h"), sym("val")], [sym("max_b"), sym("i64")], [sym("tmo_ms"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("deadline"), sym("i64"), -1]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]],
                            0,
                            [sym("+"), sym("fd"), 1]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("tmo_ms"), 0],
                            [
                                sym("let"),
                                [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("now"), 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                        [sym("sys-void"), sym("close"), sym("fd")],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                                    [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo_ms"), 1000000]],
                                    [
                                        sym("if"),
                                        sym("ovf"),
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                            [sym("sys-void"), sym("close"), sym("fd")],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [sym("set!"), sym("deadline"), sym("dl")]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cap"),
                                    sym("i64"),
                                    [sym("if"), [sym(">="), sym("tmo_ms"), 0], [sym("+"), sym("max_b"), 1], sym("max_b")]
                                ],
                                [sym("buf"), sym("i64"), 0],
                                [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                            [
                                sym("let"),
                                [
                                    [sym("n"), sym("i64"), 0],
                                    [sym("got"), sym("i64"), 0],
                                    [sym("failed"), sym("i64"), 0],
                                    [sym("peek_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                                    [sym("pflags"), sym("i64"), [sym("if"), [sym(">="), sym("deadline"), 0], 66, 2]]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("deadline"), 0],
                                        [
                                            sym("let"),
                                            [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("left"), 0],
                                                [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("n"), sym("cap")],
                                        [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rem_cap"), sym("i64"), [sym("-"), sym("cap"), sym("n")]],
                                            [sym("want"), sym("i64"), [sym("if"), [sym(">"), sym("rem_cap"), 4096], 4096, sym("rem_cap")]],
                                            [
                                                sym("rc"),
                                                sym("i64"),
                                                [sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), sym("pflags"), 0, 0]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("deadline"), 0], [sym("=="), sym("rc"), -11]],
                                            [
                                                sym("let"),
                                                [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                                [
                                                    sym("if"),
                                                    [sym("<="), sym("left"), 0],
                                                    [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1, sym("left")]]],
                                                    [sym("if"), [sym("or"), [sym("=="), sym("prc"), -4], [sym(">"), sym("prc"), 0]], [sym("continue")]],
                                                    [sym("set!"), sym("failed"), 1],
                                                    [sym("break")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("rc"), 0],
                                            [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("rc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("if"), [sym(">="), sym("deadline"), 0], [sym("set!"), sym("failed"), 1]],
                                                [sym("break")]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("j"), sym("i64"), 0], [sym("found_nl"), sym("i64"), 0]],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("j"), sym("rc")],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("=="),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("peek_buf")], sym("j")]],
                                                        10
                                                    ],
                                                    [sym("progn"), [sym("set!"), sym("found_nl"), 1], [sym("break")]]
                                                ],
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("consume"),
                                                        sym("i64"),
                                                        [sym("if"), [sym("!="), sym("found_nl"), 0], [sym("+"), sym("j"), 1], sym("rc")]
                                                    ],
                                                    [sym("cflags"), sym("i64"), [sym("if"), [sym(">="), sym("deadline"), 0], 64, 0]],
                                                    [sym("off"), sym("i64"), 0],
                                                    [sym("c_err"), sym("i64"), 0]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("=="), sym("buf"), 0], [sym(">"), [sym("+"), sym("n"), sym("consume")], 4096]],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("call"), "rt_w1s_sb_fits", sym("cap")], 0],
                                                            [
                                                                sym("progn"),
                                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                                                [sym("sys-void"), sym("close"), sym("fd")],
                                                                [sym("call-void"), "rt_sandbox_mem_err"],
                                                                [sym("ret"), [None]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("let"),
                                                            [[sym("mb"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("cap"), 0]]],
                                                            [
                                                                sym("if"),
                                                                [sym("<="), sym("mb"), 0],
                                                                [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                                            ],
                                                            [sym("set!"), sym("buf"), sym("mb")],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("cap")],
                                                            [
                                                                sym("let"),
                                                                [[sym("ci"), sym("i64"), 0]],
                                                                [
                                                                    sym("while"),
                                                                    [sym("<"), sym("ci"), sym("n")],
                                                                    [
                                                                        sym("store"),
                                                                        sym("i8"),
                                                                        [sym("i64->ptr"), sym("buf")],
                                                                        sym("ci"),
                                                                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sbuf")], sym("ci")]
                                                                    ],
                                                                    [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("dst"), sym("i64"), [sym("if"), [sym("!="), sym("buf"), 0], sym("buf"), sym("sbuf")]]],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("off"), sym("consume")],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("crc"),
                                                                    sym("i64"),
                                                                    [
                                                                        sym("sys"),
                                                                        sym("recvfrom"),
                                                                        sym("fd"),
                                                                        [sym("+"), [sym("+"), sym("dst"), sym("n")], sym("off")],
                                                                        [sym("-"), sym("consume"), sym("off")],
                                                                        sym("cflags"),
                                                                        0,
                                                                        0
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("=="), sym("crc"), -4],
                                                                [
                                                                    sym("progn"),
                                                                    [
                                                                        sym("if"),
                                                                        [
                                                                            sym("and"),
                                                                            [sym(">="), sym("deadline"), 0],
                                                                            [sym("<="), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]], 0]
                                                                        ],
                                                                        [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]
                                                                    ],
                                                                    [sym("continue")]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("and"), [sym(">="), sym("deadline"), 0], [sym("=="), sym("crc"), -11]],
                                                                [
                                                                    sym("let"),
                                                                    [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                                                    [
                                                                        sym("if"),
                                                                        [sym("<="), sym("left"), 0],
                                                                        [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]
                                                                    ],
                                                                    [
                                                                        sym("let"),
                                                                        [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1, sym("left")]]],
                                                                        [sym("if"), [sym("or"), [sym("=="), sym("prc"), -4], [sym(">"), sym("prc"), 0]], [sym("continue")]],
                                                                        [sym("set!"), sym("c_err"), 1],
                                                                        [sym("break")]
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("<="), sym("crc"), 0],
                                                                [sym("progn"), [sym("set!"), sym("c_err"), 1], [sym("break")]]
                                                            ],
                                                            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("crc")]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("c_err"), 0],
                                                    [sym("progn"), [sym("set!"), sym("failed"), 1], [sym("break")]]
                                                ],
                                                [sym("set!"), sym("got"), 1],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("found_nl"), 0],
                                                    [sym("progn"), [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("j")]], [sym("break")]]
                                                ],
                                                [sym("set!"), sym("n"), [sym("+"), sym("n"), sym("consume")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("!="), sym("failed"), 0], [sym("=="), sym("got"), 0]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("buf"), 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                            ]
                                        ],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("src"), sym("i64"), [sym("if"), [sym("!="), sym("buf"), 0], sym("buf"), sym("sbuf")]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">"), sym("n"), 0],
                                            [
                                                sym("=="),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], [sym("-"), sym("n"), 1]]
                                                ],
                                                13
                                            ]
                                        ],
                                        [sym("set!"), sym("n"), [sym("-"), sym("n"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("buf"), 0],
                                            [sym(">"), sym("n"), 0],
                                            [
                                                sym("=="),
                                                [sym("call"), "rt_w1s_sb_fits", [sym("+"), sym("cap"), [sym("and"), [sym("+"), sym("n"), 24], -8]]],
                                                0
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                            [sym("call-void"), "rt_sandbox_mem_err"],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("s"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("src"), sym("n")]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("buf"), 0],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                            ]
                                        ],
                                        [sym("ret"), sym("s")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines.
# local
def xa_air_rt_w1s_unix_routines_part_04():
    return [
        [
            sym("routine"),
            "rt_b_unix_read_line",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), 16777216, -1]
        ],
        [
            sym("routine"),
            "rt_b_unix_read_line_bounded",
            [[sym("h"), sym("val")], [sym("max_bytes"), sym("val")], [sym("timeout_ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [
                    [sym("mw"), sym("i64"), [sym("val->i64"), sym("max_bytes")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("mw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("mb"), sym("i64"), [sym("sar"), sym("mw"), 3]],
                        [sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("mb"), 1],
                            [sym(">"), sym("mb"), 16777216],
                            [sym("<"), sym("tm"), 1],
                            [sym(">"), sym("tm"), 60000]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), sym("mb"), sym("tm")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_unix_write",
            [[sym("h"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [
                        sym("let*"),
                        [
                            [sym("so"), sym("i64"), [sym("-"), sym("sw"), 2]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                            [sym("p"), sym("i64"), [sym("+"), sym("so"), 16]],
                            [sym("rem"), sym("i64"), sym("slen")],
                            [sym("ok"), sym("i64"), 1]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("rem"), 0],
                            [
                                sym("let"),
                                [[sym("rc"), sym("i64"), [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16384, 0, 0]]],
                                [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("rc")]],
                                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
                            ]
                        ],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0], [sym("true")], [None]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_unix_write_bounded",
            [[sym("h"), sym("val")], [sym("s"), sym("val")], [sym("timeout_ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("tm"), sym("i64"), [sym("sar"), sym("tw"), 3]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("tm"), 1], [sym(">"), sym("tm"), 60000]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 0]]],
                        [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                                sym("if"),
                                [sym("<"), sym("now"), 0],
                                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let"),
                                [[sym("deadline"), sym("i64"), 0]],
                                [
                                    sym("let-mv"),
                                    [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                                    [sym("add-ovf"), sym("now"), [sym("*"), sym("tm"), 1000000]],
                                    [
                                        sym("if"),
                                        sym("ovf"),
                                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                    ],
                                    [sym("set!"), sym("deadline"), sym("dl")]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("so"), sym("i64"), [sym("-"), sym("sw"), 2]],
                                        [sym("rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                                        [sym("p"), sym("i64"), [sym("+"), sym("so"), 16]],
                                        [sym("ok"), sym("i64"), 1]
                                    ],
                                    [
                                        sym("while"),
                                        [sym(">"), sym("rem"), 0],
                                        [
                                            sym("let"),
                                            [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("left"), 0],
                                                [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rc"), sym("i64"), [sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16448, 0, 0]]],
                                            [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("rc"), -11],
                                                [
                                                    sym("let"),
                                                    [[sym("left"), sym("i64"), [sym("-"), sym("deadline"), [sym("call"), "rt_w1s_now_ns"]]]],
                                                    [
                                                        sym("if"),
                                                        [sym("<="), sym("left"), 0],
                                                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [[sym("prc"), sym("i64"), [sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 4, sym("left")]]],
                                                        [sym("if"), [sym("or"), [sym("=="), sym("prc"), -4], [sym(">"), sym("prc"), 0]], [sym("continue")]],
                                                        [sym("set!"), sym("ok"), 0],
                                                        [sym("break")]
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym("<="), sym("rc"), 0], [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]],
                                            [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("rc")]],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("rc")]]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0], [sym("true")], [None]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_unix_close",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_ux_sb_chk"],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("fd"), sym("i64"), [sym("call"), "rt_w1s_ux_fd_get", [sym("sar"), sym("hw"), 3], 1]]],
                    [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("ret"), [sym("true")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_sb_chk",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1s_chk_cap", 8],
            [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("call-void"), "rt_sb_cap_err"]]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_unmap",
            [[sym("base"), sym("i64")], [sym("sz"), sym("i64")], [sym("fd1"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("and"), [sym(">"), sym("base"), 0], [sym(">"), sym("sz"), 0]],
                [sym("sys-void"), sym("munmap"), sym("base"), sym("sz")]
            ],
            [sym("if"), [sym(">"), sym("fd1"), 0], [sym("sys-void"), sym("close"), [sym("-"), sym("fd1"), 1]]]
        ]
    ]

# Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines.
# local
def xa_air_rt_w1s_unix_routines_part_05():
    return [
        [
            sym("routine"),
            "rt_w1s_shm_peer_dead",
            [[sym("fd1"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("fd1"), 0], [sym("ret"), 0]],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("sys"), sym("flock"), [sym("-"), sym("fd1"), 1], 5]]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), 0],
                            [sym("progn"), [sym("sys-void"), sym("flock"), [sym("-"), sym("fd1"), 1], 8], [sym("ret"), 1]]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_release",
            [[sym("idx"), sym("i64")], [sym("poison"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1s_ux_lock"],
            [
                sym("let*"),
                [
                    [
                        sym("sp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6]]]
                    ],
                    [sym("st"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("st"), 1], 0],
                    [
                        sym("let"),
                        [
                            [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                            [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                            [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48]]
                        ],
                        [sym("memset"), sym("sp"), 0, 64],
                        [sym("call-void"), "rt_w1s_ux_unlock"],
                        [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("sp"), 24, [sym("if"), [sym("!="), sym("poison"), 0], 4, 0]],
                        [sym("call-void"), "rt_w1s_ux_unlock"]
                    ]
                ]
            ]
        ]
    ]

# Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
# local
def xa_air_rt_w1s_unix_routines_part_06():
    return [
        [
            sym("routine"),
            "rt_b_shm_ring_attach",
            [[sym("path"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_shm_sb_chk"],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("path")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2]], 8]]],
                    [sym("if"), [sym("<"), sym("slen"), 1], [sym("ret"), [None]]],
                    [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    [
                        sym("impl"),
                        [sym("apple"), [sym("ret"), [None]]],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [
                                    [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 655362, 557058]],
                                    [sym("p_cstr"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]],
                                    [sym("fd"), sym("i64"), -4]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), sym("fd"), -4],
                                    [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100, sym("p_cstr"), sym("oflags"), 0]]
                                ],
                                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [None]]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("stb"), sym("ptr"), [sym("alloca"), 48]],
                                        [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("stb")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("src"), 0],
                                        [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("mode"), sym("i64"), [sym("load"), sym("i64"), sym("stb"), 0]],
                                            [sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("stb"), 8]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("!="), [sym("and"), sym("mode"), 61440], 32768],
                                                [sym("<"), sym("fsize"), 65536],
                                                [sym(">"), sym("fsize"), 268435456]
                                            ],
                                            [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("base"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("fsize"), 3, 1, sym("fd"), 0]]],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<="), sym("base"), 0], [sym("u>"), sym("base"), -4096]],
                                                [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), [None]]]
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                                                    [sym("m_lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]]],
                                                    [sym("m_hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 4]]],
                                                    [sym("ver"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 8]]],
                                                    [sym("hflags"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12]]],
                                                    [sym("req_off"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 16]]],
                                                    [sym("req_cap"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 20]]],
                                                    [sym("resp_off"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 24]]],
                                                    [sym("resp_cap"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 28]]],
                                                    [sym("rq_seq"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32]]],
                                                    [sym("rs_seq"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]],
                                                    [sym("req_end"), sym("i64"), [sym("+"), sym("req_off"), sym("req_cap")]],
                                                    [sym("resp_end"), sym("i64"), [sym("+"), sym("resp_off"), sym("resp_cap")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("!="), sym("m_lo"), 1313620312],
                                                        [sym("!="), sym("m_hi"), 827148371],
                                                        [sym("!="), sym("ver"), 2],
                                                        [sym("!="), [sym("and"), sym("hflags"), 1], 0],
                                                        [sym("!="), sym("rs_seq"), sym("rq_seq")],
                                                        [sym("u>"), sym("rq_seq"), 2147483647],
                                                        [sym("<"), sym("req_off"), 64],
                                                        [sym("!="), [sym("and"), sym("req_off"), 63], 0],
                                                        [sym("<"), sym("req_cap"), 4096],
                                                        [sym(">"), sym("req_end"), sym("fsize")],
                                                        [sym("<"), sym("resp_off"), 64],
                                                        [sym("!="), [sym("and"), sym("resp_off"), 63], 0],
                                                        [sym("<"), sym("resp_cap"), 4096],
                                                        [sym(">"), sym("resp_end"), sym("fsize")],
                                                        [
                                                            sym("and"),
                                                            [sym(">"), sym("req_end"), sym("resp_off")],
                                                            [sym(">"), sym("resp_end"), sym("req_off")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [sym("sys-void"), sym("munmap"), sym("base"), sym("fsize")],
                                                        [sym("sys-void"), sym("close"), sym("fd")],
                                                        [sym("ret"), [None]]
                                                    ]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("fd1"), sym("i64"), 0]],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), sym("hflags"), 2], 0],
                                                        [sym("set!"), sym("fd1"), [sym("+"), sym("fd"), 1]],
                                                        [sym("sys-void"), sym("close"), sym("fd")]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                            [sym("ret"), [None]]
                                                        ]
                                                    ],
                                                    [sym("call-void"), "rt_w1s_ux_lock"],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_shm_tab"]],
                                                            [sym("idx"), sym("i64"), -1],
                                                            [sym("i"), sym("i64"), 0]
                                                        ],
                                                        [
                                                            sym("while"),
                                                            [sym("<"), sym("i"), 32],
                                                            [
                                                                sym("let"),
                                                                [[sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 6]]]]],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), [sym("load"), sym("i64"), sym("ep"), 0], 0],
                                                                        [sym("=="), [sym("load"), sym("i64"), sym("ep"), 24], 0]
                                                                    ],
                                                                    [sym("progn"), [sym("set!"), sym("idx"), sym("i")], [sym("break")]]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("<"), sym("idx"), 0],
                                                            [
                                                                sym("progn"),
                                                                [sym("call-void"), "rt_w1s_ux_unlock"],
                                                                [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                                [sym("ret"), [None]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_shm_generation"]]],
                                                                [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0]]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("u>="), sym("gen"), 18014398509481983],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("call-void"), "rt_w1s_ux_unlock"],
                                                                    [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                                    [sym("ret"), [None]]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1]],
                                                            [sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                                                            [
                                                                sym("let"),
                                                                [
                                                                    [sym("handle"), sym("i64"), [sym("or"), [sym("shl"), sym("gen"), 5], sym("idx")]],
                                                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 6]]]]
                                                                ],
                                                                [sym("store"), sym("i64"), sym("sp"), 0, sym("handle")],
                                                                [sym("store"), sym("i64"), sym("sp"), 8, sym("base")],
                                                                [sym("store"), sym("i64"), sym("sp"), 16, sym("fsize")],
                                                                [sym("store"), sym("i64"), sym("sp"), 24, 0],
                                                                [
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("sp"),
                                                                    32,
                                                                    [sym("or"), sym("req_off"), [sym("shl"), sym("req_cap"), 32]]
                                                                ],
                                                                [
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("sp"),
                                                                    40,
                                                                    [sym("or"), sym("resp_off"), [sym("shl"), sym("resp_cap"), 32]]
                                                                ],
                                                                [sym("store"), sym("i64"), sym("sp"), 48, sym("fd1")],
                                                                [sym("store"), sym("i64"), sym("sp"), 56, 0],
                                                                [sym("call-void"), "rt_w1s_ux_unlock"],
                                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("handle"), 3]]]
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
    ]

# Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines.
# local
def xa_air_rt_w1s_unix_routines_part_07():
    return [
        [
            sym("routine"),
            "rt_w1s_shm_classify",
            [[sym("bp"), sym("ptr")], [sym("want"), sym("i64")], [sym("rs"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), [sym("and"), sym("rs"), 2147483647], sym("want")], [sym("ret"), 1]],
            [sym("if"), [sym("!="), [sym("and"), sym("rs"), 2147483648], 0], [sym("ret"), 2]],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12]], 1],
                    0
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]], 2147483647],
                        sym("want")
                    ],
                    [sym("ret"), 1],
                    [sym("ret"), 2]
                ]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_deadline",
            [[sym("tmo"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("tmo"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                [sym("if"), [sym("<"), sym("now"), 0], [sym("ret"), -1]],
                [
                    sym("let-mv"),
                    [[sym("dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                    [sym("add-ovf"), sym("now"), [sym("*"), sym("tmo"), 1000000]],
                    [sym("ret"), [sym("if"), sym("ovf"), 9223372036854775807, sym("dl")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_call_begin",
            [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("call-void"), "rt_w1s_shm_sb_chk"],
            [
                sym("let"),
                [
                    [sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]],
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("req")]],
                    [sym("tw"), sym("i64"), [sym("val->i64"), sym("timeout_ms")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("!="), [sym("and"), sym("tw"), 7], 0]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), -1]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("rw"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), -1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                        [sym("tmo"), sym("i64"), [sym("sar"), sym("tw"), 3]],
                        [sym("ro"), sym("i64"), [sym("-"), sym("rw"), 2]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("hi"), 32], [sym("<"), sym("tmo"), 0], [sym(">"), sym("tmo"), 3600000]],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("idx"), sym("i64"), [sym("and"), sym("hi"), 31]],
                            [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ro")], 8]],
                            [sym("base"), sym("i64"), 0],
                            [sym("reqw"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_w1s_ux_lock"],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sp"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                                    [sym("!="), [sym("load"), sym("i64"), sym("sp"), 24], 0]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1]]
                            ],
                            [sym("set!"), sym("reqw"), [sym("load"), sym("i64"), sym("sp"), 32]],
                            [
                                sym("if"),
                                [sym("u>"), sym("rlen"), [sym("shr"), sym("reqw"), 32]],
                                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), -1]]
                            ],
                            [sym("store"), sym("i64"), sym("sp"), 24, 2],
                            [sym("set!"), sym("base"), [sym("load"), sym("i64"), sym("sp"), 8]],
                            [sym("call-void"), "rt_w1s_ux_unlock"],
                            [
                                sym("let*"),
                                [
                                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                                    [
                                        sym("cur_req"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32]]
                                    ],
                                    [sym("rs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("!="),
                                            [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 12]], 1],
                                            0
                                        ],
                                        [sym("u>"), sym("cur_req"), 2147483647],
                                        [sym("!="), sym("rs"), sym("cur_req")]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1], [sym("ret"), -1]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("rlen"), 0],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("base"), [sym("and"), sym("reqw"), 4294967295]]],
                                        [sym("i64->ptr"), [sym("+"), sym("ro"), 16]],
                                        sym("rlen")
                                    ]
                                ],
                                [sym("store-rel"), sym("i32"), sym("bp"), 36, [sym("trunc"), sym("i32"), sym("rlen")]],
                                [
                                    sym("let"),
                                    [[sym("new_req"), sym("i64"), [sym("and"), [sym("+"), sym("cur_req"), 1], 2147483647]]],
                                    [sym("store"), sym("i64"), sym("sp"), 56, sym("new_req")],
                                    [sym("store-rel"), sym("i32"), sym("bp"), 32, [sym("trunc"), sym("i32"), sym("new_req")]],
                                    [sym("fence")],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 40]], 0],
                                        [sym("sys-void"), sym("futex"), [sym("+"), sym("base"), 32], 1, 1, 0, 0, 0]
                                    ],
                                    [sym("ret"), sym("idx")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1s_shm_call_wait",
            [[sym("idx"), sym("i64")], [sym("spin_iters"), sym("i64")], [sym("deadline_ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("sp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6]]]
                    ],
                    [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                    [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48]],
                    [sym("want"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56]],
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]],
                    [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                    [
                        sym("fast_lim"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("deadline_ns"), 0], [sym(">"), sym("spin_iters"), 1024]],
                            1024,
                            sym("spin_iters")
                        ]
                    ],
                    [sym("spin"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("spin"), sym("fast_lim")],
                    [
                        sym("let"),
                        [
                            [
                                sym("s0"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1s_shm_classify",
                                    sym("bp"),
                                    sym("want"),
                                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("s0"), 0], [sym("ret"), sym("s0")]]
                    ],
                    [sym("spin-hint")],
                    [sym("set!"), sym("spin"), [sym("+"), sym("spin"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("s1"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w1s_shm_classify",
                                sym("bp"),
                                sym("want"),
                                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("s1"), 0], [sym("<"), sym("deadline_ns"), 0]],
                        [sym("ret"), sym("s1")]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("spin_iters"), 4000],
                    [
                        sym("let"),
                        [[sym("t0"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                        [
                            sym("if"),
                            [sym(">="), sym("t0"), 0],
                            [
                                sym("if"),
                                [sym(">="), sym("t0"), sym("deadline_ns")],
                                [
                                    sym("ret"),
                                    [
                                        sym("call"),
                                        "rt_w1s_shm_classify",
                                        sym("bp"),
                                        sym("want"),
                                        [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                    ]
                                ],
                                [
                                    sym("let-mv"),
                                    [[sym("spin_dl"), sym("i64")], [sym("ovf"), sym("b1")]],
                                    [sym("add-ovf"), sym("t0"), 4000000],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("cap_dl"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("or"), sym("ovf"), [sym(">="), sym("spin_dl"), sym("deadline_ns")]],
                                                    sym("deadline_ns"),
                                                    sym("spin_dl")
                                                ]
                                            ],
                                            [sym("keep"), sym("i64"), 1]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("=="), sym("keep"), 1],
                                            [
                                                sym("let"),
                                                [[sym("k"), sym("i64"), 0]],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("k"), 1024],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("sk"),
                                                                sym("i64"),
                                                                [
                                                                    sym("call"),
                                                                    "rt_w1s_shm_classify",
                                                                    sym("bp"),
                                                                    sym("want"),
                                                                    [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("if"), [sym("!="), sym("sk"), 0], [sym("ret"), sym("sk")]]
                                                    ],
                                                    [sym("spin-hint")],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("tn"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                                                [
                                                    sym("if"),
                                                    [sym("<"), sym("tn"), 0],
                                                    [sym("set!"), sym("keep"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym(">="), sym("tn"), sym("deadline_ns")],
                                                        [
                                                            sym("ret"),
                                                            [
                                                                sym("call"),
                                                                "rt_w1s_shm_classify",
                                                                sym("bp"),
                                                                sym("want"),
                                                                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                                            ]
                                                        ],
                                                        [sym("if"), [sym(">="), sym("tn"), sym("cap_dl")], [sym("set!"), sym("keep"), 0]]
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
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("store-rel"), sym("i32"), sym("bp"), 52, [sym("trunc"), sym("i32"), 1]],
                    [sym("fence")],
                    [
                        sym("let*"),
                        [
                            [sym("rs"), sym("i64"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]],
                            [sym("s2"), sym("i64"), [sym("call"), "rt_w1s_shm_classify", sym("bp"), sym("want"), sym("rs")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("s2"), 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i32"), sym("bp"), 52, [sym("trunc"), sym("i32"), 0]],
                                [sym("ret"), sym("s2")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("deadline_ns")]],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i32"), sym("bp"), 52, [sym("trunc"), sym("i32"), 0]],
                                    [
                                        sym("ret"),
                                        [
                                            sym("call"),
                                            "rt_w1s_shm_classify",
                                            sym("bp"),
                                            sym("want"),
                                            [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("slice"), sym("i64"), [sym("-"), sym("deadline_ns"), sym("now")]]],
                                [sym("if"), [sym(">"), sym("slice"), 100000000], [sym("set!"), sym("slice"), 100000000]],
                                [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("slice"), 1000000000]],
                                [sym("store"), sym("i64"), sym("ts"), 8, [sym("srem"), sym("slice"), 1000000000]],
                                [
                                    sym("sys-void"),
                                    sym("futex"),
                                    [sym("+"), sym("base"), 44],
                                    0,
                                    sym("rs"),
                                    [sym("ptr->i64"), sym("ts")],
                                    0,
                                    0
                                ],
                                [sym("store-rel"), sym("i32"), sym("bp"), 52, [sym("trunc"), sym("i32"), 0]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("s3"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_w1s_shm_classify",
                                                sym("bp"),
                                                sym("want"),
                                                [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("s3"), 0], [sym("ret"), sym("s3")]]
                                ],
                                [sym("if"), [sym("!="), [sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0], [sym("ret"), 3]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
# local
def xa_air_rt_w1s_unix_routines_part_08():
    return [
        [
            sym("routine"),
            "rt_w1s_shm_call_finish",
            [[sym("hi"), sym("i64")], [sym("idx"), sym("i64")], [sym("st"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("st"), 1],
                [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("ent"), sym("i64"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6]]],
                    [sym("base"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 8]],
                    [sym("want"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 56]],
                    [sym("respw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 40]],
                    [
                        sym("rlen"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), [sym("i64->ptr"), sym("base")], 48]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("rlen"), [sym("shr"), sym("respw"), 32]],
                    [sym("progn"), [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1], [sym("ret"), [None]]]
                ],
                [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0],
                [sym("if"), [sym("=="), sym("rlen"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                [
                    sym("let*"),
                    [
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("u>"), sym("rlen"), 67108864],
                                [sym("call"), "rt_w1s_str_alloc_large", sym("rlen"), 0],
                                [sym("call"), "rt_str_alloc", sym("rlen")]
                            ]
                        ],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("ent")]],
                        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]
                    ],
                    [sym("call-void"), "rt_w1s_ux_lock"],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            [sym("!="), [sym("load"), sym("i64"), sym("sp"), 24], 0]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 32]], sym("want")],
                            [
                                sym("!="),
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load-acq"), sym("i32"), sym("bp"), 44]], 2147483647],
                                sym("want")
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [None]]]
                    ],
                    [sym("store"), sym("i64"), sym("sp"), 24, 2],
                    [sym("call-void"), "rt_w1s_ux_unlock"],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                        [sym("i64->ptr"), [sym("+"), sym("base"), [sym("and"), sym("respw"), 4294967295]]],
                        sym("rlen")
                    ],
                    [sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_shm_ring_call",
            [[sym("h"), sym("val")], [sym("req"), sym("val")], [sym("timeout_ms"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("idx"),
                        sym("i64"),
                        [sym("call"), "rt_w1s_shm_call_begin", sym("h"), sym("req"), sym("timeout_ms")]
                    ]
                ],
                [sym("if"), [sym("<"), sym("idx"), 0], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("st"), sym("i64"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 256, -1]]],
                    [
                        sym("if"),
                        [sym("=="), sym("st"), 0],
                        [
                            sym("let"),
                            [[sym("tmo"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("timeout_ms")], 3]]],
                            [
                                sym("if"),
                                [sym("<="), sym("tmo"), 0],
                                [sym("set!"), sym("st"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 3744, -1]],
                                [
                                    sym("let"),
                                    [[sym("dl"), sym("i64"), [sym("call"), "rt_w1s_shm_deadline", sym("tmo")]]],
                                    [sym("set!"), sym("st"), [sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 4000, sym("dl")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1s_shm_call_finish",
                        [sym("sar"), [sym("val->i64"), sym("h")], 3],
                        sym("idx"),
                        sym("st")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_shm_ring_close",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w1s_shm_sb_chk"],
            [
                sym("let"),
                [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("hi"), sym("i64"), [sym("sar"), sym("hw"), 3]]],
                    [sym("if"), [sym("<"), sym("hi"), 32], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("idx"), sym("i64"), [sym("and"), sym("hi"), 31]]],
                        [sym("call-void"), "rt_w1s_ux_lock"],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("sp"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_shm_tab"], [sym("shl"), sym("idx"), 6]]]
                                ],
                                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                                [sym("st"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("cur"), sym("hi")], [sym("!="), [sym("and"), sym("st"), 1], 0]],
                                [sym("progn"), [sym("call-void"), "rt_w1s_ux_unlock"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("st"), 2], 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("sp"), 0, 0],
                                    [sym("store"), sym("i64"), sym("sp"), 24, [sym("or"), sym("st"), 1]],
                                    [sym("call-void"), "rt_w1s_ux_unlock"],
                                    [sym("ret"), [sym("true")]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("base"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                                        [sym("sz"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                        [sym("fd1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48]]
                                    ],
                                    [sym("memset"), sym("sp"), 0, 64],
                                    [sym("call-void"), "rt_w1s_ux_unlock"],
                                    [sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")],
                                    [sym("ret"), [sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts.
def xa_air_rt_w1s_unix_routines():
    return append(
        xa_air_rt_w1s_unix_routines_part_01(),
        xa_air_rt_w1s_unix_routines_part_02(),
        xa_air_rt_w1s_unix_routines_part_03(),
        xa_air_rt_w1s_unix_routines_part_04(),
        xa_air_rt_w1s_unix_routines_part_05(),
        xa_air_rt_w1s_unix_routines_part_06(),
        xa_air_rt_w1s_unix_routines_part_07(),
        xa_air_rt_w1s_unix_routines_part_08()
    )

