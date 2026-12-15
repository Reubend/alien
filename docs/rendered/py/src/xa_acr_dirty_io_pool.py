# [Alien pure view (python) | 33 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit off-heap copy, detach, and free helpers.
# local
def xa_acr_dio_pool_buffers():
    return [
        [
            sym("routine"),
            "rt_acr_dio_memcpy",
            [[sym("dst"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("n")]
        ],
        [
            sym("routine"),
            "rt_acr_dio_detach_cstr",
            [[sym("src"), sym("i64")], [sym("slen"), sym("i64")], [sym("stack_buf"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("k"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("slen")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src")], sym("k")]],
                            0
                        ],
                        [sym("ret"), 0, 0]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("slen"), 4096],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_dio_memcpy", sym("stack_buf"), sym("src"), sym("slen")],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("stack_buf")],
                        sym("slen"),
                        [sym("trunc"), sym("i8"), 0]
                    ],
                    [sym("ret"), sym("stack_buf"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("cap"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("slen"), 1], 4095], -4096]],
                        [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                        [sym("ret"), 0, 0]
                    ],
                    [sym("call-void"), "rt_acr_dio_memcpy", sym("buf"), sym("src"), sym("slen")],
                    [sym("store"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("slen"), [sym("trunc"), sym("i8"), 0]],
                    [sym("ret"), sym("buf"), sym("cap")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_detach_bytes",
            [[sym("src"), sym("i64")], [sym("dlen"), sym("i64")], [sym("stack_buf"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("<="), sym("dlen"), 4096],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_acr_dio_memcpy", sym("stack_buf"), sym("src"), sym("dlen")],
                    [sym("ret"), sym("stack_buf"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 4095], -4096]],
                        [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                        [sym("ret"), 0, 0]
                    ],
                    [sym("call-void"), "rt_acr_dio_memcpy", sym("buf"), sym("src"), sym("dlen")],
                    [sym("ret"), sym("buf"), sym("cap")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_free_buf",
            [[sym("buf"), sym("i64")], [sym("cap"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("buf"), 0], [sym(">"), sym("cap"), 0]],
                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
            ]
        ]
    ]

# Emit the fast and slow stream readers.
# local
def xa_acr_dio_pool_streams():
    return [
        [
            sym("routine"),
            "rt_acr_dio_read_stream",
            [[sym("fd"), sym("i64")], [sym("scratch"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cap"), sym("i64"), 4096],
                    [sym("buf"), sym("i64"), sym("scratch")],
                    [sym("is_mmap"), sym("i64"), 0],
                    [sym("off"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("buf"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                            [sym("ret"), 0, 0, 0, 1]
                        ],
                        [sym("set!"), sym("is_mmap"), 1]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("=="), sym("off"), sym("cap")],
                        [
                            sym("let*"),
                            [[sym("ncap"), sym("i64"), [sym("*"), sym("cap"), 2]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("ncap"), 268435456],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("is_mmap"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                    ],
                                    [sym("ret"), 0, 0, 0, 1]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("nbuf"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("is_mmap"), 0],
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                        ],
                                        [sym("ret"), 0, 0, 0, 1]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("off")],
                                [
                                    sym("if"),
                                    [sym("!="), sym("is_mmap"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                ],
                                [sym("set!"), sym("buf"), sym("nbuf")],
                                [sym("set!"), sym("cap"), sym("ncap")],
                                [sym("set!"), sym("is_mmap"), 1]
                            ]
                        ]
                    ],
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
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("cap"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("is_mmap"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                ],
                                [sym("ret"), 0, 0, 0, 1]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), sym("buf"), sym("off"), [sym("if"), [sym("!="), sym("is_mmap"), 0], sym("cap"), 0], 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_read_stream_slow",
            [[sym("fd"), sym("i64")], [sym("scratch"), sym("i64")], [sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1, sym("job")], 0],
                [sym("ret"), 0, 0, 0, 1]
            ],
            [
                sym("let"),
                [
                    [sym("cap"), sym("i64"), 4096],
                    [sym("buf"), sym("i64"), sym("scratch")],
                    [sym("is_mmap"), sym("i64"), 0],
                    [sym("off"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("buf"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                            [sym("ret"), 0, 0, 0, 1]
                        ],
                        [sym("set!"), sym("is_mmap"), 1]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("!="), sym("is_mmap"), 0],
                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                            ],
                            [sym("ret"), 0, 0, 0, 1]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("off"), sym("cap")],
                        [
                            sym("let*"),
                            [[sym("ncap"), sym("i64"), [sym("*"), sym("cap"), 2]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("ncap"), 268435456],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("is_mmap"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                    ],
                                    [sym("ret"), 0, 0, 0, 1]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("nbuf"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("is_mmap"), 0],
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                        ],
                                        [sym("ret"), 0, 0, 0, 1]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("off")],
                                [
                                    sym("if"),
                                    [sym("!="), sym("is_mmap"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                ],
                                [sym("set!"), sym("buf"), sym("nbuf")],
                                [sym("set!"), sym("cap"), sym("ncap")],
                                [sym("set!"), sym("is_mmap"), 1]
                            ]
                        ]
                    ],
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
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("cap"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1, sym("job")], 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("is_mmap"), 0],
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                        ],
                                        [sym("ret"), 0, 0, 0, 1]
                                    ]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("is_mmap"), 0],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")]
                                ],
                                [sym("ret"), 0, 0, 0, 1]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), sym("buf"), sym("off"), [sym("if"), [sym("!="), sym("is_mmap"), 0], sym("cap"), 0], 0]
            ]
        ]
    ]

# Emit the normalized stat helpers and remaining sandbox budget lookup.
# local
def xa_acr_dio_pool_stat():
    return [
        [
            sym("routine"),
            "rt_acr_dio_stat_at",
            [
                [sym("dirfd"), sym("i64")],
                [sym("cpath"), sym("i64")],
                [sym("stx_flags"), sym("i64")],
                [sym("fstat_flags"), sym("i64")],
                [sym("out_i"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("android"),
                    [
                        sym("let"),
                        [[sym("buf"), sym("ptr"), [sym("alloca"), 256]]],
                        [sym("memset"), sym("buf"), 0, 256],
                        [
                            sym("let"),
                            [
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
                                sym("let"),
                                [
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
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("out_i")],
                                    8,
                                    [sym("load"), sym("i64"), sym("buf"), 48]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("out_i")],
                                    16,
                                    [sym("load"), sym("i64"), sym("buf"), 88]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("buf"), sym("ptr"), [sym("alloca"), 256]]],
                        [sym("memset"), sym("buf"), 0, 256],
                        [
                            sym("let"),
                            [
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
                                        [sym("i64->ptr"), sym("out_i")],
                                        0,
                                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("buf"), 28]], 65535]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("out_i")],
                                        8,
                                        [sym("load"), sym("i64"), sym("buf"), 40]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("out_i")],
                                        16,
                                        [sym("load"), sym("i64"), sym("buf"), 112]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("rc"), -38], [sym("=="), sym("rc"), -1]],
                                [
                                    sym("progn"),
                                    [sym("memset"), sym("buf"), 0, 256],
                                    [
                                        sym("set!"),
                                        sym("rc"),
                                        [
                                            sym("sys"),
                                            sym("newfstatat"),
                                            sym("dirfd"),
                                            sym("cpath"),
                                            [sym("ptr->i64"), sym("buf")],
                                            sym("fstat_flags")
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), 0],
                                        [
                                            sym("let"),
                                            [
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
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_i")], 0, sym("mode")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("out_i")],
                                                8,
                                                [sym("load"), sym("i64"), sym("buf"), 48]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("out_i")],
                                                16,
                                                [sym("load"), sym("i64"), sym("buf"), 88]
                                            ],
                                            [sym("ret"), 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("rc")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_stat_fd",
            [[sym("fd"), sym("i64")], [sym("out_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("emp_c"),
                        sym("i64"),
                        [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "acr_d_dio_empty"]], 2], 16]
                    ]
                ],
                [sym("tailcall"), "rt_acr_dio_stat_at", sym("fd"), sym("emp_c"), 4096, 4096, sym("out_i")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_stat_path",
            [[sym("cpath"), sym("i64")], [sym("out_i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_dio_stat_at", -100, sym("cpath"), 2048, 0, sym("out_i")]
        ],
        [
            sym("routine"),
            "rt_acr_dio_sb_rem",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2], [sym("ret"), -1]],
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
                [sym("if"), [sym("u>"), sym("used_sb"), sym("mlft")], [sym("ret"), 0]],
                [sym("ret"), [sym("-"), sym("mlft"), sym("used_sb")]]
            ]
        ]
    ]

# Emit argv detachment and buffer growth for sys-exec.
# local
def xa_acr_dio_pool_exec_buffers():
    return [
        [
            sym("routine"),
            "rt_acr_dio_detach_argv",
            [[sym("argv"), sym("val")], [sym("stack_buf"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("argv")], 7], 1],
                [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0, 0]]
            ],
            [
                sym("let"),
                [
                    [sym("cur"), sym("val"), sym("argv")],
                    [sym("argc"), sym("i64"), 0],
                    [sym("str_tot"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [
                        sym("if"),
                        [sym(">="), sym("argc"), 1048576],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_argv_big"]],
                            [sym("ret"), 0, 0]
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
                            sym("let"),
                            [
                                [
                                    sym("slen"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("elem")], 2]], 8]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("argc"), 0], [sym(">="), sym("slen"), 480]],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0, 0]]
                            ],
                            [sym("set!"), sym("str_tot"), [sym("+"), [sym("+"), sym("str_tot"), sym("slen")], 1]],
                            [
                                sym("if"),
                                [sym(">"), sym("str_tot"), 16777216],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_dio_argv_bytes"]],
                                    [sym("ret"), 0, 0]
                                ]
                            ],
                            [sym("set!"), sym("argc"), [sym("+"), sym("argc"), 1]],
                            [
                                sym("set!"),
                                sym("cur"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), 0, 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hdr_bytes"), sym("i64"), [sym("shl"), [sym("+"), sym("argc"), 1], 3]],
                        [sym("need"), sym("i64"), [sym("+"), sym("hdr_bytes"), sym("str_tot")]],
                        [sym("buf"), sym("i64"), 0],
                        [sym("cap"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("<="), sym("need"), 4096],
                        [sym("set!"), sym("buf"), sym("stack_buf")],
                        [
                            sym("progn"),
                            [sym("set!"), sym("cap"), [sym("and"), [sym("+"), sym("need"), 4095], -4096]],
                            [sym("set!"), sym("buf"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                                [sym("ret"), 0, 0]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("c2"), sym("val"), sym("argv")],
                            [sym("idx"), sym("i64"), 0],
                            [sym("off"), sym("i64"), sym("hdr_bytes")]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("idx"), sym("argc")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 8]
                                    ],
                                    [sym("eo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("el")], 2]],
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eo")], 8]],
                                    [sym("dst"), sym("i64"), [sym("+"), sym("buf"), sym("off")]]
                                ],
                                [sym("call-void"), "rt_acr_dio_memcpy", sym("dst"), [sym("+"), sym("eo"), 16], sym("slen")],
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("dst")], sym("slen"), [sym("trunc"), sym("i8"), 0]],
                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("idx"), 8, 0, sym("dst")],
                                [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("slen")], 1]],
                                [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1]],
                                [
                                    sym("set!"),
                                    sym("c2"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 16]
                                ]
                            ]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("buf")], sym("argc"), 8, 0, 0],
                        [sym("ret"), sym("buf"), sym("cap")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_grow_buf",
            [
                [sym("old_p"), sym("i64")],
                [sym("used"), sym("i64")],
                [sym("cap"), sym("i64")],
                [sym("other_cap"), sym("i64")],
                [sym("sb_rem"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("ncap"), 0], [sym("u>"), sym("ncap"), 536870880]],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("sb_rem"), 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("ncap"), sym("sb_rem")],
                            [sym("u>"), sym("other_cap"), sym("sb_rem")],
                            [sym("u>"), [sym("+"), sym("ncap"), sym("other_cap")], sym("sb_rem")]
                        ],
                        [sym("ret"), -2]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("nbuf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", sym("ncap"), 0]]],
                    [sym("if"), [sym("<="), sym("nbuf"), 0], [sym("ret"), -1]],
                    [
                        sym("if"),
                        [sym(">"), sym("used"), 0],
                        [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("old_p"), sym("used")]
                    ],
                    [sym("sys-void"), sym("munmap"), sym("old_p"), sym("cap")],
                    [sym("ret"), sym("nbuf")]
                ]
            ]
        ]
    ]

# Emit readiness waits, lookahead, and stdin mode probing.
# local
def xa_acr_dio_pool_line_readiness():
    return [
        [
            sym("routine"),
            "rt_acr_dio_wait_fd",
            [[sym("fd"), sym("i64")], [sym("events"), sym("i64")], [sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                    [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
                    [sym("blocked"), sym("i64"), 0],
                    [sym("rc"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                        [sym("progn"), [sym("set!"), sym("rc"), 0], [sym("break")]]
                    ],
                    [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0, [sym("trunc"), sym("i32"), sym("fd")]],
                    [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("pfd")],
                        4,
                        [sym("trunc"), sym("i16"), sym("events")]
                    ],
                    [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6, [sym("trunc"), sym("i16"), 0]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000000],
                    [
                        sym("let"),
                        [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8]]],
                        [sym("if"), [sym(">"), sym("prc"), 0], [sym("break")]],
                        [sym("if"), [sym("and"), [sym("<"), sym("prc"), 0], [sym("!="), sym("prc"), -4]], [sym("break")]],
                        [
                            sym("if"),
                            [sym("=="), sym("prc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("blocked"), 0],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("blocked"), 1],
                                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("blocked"), 0],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                ],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_rl_lookahead",
            [[sym("fd"), sym("i64")], [sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("bp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("seen_cr"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("fd"), 0],
                                    [sym("call"), "rt_acr_dio_stdin_read1", sym("bp"), sym("job")],
                                    [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -2], [sym("ret"), 4]],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1, sym("job")], 0],
                                    [sym("ret"), 4]
                                ],
                                [sym("continue")]
                            ]
                        ],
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
            "rt_acr_dio_stdin_mode",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cell"), sym("i64"), [sym("sym-addr"), "acr_dio_stdin_mode"]],
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]],
                    [sym("m"), sym("i64"), 0]
                ],
                [sym("set!"), sym("m"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0]],
                [sym("if"), [sym("!="), sym("m"), 0], [sym("ret"), sym("m")]],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [sym("set!"), sym("m"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0]],
                [
                    sym("if"),
                    [sym("=="), sym("m"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", 0, sym("st_i")]],
                            [
                                sym("fmt"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("src"), 0],
                                    -1,
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0], 61440]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("m"), 4],
                        [sym("if"), [sym("=="), sym("fmt"), 49152], [sym("set!"), sym("m"), 3]],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("fmt"), 4096], [sym("=="), sym("fmt"), 8192]],
                            [
                                sym("let"),
                                [[sym("fl"), sym("i64"), [sym("sys"), sym("fcntl"), 0, 3, 0]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("fl"), 0], [sym("!="), [sym("and"), sym("fl"), 2048], 0]],
                                    [sym("set!"), sym("m"), 2],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("nfd"),
                                                sym("i64"),
                                                [
                                                    sym("sys"),
                                                    sym("openat"),
                                                    -100,
                                                    [sym("val->i64"), [sym("data"), "acr_d_dio_stdin_path"]],
                                                    526592,
                                                    0
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("nfd"), 0],
                                            [sym("set!"), sym("m"), [sym("or"), [sym("shl"), sym("nfd"), 8], 2]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("fmt"), 0],
                                [sym("!="), sym("fmt"), 49152],
                                [sym("!="), sym("fmt"), 4096],
                                [sym("!="), sym("fmt"), 8192]
                            ],
                            [sym("set!"), sym("m"), 1]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0, sym("m")]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("ret"), sym("m")]
            ]
        ]
    ]

# Emit byte reads, poisoning, and line extraction.
# local
def xa_acr_dio_pool_lines():
    return [[
        sym("routine"),
        "rt_acr_dio_stdin_read1",
        [[sym("bp"), sym("i64")], [sym("job"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("m"), sym("i64"), [sym("call"), "rt_acr_dio_stdin_mode"]],
                [sym("kind"), sym("i64"), [sym("and"), sym("m"), 255]],
                [sym("fd"), sym("i64"), [sym("shr"), sym("m"), 8]]
            ],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 4],
                    [
                        sym("progn"),
                        [sym("if"), [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", 0, 1, sym("job")], 0], [sym("ret"), -2]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("kind"), 3],
                                [sym("sys"), sym("recvfrom"), sym("fd"), sym("bp"), 1, 64, 0, 0],
                                [sym("sys"), sym("read"), sym("fd"), sym("bp"), 1]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), -11],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1, sym("job")], 0],
                                [sym("ret"), -2]
                            ],
                            [sym("continue")]
                        ]
                    ],
                    [sym("if"), [sym(">"), sym("rc"), 0], [sym("ret"), 1]],
                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("ret"), 0]],
                    [sym("ret"), -1]
                ]
            ],
            [sym("ret"), -1]
        ]
    ], [
        sym("routine"),
        "rt_acr_dio_rl_poison",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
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
    ], [
        sym("routine"),
        "rt_acr_dio_fd_read_line",
        [
            [sym("fd"), sym("i64")],
            [sym("ctx"), sym("i64")],
            [sym("sb_rem"), sym("i64")],
            [sym("job"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("and"), [sym(">="), sym("sb_rem"), 0], [sym("u>"), 65536, sym("sb_rem")]],
            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 2], [sym("ret")]]
        ],
        [
            sym("let"),
            [[sym("buf"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]]],
            [
                sym("if"),
                [sym("<="), sym("buf"), 0],
                [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]
            ],
            [
                sym("let"),
                [
                    [sym("cap"), sym("i64"), 65536],
                    [sym("n"), sym("i64"), 0],
                    [sym("got"), sym("i64"), 0],
                    [sym("lim"), sym("i64"), 0]
                ],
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
                                    [sym("set!"), sym("lim"), [sym("call"), "rt_acr_dio_rl_lookahead", sym("fd"), sym("job")]],
                                    [sym("break")]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("sb_rem"), 0],
                                        [sym("u>"), [sym("+"), sym("cap"), sym("ncap")], sym("sb_rem")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 2],
                                        [sym("ret")]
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
                                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                            [sym("ret")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_dio_memcpy", sym("nbuf"), sym("buf"), sym("n")],
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                    [sym("set!"), sym("buf"), sym("nbuf")],
                                    [sym("set!"), sym("cap"), sym("ncap")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("and"), sym("n"), 4095], 0],
                            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                        ],
                        [sym("progn"), [sym("set!"), sym("got"), 0], [sym("break")]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("ctx"), 0],
                                    [sym("call"), "rt_acr_dio_stdin_read1", [sym("+"), sym("buf"), sym("n")], sym("job")],
                                    [sym("sys"), sym("read"), sym("fd"), [sym("+"), sym("buf"), sym("n")], 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -2],
                            [sym("progn"), [sym("set!"), sym("got"), 0], [sym("break")]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 1, sym("job")], 0],
                                    [sym("progn"), [sym("set!"), sym("got"), 0], [sym("break")]]
                                ],
                                [sym("continue")]
                            ]
                        ],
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
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                        [sym("call-void"), "rt_acr_dio_rl_poison", sym("ctx")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 3],
                        [sym("ret")]
                    ]
                ],
                [sym("if"), [sym("=="), sym("lim"), 4], [sym("set!"), sym("got"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("got"), 0],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                        [sym("ret")]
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
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("buf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("n")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, sym("cap")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 1],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0]
            ]
        ]
    ]]

# Emit the Darwin directory scan, which uses libSystem rather than getdents64.
# local
def xa_acr_dio_readdir_apple():
    return [sym("apple"), [sym("let"), [[sym("dirp"), sym("i64"), [sym("call-ext-raw"), "opendir", 0, sym("cpath")]]], [
        sym("if"),
        [sym("=="), sym("dirp"), 0],
        [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
            [sym("ret")]
        ]
    ], [
        sym("let"),
        [
            [sym("cap"), sym("i64"), 4096],
            [sym("out"), sym("i64"), sym("scratch")],
            [sym("is_mmap"), sym("i64"), 0],
            [sym("used"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [sym("=="), sym("out"), 0],
            [
                sym("progn"),
                [sym("set!"), sym("out"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("out"), 0], [sym("u>"), sym("out"), -4096]],
                    [
                        sym("progn"),
                        [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [sym("set!"), sym("is_mmap"), 1]
            ]
        ],
        [
            sym("while"),
            [sym("=="), 1, 1],
            [
                sym("let"),
                [[sym("ent"), sym("i64"), [sym("call-ext-raw"), "readdir", 0, sym("dirp")]]],
                [sym("if"), [sym("=="), sym("ent"), 0], [sym("break")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("nlen"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("ent")], 18]]
                        ],
                        [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 21]],
                        [sym("skip"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("nlen"), 1],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0]],
                                46
                            ]
                        ],
                        [sym("set!"), sym("skip"), 1]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("nlen"), 2],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0]],
                                46
                            ],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 1]],
                                46
                            ]
                        ],
                        [sym("set!"), sym("skip"), 1]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("skip"), 0],
                        [
                            sym("let"),
                            [[sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("need"), sym("cap")],
                                [
                                    sym("let"),
                                    [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                                    [
                                        sym("while"),
                                        [sym("u<"), sym("ncap"), sym("need")],
                                        [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("ncap"), 268435456],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("is_mmap"), 0],
                                                [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                                            ],
                                            [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                            [sym("ret")]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("nout"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]]],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("<="), sym("nout"), 0], [sym("u>"), sym("nout"), -4096]],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("is_mmap"), 0],
                                                    [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                                                ],
                                                [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                                [sym("ret")]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_acr_dio_memcpy", sym("nout"), sym("out"), sym("used")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("is_mmap"), 0],
                                            [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                                        ],
                                        [sym("set!"), sym("out"), sym("nout")],
                                        [sym("set!"), sym("cap"), sym("ncap")],
                                        [sym("set!"), sym("is_mmap"), 1]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("nlen"), 0],
                                [
                                    sym("call-void"),
                                    "rt_acr_dio_memcpy",
                                    [sym("+"), sym("out"), sym("used")],
                                    sym("name_p"),
                                    sym("nlen")
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("out"), [sym("+"), sym("used"), sym("nlen")]]],
                                0,
                                [sym("trunc"), sym("i8"), 0]
                            ],
                            [sym("set!"), sym("used"), sym("need")]
                        ]
                    ]
                ]
            ]
        ],
        [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("out")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("used")],
        [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("job")],
            72,
            [sym("if"), [sym("!="), sym("is_mmap"), 0], sym("cap"), 0]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
        [sym("ret")]
    ]]]

# Emit the getdents64 directory scan for the portable branch.
# local
def xa_acr_dio_readdir_portable():
    return [sym("portable"), [sym("let*"), [
        [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 540672, 589824]],
        [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), 0]]
    ], [
        sym("if"),
        [sym("<"), sym("fd"), 0],
        [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
            [sym("ret")]
        ]
    ], [sym("let"), [
        [sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
        [sym("cap"), sym("i64"), 4096],
        [sym("out"), sym("i64"), sym("scratch")],
        [sym("is_mmap"), sym("i64"), 0],
        [sym("used"), sym("i64"), 0]
    ], [
        sym("if"),
        [sym("=="), sym("out"), 0],
        [
            sym("progn"),
            [sym("set!"), sym("out"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]],
            [
                sym("if"),
                [sym("or"), [sym("<="), sym("out"), 0], [sym("u>"), sym("out"), -4096]],
                [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                    [sym("ret")]
                ]
            ],
            [sym("set!"), sym("is_mmap"), 1]
        ]
    ], [sym("while"), [sym("=="), 1, 1], [
        sym("let"),
        [[sym("nread"), sym("i64"), [sym("sys"), sym("getdents64"), sym("fd"), sym("dbuf"), 4096]]],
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
                        [sym("ent"), sym("i64"), [sym("+"), sym("dbuf"), sym("pos")]],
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
                                [[sym("nlen"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], sym("nlen")]],
                                        0
                                    ],
                                    [sym("set!"), sym("nlen"), [sym("+"), sym("nlen"), 1]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("need"), sym("i64"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1]]],
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("need"), sym("cap")],
                                        [
                                            sym("let"),
                                            [[sym("ncap"), sym("i64"), [sym("shl"), sym("cap"), 1]]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("ncap"), sym("need")],
                                                [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u>"), sym("ncap"), 268435456],
                                                [
                                                    sym("progn"),
                                                    [sym("if"), [sym("!="), sym("is_mmap"), 0], [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]],
                                                    [sym("sys-void"), sym("close"), sym("fd")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                                    [sym("ret")]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("nout"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]]],
                                                [
                                                    sym("if"),
                                                    [sym("or"), [sym("<="), sym("nout"), 0], [sym("u>"), sym("nout"), -4096]],
                                                    [sym("progn"), [sym("if"), [sym("!="), sym("is_mmap"), 0], [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]], [sym("sys-void"), sym("close"), sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]
                                                ],
                                                [sym("call-void"), "rt_acr_dio_memcpy", sym("nout"), sym("out"), sym("used")],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("is_mmap"), 0],
                                                    [sym("sys-void"), sym("munmap"), sym("out"), sym("cap")]
                                                ],
                                                [sym("set!"), sym("out"), sym("nout")],
                                                [sym("set!"), sym("cap"), sym("ncap")],
                                                [sym("set!"), sym("is_mmap"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_acr_dio_memcpy",
                                    [sym("+"), sym("out"), sym("used")],
                                    sym("name_p"),
                                    [sym("+"), sym("nlen"), 1]
                                ],
                                [sym("set!"), sym("used"), [sym("+"), [sym("+"), sym("used"), sym("nlen")], 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]], [sym("sys-void"), sym("close"), sym("fd")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("out")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("used")], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("job")],
        72,
        [sym("if"), [sym("!="), sym("is_mmap"), 0], sym("cap"), 0]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0]]]]

# Emit the directory job with both target branches in the original impl.
# local
def xa_acr_dio_pool_readdir():
    return [[sym("routine"), "rt_acr_dio_exec_readdir", [[sym("cpath"), sym("i64")], [sym("scratch"), sym("i64")], [sym("job"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("impl"), xa_acr_dio_readdir_apple(), xa_acr_dio_readdir_portable()]]]

# Emit cleanup for macOS image-activation failure.
# local
def xa_acr_dio_pool_exec_failure():
    return [
        [
            sym("routine"),
            "rt_acr_dio_exec_fail_job",
            [
                [sym("job"), sym("i64")],
                [sym("cmd0"), sym("i64")],
                [sym("in_rd"), sym("i64")],
                [sym("in_wr"), sym("i64")],
                [sym("out_rd"), sym("i64")],
                [sym("out_wr"), sym("i64")],
                [sym("err_rd"), sym("i64")],
                [sym("err_wr"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("sys-void"), sym("close"), sym("in_rd")],
            [sym("sys-void"), sym("close"), sym("in_wr")],
            [sym("sys-void"), sym("close"), sym("out_rd")],
            [sym("sys-void"), sym("close"), sym("out_wr")],
            [sym("sys-void"), sym("close"), sym("err_rd")],
            [sym("sys-void"), sym("close"), sym("err_wr")],
            [
                sym("let"),
                [
                    [sym("ob"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]],
                    [sym("eb"), sym("i64"), [sym("call"), "rt_w1s_mmap_anon", 65536, 0]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("ob"), 0], [sym("<="), sym("eb"), 0]],
                    [
                        sym("progn"),
                        [sym("if"), [sym(">"), sym("ob"), 0], [sym("sys-void"), sym("munmap"), sym("ob"), 65536]],
                        [sym("if"), [sym(">"), sym("eb"), 0], [sym("sys-void"), sym("munmap"), sym("eb"), 65536]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("el"), sym("i64"), [sym("call"), "rt_w1s_exec_fail_text", sym("eb"), 65536, sym("cmd0")]],
                        [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]]
                    ],
                    [sym("store"), sym("i64"), sym("jp"), 56, 127],
                    [sym("store"), sym("i64"), sym("jp"), 64, sym("ob")],
                    [sym("store"), sym("i64"), sym("jp"), 72, 0],
                    [sym("store"), sym("i64"), sym("jp"), 80, 65536],
                    [sym("store"), sym("i64"), sym("jp"), 96, sym("eb")],
                    [sym("store"), sym("i64"), sym("jp"), 104, sym("el")],
                    [sym("store"), sym("i64"), sym("jp"), 112, 65536],
                    [sym("store"), sym("i64"), sym("jp"), 88, 0]
                ]
            ]
        ]
    ]

# Emit the parent-side pipe polling, result collection, and child reaping.
# local
def xa_acr_dio_exec_capture():
    return [sym("let"), [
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
        [sym("blocked"), sym("i64"), 0],
        [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
        [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
        [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
        [sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
    ], [
        sym("if"),
        [sym(">"), sym("sin_len"), 0],
        [
            sym("progn"),
            [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4, 2048],
            [sym("set!"), sym("in_open"), 1]
        ],
        [sym("sys-void"), sym("close"), sym("in_wr")]
    ], [sym("if"), [sym("or"), [sym("<="), sym("out_buf"), 0], [sym("<="), sym("err_buf"), 0]], [sym("set!"), sym("grow_rc"), -1], [
        sym("while"),
        [sym("!="), [sym("or"), [sym("or"), sym("out_open"), sym("err_open")], sym("in_open")], 0],
        [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0], [sym("break")]],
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
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000000],
        [
            sym("let"),
            [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 3, sym("ts"), 0, 8]]],
            [sym("if"), [sym("=="), sym("prc"), -4], [sym("continue")]],
            [sym("if"), [sym("<"), sym("prc"), 0], [sym("break")]],
            [
                sym("if"),
                [sym("=="), sym("prc"), 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("=="), sym("blocked"), 0],
                        [
                            sym("progn"),
                            [sym("set!"), sym("blocked"), 1],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                    [sym("continue")]
                ]
            ],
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
                                    [sym("sys"), sym("write"), sym("in_wr"), [sym("+"), sym("in_buf"), sym("sin_off")], sym("rem_in")]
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
                                    [
                                        sym("call"),
                                        "rt_acr_dio_grow_buf",
                                        sym("out_buf"),
                                        sym("out_used"),
                                        sym("out_cap"),
                                        sym("err_cap"),
                                        sym("sb_rem")
                                    ]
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
                                    [
                                        sym("call"),
                                        "rt_acr_dio_grow_buf",
                                        sym("err_buf"),
                                        sym("err_used"),
                                        sym("err_cap"),
                                        sym("out_cap"),
                                        sym("sb_rem")
                                    ]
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
    ]], [
        sym("if"),
        [sym("!="), sym("blocked"), 0],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
    ], [sym("if"), [sym("!="), sym("in_open"), 0], [sym("sys-void"), sym("close"), sym("in_wr")]], [sym("if"), [sym("!="), sym("out_open"), 0], [sym("sys-void"), sym("close"), sym("out_rd")]], [sym("if"), [sym("!="), sym("err_open"), 0], [sym("sys-void"), sym("close"), sym("err_rd")]], [
        sym("if"),
        [sym("<"), sym("grow_rc"), 0],
        [
            sym("progn"),
            [sym("sys-void"), sym("kill"), sym("pid"), 9],
            [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), -1],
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
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("job")],
                88,
                [sym("if"), [sym("=="), sym("grow_rc"), -2], 2, 1]
            ],
            [sym("ret")]
        ]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0, 0], [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), -1], [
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
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("code")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("out_buf")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, sym("out_used")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, sym("out_cap")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96, sym("err_buf")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, sym("err_used")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 112, sym("err_cap")]
    ]]

# Emit the sys-exec worker path with capture in the original parent scope.
# local
def xa_acr_dio_pool_exec():
    return [[sym("routine"), "rt_acr_dio_exec_sys_exec", [[sym("job"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("av_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]], [sym("in_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]], [sym("sin_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]], [sym("sb_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]], [sym("p1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("p2"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("p3"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p1"), 524288]]], [sym("if"), [sym("<"), sym("r1"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]], [sym("let"), [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p2"), 524288]]], [sym("if"), [sym("<"), sym("r2"), 0], [sym("progn"), [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]]], [sym("let"), [[sym("r3"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p3"), 524288]]], [sym("if"), [sym("<"), sym("r3"), 0], [sym("progn"), [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0]]], [sym("sys-void"), sym("close"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]]], [sym("let*"), [[sym("in_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 0]]], [sym("in_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p1")], 4]]], [sym("out_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 0]]], [sym("out_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p2")], 4]]], [sym("err_rd"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 0]]], [sym("err_wr"), sym("i64"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p3")], 4]]], [sym("pid"), sym("i64"), [sym("sys"), sym("clone"), 17, 0, 0, 0, 0]]], [sym("impl"), [sym("darwin"), [sym("let"), [[sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0]]], [sym("set!"), sym("pid"), [sym("call"), "rt_pal_spawn_exec_search", sym("cmd0"), sym("av_buf"), 0, sym("in_rd"), sym("out_wr"), sym("err_wr")]], [sym("if"), [sym("!="), [sym("call"), "rt_w1s_exec_fail_p", sym("pid")], 0], [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_fail_job", sym("job"), sym("cmd0"), sym("in_rd"), sym("in_wr"), sym("out_rd"), sym("out_wr"), sym("err_rd"), sym("err_wr")], [sym("ret")]]]]], [sym("portable")]], [sym("if"), [sym("<"), sym("pid"), 0], [sym("progn"), [sym("sys-void"), sym("close"), sym("in_rd")], [sym("sys-void"), sym("close"), sym("in_wr")], [sym("sys-void"), sym("close"), sym("out_rd")], [sym("sys-void"), sym("close"), sym("out_wr")], [sym("sys-void"), sym("close"), sym("err_rd")], [sym("sys-void"), sym("close"), sym("err_wr")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]], [sym("if"), [sym("=="), sym("pid"), 0], [sym("let"), [[sym("cmd0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("av_buf")], 0]], [sym("envp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]], [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]]], [sym("call-void"), "rt_w1s_sig_dfl_child"], [sym("if"), [sym("!="), sym("in_rd"), 0], [sym("sys-void"), sym("dup3"), sym("in_rd"), 0, 0], [sym("sys-void"), sym("fcntl"), 0, 2, 0]], [sym("if"), [sym("!="), sym("out_wr"), 1], [sym("sys-void"), sym("dup3"), sym("out_wr"), 1, 0], [sym("sys-void"), sym("fcntl"), 1, 2, 0]], [sym("if"), [sym("!="), sym("err_wr"), 2], [sym("sys-void"), sym("dup3"), sym("err_wr"), 2, 0], [sym("sys-void"), sym("fcntl"), 2, 2, 0]], [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")], [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")], [sym("call-void"), "rt_w1s_close_gt2", sym("err_rd")], [sym("call-void"), "rt_w1s_close_gt2", sym("err_wr")], [sym("let"), [[sym("has_slash"), sym("i64"), 0], [sym("clen"), sym("i64"), 0]], [sym("while"), [sym("and"), [sym("<"), sym("clen"), 480], [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]], 0]], [sym("if"), [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd0")], sym("clen")]], 47], [sym("set!"), sym("has_slash"), 1]], [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]], [sym("if"), [sym("!="), sym("has_slash"), 0], [sym("sys-void"), sym("execve"), sym("cmd0"), sym("av_buf"), sym("envp")], [sym("if"), [sym(">"), sym("clen"), 0], [sym("progn"), [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_usrbin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")], [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_bin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")], [sym("call-void"), "rt_w1s_exec_try_pfx", [sym("data"), "acr_d_dio_usrlocbin"], sym("cmd0"), sym("pbuf"), sym("av_buf"), sym("envp")]]]], [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_sexec_pre"]], [sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")], [sym("if"), [sym("!="), sym("has_slash"), 0], [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_sexec_post2"]], [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_sexec_post"]]], [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_nl"]], [sym("sys-void"), sym("exit_group"), 127]]]], [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")], [sym("sys-void"), sym("close"), sym("in_rd")], [sym("sys-void"), sym("close"), sym("out_wr")], [sym("sys-void"), sym("close"), sym("err_wr")], xa_acr_dio_exec_capture()]]]]

# Emit child PID publication, cancellation checks, and reaping.
# local
def xa_acr_dio_pool_child_state():
    return [
        [
            sym("routine"),
            "rt_acr_dio_publish_child",
            [[sym("job"), sym("i64")], [sym("pid"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8]],
                    [sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]],
                    [sym("marked"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120, sym("pid")],
                [
                    sym("if"),
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2],
                    [sym("set!"), sym("marked"), 1]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                [sym("if"), [sym("!="), sym("marked"), 0], [sym("sys-void"), sym("kill"), sym("pid"), 9]],
                [sym("ret"), sym("marked")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_cancelled",
            [[sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8]]],
                [sym("if"), [sym("=="), sym("act"), 0], [sym("ret"), 0]],
                [
                    sym("ret"),
                    [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 192], 2], 1, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_unpublish_child",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120, -1],
            [
                sym("let"),
                [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8]]],
                [
                    sym("if"),
                    [sym("!="), sym("act"), 0],
                    [
                        sym("let"),
                        [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]],
                        [sym("call-void"), "rt_spin_lock", sym("mlk")],
                        [sym("call-void"), "rt_spin_unlock", sym("mlk")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_reap_child",
            [
                [sym("job"), sym("i64")],
                [sym("pid"), sym("i64")],
                [sym("wst"), sym("i64")],
                [sym("slot"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("si"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]], [sym("wrc"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 0, [sym("trunc"), sym("i32"), 0]],
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 12, [sym("trunc"), sym("i32"), 0]],
                        [
                            sym("let"),
                            [[sym("nh"), sym("i64"), [sym("call"), "rt_pal_waitid_exited_nowait_nohang", sym("pid"), sym("si")]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("nh"), -4],
                                    [
                                        sym("and"),
                                        [sym("=="), sym("nh"), 0],
                                        [
                                            sym("=="),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("si")], 12],
                                            [sym("trunc"), sym("i32"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]]],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1],
                                    [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                                    [
                                        sym("while"),
                                        [sym("=="), [sym("call"), "rt_pal_waitid_exited_nowait", sym("pid"), sym("si")], -4],
                                        [sym("set!"), sym("pid"), sym("pid")]
                                    ],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("portable"),
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("si")], 0, [sym("trunc"), sym("i32"), 0]],
                        [
                            sym("let"),
                            [[sym("nh"), sym("i64"), [sym("sys"), sym("waitid"), 1, sym("pid"), sym("si"), 16777221, 0]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("nh"), -4],
                                    [
                                        sym("and"),
                                        [sym("=="), sym("nh"), 0],
                                        [
                                            sym("=="),
                                            [sym("load"), sym("i32"), [sym("i64->ptr"), sym("si")], 0],
                                            [sym("trunc"), sym("i32"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]]],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1],
                                    [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                                    [
                                        sym("while"),
                                        [sym("=="), [sym("sys"), sym("waitid"), 1, sym("pid"), sym("si"), 16777220, 0], -4],
                                        [sym("set!"), sym("pid"), sym("pid")]
                                    ],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
                [
                    sym("if"),
                    [sym(">="), sym("slot"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("ref_addr"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3]]
                            ],
                            [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                        [
                            sym("while"),
                            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ref_addr")], 0], 0],
                            [sym("sys-void"), sym("nanosleep"), sym("ts"), 0]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [sym("set!"), sym("wrc"), [sym("sys"), sym("wait4"), sym("pid"), sym("wst"), 0, 0]],
                    [sym("if"), [sym("!="), sym("wrc"), -4], [sym("break")]]
                ],
                [sym("ret"), sym("wrc")]
            ]
        ]
    ]

# Emit the worker-side proc-spawn operation.
# local
def xa_acr_dio_pool_proc_spawn():
    return [[sym("routine"), "rt_acr_dio_exec_proc_spawn", [[sym("job"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [
        [sym("av_buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
        [sym("slot_idx"), sym("i64"), -1],
        [sym("handle_i"), sym("i64"), 0],
        [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_proc_tab"]]
    ], [sym("call-void"), "rt_w1s_proc_lock"], [
        sym("let"),
        [[sym("i"), sym("i64"), 0]],
        [
            sym("while"),
            [sym("<"), sym("i"), 64],
            [
                sym("if"),
                [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 5]]], 0],
                    0
                ],
                [sym("progn"), [sym("set!"), sym("slot_idx"), sym("i")], [sym("break")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
        ]
    ], [
        sym("if"),
        [sym("<"), sym("slot_idx"), 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 4],
            [sym("ret")]
        ]
    ], [
        sym("let*"),
        [
            [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_proc_generation"]]],
            [sym("gen"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0]]
        ],
        [
            sym("if"),
            [sym("u>="), sym("gen"), 281474976710655],
            [
                sym("progn"),
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 4],
                [sym("ret")]
            ]
        ],
        [sym("set!"), sym("gen"), [sym("+"), sym("gen"), 1]],
        [sym("store"), sym("i64"), sym("gp"), 0, sym("gen")],
        [sym("set!"), sym("handle_i"), [sym("or"), [sym("shl"), sym("gen"), 6], sym("slot_idx")]],
        [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]]]],
            [sym("store"), sym("i64"), sym("sp"), 0, -1],
            [sym("store"), sym("i64"), sym("sp"), 8, 0],
            [sym("store"), sym("i64"), sym("sp"), 16, -1],
            [sym("store"), sym("i64"), sym("sp"), 24, -1]
        ]
    ], [sym("call-void"), "rt_w1s_proc_unlock"], [sym("let*"), [
        [sym("p_in"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
        [sym("p_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
        [sym("r1"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_in"), 524288]]
    ], [
        sym("if"),
        [sym("<"), sym("r1"), 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_w1s_proc_lock"],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                0,
                0
            ],
            [sym("call-void"), "rt_w1s_proc_unlock"],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
            [sym("ret")]
        ]
    ], [
        sym("let"),
        [[sym("r2"), sym("i64"), [sym("sys"), sym("pipe2"), sym("p_out"), 524288]]],
        [
            sym("if"),
            [sym("<"), sym("r2"), 0],
            [
                sym("progn"),
                [
                    sym("sys-void"),
                    sym("close"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0]]
                ],
                [
                    sym("sys-void"),
                    sym("close"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4]]
                ],
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                    0,
                    0
                ],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                [sym("ret")]
            ]
        ]
    ], [
        sym("let*"),
        [
            [
                sym("in_rd"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 0]]
            ],
            [
                sym("in_wr"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_in")], 4]]
            ],
            [
                sym("out_rd"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 0]]
            ],
            [
                sym("out_wr"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p_out")], 4]]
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
                        0,
                        sym("in_rd"),
                        sym("out_wr"),
                        -1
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
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]],
                    0,
                    0
                ],
                [sym("call-void"), "rt_w1s_proc_unlock"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                [sym("ret")]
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
                    [sym("sys-void"), sym("dup3"), sym("in_rd"), 0, 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("out_wr"), 1],
                    [sym("sys-void"), sym("fcntl"), 1, 2, 0],
                    [sym("sys-void"), sym("dup3"), sym("out_wr"), 1, 0]
                ],
                [sym("call-void"), "rt_w1s_close_gt2", sym("in_rd")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("in_wr")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("out_rd")],
                [sym("call-void"), "rt_w1s_close_gt2", sym("out_wr")],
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
                                    [sym("data"), "acr_d_dio_usrbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    [sym("data"), "acr_d_dio_bin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1s_exec_try_pfx",
                                    [sym("data"), "acr_d_dio_usrlocbin"],
                                    sym("cmd0"),
                                    sym("pbuf"),
                                    sym("av_buf"),
                                    sym("envp")
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_pspawn_pre"]],
                    [sym("call-void"), "rt_write_all", 2, sym("cmd0"), sym("clen")],
                    [
                        sym("if"),
                        [sym("!="), sym("has_slash"), 0],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_sexec_post2"]],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_sexec_post"]]
                    ],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "acr_d_dio_nl"]],
                    [sym("sys-void"), sym("exit_group"), 127]
                ]
            ]
        ],
        [sym("sys-void"), sym("close"), sym("in_rd")],
        [sym("sys-void"), sym("close"), sym("out_wr")],
        [sym("sys-void"), sym("fcntl"), sym("in_wr"), 4, 2048],
        [sym("sys-void"), sym("fcntl"), sym("out_rd"), 4, 2048],
        [sym("call-void"), "rt_w1s_proc_lock"],
        [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("slot_idx"), 5]]]]],
            [sym("store"), sym("i64"), sym("sp"), 8, sym("pid")],
            [sym("store"), sym("i64"), sym("sp"), 16, sym("in_wr")],
            [sym("store"), sym("i64"), sym("sp"), 24, sym("out_rd")],
            [sym("store"), sym("i64"), sym("sp"), 0, sym("handle_i")],
            [
                sym("xadd"),
                sym("i64"),
                [
                    sym("i64->ptr"),
                    [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot_idx"), 3]]
                ],
                0,
                1
            ]
        ],
        [sym("call-void"), "rt_w1s_proc_unlock"],
        [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
        [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
        [
            sym("xadd"),
            sym("i64"),
            [
                sym("i64->ptr"),
                [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot_idx"), 3]]
            ],
            0,
            -1
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("handle_i")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
        [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
            [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("handle_i")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 6]
            ]
        ]
    ]]]]]

# Emit worker operations that read and write subprocess pipes.
# local
def xa_acr_dio_pool_proc_pipes():
    return [
        [
            sym("routine"),
            "rt_acr_dio_exec_proc_write",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
                    [sym("dbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                    [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63]],
                    [
                        sym("sp_i"),
                        sym("i64"),
                        [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("dlen"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_proc_lock"],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0], sym("hi")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 5],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("old_fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16, -1],
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("if"), [sym(">="), sym("old_fd"), 0], [sym("sys-void"), sym("close"), sym("old_fd")]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                            [sym("ret")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0], sym("hi")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 5],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16]],
                        [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("fd"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                        [
                            sym("if"),
                            [sym("<"), sym("dupfd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3]]],
                            0,
                            1
                        ],
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_dio_write_all", sym("dupfd"), sym("dbuf"), sym("dlen"), sym("job")]
                                ]
                            ],
                            [sym("sys-void"), sym("close"), sym("dupfd")],
                            [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
                            [
                                sym("xadd"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3]]],
                                0,
                                -1
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("job")],
                                88,
                                [sym("if"), [sym("<"), sym("rc"), 0], 1, 0]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("hi")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 6]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_exec_proc_read_line",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
                    [sym("sb_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                    [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63]],
                    [
                        sym("sp_i"),
                        sym("i64"),
                        [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5]]
                    ]
                ],
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0], sym("hi")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 5],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24]],
                        [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("fd"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("shr"), sym("fd"), 32], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_proc_unlock"],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 3],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("dupfd"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 1030, 0]]],
                        [
                            sym("if"),
                            [sym("<"), sym("dupfd"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1s_proc_unlock"],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3]]],
                            0,
                            1
                        ],
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
                        [sym("call-void"), "rt_acr_dio_fd_read_line", sym("dupfd"), sym("hi"), sym("sb_rem"), sym("job")],
                        [sym("sys-void"), sym("close"), sym("dupfd")],
                        [sym("call-void"), "rt_acr_dio_unpublish_child", sym("job")],
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_dio_proc_refs"], [sym("shl"), sym("slot"), 3]]],
                            0,
                            -1
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88], 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("rbuf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                                            [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 72]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("rbuf"), 0], [sym(">"), sym("rcap"), 0]],
                                            [sym("sys-void"), sym("munmap"), sym("rbuf"), sym("rcap")]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                                [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("hi")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 6]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit shared write helpers, termination, and the proc-wait operation.
# local
def xa_acr_dio_pool_proc_wait():
    return [
        [
            sym("routine"),
            "rt_acr_dio_write_nonblock",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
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
                        [sym("if"), [sym("=="), sym("rc"), -11], [sym("ret"), 1, sym("off")]],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), -1, sym("off")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), 0, sym("off")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_write_all",
            [
                [sym("fd"), sym("i64")],
                [sym("buf"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("job"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("n")],
                    [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0], [sym("ret"), -1]],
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
                        [
                            sym("if"),
                            [sym("=="), sym("rc"), -11],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("fd"), 4, sym("job")], 0],
                                    [sym("ret"), -1]
                                ],
                                [sym("continue")]
                            ]
                        ],
                        [sym("if"), [sym("<="), sym("rc"), 0], [sym("ret"), -1]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_cancel_proc",
            [[sym("job"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
                    [sym("r0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56]],
                    [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 88]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("hi")],
                [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("a0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("r0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, sym("e0")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_exec_proc_wait",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
                    [sym("slot"), sym("i64"), [sym("and"), sym("hi"), 63]],
                    [
                        sym("sp_i"),
                        sym("i64"),
                        [sym("+"), [sym("sym-addr"), "rt_proc_tab"], [sym("shl"), sym("slot"), 5]]
                    ]
                ],
                [sym("call-void"), "rt_w1s_proc_lock"],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0], sym("hi")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 5],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("pid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8]],
                        [sym("in_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16]],
                        [sym("out_raw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24]],
                        [
                            sym("out_r"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("out_raw"), 0], -1, [sym("and"), sym("out_raw"), 2147483647]]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0, -1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 8, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 16, -1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 24, -1],
                    [sym("call-void"), "rt_w1s_proc_unlock"],
                    [sym("call"), "rt_acr_dio_publish_child", sym("job"), sym("pid")],
                    [sym("if"), [sym(">="), sym("in_w"), 0], [sym("sys-void"), sym("close"), sym("in_w")]],
                    [
                        sym("if"),
                        [sym(">="), sym("out_r"), 0],
                        [
                            sym("let"),
                            [[sym("dbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048]]]],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0], [sym("break")]],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("sys"), sym("read"), sym("out_r"), sym("dbuf"), 2048]]],
                                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("rc"), -11],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_acr_dio_wait_fd", sym("out_r"), 1, sym("job")], 0],
                                                [sym("break")]
                                            ],
                                            [sym("continue")]
                                        ]
                                    ],
                                    [sym("if"), [sym("<="), sym("rc"), 0], [sym("break")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("wst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]], [sym("wrc"), sym("i64"), 0]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wst")], 0, 0],
                        [
                            sym("set!"),
                            sym("wrc"),
                            [sym("call"), "rt_acr_dio_reap_child", sym("job"), sym("pid"), sym("wst"), sym("slot")]
                        ],
                        [sym("if"), [sym(">="), sym("out_r"), 0], [sym("sys-void"), sym("close"), sym("out_r")]],
                        [sym("call-void"), "rt_w1s_proc_lock"],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp_i")], 0, 0],
                        [sym("call-void"), "rt_w1s_proc_unlock"],
                        [
                            sym("if"),
                            [sym("<"), sym("wrc"), 0],
                            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]
                        ],
                        [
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
                                        [sym("+"), 128, sym("sig")]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("code")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit slow-lane stream writes and cooperative queue yielding.
# local
def xa_acr_dio_pool_write_slow():
    return [[sym("routine"), "rt_acr_dio_exec_write_slow", [[sym("job"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("fd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]],
            [sym("buf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
            [sym("mflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]],
            [sym("cpath"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 96]],
            [sym("oflags"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104]],
            [sym("mode"), sym("i64"), [sym("and"), sym("mflags"), 4095]],
            [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
            [sym("qcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_queued"]],
            [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
            [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
            [sym("blocked"), sym("i64"), 0],
            [sym("off"), sym("i64"), 0]
        ],
        [
            sym("while"),
            [sym("<"), sym("fd"), 0],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), sym("blocked"), 0],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                    [sym("ret")]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("ofd"),
                        sym("i64"),
                        [sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), sym("mode")]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("ofd"), 0],
                    [sym("progn"), [sym("set!"), sym("fd"), sym("ofd")], [sym("break")]]
                ],
                [sym("if"), [sym("=="), sym("ofd"), -4], [sym("continue")]],
                [
                    sym("if"),
                    [sym("!="), sym("ofd"), -6],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), sym("blocked"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("blocked"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("blocked"), 1],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1]
                    ]
                ],
                [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000000],
                [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), sym("blocked"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0], 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("ofd2"),
                                sym("i64"),
                                [sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), sym("mode")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("ofd2"), 0],
                            [sym("progn"), [sym("set!"), sym("fd"), sym("ofd2")], [sym("break")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("ofd2"), -6], [sym("!="), sym("ofd2"), -4]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("blocked"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("blocked"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, -1],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 8],
                        [sym("ret")]
                    ]
                ]
            ]
        ],
        [
            sym("while"),
            [sym("<"), sym("off"), sym("n")],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), sym("blocked"), 0],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                    [sym("ret")]
                ]
            ],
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
                [
                    sym("if"),
                    [sym("=="), sym("rc"), -11],
                    [
                        sym("progn"),
                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pfd")], 0, [sym("trunc"), sym("i32"), sym("fd")]],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4, [sym("trunc"), sym("i16"), 4]],
                        [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6, [sym("trunc"), sym("i16"), 0]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 20000000],
                        [
                            sym("let"),
                            [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("ts"), 0, 8]]],
                            [sym("if"), [sym(">"), sym("prc"), 0], [sym("continue")]],
                            [
                                sym("if"),
                                [sym("=="), sym("prc"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("blocked"), 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("blocked"), 1],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_acr_dio_blocked_maybe_grow"],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("blocked"), 0],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                                            ],
                                            [sym("sys-void"), sym("close"), sym("fd")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                            [sym("ret")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0], 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("blocked"), 0],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("fd")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("off")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 8],
                                            [sym("ret")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("continue")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("rc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), sym("blocked"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                        ],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("blocked"), 0],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
        ],
        [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
            [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("mflags"), 65536], 0],
            [sym("sys-void"), sym("fchmod"), sym("fd"), sym("mode")]
        ],
        [sym("sys-void"), sym("close"), sym("fd")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0]
    ]]]

# Emit dispatch for regular-file reads and their stream handoff.
# local
def xa_acr_dio_dispatch_read():
    return [[sym("if"), [sym("=="), sym("op"), 1], [sym("let*"), [
        [sym("sb"), sym("i64"), sym("arg3")],
        [
            sym("oflags"),
            sym("i64"),
            [sym("or"), 526336, [sym("if"), [sym("=="), sym("sb"), 2], sym("nofollow"), 0]]
        ],
        [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("arg0"), sym("oflags"), 0]]
    ], [
        sym("if"),
        [sym("<"), sym("fd"), 0],
        [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]
    ], [
        sym("let*"),
        [
            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
            [
                sym("mode"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("<"), sym("src"), 0],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                ]
            ],
            [
                sym("fsize"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("<"), sym("src"), 0],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("or"), [sym("<"), sym("src"), 0], [sym("=="), [sym("and"), sym("mode"), 61440], 16384]],
            [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("mode"), 61440], 32768],
            [
                sym("progn"),
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("sb"), 2],
                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                    ],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 7],
                [sym("ret")]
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
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("b"), sym("i64")], [sym("n"), sym("i64")], [sym("c"), sym("i64")], [sym("e"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_read_stream", sym("fd"), sym("arg1")],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("b")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("n")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, sym("c")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, sym("e")],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("u>"), sym("fsize"), 268435456],
            [
                sym("progn"),
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("and"), [sym("<="), sym("fsize"), 4096], [sym("!="), sym("arg1"), 0]],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("fsize")],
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
                                    [sym("+"), sym("arg1"), sym("off")],
                                    [sym("-"), sym("fsize"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("arg1")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("off")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("cap"), sym("i64"), [sym("and"), [sym("+"), sym("fsize"), 4095], -4096]],
                [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("cap"), 3, 34, -1, 0]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                    [sym("ret")]
                ]
            ],
            [
                sym("let"),
                [[sym("off"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("off"), sym("fsize")],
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
                                    [sym("+"), sym("buf"), sym("off")],
                                    [sym("-"), sym("fsize"), sym("off")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("buf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("off")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, sym("cap")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ]
    ]]]]

# Emit dispatch for writes, appends, and bytes-write-file.
# local
def xa_acr_dio_dispatch_write():
    return [
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("op"), 2], [sym("=="), sym("op"), 3]],
            [
                sym("let*"),
                [
                    [sym("sb"), sym("i64"), sym("arg3")],
                    [sym("base_fl"), sym("i64"), [sym("if"), [sym("=="), sym("op"), 2], 526913, 527425]],
                    [
                        sym("oflags"),
                        sym("i64"),
                        [
                            sym("or"),
                            sym("base_fl"),
                            [sym("if"), [sym("or"), [sym("=="), sym("op"), 3], [sym("=="), sym("sb"), 2]], sym("nofollow"), 0]
                        ]
                    ],
                    [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("arg0"), sym("oflags"), 420]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("fd"), -6],
                                [sym("!="), sym("sb"), 2],
                                [sym("=="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                                    [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]],
                                    [
                                        sym("mode"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("<"), sym("src"), 0],
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("src"), 0], [sym("=="), [sym("and"), sym("mode"), 61440], 4096]],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, -1],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, [sym("and"), sym("oflags"), -65]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 7],
                                        [sym("ret")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
                            [
                                sym("mode"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("src"), 0],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("mode"), 61440], 32768]],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("wst"), sym("i64")], [sym("woff"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_write_nonblock", sym("fd"), sym("arg1"), sym("arg2")],
                    [
                        sym("if"),
                        [sym("=="), sym("wst"), 1],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("sb"), 2],
                                    [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                    [sym("ret")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("fd")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("woff")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, [sym("and"), sym("oflags"), -65]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 7],
                            [sym("ret")]
                        ]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("job")],
                        88,
                        [sym("if"), [sym("<"), sym("wst"), 0], 1, 0]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 4],
            [
                sym("let*"),
                [
                    [sym("m"), sym("i64"), [sym("and"), sym("arg3"), 4095]],
                    [sym("sb"), sym("i64"), [sym("sar"), sym("arg3"), 16]],
                    [
                        sym("oflags"),
                        sym("i64"),
                        [sym("or"), 526913, [sym("if"), [sym("=="), sym("sb"), 2], sym("nofollow"), 0]]
                    ],
                    [sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100, sym("arg0"), sym("oflags"), sym("m")]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fd"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("fd"), -6],
                                [sym("!="), sym("sb"), 2],
                                [sym("=="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                                    [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]],
                                    [
                                        sym("st_mode"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("<"), sym("src"), 0],
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("src"), 0], [sym("=="), [sym("and"), sym("st_mode"), 61440], 4096]],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, -1],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, [sym("and"), sym("oflags"), -65]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 7],
                                        [sym("ret")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("let*"),
                        [
                            [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                            [sym("src"), sym("i64"), [sym("call"), "rt_acr_dio_stat_fd", sym("fd"), sym("st_i")]],
                            [
                                sym("st_mode"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("src"), 0],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("st_mode"), 61440], 32768]],
                            [
                                sym("progn"),
                                [sym("sys-void"), sym("close"), sym("fd")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("wst"), sym("i64")], [sym("woff"), sym("i64")]],
                    [sym("call"), "rt_acr_dio_write_nonblock", sym("fd"), sym("arg1"), sym("arg2")],
                    [
                        sym("if"),
                        [sym("=="), sym("wst"), 1],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("sb"), 2],
                                    [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("close"), sym("fd")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                                    [sym("ret")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("fd")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("woff")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, [sym("and"), sym("oflags"), -65]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 7],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("wst"), 0],
                        [
                            sym("progn"),
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                            [sym("ret")]
                        ]
                    ],
                    [sym("sys-void"), sym("fchmod"), sym("fd"), sym("m")],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                    [sym("ret")]
                ]
            ]
        ]
    ]

# Emit dispatch for stat, mkdir, rename, and unlink jobs.
# local
def xa_acr_dio_dispatch_stat():
    return [
        [
            sym("if"),
            [sym("=="), sym("op"), 5],
            [
                sym("let*"),
                [
                    [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                    [sym("rc"), sym("i64"), [sym("call"), "rt_acr_dio_stat_path", sym("arg0"), sym("st_i")]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [
                    sym("if"),
                    [sym(">="), sym("rc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            64,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            72,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            80,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 16]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 6],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("mkdirat"), -100, sym("arg0"), 493]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 7],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("renameat"), -100, sym("arg0"), -100, sym("arg1")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 8],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("unlinkat"), -100, sym("arg0"), 0]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ]
    ]

# Emit dispatch for the remaining path operations, stdin, and subprocess jobs.
# local
def xa_acr_dio_dispatch_paths_and_proc():
    return [
        [
            sym("if"),
            [sym("=="), sym("op"), 10],
            [
                sym("let*"),
                [
                    [sym("st_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48]]],
                    [
                        sym("rc"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dio_stat_at", -100, sym("arg0"), 2304, 256, sym("st_i")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [
                    sym("if"),
                    [sym(">="), sym("rc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            64,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            72,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 8]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("job")],
                            80,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st_i")], 16]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 11],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("readlinkat"), -100, sym("arg0"), sym("arg1"), 4096]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 12],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("getcwd"), sym("arg0"), 4096]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 13],
            [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_exec_readdir", sym("arg0"), sym("arg1"), sym("job")],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 14],
            [
                sym("progn"),
                [sym("call-void"), "rt_acr_dio_fd_read_line", 0, 0, sym("arg0"), sym("job")],
                [sym("ret")]
            ]
        ],
        [
            sym("impl"),
            [
                sym("android"),
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 15], [sym("=="), sym("op"), 16]],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1], [sym("ret")]]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("if"),
                    [sym("=="), sym("op"), 15],
                    [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_sys_exec", sym("job")], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 16],
                    [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_spawn", sym("job")], [sym("ret")]]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 17],
            [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_write", sym("job")], [sym("ret")]]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 18],
            [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_read_line", sym("job")], [sym("ret")]]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 19],
            [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")], [sym("ret")]]
        ]
    ]

# Emit dispatch for SHM waits and both slow-lane stream handoffs.
# local
def xa_acr_dio_dispatch_ring_and_streams():
    return [
        [
            sym("if"),
            [sym("=="), sym("op"), 20],
            [
                sym("let"),
                [
                    [sym("wst"), sym("i64"), 0],
                    [sym("spin"), sym("i64"), 4000],
                    [sym("scnt"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_slow"]],
                    [sym("blocked"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                            [
                                sym("slice_dl"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("now"), 0], [sym("<"), [sym("-"), sym("arg1"), sym("now")], 100000000]],
                                    sym("arg1"),
                                    [sym("+"), sym("now"), 100000000]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("wst"),
                            [sym("call"), "rt_w1s_shm_call_wait", sym("arg0"), sym("spin"), sym("slice_dl")]
                        ],
                        [sym("set!"), sym("spin"), 0],
                        [sym("if"), [sym("!="), sym("wst"), 0], [sym("break")]],
                        [
                            sym("let"),
                            [[sym("now2"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("now2"), 0], [sym(">="), sym("now2"), sym("arg1")]],
                                [sym("break")]
                            ]
                        ],
                        [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0], [sym("break")]],
                        [
                            sym("if"),
                            [sym("=="), sym("blocked"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("blocked"), 1],
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, 1]
                            ]
                        ],
                        [sym("call-void"), "rt_acr_dio_fast_maybe_grow"]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("blocked"), 0],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("scnt")], 0, -1]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("wst")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 21],
            [
                sym("let-mv"),
                [[sym("b"), sym("i64")], [sym("n"), sym("i64")], [sym("c"), sym("i64")], [sym("e"), sym("i64")]],
                [sym("call"), "rt_acr_dio_read_stream_slow", sym("arg0"), sym("arg1"), sym("job")],
                [sym("sys-void"), sym("close"), sym("arg0")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("b")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, sym("n")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, sym("c")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, sym("e")],
                [sym("ret")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("op"), 22],
            [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_write_slow", sym("job")], [sym("ret")]]
        ]
    ]

# Emit the cancellable lock wait and filesystem sync operations for fd jobs.
# local
def xa_acr_dio_pool_fd():
    return [
        [
            sym("routine"),
            "rt_acr_dio_flock_identity",
            [[sym("job"), sym("i64")], [sym("fd"), sym("i64")], [sym("capture"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), -9]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("st"), sym("ptr"), [sym("alloca"), 144]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("sys"), sym("fstat"), sym("fd"), [sym("ptr->i64"), sym("st")]], 0],
                            [sym("ret"), -9]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("dev"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                                [sym("ino"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("capture"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 40, sym("dev")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 48, sym("ino")]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), sym("dev"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                                        [sym("!="), sym("ino"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]]
                                    ],
                                    [sym("ret"), -9]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_flock_wait",
            [[sym("job"), sym("i64")], [sym("fd"), sym("i64")], [sym("op"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), -4]],
                [
                    sym("while"),
                    [sym("=="), sym("rc"), -4],
                    [sym("if"), [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0], [sym("ret"), -125]],
                    [
                        sym("impl"),
                        [
                            sym("acr-lib"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0],
                                    0
                                ],
                                [sym("ret"), -125]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_dio_flock_identity", sym("job"), sym("fd"), 0], 0],
                        [sym("ret"), -9]
                    ],
                    [sym("set!"), sym("rc"), [sym("sys"), sym("flock"), sym("fd"), sym("op")]]
                ],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_sync_dir",
            [[sym("cpath"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("flags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 589824, 540672]],
                    [sym("fd"), sym("i64"), -4],
                    [sym("rc"), sym("i64"), -4]
                ],
                [
                    sym("while"),
                    [sym("=="), sym("fd"), -4],
                    [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100, sym("cpath"), sym("flags"), 0]]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), sym("fd")]],
                [
                    sym("while"),
                    [sym("=="), sym("rc"), -4],
                    [sym("set!"), sym("rc"), [sym("sys"), sym("fsync"), sym("fd")]]
                ],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_exec_fd",
            [
                [sym("job"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("arg0"), sym("i64")],
                [sym("arg1"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), -4]],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 23],
                    [
                        sym("set!"),
                        sym("rc"),
                        [sym("call"), "rt_acr_dio_flock_wait", sym("job"), sym("arg0"), sym("arg1")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("op"), 24],
                        [
                            sym("while"),
                            [sym("=="), sym("rc"), -4],
                            [sym("set!"), sym("rc"), [sym("sys"), sym("fdatasync"), sym("arg0")]]
                        ],
                        [sym("set!"), sym("rc"), [sym("call"), "rt_acr_dio_sync_dir", sym("arg0")]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")]
            ]
        ]
    ]

# Emit worker dispatch, splicing op fragments under the same job locals.
# local
def xa_acr_dio_pool_dispatch():
    return [[sym("routine"), "rt_acr_dio_exec_job", [[sym("job"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [[sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16]], [sym("arg0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]], [sym("arg1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]], [sym("arg2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]], [sym("arg3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]], [sym("nofollow"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 131072, 32768]]], *xa_acr_dio_dispatch_read(), *xa_acr_dio_dispatch_write(), *xa_acr_dio_dispatch_stat(), *xa_acr_dio_dispatch_paths_and_proc(), *xa_acr_dio_dispatch_ring_and_streams(), [sym("if"), [sym("and"), [sym(">="), sym("op"), 23], [sym("<="), sym("op"), 25]], [sym("call-void"), "rt_acr_dio_exec_fd", sym("job"), sym("op"), sym("arg0"), sym("arg1")]]]]]

# Emit lane selection and OS thread creation.
# local
def xa_acr_dio_pool_spawn():
    return [
        [
            sym("routine"),
            "rt_acr_dio_op_is_fast",
            [[sym("op"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("and"), [sym(">="), sym("op"), 1], [sym("<="), sym("op"), 8]],
                        [sym("and"), [sym(">="), sym("op"), 10], [sym("<="), sym("op"), 13]],
                        [sym("=="), sym("op"), 20]
                    ],
                    1,
                    0
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_spawn_worker",
            [[sym("wid"), sym("i64")], [sym("lane"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("entry"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("lane"), 0],
                                    [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                                    [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), -1]],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [sym("call"), "rt_pal_thread_spawn_tc", sym("entry"), sym("wid"), sym("tc"), sym("tid_out")],
                                0
                            ],
                            [sym("progn"), [sym("sys-void"), sym("munmap"), sym("tc"), 131072], [sym("ret"), -1]]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [
                            [sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]],
                            [sym("tid_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("entry"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("lane"), 0],
                                    [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                                    [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), -1]],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [sym("call"), "rt_pal_thread_spawn_tc", sym("entry"), sym("wid"), sym("tc"), sym("tid_out")],
                                0
                            ],
                            [sym("progn"), [sym("sys-void"), sym("munmap"), sym("tc"), 131072], [sym("ret"), -1]]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 524288, 3, 34, -1, 0]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("stk"), 0], [sym("u>"), sym("stk"), -4096]],
                            [sym("ret"), -1]
                        ],
                        [
                            sym("if"),
                            [sym("<"), [sym("sys"), sym("mprotect"), sym("stk"), 4096, 0], 0],
                            [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 524288], [sym("ret"), -1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tc"),
                                    sym("i64"),
                                    [sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, [sym("+"), sym("stk"), 65536], 0, 0, 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [sym("progn"), [sym("sys-void"), sym("munmap"), sym("stk"), 524288], [sym("ret"), -1]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("entry"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("lane"), 0],
                                            [sym("sym-addr"), "rt_acr_dio_fast_worker_entry"],
                                            [sym("sym-addr"), "rt_acr_dio_worker_entry"]
                                        ]
                                    ],
                                    [
                                        sym("tid"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_clone_thread",
                                            sym("entry"),
                                            sym("wid"),
                                            [sym("+"), sym("stk"), 524272],
                                            sym("tc")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("tid"), 0],
                                    [
                                        sym("progn"),
                                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                        [sym("sys-void"), sym("munmap"), sym("stk"), 524288],
                                        [sym("ret"), -1]
                                    ]
                                ],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit elastic growth for both lanes and lane-specific job classification.
# local
def xa_acr_dio_pool_grow():
    return [
        [
            sym("routine"),
            "rt_acr_dio_maybe_grow",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0]
                    ],
                    [
                        sym("q"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_queued"]], 0]
                    ],
                    [
                        sym("r"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_running"]], 0]
                    ],
                    [
                        sym("s"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_slow"]], 0]
                    ],
                    [
                        sym("b"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_readers"]], 0]
                    ],
                    [
                        sym("base"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_base"]], 0]
                    ],
                    [
                        sym("lim"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("b"), 56], [sym("<"), [sym("+"), sym("base"), sym("s")], 64]],
                            64,
                            [sym("+"), sym("base"), sym("s")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("q"), 0],
                        [sym("<="), [sym("+"), sym("q"), sym("r")], sym("nw")],
                        [sym(">="), sym("nw"), sym("lim")],
                        [sym(">="), sym("nw"), 64]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("set!"),
                        sym("nw"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("q"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_queued"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("r"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_running"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("s"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_slow"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("b"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_readers"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("lim"),
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("b"), 56], [sym("<"), [sym("+"), sym("base"), sym("s")], 64]],
                            64,
                            [sym("+"), sym("base"), sym("s")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">"), sym("q"), 0],
                            [sym(">"), [sym("+"), sym("q"), sym("r")], sym("nw")],
                            [sym("<"), sym("nw"), sym("lim")],
                            [sym("<"), sym("nw"), 64]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 0], 0],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]],
                                0,
                                [sym("+"), sym("nw"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_blocked_maybe_grow",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_acr_dio_maybe_grow"],
            [
                sym("let*"),
                [
                    [sym("d"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]],
                    [sym("s"), sym("i64"), [sym("sym-addr"), "acr_dio_slow"]],
                    [sym("n"), sym("i64"), [sym("sym-addr"), "acr_dio_nworkers"]],
                    [sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("d")], 0], 0],
                        [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("s")], 0], sym("nw")],
                        [sym(">="), sym("nw"), 64]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [sym("set!"), sym("nw"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("n")], 0]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("d")], 0], 0],
                            [sym(">="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("s")], 0], sym("nw")],
                            [sym("<"), sym("nw"), 64]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 0], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("n")], 0, [sym("+"), sym("nw"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_fast_maybe_grow",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]], 0]
                    ],
                    [
                        sym("q"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_queued"]], 0]
                    ],
                    [
                        sym("r"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_running"]], 0]
                    ],
                    [
                        sym("s"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_slow"]], 0]
                    ],
                    [
                        sym("b"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_readers"]], 0]
                    ],
                    [
                        sym("base"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_base"]], 0]
                    ],
                    [
                        sym("lim"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("b"), 24], [sym("<"), [sym("+"), sym("base"), sym("s")], 25]],
                            25,
                            [sym("+"), sym("base"), sym("s")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("q"), 0],
                        [sym("<="), [sym("+"), sym("q"), sym("r")], sym("nw")],
                        [sym(">="), sym("nw"), sym("lim")],
                        [sym(">="), sym("nw"), 32]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_init_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("set!"),
                        sym("nw"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("q"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_queued"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("r"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_running"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("s"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_slow"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("b"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_readers"]], 0]
                    ],
                    [
                        sym("set!"),
                        sym("lim"),
                        [
                            sym("if"),
                            [sym("and"), [sym(">="), sym("b"), 24], [sym("<"), [sym("+"), sym("base"), sym("s")], 25]],
                            25,
                            [sym("+"), sym("base"), sym("s")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">"), sym("q"), 0],
                            [sym(">"), [sym("+"), sym("q"), sym("r")], sym("nw")],
                            [sym("<"), sym("nw"), sym("lim")],
                            [sym("<"), sym("nw"), 32]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_acr_dio_spawn_worker", sym("nw"), 1], 0],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]],
                                0,
                                [sym("+"), sym("nw"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_job_blocking",
            [[sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("op"), 14],
                            [sym("and"), [sym(">="), sym("op"), 18], [sym("<="), sym("op"), 21]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ]
    ]

# Emit cancellation and resource cleanup for queued work.
# local
def xa_acr_dio_pool_cancel():
    return [
        [
            sym("routine"),
            "rt_acr_dio_cancel_job",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("op"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16]],
                    [sym("arg0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 24]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 21], [sym("=="), sym("op"), 22]],
                    [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("arg0"), 0], [sym("sys-void"), sym("close"), sym("arg0")]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 18],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                        [sym("call-void"), "rt_acr_dio_cancel_proc", sym("job"), sym("arg0")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 6],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 19],
                    [sym("progn"), [sym("call-void"), "rt_acr_dio_exec_proc_wait", sym("job")], [sym("ret")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 20],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 88, 0],
                        [sym("ret")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 64, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 72, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 80, 0],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("job")],
                    88,
                    [sym("if"), [sym("=="), sym("op"), 14], 0, 1]
                ]
            ]
        ]
    ]

# Emit constant-time FIFO link updates and the wake-free flock requeue.
# local
def xa_acr_dio_pool_queues():
    return [
        [
            sym("routine"),
            "rt_acr_dio_append_locked",
            [[sym("job"), sym("i64")], [sym("head"), sym("i64")], [sym("tail"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0, 0],
            [
                sym("let"),
                [[sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0]]],
                [
                    sym("if"),
                    [sym("=="), sym("prev"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("head")], 0, sym("job")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 0, sym("job")]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0, sym("job")]
        ],
        [
            sym("routine"),
            "rt_acr_dio_unlink_locked",
            [
                [sym("job"), sym("i64")],
                [sym("prev"), sym("i64")],
                [sym("head"), sym("i64")],
                [sym("tail"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("next"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 0, 0],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("if"), [sym("=="), sym("prev"), 0], sym("head"), sym("prev")]],
                    0,
                    sym("next")
                ],
                [
                    sym("if"),
                    [sym("=="), sym("next"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tail")], 0, sym("prev")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_retry_head_locked",
            None,
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("short_head"), sym("i64"), [sym("sym-addr"), "acr_dio_d_head"]],
                    [sym("long_head"), sym("i64"), [sym("sym-addr"), "acr_dio_d_backoff_head"]],
                    [sym("short_job"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("short_head")], 0]],
                    [sym("long_job"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("long_head")], 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("long_job"), 0],
                        [
                            sym("and"),
                            [sym("!="), sym("short_job"), 0],
                            [
                                sym("<="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("short_job")], 96],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("long_job")], 96]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("short_job"), sym("short_head"), [sym("sym-addr"), "acr_dio_d_tail"]]
                ],
                [sym("ret"), sym("long_job"), sym("long_head"), [sym("sym-addr"), "acr_dio_d_backoff_tail"]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_defer_flock",
            [[sym("job"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("qlk"), sym("i64"), [sym("sym-addr"), "acr_dio_q_lock"]],
                    [sym("dcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]]
                ],
                [sym("call-void"), "rt_spin_lock", sym("qlk")],
                [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                        sym("if"),
                        [sym(">="), sym("now"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0]],
                                [sym("step"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 104]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("step"), 4],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 104, [sym("+"), sym("step"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("step"), 4], [sym("=="), sym("n"), 0]],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96, [sym("+"), sym("now"), 5000000]],
                                    [
                                        sym("call-void"),
                                        "rt_acr_dio_append_locked",
                                        sym("job"),
                                        [sym("sym-addr"), "acr_dio_d_head"],
                                        [sym("sym-addr"), "acr_dio_d_tail"]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 96, [sym("+"), sym("now"), 25000000]],
                                    [
                                        sym("call-void"),
                                        "rt_acr_dio_append_locked",
                                        sym("job"),
                                        [sym("sym-addr"), "acr_dio_d_backoff_head"],
                                        [sym("sym-addr"), "acr_dio_d_backoff_tail"]
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0, [sym("+"), sym("n"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("qlk")],
                    [sym("ret"), [sym("if"), [sym("<"), sym("now"), 0], sym("now"), 0]]
                ]
            ]
        ]
    ]

# Emit the shared worker loop, including the slow lane's exclusive retry role.
# local
def xa_acr_dio_pool_worker():
    return [[sym("routine"), "rt_acr_dio_worker_loop", [[sym("lane"), sym("i64")], [sym("wid"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let"), [
        [
            sym("qlk"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_q_lock"],
                [sym("sym-addr"), "acr_dio_q_lock"]
            ]
        ],
        [
            sym("qhd"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_q_head"],
                [sym("sym-addr"), "acr_dio_q_head"]
            ]
        ],
        [
            sym("qtl"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_q_tail"],
                [sym("sym-addr"), "acr_dio_q_tail"]
            ]
        ],
        [
            sym("qft"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_q_futex"],
                [sym("sym-addr"), "acr_dio_q_futex"]
            ]
        ],
        [
            sym("qcnt"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_queued"],
                [sym("sym-addr"), "acr_dio_queued"]
            ]
        ],
        [
            sym("rcnt"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_running"],
                [sym("sym-addr"), "acr_dio_running"]
            ]
        ],
        [
            sym("bcnt"),
            sym("i64"),
            [
                sym("if"),
                [sym("!="), sym("lane"), 0],
                [sym("sym-addr"), "acr_dio_fast_readers"],
                [sym("sym-addr"), "acr_dio_readers"]
            ]
        ],
        [sym("bcap"), sym("i64"), [sym("if"), [sym("!="), sym("lane"), 0], 24, 56]],
        [sym("dcnt"), sym("i64"), [sym("sym-addr"), "acr_dio_deferred"]],
        [sym("owner"), sym("i64"), [sym("sym-addr"), "acr_dio_retry_owner"]],
        [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
        [sym("token"), sym("i64"), [sym("+"), sym("wid"), 1]],
        [sym("last_ready"), sym("i64"), 0]
    ], [sym("while"), [sym("=="), 1, 1], [
        sym("let"),
        [
            [sym("job"), sym("i64"), 0],
            [sym("first"), sym("i64"), 0],
            [sym("dhead"), sym("i64"), 0],
            [sym("dtail"), sym("i64"), 0],
            [sym("flock_ns"), sym("i64"), 0],
            [sym("prev"), sym("i64"), 0],
            [sym("blk"), sym("i64"), 0],
            [sym("can_cancel"), sym("i64"), 0],
            [sym("wait_ns"), sym("i64"), 0],
            [sym("wake_retry"), sym("i64"), 0],
            [sym("stopping"), sym("i64"), 0],
            [sym("seq"), sym("i64"), 0],
            [sym("picked_cnt"), sym("i64"), sym("qcnt")]
        ],
        [sym("call-void"), "rt_spin_lock", sym("qlk")],
        [
            sym("if"),
            [sym("=="), sym("lane"), 0],
            [
                sym("let"),
                [[sym("who"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("who"), 0],
                        [sym("=="), sym("who"), sym("token")],
                        [sym("=="), sym("who"), [sym("-"), 0, sym("token")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dcnt")], 0], 0],
                        [
                            sym("if"),
                            [sym("!="), sym("who"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0, 0]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("head_job"), sym("i64")], [sym("head_cell"), sym("i64")], [sym("tail_cell"), sym("i64")]],
                            [sym("call"), "rt_acr_dio_retry_head_locked"],
                            [sym("set!"), sym("first"), sym("head_job")],
                            [sym("set!"), sym("dhead"), sym("head_cell")],
                            [sym("set!"), sym("dtail"), sym("tail_cell")],
                            [
                                sym("let"),
                                [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("now"), 0],
                                    [
                                        sym("set!"),
                                        sym("flock_ns"),
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 96], sym("now")]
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
                sym("or"),
                [sym("=="), sym("last_ready"), 0],
                [sym("=="), sym("first"), 0],
                [sym(">"), sym("flock_ns"), 0]
            ],
            [
                sym("progn"),
                [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qhd")], 0]],
                [
                    sym("while"),
                    [sym("!="), sym("job"), 0],
                    [sym("set!"), sym("blk"), [sym("call"), "rt_acr_dio_job_blocking", sym("job")]],
                    [sym("if"), [sym("=="), sym("blk"), 0], [sym("break")]],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_dio_cancelled", sym("job")], 0],
                        [sym("progn"), [sym("set!"), sym("can_cancel"), 1], [sym("break")]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0], sym("bcap")],
                        [sym("break")]
                    ],
                    [sym("set!"), sym("prev"), sym("job")],
                    [sym("set!"), sym("job"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 0]]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("job"), 0],
            [
                sym("progn"),
                [sym("set!"), sym("last_ready"), 1],
                [sym("call-void"), "rt_acr_dio_unlink_locked", sym("job"), sym("prev"), sym("qhd"), sym("qtl")],
                [
                    sym("if"),
                    [sym("!="), sym("first"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0, 0],
                        [sym("set!"), sym("wake_retry"), 1],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0, 1]
                    ]
                ]
            ],
            [
                sym("progn"),
                [sym("set!"), sym("seq"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0]],
                [
                    sym("impl"),
                    [
                        sym("acr-lib"),
                        [
                            sym("set!"),
                            sym("stopping"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_lib_stopping"]], 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("first"), 0],
                    [sym("if"), [sym("!="), sym("prev"), 0], [sym("set!"), sym("wait_ns"), 20000000]],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("stopping"), 0], [sym("<="), sym("flock_ns"), 0]],
                        [
                            sym("progn"),
                            [sym("set!"), sym("job"), sym("first")],
                            [sym("set!"), sym("blk"), 0],
                            [sym("set!"), sym("last_ready"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0, sym("token")],
                            [sym("set!"), sym("picked_cnt"), sym("dcnt")],
                            [sym("call-void"), "rt_acr_dio_unlink_locked", sym("job"), 0, sym("dhead"), sym("dtail")]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("owner")], 0, [sym("-"), 0, sym("token")]],
                            [
                                sym("set!"),
                                sym("wait_ns"),
                                [sym("if"), [sym(">"), sym("flock_ns"), 5000000], 5000000, sym("flock_ns")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("job"), 0],
            [
                sym("progn"),
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("picked_cnt")],
                    0,
                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("picked_cnt")], 0], 1]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("rcnt")], 0, 1],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("blk"), 0], [sym("=="), sym("can_cancel"), 0]],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0, 1]
                ]
            ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("qlk")],
        [
            sym("if"),
            [sym("!="), sym("wake_retry"), 0],
            [sym("sys-void"), sym("futex"), sym("qft"), 129, 1, 0, 0, 0]
        ],
        [
            sym("if"),
            [sym("=="), sym("job"), 0],
            [
                sym("progn"),
                [sym("if"), [sym("!="), sym("stopping"), 0], [sym("break")]],
                [
                    sym("if"),
                    [sym(">"), sym("wait_ns"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, sym("wait_ns")],
                        [sym("sys-void"), sym("futex"), sym("qft"), 128, sym("seq"), sym("ts"), 0, 0]
                    ],
                    [sym("sys-void"), sym("futex"), sym("qft"), 128, sym("seq"), 0, 0, 0]
                ],
                [sym("continue")]
            ]
        ],
        [
            sym("let"),
            [[sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8]]],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120, -1],
            [
                sym("if"),
                [sym("!="), sym("can_cancel"), 0],
                [sym("call-void"), "rt_acr_dio_cancel_job", sym("job")],
                [sym("call-void"), "rt_acr_dio_exec_job", sym("job")]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("rcnt")], 0, -1],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("blk"), 0], [sym("=="), sym("can_cancel"), 0]],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("bcnt")], 0, -1]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("lane"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16], 23],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 56], -11]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_acr_dio_defer_flock", sym("job")]]],
                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("continue")]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 56, sym("rc")]
                ]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("job")], 120, 1],
            [sym("call-void"), "rt_acr_wake_from_io", sym("act")],
            [sym("call-void"), "rt_acr_desc_release", sym("act")]
        ]
    ]]]]]

# Emit the native entrypoints for the two dirty lanes.
# local
def xa_acr_dio_pool_worker_entries():
    return [
        [
            sym("routine"),
            "rt_acr_dio_worker_entry",
            [[sym("wid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_dio_worker_loop", 0, sym("wid")]
        ],
        [
            sym("routine"),
            "rt_acr_dio_fast_worker_entry",
            [[sym("wid"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_acr_dio_worker_loop", 1, sym("wid")]
        ]
    ]

# Emit the per-lane lazy pool initialization routines.
# local
def xa_acr_dio_pool_init():
    return [
        [
            sym("routine"),
            "rt_acr_dio_ensure",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0],
                    0
                ],
                [sym("ret")]
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [
                sym("let"),
                [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_init_lock"]]],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("nw"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                [sym("val->i64"), [sym("data"), "acr_d_env_dirty_workers"]],
                                24,
                                2,
                                1,
                                16
                            ]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_base"]], 0, sym("nw")],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_nworkers"]],
                        0,
                        sym("nw")
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nw")],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_dio_spawn_worker", sym("i"), 0], 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_dio_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_inited"]], 0, 1],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_fast_ensure",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0],
                    0
                ],
                [sym("ret")]
            ],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [
                sym("let"),
                [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_dio_fast_init_lock"]]],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("nw"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_parse_env_u64",
                                [sym("val->i64"), [sym("data"), "acr_d_env_dirty_workers"]],
                                24,
                                2,
                                1,
                                16
                            ]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_base"]],
                        0,
                        sym("nw")
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_nworkers"]],
                        0,
                        sym("nw")
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nw")],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_acr_dio_spawn_worker", sym("i"), 1], 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_dio_init_err"]],
                                [sym("ret")]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_dio_fast_inited"]], 0, 1],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")]
                ]
            ]
        ]
    ]

# Emit the job enqueue, actor park, and final completion handshake.
# local
def xa_acr_dio_pool_submit():
    return [
        [
            sym("routine"),
            "rt_acr_dio_enqueue",
            [[sym("job"), sym("i64")], [sym("fast"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("qlk"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fast"), 0],
                            [sym("sym-addr"), "acr_dio_fast_q_lock"],
                            [sym("sym-addr"), "acr_dio_q_lock"]
                        ]
                    ],
                    [
                        sym("qhd"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fast"), 0],
                            [sym("sym-addr"), "acr_dio_fast_q_head"],
                            [sym("sym-addr"), "acr_dio_q_head"]
                        ]
                    ],
                    [
                        sym("qtl"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fast"), 0],
                            [sym("sym-addr"), "acr_dio_fast_q_tail"],
                            [sym("sym-addr"), "acr_dio_q_tail"]
                        ]
                    ],
                    [
                        sym("qft"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fast"), 0],
                            [sym("sym-addr"), "acr_dio_fast_q_futex"],
                            [sym("sym-addr"), "acr_dio_q_futex"]
                        ]
                    ],
                    [
                        sym("qcnt"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("fast"), 0],
                            [sym("sym-addr"), "acr_dio_fast_queued"],
                            [sym("sym-addr"), "acr_dio_queued"]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("qlk")],
                [sym("call-void"), "rt_acr_dio_append_locked", sym("job"), sym("qhd"), sym("qtl")],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("qcnt")],
                    0,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("qcnt")], 0], 1]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("qft")], 0, 1],
                [sym("call-void"), "rt_spin_unlock", sym("qlk")],
                [sym("sys-void"), sym("futex"), sym("qft"), 129, 1, 0, 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_dio_submit_and_wait",
            [[sym("act"), sym("i64")], [sym("job"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("fast"),
                        sym("i64"),
                        [sym("call"), "rt_acr_dio_op_is_fast", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 16]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("fast"), 0],
                    [sym("call-void"), "rt_acr_dio_fast_ensure"],
                    [sym("call-void"), "rt_acr_dio_ensure"]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 8, sym("act")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 120, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0],
                [
                    sym("let"),
                    [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]], [sym("tc"), sym("i64"), 0]],
                    [sym("call-void"), "rt_spin_lock", sym("mlk")],
                    [sym("set!"), sym("tc"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32]],
                    [
                        sym("if"),
                        [sym("!="), sym("tc"), 0],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984]], 0, sym("job")]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("mlk")]
                ],
                [sym("call-void"), "rt_acr_dio_enqueue", sym("job"), sym("fast")],
                [
                    sym("if"),
                    [sym("!="), sym("fast"), 0],
                    [sym("call-void"), "rt_acr_dio_fast_maybe_grow"],
                    [sym("call-void"), "rt_acr_dio_maybe_grow"]
                ],
                [
                    sym("while"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("job")], 120], 1],
                    [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
                ],
                [
                    sym("let"),
                    [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]], [sym("tc"), sym("i64"), 0]],
                    [sym("call-void"), "rt_spin_lock", sym("mlk")],
                    [sym("set!"), sym("tc"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 32]],
                    [
                        sym("if"),
                        [sym("!="), sym("tc"), 0],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984]], 0],
                                sym("job")
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122984]], 0, 0]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("mlk")]
                ]
            ]
        ]
    ]

# Collect detached-buffer, job, and worker routines in declaration order.
def xa_acr_dio_pool_routines():
    return [*xa_acr_dio_pool_buffers(), *xa_acr_dio_pool_streams(), *xa_acr_dio_pool_stat(), *xa_acr_dio_pool_exec_buffers(), *xa_acr_dio_pool_line_readiness(), *xa_acr_dio_pool_lines(), *xa_acr_dio_pool_readdir(), *xa_acr_dio_pool_exec_failure(), *xa_acr_dio_pool_exec(), *xa_acr_dio_pool_child_state(), *xa_acr_dio_pool_proc_spawn(), *xa_acr_dio_pool_proc_pipes(), *xa_acr_dio_pool_proc_wait(), *xa_acr_dio_pool_write_slow(), *xa_acr_dio_pool_fd(), *xa_acr_dio_pool_dispatch(), *xa_acr_dio_pool_spawn(), *xa_acr_dio_pool_grow(), *xa_acr_dio_pool_cancel(), *xa_acr_dio_pool_queues(), *xa_acr_dio_pool_worker(), *xa_acr_dio_pool_worker_entries(), *xa_acr_dio_pool_init(), *xa_acr_dio_pool_submit()]

