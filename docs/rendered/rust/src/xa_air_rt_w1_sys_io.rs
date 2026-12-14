// [Alien pure view (rust) | 30 fns, 0 structs | 0 effectful]

/// Piece 1 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_piece_1() -> Val {
    vec![
        vec![sym("call-void"), "rt_w1s_chk_cap", 16],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("stdin_str")], 7], 2],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("argv")], 7], 1],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
        ]
    ]
}

/// Piece 2 of the oversized `rt_b_sys_exec` routine body forms, concatenated verbatim by xa-air-rt-w1s-rt-b-sys-exec-form; builds the char*[] argv (rt_w1s_argv_build) and constructs the top-level `(let* ...)` with same-shard sub-helpers for the pipe setup, fd/fork, parent I/O loop and result-build so each `def-` stays <= 140 LOC.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_piece_2() -> Val {
    vec![
        vec![
            sym("let*"),
            vec![
                vec![sym("av_stk"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2064]]],
                vec![sym("av_buf"), sym("i64"), vec![sym("call"), "rt_w1s_argv_build", sym("argv"), sym("av_stk")]]
            ],
            xa_air_rt_w1s_rt_b_sys_exec_pipes_form()
        ]
    ]
}

/// `rt_b_sys_exec` pipes form: allocates p1/p2/p3 + r1, checks each `pipe2` result (cleaning up earlier fds on failure), then delegates the fd/fork/parent sequence to `-fd-form`.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_pipes_form() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("p1"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("p2"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("p3"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
            vec![sym("r1"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("p1"), 524288]]
        ],
        vec![
            sym("if"),
            vec![sym("<"), sym("r1"), 0],
            vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("r2"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("p2"), 524288]]],
            vec![
                sym("if"),
                vec![sym("<"), sym("r2"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 0]]
                    ],
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 4]]
                    ],
                    vec![sym("call-void"), "rt_w1s_io_err"],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("r3"), sym("i64"), vec![sym("sys"), sym("pipe2"), sym("p3"), 524288]]],
            vec![
                sym("if"),
                vec![sym("<"), sym("r3"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 0]]
                    ],
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 4]]
                    ],
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p2")], 0]]
                    ],
                    vec![
                        sym("sys-void"),
                        sym("close"),
                        vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p2")], 4]]
                    ],
                    vec![sym("call-void"), "rt_w1s_io_err"],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_fd_form()
    ]
}

/// `rt_b_sys_exec` fd/fork form: destructures the 6 fds from p1/p2/p3, clones a child (or posix_spawns on macOS), runs the full child path inline, and after the child case closes the three inherited fds and hands off to `-parent-state-form`.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_fd_form() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![
                sym("in_rd"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 0]]
            ],
            vec![
                sym("in_wr"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p1")], 4]]
            ],
            vec![
                sym("out_rd"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p2")], 0]]
            ],
            vec![
                sym("out_wr"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p2")], 4]]
            ],
            vec![
                sym("err_rd"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p3")], 0]]
            ],
            vec![
                sym("err_wr"),
                sym("i64"),
                vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("p3")], 4]]
            ],
            vec![sym("pid"), sym("i64"), vec![sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]
        ],
        vec![
            sym("impl"),
            vec![
                sym("darwin"),
                vec![
                    sym("set!"),
                    sym("pid"),
                    vec![
                        sym("call"),
                        "rt_pal_spawn_exec_search",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("av_buf")], 0],
                        sym("av_buf"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0],
                        sym("in_rd"),
                        sym("out_wr"),
                        sym("err_wr")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_w1s_exec_fail_p", sym("pid")], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mb"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4608]]],
                            vec![
                                sym("ml"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1s_exec_fail_text",
                                    sym("mb"),
                                    4608,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("av_buf")], 0]
                                ]
                            ]
                        ],
                        vec![sym("sys-void"), sym("close"), sym("in_rd")],
                        vec![sym("sys-void"), sym("close"), sym("in_wr")],
                        vec![sym("sys-void"), sym("close"), sym("out_rd")],
                        vec![sym("sys-void"), sym("close"), sym("out_wr")],
                        vec![sym("sys-void"), sym("close"), sym("err_rd")],
                        vec![sym("sys-void"), sym("close"), sym("err_wr")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("err_s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("mb"), sym("ml")]],
                                vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("err_s"), vec![None]]],
                                vec![
                                    sym("l2"),
                                    sym("val"),
                                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_empty"], sym("l1")]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), 127, 3]], sym("l2")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("portable")]
        ],
        vec![
            sym("if"),
            vec![sym("<"), sym("pid"), 0],
            vec![
                sym("progn"),
                vec![sym("sys-void"), sym("close"), sym("in_rd")],
                vec![sym("sys-void"), sym("close"), sym("in_wr")],
                vec![sym("sys-void"), sym("close"), sym("out_rd")],
                vec![sym("sys-void"), sym("close"), sym("out_wr")],
                vec![sym("sys-void"), sym("close"), sym("err_rd")],
                vec![sym("sys-void"), sym("close"), sym("err_wr")],
                vec![sym("call-void"), "rt_w1s_io_err"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("pid"), 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cmd0"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("av_buf")], 0]
                    ],
                    vec![
                        sym("envp"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    vec![sym("pbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]]
                ],
                vec![sym("call-void"), "rt_w1s_sig_dfl_child"],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("in_rd"), 0],
                    vec![sym("sys-void"), sym("fcntl"), 0, 2, 0],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("sys"), sym("dup3"), sym("in_rd"), 0, 0], -4],
                        vec![sym("set!"), sym("in_rd"), sym("in_rd")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("out_wr"), 1],
                    vec![sym("sys-void"), sym("fcntl"), 1, 2, 0],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("sys"), sym("dup3"), sym("out_wr"), 1, 0], -4],
                        vec![sym("set!"), sym("out_wr"), sym("out_wr")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("err_wr"), 2],
                    vec![sym("sys-void"), sym("fcntl"), 2, 2, 0],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("sys"), sym("dup3"), sym("err_wr"), 2, 0], -4],
                        vec![sym("set!"), sym("err_wr"), sym("err_wr")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("err_rd")],
                vec![sym("call-void"), "rt_w1s_close_gt2", sym("err_wr")],
                vec![
                    sym("let"),
                    vec![vec![sym("has_slash"), sym("i64"), 0], vec![sym("clen"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("clen"), 480],
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd0")], sym("clen")]
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd0")], sym("clen")]
                                ],
                                47
                            ],
                            vec![sym("set!"), sym("has_slash"), 1]
                        ],
                        vec![sym("set!"), sym("clen"), vec![sym("+"), sym("clen"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("has_slash"), 0],
                        vec![sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("clen"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    vec![sym("data"), "rt_d_w1s_usrbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    vec![sym("data"), "rt_d_w1s_bin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    vec![sym("data"), "rt_d_w1s_usrlocbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_sexec_pre"]],
                    vec![sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("has_slash"), 0],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_sexec_post2"]],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_w1s_sexec_post"]]
                    ],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                    vec![sym("sys-void"), sym("exit_group"), 127]
                ]
            ]
        ],
        vec![sym("sys-void"), sym("close"), sym("in_rd")],
        vec![sym("sys-void"), sym("close"), sym("out_wr")],
        vec![sym("sys-void"), sym("close"), sym("err_wr")],
        xa_air_rt_w1s_rt_b_sys_exec_parent_state_form()
    ]
}

/// `rt_b_sys_exec` parent-state form: binds every parent-side state slot (stdin cursor, open flags, mmapped out/err buffers, grow_rc, pfd/wst), runs the poll pump, cleans leftover fds, handles grow_rc<0, reaps the child, and hands off to `-result-form`.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_parent_state_form() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("sobj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("stdin_str")], 2]],
            vec![
                sym("sin_len"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sobj0")], 8]
            ],
            vec![sym("sin_off"), sym("i64"), 0],
            vec![sym("in_open"), sym("i64"), 0],
            vec![sym("out_open"), sym("i64"), 1],
            vec![sym("err_open"), sym("i64"), 1],
            vec![sym("out_buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
            vec![sym("out_used"), sym("i64"), 0],
            vec![sym("out_cap"), sym("i64"), 65536],
            vec![sym("err_buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
            vec![sym("err_used"), sym("i64"), 0],
            vec![sym("err_cap"), sym("i64"), 65536],
            vec![sym("grow_rc"), sym("i64"), 0],
            vec![sym("pfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
            vec![sym("wst"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
        ],
        vec![
            sym("if"),
            vec![sym(">"), sym("sin_len"), 0],
            vec![
                sym("progn"),
                vec![sym("sys-void"), sym("fcntl"), sym("in_wr"), 4, 2048],
                vec![sym("set!"), sym("in_open"), 1]
            ],
            vec![sym("sys-void"), sym("close"), sym("in_wr")]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<="), sym("out_buf"), 0], vec![sym("<="), sym("err_buf"), 0]],
            vec![sym("set!"), sym("grow_rc"), -1],
            xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form()
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("in_open"), 0],
            vec![sym("sys-void"), sym("close"), sym("in_wr")]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("out_open"), 0],
            vec![sym("sys-void"), sym("close"), sym("out_rd")]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("err_open"), 0],
            vec![sym("sys-void"), sym("close"), sym("err_rd")]
        ],
        vec![
            sym("if"),
            vec![sym("<"), sym("grow_rc"), 0],
            vec![
                sym("progn"),
                vec![sym("sys-void"), sym("kill"), sym("pid"), 9],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0], -4],
                    vec![sym("set!"), sym("grow_rc"), sym("grow_rc")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("out_buf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("err_buf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("grow_rc"), -2],
                    vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                    vec![sym("call-void"), "rt_w1s_io_err"]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wst")], 0, 0],
        vec![
            sym("while"),
            vec![sym("=="), vec![sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0], -4],
            vec![sym("set!"), sym("pid"), sym("pid")]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_result_form()
    ]
}

/// `rt_b_sys_exec` poll-pump form: drains stdin into `in_wr`, reads stdout/stderr through `rt_w1s_grow_buf`-backed buffers until all three fds are closed, and records a negative `grow_rc` on allocator failure.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_poll_loop_form() -> Val {
    vec![
        sym("while"),
        vec![sym("!="), vec![sym("or"), sym("out_open"), sym("err_open"), sym("in_open")], 0],
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), sym("pfd")],
            0,
            vec![
                sym("trunc"),
                sym("i32"),
                vec![sym("if"), vec![sym("!="), sym("out_open"), 0], sym("out_rd"), -1]
            ]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            4,
            vec![sym("trunc"), sym("i16"), vec![sym("if"), vec![sym("!="), sym("out_open"), 0], 1, 0]]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            6,
            vec![sym("trunc"), sym("i16"), 0]
        ],
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), sym("pfd")],
            8,
            vec![
                sym("trunc"),
                sym("i32"),
                vec![sym("if"), vec![sym("!="), sym("err_open"), 0], sym("err_rd"), -1]
            ]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            12,
            vec![sym("trunc"), sym("i16"), vec![sym("if"), vec![sym("!="), sym("err_open"), 0], 1, 0]]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            14,
            vec![sym("trunc"), sym("i16"), 0]
        ],
        vec![
            sym("store"),
            sym("i32"),
            vec![sym("i64->ptr"), sym("pfd")],
            16,
            vec![
                sym("trunc"),
                sym("i32"),
                vec![sym("if"), vec![sym("!="), sym("in_open"), 0], sym("in_wr"), -1]
            ]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            20,
            vec![sym("trunc"), sym("i16"), vec![sym("if"), vec![sym("!="), sym("in_open"), 0], 4, 0]]
        ],
        vec![
            sym("store"),
            sym("i16"),
            vec![sym("i64->ptr"), sym("pfd")],
            22,
            vec![sym("trunc"), sym("i16"), 0]
        ],
        vec![
            sym("let"),
            vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd"), 3, 0, 0, 8]]],
            vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
            vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("break")]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("in_open"), 0],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 22]],
                            65535
                        ],
                        0
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rem_in"), sym("i64"), vec![sym("-"), sym("sin_len"), sym("sin_off")]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("rem_in"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("close"), sym("in_wr")],
                            vec![sym("set!"), sym("in_open"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("wrc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("write"),
                                        sym("in_wr"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("stdin_str")], 2], 16, sym("sin_off")],
                                        sym("rem_in")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("wrc"), -4], vec![sym("!="), sym("wrc"), -11]],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("wrc"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("in_wr")],
                                        vec![sym("set!"), sym("in_open"), 0]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("sin_off"), vec![sym("+"), sym("sin_off"), sym("wrc")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("sin_off"), sym("sin_len")],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("close"), sym("in_wr")],
                                                vec![sym("set!"), sym("in_open"), 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("out_open"), 0],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 6]],
                            65535
                        ],
                        0
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("u>"), vec![sym("+"), sym("out_used"), 4096], sym("out_cap")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nb"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_grow_buf",
                                        sym("out_buf"),
                                        sym("out_used"),
                                        sym("out_cap"),
                                        sym("err_cap")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("nb"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("grow_rc"), sym("nb")], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("out_buf"), sym("nb")],
                            vec![sym("set!"), sym("out_cap"), vec![sym("shl"), sym("out_cap"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rrc"),
                                sym("i64"),
                                vec![sym("sys"), sym("read"), sym("out_rd"), vec![sym("+"), sym("out_buf"), sym("out_used")], 4096]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rrc"), -4],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("rrc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("close"), sym("out_rd")],
                                    vec![sym("set!"), sym("out_open"), 0]
                                ],
                                vec![sym("set!"), sym("out_used"), vec![sym("+"), sym("out_used"), sym("rrc")]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("err_open"), 0],
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("pfd")], 14]],
                            65535
                        ],
                        0
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("u>"), vec![sym("+"), sym("err_used"), 4096], sym("err_cap")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nb"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_grow_buf",
                                        sym("err_buf"),
                                        sym("err_used"),
                                        sym("err_cap"),
                                        sym("out_cap")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("nb"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("grow_rc"), sym("nb")], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("err_buf"), sym("nb")],
                            vec![sym("set!"), sym("err_cap"), vec![sym("shl"), sym("err_cap"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rrc"),
                                sym("i64"),
                                vec![sym("sys"), sym("read"), sym("err_rd"), vec![sym("+"), sym("err_buf"), sym("err_used")], 4096]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rrc"), -4],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("rrc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("close"), sym("err_rd")],
                                    vec![sym("set!"), sym("err_open"), 0]
                                ],
                                vec![sym("set!"), sym("err_used"), vec![sym("+"), sym("err_used"), sym("rrc")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// `rt_b_sys_exec` result form: decodes the wait4 status into (status, sig, code), enforces output-size/sandbox caps, publishes the mmapped out/err buffers to the tc GC slots, and tail-cons-returns `(code out_s err_s)`.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_result_form() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![
                sym("status"),
                sym("i64"),
                vec![
                    sym("and"),
                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wst")], 0]],
                    65535
                ]
            ],
            vec![sym("sig"), sym("i64"), vec![sym("and"), sym("status"), 127]],
            vec![
                sym("code"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sig"), 0],
                    vec![sym("and"), vec![sym("shr"), sym("status"), 8], 255],
                    vec![sym("-"), 0, sym("sig")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u>"), sym("out_used"), 536870880],
                vec![sym("u>"), sym("err_used"), 536870880]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym(">"), sym("out_buf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("err_buf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                ],
                vec![sym("call-void"), "rt_prim_oob"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("out_used"), sym("err_used"), 256]],
                    vec![
                        sym("used_sb"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![sym("hp-get")],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                        ]
                    ],
                    vec![
                        sym("mlft"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("used_sb"), sym("mlft")],
                        vec![sym("u>"), sym("need"), vec![sym("-"), sym("mlft"), sym("used_sb")]]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("out_buf"), 0],
                            vec![sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("err_buf"), 0],
                            vec![sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                        ],
                        vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("err_used"), 0], vec![sym(">"), sym("err_buf"), 0]],
                vec![
                    sym("progn"),
                    vec![sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")],
                    vec![sym("set!"), sym("err_buf"), 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("out_buf"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]],
                        0,
                        sym("out_buf")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]],
                        0,
                        sym("out_cap")
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("err_buf"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]],
                        0,
                        sym("err_buf")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]],
                        0,
                        sym("err_cap")
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("out_s"),
                        sym("val"),
                        vec![sym("call"), "rt_w1s_str_from_buf", sym("out_buf"), sym("out_used")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("out_buf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("out_buf"), sym("out_cap")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("err_s"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("err_used"), 0],
                                vec![sym("data"), "rt_d_empty"],
                                vec![sym("call"), "rt_w1s_str_from_buf", sym("err_buf"), sym("err_used")]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0, 0],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("err_buf"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("err_buf"), sym("err_cap")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("err_s"), vec![None]]],
                            vec![sym("l2"), sym("val"), vec![sym("call"), "rt_b_cons", sym("out_s"), sym("l1")]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_b_cons",
                            vec![sym("fix-word"), vec![sym("shl"), sym("code"), 3]],
                            sym("l2")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Rebuilds the oversized `rt_b_sys_exec` routine form from its inline head and 2 same-shard body pieces; the result is `equal` to the original.
// local
fn xa_air_rt_w1s_rt_b_sys_exec_form() -> Val {
    append(
        vec![
            sym("routine"),
            "rt_b_sys_exec",
            vec![vec![sym("argv"), sym("val")], vec![sym("stdin_str"), sym("val")]],
            sym("->"),
            vec![sym("val")]
        ],
        xa_air_rt_w1s_rt_b_sys_exec_piece_1(),
        xa_air_rt_w1s_rt_b_sys_exec_piece_2()
    )
}

/// Part 1 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 10 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_io_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_io"]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_chk_cap",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("need"), 0],
                        vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], sym("need")], sym("need")]
                    ],
                    vec![sym("call-void"), "rt_sb_cap_err"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sb_tick",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_sandbox_tick"]
        ],
        vec![
            sym("routine"),
            "rt_w1s_str_check_no_nul",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("base"), sym("i64"), vec![sym("+"), sym("obj"), 16]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("q"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("i")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![sym("and"), vec![sym("-"), sym("q"), 72340172838076673], vec![sym("xor"), sym("q"), -1]],
                                        -9187201950435737472
                                    ],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret")]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base")], sym("i")]
                                ],
                                0
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_file_str_storage",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1s_pfree_large_alloc", sym("sz")]
        ],
        vec![
            sym("routine"),
            "rt_w1s_str_alloc_large",
            vec![vec![sym("nbytes"), sym("i64")], vec![sym("file_snapshot"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("nbytes"), 0], vec![sym("u>"), sym("nbytes"), 536870888]],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("nbytes"), 0],
                vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nbytes"), 24], -8]],
                    vec![
                        sym("p"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("file_snapshot"), 0],
                            vec![sym("call"), "rt_w1s_file_str_storage", sym("totb")],
                            vec![sym("call"), "rt_alloc", sym("totb")]
                        ]
                    ],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nbytes")],
                vec![
                    sym("store"),
                    sym("i8"),
                    sym("pp"),
                    vec![sym("+"), 16, sym("nbytes")],
                    vec![sym("trunc"), sym("i8"), 0]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_str_from_buf",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("n"), 67108864],
                            vec![sym("call"), "rt_w1s_str_alloc_large", sym("n"), 0],
                            vec![sym("call"), "rt_str_alloc", sym("n")]
                        ]
                    ]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                    vec![sym("i64->ptr"), sym("buf")],
                    sym("n")
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_str_from_cstr",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], sym("n")]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                ],
                vec![sym("tailcall"), "rt_w1s_str_from_buf", sym("p"), sym("n")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_write_all_chk",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("write"),
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), -1]],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_out_oflags",
            vec![vec![sym("sb"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("ret"), 526913]],
            vec![
                sym("impl"),
                vec![sym("linux-kernel"), vec![sym("ret"), 524353]],
                vec![sym("portable"), vec![sym("ret"), 524865]]
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_trunc_tail",
            vec![vec![sym("fd"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("wrc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("linux-kernel"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("wrc"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("zrc"), sym("i64"), -4]],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("zrc"), -4],
                                vec![sym("set!"), sym("zrc"), vec![sym("sys"), sym("ftruncate"), sym("fd"), 0]]
                            ],
                            vec![sym("ret"), sym("wrc")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), -4]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("rc"), -4],
                            vec![sym("set!"), sym("rc"), vec![sym("sys"), sym("ftruncate"), sym("fd"), sym("n")]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("src"), 0],
                                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("st"), 0], 61440], 32768]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("ret"), -1]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), sym("wrc")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_mmap_anon",
            vec![vec![sym("nbytes"), sym("i64")], vec![sym("noreserve"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("flags"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("noreserve"), 0], 16418, 34]],
                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, sym("flags"), -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                    vec![sym("ret"), -1]
                ],
                vec![sym("ret"), sym("m")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_grow_buf",
            vec![
                vec![sym("old_p"), sym("i64")],
                vec![sym("used"), sym("i64")],
                vec![sym("cap"), sym("i64")],
                vec![sym("other_cap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ncap"), sym("i64"), vec![sym("shl"), sym("cap"), 1]]],
                vec![sym("if"), vec![sym("<="), sym("ncap"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![
                                sym("used_sb"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("hp-get")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                ]
                            ],
                            vec![
                                sym("mlft"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), sym("used_sb"), sym("mlft")], vec![sym("ret"), -2]],
                        vec![
                            sym("let"),
                            vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("mlft"), sym("used_sb")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("ncap"), sym("rem")],
                                    vec![sym("u>"), sym("other_cap"), sym("rem")],
                                    vec![sym("u>"), vec![sym("+"), sym("ncap"), sym("other_cap")], sym("rem")]
                                ],
                                vec![sym("ret"), -2]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("nbuf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0]]],
                    vec![sym("if"), vec![sym("<="), sym("nbuf"), 0], vec![sym("ret"), -1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("used"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("nbuf")],
                            vec![sym("i64->ptr"), sym("old_p")],
                            sym("used")
                        ]
                    ],
                    vec![sym("sys-void"), sym("munmap"), sym("old_p"), sym("cap")],
                    vec![sym("ret"), sym("nbuf")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_read_stream",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("off"), sym("i64"), 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                    0,
                    vec![sym("+"), sym("fd"), 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sb_i"), sym("i64"), vec![sym("ptr->i64"), sym("sbuf")]]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("off"), 4096],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("read"),
                                        sym("fd"),
                                        vec![sym("+"), sym("sb_i"), sym("off")],
                                        vec![sym("-"), 4096, sym("off")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("off"), 0],
                                        vec![sym("ret"), vec![sym("data"), "rt_d_empty"]],
                                        vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("sb_i"), sym("off")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 67112960, 1]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("m"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("m")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 67112960],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("m")], sym("sbuf"), sym("off")],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("rem"), sym("i64"), vec![sym("-"), 67108865, sym("off")]],
                                    vec![
                                        sym("chunk"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym(">"), sym("rem"), 65536], 65536, sym("rem")]
                                    ],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("sys"), sym("read"), sym("fd"), vec![sym("+"), sym("m"), sym("off")], sym("chunk")]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("rc"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_w1s_io_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("off"), 67108864],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_rf_toolarge"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("m"), sym("off")]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                            vec![sym("sys-void"), sym("munmap"), sym("m"), 67112960],
                            vec![sym("ret"), sym("s")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_stat_at",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("cpath"), sym("i64")],
                vec![sym("stx_flags"), sym("i64")],
                vec![sym("fstat_flags"), sym("i64")],
                vec![sym("out"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("android"),
                    vec![
                        sym("tailcall"),
                        "rt_w1s_fstatat_out",
                        sym("dirfd"),
                        sym("cpath"),
                        sym("fstat_flags"),
                        sym("out")
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 256]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("statx"),
                                    sym("dirfd"),
                                    sym("cpath"),
                                    sym("stx_flags"),
                                    2047,
                                    vec![sym("ptr->i64"), sym("buf")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("out"),
                                    0,
                                    vec![
                                        sym("and"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("buf"), 28]],
                                        65535
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("buf"), 40]],
                                vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("buf"), 112]],
                                vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("buf"), 32]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("out"),
                                    32,
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 136]], 32],
                                        vec![
                                            sym("and"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 140]],
                                            4294967295
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("rc"), -38], vec![sym("=="), sym("rc"), -1]],
                            vec![
                                sym("tailcall"),
                                "rt_w1s_fstatat_out",
                                sym("dirfd"),
                                sym("cpath"),
                                sym("fstat_flags"),
                                sym("out")
                            ]
                        ],
                        vec![sym("ret"), sym("rc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fstatat_out",
            vec![
                vec![sym("dirfd"), sym("i64")],
                vec![sym("cpath"), sym("i64")],
                vec![sym("fstat_flags"), sym("i64")],
                vec![sym("out"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 256]],
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("newfstatat"),
                            sym("dirfd"),
                            sym("cpath"),
                            vec![sym("ptr->i64"), sym("buf")],
                            sym("fstat_flags")
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("st_dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("buf"), 0]],
                        vec![
                            sym("maj"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 8], 4095],
                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 32], 4294963200]
                            ]
                        ],
                        vec![
                            sym("min"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("st_dev"), 255],
                                vec![sym("and"), vec![sym("shr"), sym("st_dev"), 12], 4294967040]
                            ]
                        ],
                        vec![
                            sym("mode"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("arch-id")], 0],
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 24]],
                                    4294967295
                                ],
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("buf"), 16]],
                                    4294967295
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("out"), 0, sym("mode")],
                    vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("buf"), 48]],
                    vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("buf"), 88]],
                    vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("buf"), 8]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("out"),
                        32,
                        vec![sym("or"), vec![sym("shl"), sym("maj"), 32], sym("min")]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_stat_fd",
            vec![vec![sym("fd"), sym("i64")], vec![sym("out"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ps"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_pal_fstat", sym("fd"), vec![sym("ptr->i64"), sym("ps")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("out"),
                            0,
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ps"), 0]]
                        ],
                        vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("ps"), 8]],
                        vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("ps"), 16]],
                        vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("ps"), 32]],
                        vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("ps"), 40]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("emp_c"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_empty"]], 2], 16]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1s_stat_at", sym("fd"), sym("emp_c"), 4096, 4096, sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_stat_path",
            vec![
                vec![sym("cpath"), sym("i64")],
                vec![sym("nofollow"), sym("i64")],
                vec![sym("out"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ps"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_pal_stat", sym("cpath"), sym("nofollow"), vec![sym("ptr->i64"), sym("ps")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("out"),
                            0,
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ps"), 0]]
                        ],
                        vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("ps"), 8]],
                        vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("ps"), 16]],
                        vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("ps"), 32]],
                        vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("ps"), 40]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("stx_fl"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("nofollow"), 0], 2304, 2048]],
                            vec![sym("fstat_fl"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("nofollow"), 0], 256, 0]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1s_stat_at",
                            -100,
                            sym("cpath"),
                            sym("stx_fl"),
                            sym("fstat_fl"),
                            sym("out")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 4 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_read_file",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 2], 2],
                        vec![sym("call-void"), "rt_sb_cap_err"]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("oflags"),
                            sym("i64"),
                            vec![sym("+"), 524288, vec![sym("if"), vec![sym("=="), sym("sb"), 2], 2048, 0]]
                        ],
                        vec![
                            sym("fd"),
                            sym("i64"),
                            vec![
                                sym("sys"),
                                sym("openat"),
                                -100,
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                                sym("oflags"),
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("fd"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            vec![
                                sym("mode"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                            ],
                            vec![
                                sym("fsize"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("src"), 0],
                                vec![sym("=="), vec![sym("and"), sym("mode"), 61440], 16384]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sb"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_w1s_io_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("fsize"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sb"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("fsize"), 268435456],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sb"), 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("fsize"), 24], -8]],
                                    vec![
                                        sym("used_sb"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("hp-get")],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("mlft"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                        vec![sym("u>"), sym("totb"), vec![sym("-"), sym("mlft"), sym("used_sb")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_w1s_fatal_sb_mem"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                                0,
                                vec![sym("+"), sym("fd"), 1]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1]],
                                    vec![sym("off"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("off"), sym("fsize")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("buf"),
                                                sym("i64"),
                                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16, sym("off")]
                                            ],
                                            vec![
                                                sym("rc"),
                                                sym("i64"),
                                                vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), vec![sym("-"), sym("fsize"), sym("off")]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("rc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                vec![sym("call-void"), "rt_w1s_io_err"],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("off"), sym("fsize")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("oo")], 8, sym("off")],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                            sym("off"),
                                            vec![sym("trunc"), sym("i8"), 0]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_write_file",
            vec![vec![sym("path"), sym("val")], vec![sym("content"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("path")], 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("content")], 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![
                        sym("oflags"),
                        sym("i64"),
                        vec![sym("+"), 524865, vec![sym("if"), vec![sym("=="), sym("sb"), 2], 2048, 0]]
                    ],
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("openat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            420
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("fd"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            vec![
                                sym("mode"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("src"), 0],
                                vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("co"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("content")], 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("co")], 8]],
                        vec![
                            sym("wrc"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_write_all_chk", sym("fd"), vec![sym("+"), sym("co"), 16], sym("slen")]
                        ]
                    ],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("wrc"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_append_file",
            vec![vec![sym("path"), sym("val")], vec![sym("content"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("path")], 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("content")], 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![
                        sym("base_flags"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 656449, 558145]
                    ],
                    vec![
                        sym("oflags"),
                        sym("i64"),
                        vec![sym("+"), sym("base_flags"), vec![sym("if"), vec![sym("=="), sym("sb"), 2], 2048, 0]]
                    ],
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("openat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            420
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("fd"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                            vec![
                                sym("mode"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("src"), 0],
                                vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("co"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("content")], 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("co")], 8]],
                        vec![
                            sym("wrc"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_write_all_chk", sym("fd"), vec![sym("+"), sym("co"), 16], sym("slen")]
                        ]
                    ],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("wrc"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_mmap_file",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_sb_mmap"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("openat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            526336,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("fd"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                        vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                        vec![
                            sym("mode"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                        ],
                        vec![
                            sym("fsize"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 8]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("src"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("call-void"), "rt_w1s_io_err"],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_mmf_notreg"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("fsize"), 536870888],
                        vec![
                            sym("progn"),
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("call-void"), "rt_w1s_io_err"],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("fsize"), 0],
                        vec![sym("tailcall"), "rt_w1s_read_stream", sym("fd")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                            0,
                            vec![sym("+"), sym("fd"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1s_str_alloc_large", sym("fsize"), 1]],
                                vec![sym("off"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("off"), sym("fsize")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("buf"),
                                            sym("i64"),
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16, sym("off")]
                                        ],
                                        vec![
                                            sym("rc"),
                                            sym("i64"),
                                            vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), vec![sym("-"), sym("fsize"), sym("off")]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("rc"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                            vec![sym("sys-void"), sym("close"), sym("fd")],
                                            vec![sym("call-void"), "rt_w1s_io_err"],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("oo")], 8, sym("off")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                    sym("off"),
                                    vec![sym("trunc"), sym("i8"), 0]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                            vec![sym("sys-void"), sym("close"), sym("fd")],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rl_lookahead",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("bp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("seen_cr"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("read"), sym("fd"), sym("bp"), 1]]],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), 0],
                            vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("seen_cr"), 0], 2, 1]]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), 4]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("b"), 10],
                                vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("seen_cr"), 0], 2, 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("!="), sym("b"), 13], vec![sym("!="), sym("seen_cr"), 0]],
                                vec![sym("ret"), 3]
                            ],
                            vec![sym("set!"), sym("seen_cr"), 1]
                        ]
                    ]
                ],
                vec![sym("ret"), 3]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_rl_poison",
            vec![vec![sym("ctx"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("call-void"), "rt_w1s_proc_lock"],
            vec![
                sym("if"),
                vec![sym("=="), sym("ctx"), 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_rl_stdin_poison"]],
                    0,
                    1
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![
                                sym("i64->ptr"),
                                vec![
                                    sym("+"),
                                    vec![sym("sym-addr"), "rt_proc_tab"],
                                    vec![sym("shl"), vec![sym("and"), sym("ctx"), 63], 5]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("ctx")],
                        vec![
                            sym("let"),
                            vec![vec![sym("ofd"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("ofd"), 0],
                                vec![sym("store"), sym("i64"), sym("sp"), 24, vec![sym("or"), sym("ofd"), 4294967296]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_proc_unlock"]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_fd_read_line",
            vec![vec![sym("fd"), sym("i64")], vec![sym("ctx"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("ctx"), 0],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_rl_stdin_poison"]], 0],
                            0
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_rl_toolarge"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("used_sb"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("hp-get")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                ]
                            ],
                            vec![
                                sym("mlft"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                vec![sym("u>"), 65536, vec![sym("-"), sym("mlft"), sym("used_sb")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), vec![None]]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", 65536, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("buf"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cap"), sym("i64"), 65536],
                            vec![sym("n"), sym("i64"), 0],
                            vec![sym("got"), sym("i64"), 0],
                            vec![sym("lim"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("cap")],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("n"), sym("cap")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("cap"), 16777216],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("lim"), vec![sym("call"), "rt_w1s_rl_lookahead", sym("fd")]],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ncap"), sym("i64"), vec![sym("shl"), sym("cap"), 1]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("used_sb"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("-"),
                                                            vec![sym("hp-get")],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("mlft"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                                        vec![
                                                            sym("u>"),
                                                            vec![sym("+"), sym("cap"), sym("ncap")],
                                                            vec![sym("-"), sym("mlft"), sym("used_sb")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                        vec![sym("call-void"), "rt_sandbox_mem_err"],
                                                        vec![sym("ret"), vec![None]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("nbuf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("nbuf"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ],
                                            vec![sym("memcpy"), vec![sym("i64->ptr"), sym("nbuf")], vec![sym("i64->ptr"), sym("buf")], sym("n")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("nbuf")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]],
                                                0,
                                                sym("ncap")
                                            ],
                                            vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                            vec![sym("set!"), sym("buf"), sym("nbuf")],
                                            vec![sym("set!"), sym("cap"), sym("ncap")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("sys"), sym("read"), sym("fd"), vec![sym("+"), sym("buf"), sym("n")], 1]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("rc"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("got"), 0], vec![sym("break")]]
                                ],
                                vec![sym("set!"), sym("got"), 1],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("n")]
                                        ],
                                        10
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("lim"), 3],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                vec![sym("call-void"), "rt_w1s_rl_poison", sym("ctx")],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_rl_toolarge"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("lim"), 4], vec![sym("set!"), sym("got"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("got"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("lim"), 2],
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], vec![sym("-"), sym("n"), 1]]
                                        ],
                                        13
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("n"), 0],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("used_sb"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("hp-get")],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("mlft"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                        vec![
                                            sym("u>"),
                                            vec![sym("+"), sym("cap"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]],
                                            vec![sym("-"), sym("mlft"), sym("used_sb")]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                        vec![sym("call-void"), "rt_sandbox_mem_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf"), sym("n")]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                            vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                            vec![sym("ret"), sym("s")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_read_line",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![sym("tailcall"), "rt_w1s_fd_read_line", 0, 0]
        ]
    ]
}

/// Part 7 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_unpack_i64pair",
            vec![
                vec![sym("p_in"), sym("i64")],
                vec![sym("dst_end"), sym("i64")],
                vec![sym("pobj"), sym("i64")],
                vec![sym("robj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pobj")], 8]],
                    vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("robj")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("plen"), 0],
                        vec![sym("<"), sym("rlen"), 0],
                        vec![sym("!="), vec![sym("and"), sym("rlen"), 1], 0],
                        vec![sym("u>"), sym("plen"), 67108864],
                        vec![sym("u>"), sym("rlen"), 67108864]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("p"), sym("i64"), sym("p_in")],
                        vec![sym("pi"), sym("i64"), 0],
                        vec![sym("ri"), sym("i64"), 0],
                        vec![
                            sym("next_rel"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), 0, sym("rlen")],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("robj")], 16],
                                -1
                            ]
                        ],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("pobj"), 16]]],
                        vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("robj"), 16]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pi"), sym("plen")],
                        vec![
                            sym("let"),
                            vec![vec![sym("v"), sym("i64"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pi"), sym("next_rel")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("v"),
                                        vec![sym("loadx"), sym("i64"), sym("rp"), vec![sym("+"), sym("ri"), 1], 8, 0]
                                    ],
                                    vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 2]],
                                    vec![
                                        sym("set!"),
                                        sym("next_rel"),
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("ri"), sym("rlen")],
                                            vec![sym("loadx"), sym("i64"), sym("rp"), sym("ri"), 8, 0],
                                            -1
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("v"), vec![sym("loadx"), sym("i64"), sym("pp"), sym("pi"), 8, 0]]
                            ],
                            vec![sym("set!"), sym("pi"), vec![sym("+"), sym("pi"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("v"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("zc"), sym("i64"), vec![sym("-"), 0, sym("v")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("zc"), vec![sym("-"), sym("dst_end"), sym("p")]],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("zc")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cnt"), sym("i64"), vec![sym("shr"), sym("v"), 56]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("u>"), sym("cnt"), 7],
                                            vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("dst_end"), sym("p")]]
                                        ],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("val_u"),
                                                sym("i64"),
                                                vec![sym("and"), sym("v"), vec![sym("-"), vec![sym("shl"), 1, vec![sym("shl"), sym("cnt"), 3]], 1]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), vec![sym("-"), sym("dst_end"), sym("p")], 8],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("val_u")],
                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("cnt")]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), 0]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), sym("cnt")],
                                                    vec![
                                                        sym("store"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), sym("p")],
                                                        0,
                                                        vec![sym("trunc"), sym("i8"), sym("val_u")]
                                                    ],
                                                    vec![sym("set!"), sym("val_u"), vec![sym("shr"), sym("val_u"), 8]],
                                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("ri"), sym("rlen")], vec![sym("ret"), -1]],
                    vec![sym("ret"), sym("p")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_unpack_chunks",
            vec![
                vec![sym("dst_start"), sym("i64")],
                vec![sym("chunks"), sym("val")],
                vec![sym("dst_end"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), sym("dst_start")],
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("chunks")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("el"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 7]]],
                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 15]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("el"), 7], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("v"), sym("i64"), vec![sym("sar"), sym("el"), 3]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("v"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("zc"), sym("i64"), vec![sym("-"), 0, sym("v")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>"), sym("zc"), vec![sym("-"), sym("dst_end"), sym("p")]],
                                            vec![sym("ret"), -1]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("zc")]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("cnt"), sym("i64"), vec![sym("shr"), sym("v"), 56]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("u>"), sym("cnt"), 7],
                                                vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("dst_end"), sym("p")]]
                                            ],
                                            vec![sym("ret"), -1]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("val_u"),
                                                    sym("i64"),
                                                    vec![sym("and"), sym("v"), vec![sym("-"), vec![sym("shl"), 1, vec![sym("shl"), sym("cnt"), 3]], 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">="), vec![sym("-"), sym("dst_end"), sym("p")], 8],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("val_u")],
                                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("cnt")]]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("k"), sym("i64"), 0]],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("k"), sym("cnt")],
                                                        vec![
                                                            sym("store"),
                                                            sym("i8"),
                                                            vec![sym("i64->ptr"), sym("p")],
                                                            0,
                                                            vec![sym("trunc"), sym("i8"), sym("val_u")]
                                                        ],
                                                        vec![sym("set!"), sym("val_u"), vec![sym("shr"), sym("val_u"), 8]],
                                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]],
                                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("el"), 7], 2],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("sobj"), sym("i64"), vec![sym("-"), sym("el"), 2]],
                                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sobj")], 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("slen"), vec![sym("-"), sym("dst_end"), sym("p")]],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("slen"), 0],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), sym("p")],
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("sobj"), 16]],
                                            sym("slen")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("slen")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("el"), 7], 5],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("vobj"), sym("i64"), vec![sym("-"), sym("el"), 5]]],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 0], 248],
                                                104
                                            ],
                                            vec![sym("ret"), -1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 8], 2],
                                            vec![sym("ret"), -1]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("pv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 16]],
                                                vec![sym("rv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 24]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("!="), vec![sym("and"), sym("pv"), 7], 5],
                                                    vec![sym("!="), vec![sym("and"), sym("rv"), 7], 5]
                                                ],
                                                vec![sym("ret"), -1]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("pobj"), sym("i64"), vec![sym("-"), sym("pv"), 5]],
                                                    vec![sym("robj"), sym("i64"), vec![sym("-"), sym("rv"), 5]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pobj")], 0], 248],
                                                            136
                                                        ],
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("robj")], 0], 248],
                                                            136
                                                        ]
                                                    ],
                                                    vec![sym("ret"), -1]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("np"),
                                                            sym("i64"),
                                                            vec![sym("call"), "rt_w1s_unpack_i64pair", sym("p"), sym("dst_end"), sym("pobj"), sym("robj")]
                                                        ]
                                                    ],
                                                    vec![sym("if"), vec![sym("<"), sym("np"), 0], vec![sym("ret"), -1]],
                                                    vec![sym("set!"), sym("p"), sym("np")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("cur"), 7], vec![sym("ret"), -1]],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 8 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_write_elf_raw",
            vec![vec![sym("path"), sym("val")], vec![sym("chunks"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("chunks")], 7], 1],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("co"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("chunks")], 1]],
                    vec![sym("hdr_w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("co")], 8]],
                    vec![sym("tail"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("co")], 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hdr_w"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tsz"), sym("i64"), vec![sym("sar"), sym("hdr_w"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("tsz"), 0], vec![sym("u>"), sym("tsz"), 268435456]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("msz"), sym("i64"), vec![sym("+"), sym("tsz"), 4096]],
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("used_sb"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("hp-get")],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("mlft"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                        vec![sym("u>"), sym("msz"), vec![sym("-"), sym("mlft"), sym("used_sb")]]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), vec![None]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("buf"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", sym("msz"), 0]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("buf"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("msz")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_unpack_chunks",
                                        sym("buf"),
                                        sym("tail"),
                                        vec![sym("+"), sym("buf"), sym("tsz")]
                                    ],
                                    0
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                                    vec![sym("oflags"), sym("i64"), vec![sym("call"), "rt_w1s_out_oflags", sym("sb")]],
                                    vec![
                                        sym("fd"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("openat"),
                                            -100,
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                                            sym("oflags"),
                                            493
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("fd"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                        vec![sym("call-void"), "rt_w1s_io_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sb"), 2],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                                            vec![
                                                sym("mode"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("<"), sym("src"), 0],
                                                vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                                vec![sym("call-void"), "rt_w1s_io_err"],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("wrc"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1s_write_all_chk", sym("fd"), sym("buf"), sym("tsz")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("oflags"), 512], 0],
                                        vec![
                                            sym("set!"),
                                            sym("wrc"),
                                            vec![
                                                sym("call"),
                                                "rt_w1s_trunc_tail",
                                                sym("fd"),
                                                vec![sym("if"), vec![sym("=="), sym("wrc"), 0], sym("tsz"), 0],
                                                sym("wrc")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("wrc"), 0],
                                        vec![sym("sys-void"), sym("fchmod"), sym("fd"), 493]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("msz")],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("wrc"), 0],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![sym("ret"), vec![sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_stat",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 2], 2],
                    vec![sym("call-void"), "rt_sb_cap_err"]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![
                        sym("cpath"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                    ],
                    vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_w1s_stat_path", sym("cpath"), 0, sym("st")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("rc"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("rc"), -2],
                            vec![sym("=="), sym("rc"), -20],
                            vec![sym("=="), sym("rc"), -36]
                        ],
                        vec![sym("ret"), vec![None]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                        vec![sym("fsize"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]],
                        vec![sym("mtime"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 16]],
                        vec![
                            sym("dir_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("mode"), 61440], 16384],
                                vec![sym("true")],
                                vec![None]
                            ]
                        ],
                        vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("dir_v"), vec![None]]],
                        vec![
                            sym("l2"),
                            sym("val"),
                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), sym("mode"), 3]], sym("l1")]
                        ],
                        vec![
                            sym("mt_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("mtime"), -1152921504606846976],
                                    vec![sym("<="), sym("mtime"), 1152921504606846975]
                                ],
                                vec![sym("fix-word"), vec![sym("shl"), sym("mtime"), 3]],
                                vec![sym("call"), "rt_i64_to_val", sym("mtime")]
                            ]
                        ],
                        vec![sym("l3"), sym("val"), vec![sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                        vec![
                            sym("sz_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("fsize"), -1152921504606846976],
                                    vec![sym("<="), sym("fsize"), 1152921504606846975]
                                ],
                                vec![sym("fix-word"), vec![sym("shl"), sym("fsize"), 3]],
                                vec![sym("call"), "rt_i64_to_val", sym("fsize")]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                ]
            ]
        ]
    ]
}

/// Part 9 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_sys_lstat",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 2], 2],
                    vec![sym("call-void"), "rt_sb_cap_err"]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![
                        sym("cpath"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                    ],
                    vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_w1s_stat_path", sym("cpath"), 1, sym("st")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("rc"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("rc"), -2],
                            vec![sym("=="), sym("rc"), -20],
                            vec![sym("=="), sym("rc"), -36]
                        ],
                        vec![sym("ret"), vec![None]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                        vec![sym("fsize"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]],
                        vec![sym("mtime"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 16]],
                        vec![
                            sym("dir_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("mode"), 61440], 16384],
                                vec![sym("true")],
                                vec![None]
                            ]
                        ],
                        vec![sym("l1"), sym("val"), vec![sym("call"), "rt_b_cons", sym("dir_v"), vec![None]]],
                        vec![
                            sym("l2"),
                            sym("val"),
                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), vec![sym("shl"), sym("mode"), 3]], sym("l1")]
                        ],
                        vec![
                            sym("mt_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("mtime"), -1152921504606846976],
                                    vec![sym("<="), sym("mtime"), 1152921504606846975]
                                ],
                                vec![sym("fix-word"), vec![sym("shl"), sym("mtime"), 3]],
                                vec![sym("call"), "rt_i64_to_val", sym("mtime")]
                            ]
                        ],
                        vec![sym("l3"), sym("val"), vec![sym("call"), "rt_b_cons", sym("mt_v"), sym("l2")]],
                        vec![
                            sym("sz_v"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("fsize"), -1152921504606846976],
                                    vec![sym("<="), sym("fsize"), 1152921504606846975]
                                ],
                                vec![sym("fix-word"), vec![sym("shl"), sym("fsize"), 3]],
                                vec![sym("call"), "rt_i64_to_val", sym("fsize")]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_b_cons", sym("sz_v"), sym("l3")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_readlink",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("buf_i"), sym("i64"), vec![sym("ptr->i64"), sym("buf")]],
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("readlinkat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            sym("buf_i"),
                            4096
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("rc"), 0], vec![sym(">="), sym("rc"), 4096]],
                    vec![sym("ret"), vec![None]]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), sym("rc")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_getcwd",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("buf_i"), sym("i64"), vec![sym("ptr->i64"), sym("buf")]],
                    vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("getcwd"), sym("buf_i"), 4096]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("rc"), 2],
                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("buf"), 0]], 47]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("call"), "rt_w1s_str_from_buf", sym("buf_i"), vec![sym("-"), sym("rc"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_write_stdout",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 1],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("so"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]],
                        vec![
                            sym("wrc"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_write_all_chk", 1, vec![sym("+"), sym("so"), 16], sym("slen")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("wrc"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ]
    ]
}

/// Part 10 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_sys_fd_read_bytes",
            vec![vec![sym("fdv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
                    vec![sym("max_n"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("nv")]]
                ],
                vec![sym("call-void"), "rt_w1s_chk_cap", vec![sym("if"), vec![sym("u<="), sym("fd"), 2], 1, 3]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">"), sym("fd"), 2147483647]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("max_n"), 0], vec![sym("u>"), sym("max_n"), 268435456]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("max_n"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", 16]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), 16, 8], 248]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, 0],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("max_n"), 4096],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                            vec![sym("r"), sym("i64"), -4]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("r"), -4],
                            vec![sym("set!"), sym("r"), vec![sym("call"), "rt_pal_read", sym("fd"), sym("sbuf"), sym("max_n")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("r"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("r")], 7], -8]],
                                vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("r")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("r"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                                        vec![sym("i64->ptr"), sym("sbuf")],
                                        sym("r")
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("max_n"), 4095], -4096]],
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("used_sb"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("hp-get")],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                    ]
                                ],
                                vec![
                                    sym("mlft"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                    vec![sym("u>"), sym("sz"), vec![sym("-"), sym("mlft"), sym("used_sb")]]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), vec![None]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("buf"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", sym("sz")]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("buf"), 0], vec![sym("u>"), sym("buf"), -4096]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("sz")],
                        vec![
                            sym("let"),
                            vec![vec![sym("r"), sym("i64"), -4]],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("r"), -4],
                                vec![sym("set!"), sym("r"), vec![sym("call"), "rt_pal_read", sym("fd"), sym("buf"), sym("max_n")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("r"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                    vec![sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("r")], 7], -8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("used_sb"),
                                                sym("i64"),
                                                vec![
                                                    sym("-"),
                                                    vec![sym("hp-get")],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("mlft"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("u>"), sym("used_sb"), sym("mlft")],
                                                vec![sym("u>"), vec![sym("+"), sym("sz"), sym("totb")], vec![sym("-"), sym("mlft"), sym("used_sb")]]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                vec![sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                                vec![sym("call-void"), "rt_sandbox_mem_err"],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("raw"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("raw")]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("r")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("r"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("raw"), 16]],
                                                vec![sym("i64->ptr"), sym("buf")],
                                                sym("r")
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                    vec![sym("call"), "rt_pal_munmap", sym("buf"), sym("sz")],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("raw"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_fd_write_bytes",
            vec![
                vec![sym("fdv"), sym("val")],
                vec![sym("buf"), sym("val")],
                vec![sym("offv"), sym("val")],
                vec![sym("lenv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fd"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("fdv")]],
                    vec![sym("off"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("offv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_val_to_raw_i64", sym("lenv")]]
                ],
                vec![sym("call-void"), "rt_w1s_chk_cap", vec![sym("if"), vec![sym("u<="), sym("fd"), 2], 1, 5]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym(">"), sym("fd"), 2147483647]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("buf")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]],
                        vec![sym("obj"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 2],
                        vec![sym("set!"), sym("obj"), vec![sym("-"), sym("w"), 2]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tg"), 5],
                            vec![
                                sym("let"),
                                vec![vec![sym("o5"), sym("i64"), vec![sym("-"), sym("w"), 5]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("o5")], 0], 248],
                                        248
                                    ],
                                    vec![sym("set!"), sym("obj"), sym("o5")],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                                ]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym(">"), sym("off"), sym("blen")],
                                vec![sym(">"), sym("n"), vec![sym("-"), sym("blen"), sym("off")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sent"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("sent"), sym("n")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("wrc"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_pal_write",
                                                sym("fd"),
                                                vec![sym("+"), vec![sym("+"), sym("obj"), 16], vec![sym("+"), sym("off"), sym("sent")]],
                                                vec![sym("-"), sym("n"), sym("sent")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("wrc"), -4], vec![sym("continue")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("wrc"), 0],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![sym("set!"), sym("sent"), vec![sym("+"), sym("sent"), sym("wrc")]]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_i64_to_val", sym("sent")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_mkdir",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("mkdirat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            493
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("rc"), 0], vec![sym("=="), sym("rc"), -17]],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 11 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: 7 routines.
// local
fn xa_air_rt_w1s_os_io_routines_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_sys_rename",
            vec![vec![sym("src"), sym("val")], vec![sym("dst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("src")],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("dst")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("renameat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 2], 16],
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 2], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("true")], vec![None]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_unlink",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 4],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("unlinkat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            0
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("true")], vec![None]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_readdir",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("tailcall"),
                        "rt_pal_dir_list",
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                    ]
                ],
                vec![sym("portable")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oflags"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 540672, 589824]
                    ],
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![
                            sym("sys"),
                            sym("openat"),
                            -100,
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16],
                            sym("oflags"),
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("buf_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                        vec![sym("acc"), sym("val"), vec![None]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                        0,
                        vec![sym("+"), sym("fd"), 1]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("nread"), sym("i64"), vec![sym("sys"), sym("getdents64"), sym("fd"), sym("buf_i"), 4096]]],
                            vec![sym("if"), vec![sym("=="), sym("nread"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("<="), sym("nread"), 0], vec![sym("break")]],
                            vec![
                                sym("let"),
                                vec![vec![sym("pos"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("nread")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("ent"), sym("i64"), vec![sym("+"), sym("buf_i"), sym("pos")]],
                                            vec![
                                                sym("b0"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ent")], 16]]
                                            ],
                                            vec![
                                                sym("b1"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ent")], 17]]
                                            ],
                                            vec![sym("reclen"), sym("i64"), vec![sym("or"), sym("b0"), vec![sym("shl"), sym("b1"), 8]]]
                                        ],
                                        vec![sym("if"), vec![sym("<="), sym("reclen"), 0], vec![sym("break")]],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("reclen")]],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("name_p"), sym("i64"), vec![sym("+"), sym("ent"), 19]],
                                                vec![
                                                    sym("c0"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 0]]
                                                ],
                                                vec![sym("skip"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("c0"), 46],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("c1"),
                                                            sym("i64"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 1]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("c1"), 0],
                                                        vec![sym("set!"), sym("skip"), 1],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("=="), sym("c1"), 46],
                                                                vec![
                                                                    sym("=="),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 2]],
                                                                    0
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("skip"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("skip"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_cstr", sym("name_p")]]],
                                                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("s"), sym("acc")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_close_gt2",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">"), sym("fd"), 2], vec![sym("sys-void"), sym("close"), sym("fd")]]
        ],
        vec![
            sym("routine"),
            "rt_w1s_exec_fail_p",
            vec![vec![sym("rc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("rc"), -2],
                    vec![sym("=="), sym("rc"), -13],
                    vec![sym("=="), sym("rc"), -8],
                    vec![sym("=="), sym("rc"), -20],
                    vec![sym("=="), sym("rc"), -40]
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("rc"), -36],
                    vec![sym("=="), sym("rc"), -21],
                    vec![sym("=="), sym("rc"), -7],
                    vec![sym("=="), sym("rc"), -26],
                    vec![sym("=="), sym("rc"), -5]
                ],
                vec![sym("ret"), 1]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_exec_fail_text",
            vec![vec![sym("buf"), sym("i64")], vec![sym("cap"), sym("i64")], vec![sym("cmd0"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("clen"), sym("i64"), 0],
                    vec![sym("has_slash"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("clen"), 4096],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd0")], sym("clen")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("break")]],
                        vec![sym("if"), vec![sym("=="), sym("c"), 47], vec![sym("set!"), sym("has_slash"), 1]]
                    ],
                    vec![sym("set!"), sym("clen"), vec![sym("+"), sym("clen"), 1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("pre"),
                            sym("i64"),
                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1s_sexec_pre"]], 2]
                        ],
                        vec![
                            sym("post"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("val->i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("has_slash"), 0],
                                        vec![sym("data"), "rt_d_w1s_sexec_post2"],
                                        vec![sym("data"), "rt_d_w1s_sexec_post"]
                                    ]
                                ],
                                2
                            ]
                        ],
                        vec![sym("prel"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pre")], 8]],
                        vec![sym("postl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("post")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym(">"),
                            vec![sym("+"), vec![sym("+"), sym("prel"), sym("clen")], vec![sym("+"), sym("postl"), 1]],
                            sym("cap")
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("buf")],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("pre"), 16]],
                        sym("prel")
                    ],
                    vec![sym("set!"), sym("n"), sym("prel")],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("n")]],
                        vec![sym("i64->ptr"), sym("cmd0")],
                        sym("clen")
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("clen")]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("n")]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("post"), 16]],
                        sym("postl")
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("postl")]],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("n")]],
                        0,
                        vec![sym("trunc"), sym("i8"), 10]
                    ],
                    vec![sym("ret"), vec![sym("+"), sym("n"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_exec_try_pfx",
            vec![
                vec![sym("pfx"), sym("val")],
                vec![sym("cmd_cstr"), sym("i64")],
                vec![sym("pbuf"), sym("i64")],
                vec![sym("av_ptr"), sym("i64")],
                vec![sym("envp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("po"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("pfx")], 2]],
                    vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("po")], 8]],
                    vec![sym("clen"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("!="),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd_cstr")], sym("clen")]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("clen"), vec![sym("+"), sym("clen"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), vec![sym("+"), sym("plen"), sym("clen"), 1], 512],
                    vec![sym("ret")]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("pbuf")],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("po"), 16]],
                    sym("plen")
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("pbuf"), sym("plen")]],
                    vec![sym("i64->ptr"), sym("cmd_cstr")],
                    vec![sym("+"), sym("clen"), 1]
                ],
                vec![sym("sys-void"), sym("execve"), sym("pbuf"), sym("av_ptr"), sym("envp")]
            ]
        ]
    ]
}

/// Part 12 of the xa-air-rt-w1s-os-io-routines Alien-S routine bundle: the argv builder shared by sys-exec and
/// proc-spawn, then the oversized `rt_b_sys_exec` factored via xa-air-rt-w1s-rt-b-sys-exec-form.
// local
fn xa_air_rt_w1s_os_io_routines_part_12() -> Val {
    cons(
        vec![
            sym("routine"),
            "rt_w1s_argv_build",
            vec![vec![sym("argv"), sym("val")], vec![sym("stk"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("argv")],
                    vec![sym("argc"), sym("i64"), 0],
                    vec![sym("tot"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("argc"), 1048576],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_argv_big"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("elem"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    8
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("elem")],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("+"),
                                    sym("tot"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("elem")], 2]],
                                        8
                                    ]
                                ],
                                1
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tot"), 16777216],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1s_argv_bytes"]],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("argc"), vec![sym("+"), sym("argc"), 1]],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                            16
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("buf"), sym("i64"), sym("stk")]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("argc"), 256],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hb"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_alloc", vec![sym("shl"), vec![sym("+"), sym("argc"), 1], 3]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("buf"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("hb")], 2], 16]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("c2"), sym("val"), sym("argv")], vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("argc")],
                            vec![
                                sym("storex"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("buf")],
                                sym("i"),
                                8,
                                0,
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("-"),
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                                8
                                            ]
                                        ],
                                        2
                                    ],
                                    16
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("c2"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                    16
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("buf")], sym("argc"), 8, 0, 0],
                    vec![sym("ret"), sym("buf")]
                ]
            ]
        ],
        vec![xa_air_rt_w1s_rt_b_sys_exec_form()]
    )
}

/// Assembles the os-io-routines Alien-S v2 routine bundle by appending its 12 decomposed parts.
pub fn xa_air_rt_w1s_os_io_routines() -> Val {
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
    )
}

/// Part 1 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 8 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_ux_sb_chk",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1s_chk_cap", 8]
        ],
        vec![
            sym("routine"),
            "rt_w1s_sb_fits",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("ret"), 1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("used_sb"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![sym("hp-get")],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                        ]
                    ],
                    vec![
                        sym("mlft"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("used_sb"), sym("mlft")],
                            vec![sym("u>"), sym("need"), vec![sym("-"), sym("mlft"), sym("used_sb")]]
                        ],
                        0,
                        1
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ux_lock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ux_fd_lock"]]],
                    vec![
                        sym("lkp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                        vec![sym("if"), sym("ok"), vec![sym("break")]]
                    ],
                    vec![sym("spin-hint")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("lkp"),
                    0,
                    vec![sym("or"), vec![sym("load"), sym("i64"), sym("lkp"), 0], 16]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ux_unlock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lkp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("lkp"),
                    0,
                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("lkp"), 0], -17]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ux_fd_lock"]],
                    0,
                    0
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ux_fd_publish",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("fd"), 0], vec![sym("u>="), sym("fd"), 4096]],
                vec![
                    sym("progn"),
                    vec![sym("if"), vec![sym(">="), sym("fd"), 0], vec![sym("sys-void"), sym("close"), sym("fd")]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("call-void"), "rt_w1s_ux_lock"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("gp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ux_fd_generation"]]],
                    vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), sym("gp"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("gen"), 281474976710655],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w1s_ux_unlock"],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("set!"), sym("gen"), vec![sym("+"), sym("gen"), 1]],
                vec![sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                vec![
                    sym("let"),
                    vec![vec![sym("handle"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("gen"), 12], sym("fd")]]],
                    vec![
                        sym("storex"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_unix_fd_tab"]],
                        sym("fd"),
                        8,
                        0,
                        sym("handle")
                    ],
                    vec![sym("call-void"), "rt_w1s_ux_unlock"],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("handle"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ux_fd_get",
            vec![vec![sym("handle_i"), sym("i64")], vec![sym("remove_p"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("handle_i"), 4096], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![vec![sym("fd"), sym("i64"), vec![sym("and"), sym("handle_i"), 4095]]],
                vec![sym("call-void"), "rt_w1s_ux_lock"],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tab"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_unix_fd_tab"]]],
                        vec![sym("cur"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("tab"), sym("fd"), 8, 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cur"), sym("handle_i")],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), -1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("remove_p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("storex"), sym("i64"), sym("tab"), sym("fd"), 8, 0, 0],
                            vec![sym("call-void"), "rt_w1s_ux_unlock"],
                            vec![sym("ret"), sym("fd")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("dupfd"), sym("i64"), vec![sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                            vec![sym("call-void"), "rt_w1s_ux_unlock"],
                            vec![sym("ret"), sym("dupfd")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_fill_sockaddr",
            vec![vec![sym("addr"), sym("i64")], vec![sym("path"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("memset"), vec![sym("i64->ptr"), sym("addr")], 0, 112],
            vec![
                sym("store"),
                sym("i16"),
                vec![sym("i64->ptr"), sym("addr")],
                0,
                vec![sym("trunc"), sym("i16"), 1]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("po"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("po")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("slen"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("addr"), 2]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("po"), 16]],
                        sym("slen")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_now_ns",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![sym("sys"), sym("clock_gettime"), 1, vec![sym("ptr->i64"), sym("ts")]]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                vec![
                    sym("ret"),
                    vec![
                        sym("+"),
                        vec![sym("*"), vec![sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                        vec![sym("load"), sym("i64"), sym("ts"), 8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_ppoll_fd",
            vec![vec![sym("fd"), sym("i64")], vec![sym("events"), sym("i64")], vec![sym("tmo_ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), sym("events")]],
                vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("tmo_ns"), 1000000000]],
                vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("srem"), sym("tmo_ns"), 1000000000]],
                vec![
                    sym("ret"),
                    vec![
                        sym("sys"),
                        sym("ppoll"),
                        vec![sym("ptr->i64"), sym("pfd")],
                        1,
                        vec![sym("ptr->i64"), sym("ts")],
                        0,
                        8
                    ]
                ]
            ]
        ]
    ]
}

/// Part 2 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_unix_listen",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("path")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("slen"), 1], vec![sym(">"), sym("slen"), 107]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    vec![
                        sym("let"),
                        vec![vec![sym("sfd"), sym("i64"), vec![sym("sys"), sym("socket"), 1, 524289, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("sfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("sfd"), 4096],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 112]]],
                                vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                                vec![
                                    sym("path_cstr"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("sys"), sym("bind"), sym("sfd"), sym("sa"), 110], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1, sym("st")], 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                                    vec![sym("ino"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                                    vec![sym("dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 49152],
                                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), vec![sym("sys"), sym("fchmodat"), -100, sym("path_cstr"), 384, 0], 0],
                                        vec![sym("<"), vec![sym("sys"), sym("listen"), sym("sfd"), 16], 0]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("call"), "rt_w1s_stat_path", sym("path_cstr"), 1, sym("st")], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("cur_mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                                                    vec![sym("cur_ino"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                                                    vec![sym("cur_dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), vec![sym("and"), sym("cur_mode"), 61440], 49152],
                                                        vec![sym("=="), sym("cur_ino"), sym("ino")],
                                                        vec![sym("=="), sym("cur_dev"), sym("dev")]
                                                    ],
                                                    vec![sym("sys-void"), sym("unlinkat"), -100, sym("path_cstr"), 0]
                                                ]
                                            ]
                                        ],
                                        vec![sym("sys-void"), sym("close"), sym("sfd")],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pub"), sym("val"), vec![sym("call"), "rt_w1s_ux_fd_publish", sym("sfd")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("val->i64"), sym("pub")], 7],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pc2"),
                                                    sym("i64"),
                                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("call"), "rt_w1s_stat_path", sym("pc2"), 1, sym("st")], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("cur_mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                                                        vec![sym("cur_ino"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                                                        vec![sym("cur_dev"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("and"), sym("cur_mode"), 61440], 49152],
                                                            vec![sym("=="), sym("cur_ino"), sym("ino")],
                                                            vec![sym("=="), sym("cur_dev"), sym("dev")]
                                                        ],
                                                        vec![sym("sys-void"), sym("unlinkat"), -100, sym("pc2"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), sym("pub")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_connect",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("path")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("slen"), 1], vec![sym(">"), sym("slen"), 107]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    vec![
                        sym("let"),
                        vec![vec![sym("sfd"), sym("i64"), vec![sym("sys"), sym("socket"), 1, 524289, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("sfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("sfd"), 4096],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sa"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 112]]],
                                vec![sym("rc"), sym("i64"), -4]
                            ],
                            vec![sym("call-void"), "rt_w1s_fill_sockaddr", sym("sa"), sym("path")],
                            vec![
                                sym("while"),
                                vec![sym("=="), sym("rc"), -4],
                                vec![sym("set!"), sym("rc"), vec![sym("sys"), sym("connect"), sym("sfd"), sym("sa"), 110]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("sfd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("tailcall"), "rt_w1s_ux_fd_publish", sym("sfd")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_accept",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![sym("call-void"), "rt_w1s_helper_reap", 100],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lfd"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("lfd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("cfd"), sym("i64"), -4]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("cfd"), -4],
                            vec![sym("set!"), sym("cfd"), vec![sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]
                        ],
                        vec![sym("sys-void"), sym("close"), sym("lfd")],
                        vec![sym("if"), vec![sym("<"), sym("cfd"), 0], vec![sym("ret"), vec![None]]],
                        vec![sym("tailcall"), "rt_w1s_ux_fd_publish", sym("cfd")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 3 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_ux_read_line_impl",
            vec![vec![sym("h"), sym("val")], vec![sym("max_b"), sym("i64")], vec![sym("tmo_ms"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("fd"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("deadline"), sym("i64"), -1]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                            0,
                            vec![sym("+"), sym("fd"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("tmo_ms"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("now"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                                    vec![sym("add-ovf"), sym("now"), vec![sym("*"), sym("tmo_ms"), 1000000]],
                                    vec![
                                        sym("if"),
                                        sym("ovf"),
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                            vec![sym("sys-void"), sym("close"), sym("fd")],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("deadline"), sym("dl")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cap"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym(">="), sym("tmo_ms"), 0], vec![sym("+"), sym("max_b"), 1], sym("max_b")]
                                ],
                                vec![sym("buf"), sym("i64"), 0],
                                vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), 0],
                                    vec![sym("got"), sym("i64"), 0],
                                    vec![sym("failed"), sym("i64"), 0],
                                    vec![sym("peek_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                                    vec![sym("pflags"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("deadline"), 0], 66, 2]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("deadline"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("left"), 0],
                                                vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("n"), sym("cap")],
                                        vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rem_cap"), sym("i64"), vec![sym("-"), sym("cap"), sym("n")]],
                                            vec![
                                                sym("want"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym(">"), sym("rem_cap"), 4096], 4096, sym("rem_cap")]
                                            ],
                                            vec![
                                                sym("rc"),
                                                sym("i64"),
                                                vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("peek_buf"), sym("want"), sym("pflags"), 0, 0]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym(">="), sym("deadline"), 0], vec![sym("=="), sym("rc"), -11]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<="), sym("left"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("prc"), sym("i64"), vec![sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1, sym("left")]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("=="), sym("prc"), -4], vec![sym(">"), sym("prc"), 0]],
                                                        vec![sym("continue")]
                                                    ],
                                                    vec![sym("set!"), sym("failed"), 1],
                                                    vec![sym("break")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("rc"), 0],
                                            vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("rc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("if"), vec![sym(">="), sym("deadline"), 0], vec![sym("set!"), sym("failed"), 1]],
                                                vec![sym("break")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("j"), sym("i64"), 0], vec![sym("found_nl"), sym("i64"), 0]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("j"), sym("rc")],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("peek_buf")], sym("j")]
                                                        ],
                                                        10
                                                    ],
                                                    vec![sym("progn"), vec![sym("set!"), sym("found_nl"), 1], vec![sym("break")]]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("consume"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym("!="), sym("found_nl"), 0], vec![sym("+"), sym("j"), 1], sym("rc")]
                                                    ],
                                                    vec![sym("cflags"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("deadline"), 0], 64, 0]],
                                                    vec![sym("off"), sym("i64"), 0],
                                                    vec![sym("c_err"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), sym("buf"), 0],
                                                        vec![sym(">"), vec![sym("+"), sym("n"), sym("consume")], 4096]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("call"), "rt_w1s_sb_fits", sym("cap")], 0],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                                vec![sym("call-void"), "rt_sandbox_mem_err"],
                                                                vec![sym("ret"), vec![None]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("mb"), sym("i64"), vec![sym("call"), "rt_w1s_mmap_anon", sym("cap"), 0]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<="), sym("mb"), 0],
                                                                vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                                            ],
                                                            vec![sym("set!"), sym("buf"), sym("mb")],
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")],
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("cap")],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("ci"), sym("i64"), 0]],
                                                                vec![
                                                                    sym("while"),
                                                                    vec![sym("<"), sym("ci"), sym("n")],
                                                                    vec![
                                                                        sym("store"),
                                                                        sym("i8"),
                                                                        vec![sym("i64->ptr"), sym("buf")],
                                                                        sym("ci"),
                                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sbuf")], sym("ci")]
                                                                    ],
                                                                    vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("dst"),
                                                            sym("i64"),
                                                            vec![sym("if"), vec![sym("!="), sym("buf"), 0], sym("buf"), sym("sbuf")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("off"), sym("consume")],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("crc"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("sys"),
                                                                        sym("recvfrom"),
                                                                        sym("fd"),
                                                                        vec![sym("+"), vec![sym("+"), sym("dst"), sym("n")], sym("off")],
                                                                        vec![sym("-"), sym("consume"), sym("off")],
                                                                        sym("cflags"),
                                                                        0,
                                                                        0
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("crc"), -4],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym(">="), sym("deadline"), 0],
                                                                            vec![sym("<="), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]], 0]
                                                                        ],
                                                                        vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]
                                                                    ],
                                                                    vec![sym("continue")]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("and"), vec![sym(">="), sym("deadline"), 0], vec![sym("=="), sym("crc"), -11]],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]]]],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("<="), sym("left"), 0],
                                                                        vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]
                                                                    ],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("prc"), sym("i64"), vec![sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 1, sym("left")]]],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("or"), vec![sym("=="), sym("prc"), -4], vec![sym(">"), sym("prc"), 0]],
                                                                            vec![sym("continue")]
                                                                        ],
                                                                        vec![sym("set!"), sym("c_err"), 1],
                                                                        vec![sym("break")]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("<="), sym("crc"), 0],
                                                                vec![sym("progn"), vec![sym("set!"), sym("c_err"), 1], vec![sym("break")]]
                                                            ],
                                                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("crc")]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("c_err"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                                ],
                                                vec![sym("set!"), sym("got"), 1],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("found_nl"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("j")]],
                                                        vec![sym("break")]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), sym("consume")]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("!="), sym("failed"), 0], vec![sym("=="), sym("got"), 0]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("buf"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                            ]
                                        ],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("src"),
                                            sym("i64"),
                                            vec![sym("if"), vec![sym("!="), sym("buf"), 0], sym("buf"), sym("sbuf")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">"), sym("n"), 0],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("src")], vec![sym("-"), sym("n"), 1]]
                                                ],
                                                13
                                            ]
                                        ],
                                        vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("buf"), 0],
                                            vec![sym(">"), sym("n"), 0],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1s_sb_fits",
                                                    vec![sym("+"), sym("cap"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]]
                                                ],
                                                0
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                            vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                            vec![sym("call-void"), "rt_sandbox_mem_err"],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("src"), sym("n")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("buf"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                            ]
                                        ],
                                        vec![sym("ret"), sym("s")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 4 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 7 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_unix_read_line",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), 16777216, -1]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_read_line_bounded",
            vec![
                vec![sym("h"), sym("val")],
                vec![sym("max_bytes"), sym("val")],
                vec![sym("timeout_ms"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![
                    vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("max_bytes")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mb"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
                        vec![sym("tm"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("mb"), 1],
                            vec![sym(">"), sym("mb"), 16777216],
                            vec![sym("<"), sym("tm"), 1],
                            vec![sym(">"), sym("tm"), 60000]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("tailcall"), "rt_w1s_ux_read_line_impl", sym("h"), sym("mb"), sym("tm")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_write",
            vec![vec![sym("h"), sym("val")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![
                    vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("fd"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("so"), sym("i64"), vec![sym("-"), sym("sw"), 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]],
                            vec![sym("p"), sym("i64"), vec![sym("+"), sym("so"), 16]],
                            vec![sym("rem"), sym("i64"), sym("slen")],
                            vec![sym("ok"), sym("i64"), 1]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("rem"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16384, 0, 0]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("rc"), 0],
                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("rc")]],
                                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rc")]]
                            ]
                        ],
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], vec![sym("true")], vec![None]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_write_bounded",
            vec![vec![sym("h"), sym("val")], vec![sym("s"), sym("val")], vec![sym("timeout_ms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![
                    vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tm"), sym("i64"), vec![sym("sar"), sym("tw"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("tm"), 1], vec![sym(">"), sym("tm"), 60000]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("now"), 0],
                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("deadline"), sym("i64"), 0]],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                                    vec![sym("add-ovf"), sym("now"), vec![sym("*"), sym("tm"), 1000000]],
                                    vec![
                                        sym("if"),
                                        sym("ovf"),
                                        vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![sym("set!"), sym("deadline"), sym("dl")]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("so"), sym("i64"), vec![sym("-"), sym("sw"), 2]],
                                        vec![sym("rem"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]],
                                        vec![sym("p"), sym("i64"), vec![sym("+"), sym("so"), 16]],
                                        vec![sym("ok"), sym("i64"), 1]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym(">"), sym("rem"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("left"), 0],
                                                vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("rc"),
                                                    sym("i64"),
                                                    vec![sym("sys"), sym("sendto"), sym("fd"), sym("p"), sym("rem"), 16448, 0, 0]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("rc"), -11],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("left"), sym("i64"), vec![sym("-"), sym("deadline"), vec![sym("call"), "rt_w1s_now_ns"]]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("<="), sym("left"), 0],
                                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("prc"), sym("i64"), vec![sym("call"), "rt_w1s_ppoll_fd", sym("fd"), 4, sym("left")]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("or"), vec![sym("=="), sym("prc"), -4], vec![sym(">"), sym("prc"), 0]],
                                                            vec![sym("continue")]
                                                        ],
                                                        vec![sym("set!"), sym("ok"), 0],
                                                        vec![sym("break")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("rc"), 0],
                                                vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                            ],
                                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("rc")]],
                                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), sym("rc")]]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], vec![sym("true")], vec![None]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_unix_close",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_ux_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("fd"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1s_ux_fd_get", vec![sym("sar"), sym("hw"), 3], 1]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                    vec![sym("sys-void"), sym("close"), sym("fd")],
                    vec![sym("ret"), vec![sym("true")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_sb_chk",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_sb_cap_err"]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_unmap",
            vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("fd1"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">"), sym("base"), 0], vec![sym(">"), sym("sz"), 0]],
                vec![sym("sys-void"), sym("munmap"), sym("base"), sym("sz")]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("fd1"), 0],
                vec![sym("sys-void"), sym("close"), vec![sym("-"), sym("fd1"), 1]]
            ]
        ]
    ]
}

/// Part 5 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 2 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_shm_peer_dead",
            vec![vec![sym("fd1"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("fd1"), 0], vec![sym("ret"), 0]],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("flock"), vec![sym("-"), sym("fd1"), 1], 5]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("rc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("flock"), vec![sym("-"), sym("fd1"), 1], 8],
                                vec![sym("ret"), 1]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_release",
            vec![vec![sym("idx"), sym("i64")], vec![sym("poison"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1s_ux_lock"],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "rt_shm_tab"], vec![sym("shl"), sym("idx"), 6]]
                        ]
                    ],
                    vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("st"), 1], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                            vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                            vec![sym("fd1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 48]]
                        ],
                        vec![sym("memset"), sym("sp"), 0, 64],
                        vec![sym("call-void"), "rt_w1s_ux_unlock"],
                        vec![sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("sp"),
                            24,
                            vec![sym("if"), vec![sym("!="), sym("poison"), 0], 4, 0]
                        ],
                        vec![sym("call-void"), "rt_w1s_ux_unlock"]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 1 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_shm_ring_attach",
            vec![vec![sym("path"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_shm_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("path")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("slen"), 1], vec![sym("ret"), vec![None]]],
                    vec![sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
                    vec![
                        sym("impl"),
                        vec![sym("apple"), vec![sym("ret"), vec![None]]],
                        vec![
                            sym("portable"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("oflags"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 655362, 557058]
                                    ],
                                    vec![
                                        sym("p_cstr"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("path")], 2], 16]
                                    ],
                                    vec![sym("fd"), sym("i64"), -4]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), sym("fd"), -4],
                                    vec![sym("set!"), sym("fd"), vec![sym("sys"), sym("openat"), -100, sym("p_cstr"), sym("oflags"), 0]]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("ret"), vec![None]]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("stb"), sym("ptr"), vec![sym("alloca"), 48]],
                                        vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("stb")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("src"), 0],
                                        vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("stb"), 0]],
                                            vec![sym("fsize"), sym("i64"), vec![sym("load"), sym("i64"), sym("stb"), 8]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("!="), vec![sym("and"), sym("mode"), 61440], 32768],
                                                vec![sym("<"), sym("fsize"), 65536],
                                                vec![sym(">"), sym("fsize"), 268435456]
                                            ],
                                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("base"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("fsize"), 3, 1, sym("fd"), 0]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<="), sym("base"), 0], vec![sym("u>"), sym("base"), -4096]],
                                                vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), vec![None]]]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]],
                                                    vec![
                                                        sym("m_lo"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 0]]
                                                    ],
                                                    vec![
                                                        sym("m_hi"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 4]]
                                                    ],
                                                    vec![
                                                        sym("ver"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 8]]
                                                    ],
                                                    vec![
                                                        sym("hflags"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 12]]
                                                    ],
                                                    vec![
                                                        sym("req_off"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 16]]
                                                    ],
                                                    vec![
                                                        sym("req_cap"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 20]]
                                                    ],
                                                    vec![
                                                        sym("resp_off"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 24]]
                                                    ],
                                                    vec![
                                                        sym("resp_cap"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 28]]
                                                    ],
                                                    vec![
                                                        sym("rq_seq"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 32]]
                                                    ],
                                                    vec![
                                                        sym("rs_seq"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                                    ],
                                                    vec![sym("req_end"), sym("i64"), vec![sym("+"), sym("req_off"), sym("req_cap")]],
                                                    vec![sym("resp_end"), sym("i64"), vec![sym("+"), sym("resp_off"), sym("resp_cap")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("!="), sym("m_lo"), 1313620312],
                                                        vec![sym("!="), sym("m_hi"), 827148371],
                                                        vec![sym("!="), sym("ver"), 2],
                                                        vec![sym("!="), vec![sym("and"), sym("hflags"), 1], 0],
                                                        vec![sym("!="), sym("rs_seq"), sym("rq_seq")],
                                                        vec![sym("u>"), sym("rq_seq"), 2147483647],
                                                        vec![sym("<"), sym("req_off"), 64],
                                                        vec![sym("!="), vec![sym("and"), sym("req_off"), 63], 0],
                                                        vec![sym("<"), sym("req_cap"), 4096],
                                                        vec![sym(">"), sym("req_end"), sym("fsize")],
                                                        vec![sym("<"), sym("resp_off"), 64],
                                                        vec![sym("!="), vec![sym("and"), sym("resp_off"), 63], 0],
                                                        vec![sym("<"), sym("resp_cap"), 4096],
                                                        vec![sym(">"), sym("resp_end"), sym("fsize")],
                                                        vec![
                                                            sym("and"),
                                                            vec![sym(">"), sym("req_end"), sym("resp_off")],
                                                            vec![sym(">"), sym("resp_end"), sym("req_off")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("sys-void"), sym("munmap"), sym("base"), sym("fsize")],
                                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                                        vec![sym("ret"), vec![None]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fd1"), sym("i64"), 0]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), sym("hflags"), 2], 0],
                                                        vec![sym("set!"), sym("fd1"), vec![sym("+"), sym("fd"), 1]],
                                                        vec![sym("sys-void"), sym("close"), sym("fd")]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                            vec![sym("ret"), vec![None]]
                                                        ]
                                                    ],
                                                    vec![sym("call-void"), "rt_w1s_ux_lock"],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_shm_tab"]],
                                                            vec![sym("idx"), sym("i64"), -1],
                                                            vec![sym("i"), sym("i64"), 0]
                                                        ],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("<"), sym("i"), 32],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("ep"),
                                                                        sym("ptr"),
                                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 6]]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 0], 0],
                                                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 24], 0]
                                                                    ],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("idx"), sym("i")], vec![sym("break")]]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), sym("idx"), 0],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("call-void"), "rt_w1s_ux_unlock"],
                                                                vec![sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                                vec![sym("ret"), vec![None]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("gp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_shm_generation"]]],
                                                                vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), sym("gp"), 0]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>="), sym("gen"), 18014398509481983],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("call-void"), "rt_w1s_ux_unlock"],
                                                                    vec![sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("fsize"), sym("fd1")],
                                                                    vec![sym("ret"), vec![None]]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("gen"), vec![sym("+"), sym("gen"), 1]],
                                                            vec![sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![sym("handle"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("gen"), 5], sym("idx")]],
                                                                    vec![
                                                                        sym("sp"),
                                                                        sym("ptr"),
                                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("idx"), 6]]]
                                                                    ]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 0, sym("handle")],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 8, sym("base")],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 16, sym("fsize")],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 24, 0],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("sp"),
                                                                    32,
                                                                    vec![sym("or"), sym("req_off"), vec![sym("shl"), sym("req_cap"), 32]]
                                                                ],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("sp"),
                                                                    40,
                                                                    vec![sym("or"), sym("resp_off"), vec![sym("shl"), sym("resp_cap"), 32]]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 48, sym("fd1")],
                                                                vec![sym("store"), sym("i64"), sym("sp"), 56, 0],
                                                                vec![sym("call-void"), "rt_w1s_ux_unlock"],
                                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("handle"), 3]]]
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
}

/// Part 7 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 4 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_shm_classify",
            vec![vec![sym("bp"), sym("ptr")], vec![sym("want"), sym("i64")], vec![sym("rs"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("rs"), 2147483647], sym("want")],
                vec![sym("ret"), 1]
            ],
            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rs"), 2147483648], 0], vec![sym("ret"), 2]],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 12]], 1],
                    0
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]],
                            2147483647
                        ],
                        sym("want")
                    ],
                    vec![sym("ret"), 1],
                    vec![sym("ret"), 2]
                ]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_deadline",
            vec![vec![sym("tmo"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("tmo"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                vec![sym("if"), vec![sym("<"), sym("now"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                    vec![sym("add-ovf"), sym("now"), vec![sym("*"), sym("tmo"), 1000000]],
                    vec![sym("ret"), vec![sym("if"), sym("ovf"), 9223372036854775807, sym("dl")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_call_begin",
            vec![vec![sym("h"), sym("val")], vec![sym("req"), sym("val")], vec![sym("timeout_ms"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("call-void"), "rt_w1s_shm_sb_chk"],
            vec![
                sym("let"),
                vec![
                    vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]],
                    vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("req")]],
                    vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("timeout_ms")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("rw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                        vec![sym("tmo"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
                        vec![sym("ro"), sym("i64"), vec![sym("-"), sym("rw"), 2]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("hi"), 32],
                            vec![sym("<"), sym("tmo"), 0],
                            vec![sym(">"), sym("tmo"), 3600000]
                        ],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("idx"), sym("i64"), vec![sym("and"), sym("hi"), 31]],
                            vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ro")], 8]],
                            vec![sym("base"), sym("i64"), 0],
                            vec![sym("reqw"), sym("i64"), 0]
                        ],
                        vec![sym("call-void"), "rt_w1s_ux_lock"],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("sym-addr"), "rt_shm_tab"], vec![sym("shl"), sym("idx"), 6]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 24], 0]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), -1]]
                            ],
                            vec![sym("set!"), sym("reqw"), vec![sym("load"), sym("i64"), sym("sp"), 32]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("rlen"), vec![sym("shr"), sym("reqw"), 32]],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), -1]]
                            ],
                            vec![sym("store"), sym("i64"), sym("sp"), 24, 2],
                            vec![sym("set!"), sym("base"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                            vec![sym("call-void"), "rt_w1s_ux_unlock"],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]],
                                    vec![
                                        sym("cur_req"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 32]]
                                    ],
                                    vec![
                                        sym("rs"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 12]], 1],
                                            0
                                        ],
                                        vec![sym("u>"), sym("cur_req"), 2147483647],
                                        vec![sym("!="), sym("rs"), sym("cur_req")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1],
                                        vec![sym("ret"), -1]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("rlen"), 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("and"), sym("reqw"), 4294967295]]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("ro"), 16]],
                                        sym("rlen")
                                    ]
                                ],
                                vec![sym("store-rel"), sym("i32"), sym("bp"), 36, vec![sym("trunc"), sym("i32"), sym("rlen")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("new_req"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("cur_req"), 1], 2147483647]]],
                                    vec![sym("store"), sym("i64"), sym("sp"), 56, sym("new_req")],
                                    vec![sym("store-rel"), sym("i32"), sym("bp"), 32, vec![sym("trunc"), sym("i32"), sym("new_req")]],
                                    vec![sym("fence")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 40]], 0],
                                        vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("base"), 32], 1, 1, 0, 0, 0]
                                    ],
                                    vec![sym("ret"), sym("idx")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1s_shm_call_wait",
            vec![
                vec![sym("idx"), sym("i64")],
                vec![sym("spin_iters"), sym("i64")],
                vec![sym("deadline_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "rt_shm_tab"], vec![sym("shl"), sym("idx"), 6]]
                        ]
                    ],
                    vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                    vec![sym("fd1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 48]],
                    vec![sym("want"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 56]],
                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![
                        sym("fast_lim"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">="), sym("deadline_ns"), 0], vec![sym(">"), sym("spin_iters"), 1024]],
                            1024,
                            sym("spin_iters")
                        ]
                    ],
                    vec![sym("spin"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("spin"), sym("fast_lim")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("s0"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1s_shm_classify",
                                    sym("bp"),
                                    sym("want"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("s0"), 0], vec![sym("ret"), sym("s0")]]
                    ],
                    vec![sym("spin-hint")],
                    vec![sym("set!"), sym("spin"), vec![sym("+"), sym("spin"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("s1"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_w1s_shm_classify",
                                sym("bp"),
                                sym("want"),
                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("!="), sym("s1"), 0], vec![sym("<"), sym("deadline_ns"), 0]],
                        vec![sym("ret"), sym("s1")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("spin_iters"), 4000],
                    vec![
                        sym("let"),
                        vec![vec![sym("t0"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("t0"), 0],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("t0"), sym("deadline_ns")],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("call"),
                                        "rt_w1s_shm_classify",
                                        sym("bp"),
                                        sym("want"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                    ]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("spin_dl"), sym("i64")], vec![sym("ovf"), sym("b1")]],
                                    vec![sym("add-ovf"), sym("t0"), 4000000],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("cap_dl"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), sym("ovf"), vec![sym(">="), sym("spin_dl"), sym("deadline_ns")]],
                                                    sym("deadline_ns"),
                                                    sym("spin_dl")
                                                ]
                                            ],
                                            vec![sym("keep"), sym("i64"), 1]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), sym("keep"), 1],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k"), sym("i64"), 0]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("k"), 1024],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("sk"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("call"),
                                                                    "rt_w1s_shm_classify",
                                                                    sym("bp"),
                                                                    sym("want"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("if"), vec![sym("!="), sym("sk"), 0], vec![sym("ret"), sym("sk")]]
                                                    ],
                                                    vec![sym("spin-hint")],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("tn"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("tn"), 0],
                                                    vec![sym("set!"), sym("keep"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">="), sym("tn"), sym("deadline_ns")],
                                                        vec![
                                                            sym("ret"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_w1s_shm_classify",
                                                                sym("bp"),
                                                                sym("want"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                                            ]
                                                        ],
                                                        vec![sym("if"), vec![sym(">="), sym("tn"), sym("cap_dl")], vec![sym("set!"), sym("keep"), 0]]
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
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![sym("store-rel"), sym("i32"), sym("bp"), 52, vec![sym("trunc"), sym("i32"), 1]],
                    vec![sym("fence")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("rs"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                            ],
                            vec![
                                sym("s2"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1s_shm_classify", sym("bp"), sym("want"), sym("rs")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("s2"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i32"), sym("bp"), 52, vec![sym("trunc"), sym("i32"), 0]],
                                vec![sym("ret"), sym("s2")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("deadline_ns")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i32"), sym("bp"), 52, vec![sym("trunc"), sym("i32"), 0]],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("call"),
                                            "rt_w1s_shm_classify",
                                            sym("bp"),
                                            sym("want"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("slice"), sym("i64"), vec![sym("-"), sym("deadline_ns"), sym("now")]]],
                                vec![sym("if"), vec![sym(">"), sym("slice"), 100000000], vec![sym("set!"), sym("slice"), 100000000]],
                                vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("slice"), 1000000000]],
                                vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("srem"), sym("slice"), 1000000000]],
                                vec![
                                    sym("sys-void"),
                                    sym("futex"),
                                    vec![sym("+"), sym("base"), 44],
                                    0,
                                    sym("rs"),
                                    vec![sym("ptr->i64"), sym("ts")],
                                    0,
                                    0
                                ],
                                vec![sym("store-rel"), sym("i32"), sym("bp"), 52, vec![sym("trunc"), sym("i32"), 0]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("s3"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_w1s_shm_classify",
                                                sym("bp"),
                                                sym("want"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("s3"), 0], vec![sym("ret"), sym("s3")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("call"), "rt_w1s_shm_peer_dead", sym("fd1")], 0],
                                    vec![sym("ret"), 3]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 8 of the xa-air-rt-w1s-unix-routines Alien-S routine bundle: 3 routines.
// local
fn xa_air_rt_w1s_unix_routines_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1s_shm_call_finish",
            vec![vec![sym("hi"), sym("i64")], vec![sym("idx"), sym("i64")], vec![sym("st"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("st"), 1],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ent"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "rt_shm_tab"], vec![sym("shl"), sym("idx"), 6]]
                    ],
                    vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 8]],
                    vec![sym("want"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 56]],
                    vec![sym("respw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 40]],
                    vec![
                        sym("rlen"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i32"), vec![sym("i64->ptr"), sym("base")], 48]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("rlen"), vec![sym("shr"), sym("respw"), 32]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w1s_shm_release", sym("idx"), 1],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0],
                vec![sym("if"), vec![sym("=="), sym("rlen"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("rlen"), 67108864],
                                vec![sym("call"), "rt_w1s_str_alloc_large", sym("rlen"), 0],
                                vec![sym("call"), "rt_str_alloc", sym("rlen")]
                            ]
                        ],
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("ent")]],
                        vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]]
                    ],
                    vec![sym("call-void"), "rt_w1s_ux_lock"],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("hi")],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 24], 0]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 32]],
                                sym("want")
                            ],
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("bp"), 44]],
                                    2147483647
                                ],
                                sym("want")
                            ]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("store"), sym("i64"), sym("sp"), 24, 2],
                    vec![sym("call-void"), "rt_w1s_ux_unlock"],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("and"), sym("respw"), 4294967295]]],
                        sym("rlen")
                    ],
                    vec![sym("call-void"), "rt_w1s_shm_release", sym("idx"), 0],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_shm_ring_call",
            vec![vec![sym("h"), sym("val")], vec![sym("req"), sym("val")], vec![sym("timeout_ms"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("idx"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1s_shm_call_begin", sym("h"), sym("req"), sym("timeout_ms")]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("idx"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("st"), sym("i64"), vec![sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 256, -1]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("st"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("tmo"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("timeout_ms")], 3]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("tmo"), 0],
                                vec![sym("set!"), sym("st"), vec![sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 3744, -1]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("dl"), sym("i64"), vec![sym("call"), "rt_w1s_shm_deadline", sym("tmo")]]],
                                    vec![sym("set!"), sym("st"), vec![sym("call"), "rt_w1s_shm_call_wait", sym("idx"), 4000, sym("dl")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1s_shm_call_finish",
                        vec![sym("sar"), vec![sym("val->i64"), sym("h")], 3],
                        sym("idx"),
                        sym("st")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_shm_ring_close",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_shm_sb_chk"],
            vec![
                sym("let"),
                vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("hw"), 3]]],
                    vec![sym("if"), vec![sym("<"), sym("hi"), 32], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("idx"), sym("i64"), vec![sym("and"), sym("hi"), 31]]],
                        vec![sym("call-void"), "rt_w1s_ux_lock"],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("sym-addr"), "rt_shm_tab"], vec![sym("shl"), sym("idx"), 6]]
                                    ]
                                ],
                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                vec![sym("st"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("cur"), sym("hi")],
                                    vec![sym("!="), vec![sym("and"), sym("st"), 1], 0]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_ux_unlock"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("st"), 2], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("sp"), 0, 0],
                                    vec![sym("store"), sym("i64"), sym("sp"), 24, vec![sym("or"), sym("st"), 1]],
                                    vec![sym("call-void"), "rt_w1s_ux_unlock"],
                                    vec![sym("ret"), vec![sym("true")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                        vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                        vec![sym("fd1"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 48]]
                                    ],
                                    vec![sym("memset"), sym("sp"), 0, 64],
                                    vec![sym("call-void"), "rt_w1s_ux_unlock"],
                                    vec![sym("call-void"), "rt_w1s_shm_unmap", sym("base"), sym("sz"), sym("fd1")],
                                    vec![sym("ret"), vec![sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Assembles the unix-routines Alien-S v2 routine bundle by appending its 8 decomposed parts.
pub fn xa_air_rt_w1s_unix_routines() -> Val {
    append(
        xa_air_rt_w1s_unix_routines_part_01(),
        xa_air_rt_w1s_unix_routines_part_02(),
        xa_air_rt_w1s_unix_routines_part_03(),
        xa_air_rt_w1s_unix_routines_part_04(),
        xa_air_rt_w1s_unix_routines_part_05(),
        xa_air_rt_w1s_unix_routines_part_06(),
        xa_air_rt_w1s_unix_routines_part_07(),
        xa_air_rt_w1s_unix_routines_part_08()
    )
}

