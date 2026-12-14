# [Alien pure view (python) | 97 fns, 0 structs | 0 effectful]
from __future__ import annotations
from typing import Annotated
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_at(v, i):  # at: string -> byte code; negative i counts from the end (out of range raises as for vec; a list `at` yields nil)
    if v is None: return None
    return v.encode("utf-8", "surrogateescape")[i] if isinstance(v, str) else v[i]
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Returns static data forms: fd/adler error messages, 4 KiB CRC32C table, 1 KiB wasm32 IEEE CRC-32 table,
# and 8 KiB native slicing-by-8 IEEE CRC-32 table.
def xa_air_rt_w1f_data():
    return [
        [sym("data"), "rt_d_w1f_bad_u8v", "string", "fd-*: expected u8-vec"],
        [
            sym("data"),
            "rt_d_w1f_bad_adler_state",
            "string",
            "adler32-*: non-canonical state (expected a, b in 0..65520)"
        ],
        [sym("data"), "rt_d_w1f_bad_adler_len", "string", "adler32-combine: len2 must be non-negative"],
        [sym("data"), "rt_d_w1f_no_hw_media", "string", "ALIEN_NO_HW_MEDIA"],
        [sym("data"), "rt_d_w1f_a64_crc32", "string", "ALIEN_A64_CRC32"],
        [sym("data"), "rt_d_w1f_crc32c_tab", "raw", xa_air_rt_w1f_crc_table_bytes()],
        [sym("data"), "rt_d_w1f_crc32_ieee_t0", "raw", xa_air_rt_w1f_crc_ieee_t0_bytes()],
        [sym("data"), "rt_d_w1f_crc32_ieee_s8", "raw", xa_air_rt_w1f_crc_ieee_s8_bytes()],
        [sym("data"), "rt_d_w1r5_qrecip", "raw", xa_air_rt_w1r5_qrecip_bytes()]
    ]

# Translate portable Alien open-flags bitmask to Linux kernel flags, always OR-ing O_CLOEXEC.
# Portable: 0=RDONLY 1=WRONLY 2=RDWR 4=CREAT 8=EXCL 16=TRUNC 32=APPEND 64=NOFOLLOW 128=NONBLOCK 256=REGONLY.
# When NONBLOCK or REGONLY is set, also OR O_NOCTTY (256) so opening a tty device never acquires a controlling terminal.
def xa_air_rt_w1f_open_flags_routine():
    return [
        sym("routine"),
        "rt_w1f_flags",
        [[sym("af"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [[sym("mode"), sym("i64"), [sym("and"), sym("af"), 3]], [sym("kf"), sym("i64"), sym("mode")]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 4], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 64]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 8], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 128]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 16], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 512]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 32], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 1024]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 64], 0],
                [
                    sym("set!"),
                    sym("kf"),
                    [sym("or"), sym("kf"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 131072, 32768]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 128], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 2048]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("af"), 384], 0],
                [sym("set!"), sym("kf"), [sym("or"), sym("kf"), 256]]
            ],
            [sym("ret"), [sym("or"), sym("kf"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 524288, 524288]]]
        ]
    ]

# Returns the fd-open builtin routine: opens a file by path with portable flags, returns fd or -errno.
# When portable flag 256 (REGONLY) is set, verifies S_IFREG on the open fd via kernel rt_w1s_stat_fd (zero /proc dep).
def xa_air_rt_w1f_fd_open_routine():
    return [
        sym("routine"),
        "rt_b_fd_open",
        [[sym("path"), sym("val")], [sym("flags"), sym("val")], [sym("mode"), sym("val")]],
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
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("flags")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("mode")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
        [
            sym("let*"),
            [
                [sym("af"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flags")], 3]],
                [sym("am"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mode")], 3]],
                [sym("kf"), sym("i64"), [sym("call"), "rt_w1f_flags", sym("af")]],
                [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]],
                [sym("rc"), sym("i64"), -4]
            ],
            [
                sym("while"),
                [sym("=="), sym("rc"), -4],
                [sym("set!"), sym("rc"), [sym("sys"), sym("openat"), -100, sym("cpath"), sym("kf"), sym("am")]]
            ],
            [
                sym("if"),
                [sym("and"), [sym(">="), sym("rc"), 0], [sym("!="), [sym("and"), sym("af"), 256], 0]],
                [
                    sym("let*"),
                    [
                        [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                        [sym("src"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("rc"), sym("st")]],
                        [
                            sym("fmode"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("src"), 0], 0, [sym("load"), sym("i64"), sym("st"), 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("src"), 0], [sym("!="), [sym("and"), sym("fmode"), 61440], 32768]],
                        [sym("progn"), [sym("sys-void"), sym("close"), sym("rc")], [sym("set!"), sym("rc"), -22]]
                    ]
                ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
        ]
    ]

# Returns fd-close routine: closes an open fd, returns 0 or -errno.
def xa_air_rt_w1f_fd_close_routine():
    return [
        sym("routine"),
        "rt_b_fd_close",
        [[sym("fd_v"), sym("val")]],
        sym("->"),
        [sym("val")],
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
            [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("sys"), sym("close"), sym("fd")]]],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
            ]
        ]
    ]

# Returns fd-size routine: fstat on open fd to get st_size, returns size or -errno.
def xa_air_rt_w1f_fd_size_routine():
    return [
        sym("routine"),
        "rt_b_fd_size",
        [[sym("fd_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 2],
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
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]
                ],
                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]],
                [
                    sym("let"),
                    [[sym("fsize"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">="), sym("fsize"), -1152921504606846976],
                            [sym("<="), sym("fsize"), 1152921504606846975]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("fsize"), 3]]],
                        [sym("tailcall"), "rt_i64_to_val", sym("fsize")]
                    ]
                ]
            ]
        ]
    ]

# Returns fd-pread routine: positional read of up to len bytes, returns string.
def xa_air_rt_w1f_fd_pread_routine():
    return [
        sym("routine"),
        "rt_b_fd_pread",
        [[sym("fd_v"), sym("val")], [sym("len_v"), sym("val")], [sym("off_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 2],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]],
                [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("off"), 0], [sym("u>"), sym("fd"), 2147483647]],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("<"), sym("rlen"), 0],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
            ],
            [sym("if"), [sym("=="), sym("rlen"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
                sym("if"),
                [sym("u>"), sym("rlen"), 67108864],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("rlen")]],
                    [sym("buf"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("done"), sym("rlen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("pread64"),
                                    sym("fd"),
                                    [sym("+"), sym("buf"), sym("done")],
                                    [sym("-"), sym("rlen"), sym("done")],
                                    [sym("+"), sym("off"), sym("done")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("done"), sym("rlen")],
                    [
                        sym("if"),
                        [sym("=="), sym("done"), 0],
                        [sym("ret"), [sym("data"), "rt_d_empty"]],
                        [
                            sym("let"),
                            [[sym("shrunk"), sym("val"), [sym("call"), "rt_str_alloc", sym("done")]]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("shrunk")], 2], 16]],
                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                sym("done")
                            ],
                            [sym("ret"), sym("shrunk")]
                        ]
                    ]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Returns fd-pwrite routine: positional write of string data, returns bytes written or -errno.
def xa_air_rt_w1f_fd_pwrite_routine():
    return [
        sym("routine"),
        "rt_b_fd_pwrite",
        [[sym("fd_v"), sym("val")], [sym("data_v"), sym("val")], [sym("off_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("data_v")], 7], 2],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
        ],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_v")], 2]],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                [sym("buf"), sym("i64"), [sym("+"), sym("co"), 16]],
                [sym("done"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [sym("if"), [sym("<"), sym("off"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]],
            [
                sym("while"),
                [sym("<"), sym("done"), sym("slen")],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("sys"),
                                sym("pwrite64"),
                                sym("fd"),
                                [sym("+"), sym("buf"), sym("done")],
                                [sym("-"), sym("slen"), sym("done")],
                                [sym("+"), sym("off"), sym("done")]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]],
                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                    [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
                ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3]]]
        ]
    ]

# Returns fd-write-append routine: appends data via write(2) on O_APPEND fd, returns bytes or -errno.
def xa_air_rt_w1f_fd_write_append_routine():
    return [
        sym("routine"),
        "rt_b_fd_write_append",
        [[sym("fd_v"), sym("val")], [sym("data_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("data_v")], 7], 2],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("co"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data_v")], 2]],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("co")], 8]],
                [sym("buf"), sym("i64"), [sym("+"), sym("co"), 16]],
                [sym("done"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [
                sym("while"),
                [sym("<"), sym("done"), sym("slen")],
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
                                [sym("+"), sym("buf"), sym("done")],
                                [sym("-"), sym("slen"), sym("done")]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                    [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]],
                    [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                    [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
                ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3]]]
        ]
    ]

# Returns fd-pread-u8 routine: positional read into a fresh u8-vec.
def xa_air_rt_w1f_fd_pread_u8_routine():
    return [
        sym("routine"),
        "rt_b_fd_pread_u8",
        [[sym("fd_v"), sym("val")], [sym("len_v"), sym("val")], [sym("off_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 2],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("rlen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]],
                [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("off"), 0],
                    [sym("<"), sym("rlen"), 0],
                    [sym("u>"), sym("fd"), 2147483647]
                ],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("=="), sym("rlen"), 0],
                [sym("ret"), [sym("call"), "rt_b_u8_vec_make", [sym("fix-word"), 0], [sym("fix-word"), 0]]]
            ],
            [
                sym("if"),
                [sym("u>"), sym("rlen"), 67108864],
                [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("u8v"),
                        sym("val"),
                        [
                            sym("call"),
                            "rt_b_u8_vec_make",
                            [sym("fix-word"), [sym("shl"), sym("rlen"), 3]],
                            [sym("fix-word"), 0]
                        ]
                    ],
                    [sym("base"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5], 16]],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("done"), sym("rlen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sys"),
                                    sym("pread64"),
                                    sym("fd"),
                                    [sym("+"), sym("base"), sym("done")],
                                    [sym("-"), sym("rlen"), sym("done")],
                                    [sym("+"), sym("off"), sym("done")]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                        [
                            sym("if"),
                            [sym("<"), sym("rc"), 0],
                            [sym("progn"), [sym("call-void"), "rt_w1s_io_err"], [sym("ret"), [None]]]
                        ],
                        [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                        [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("u8v")], 5]],
                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16, sym("done")], 7], -8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            sym("totb"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0], 8]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                            ],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 248]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("done")],
                            [
                                sym("if"),
                                [sym(">"), sym("done"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("u8v")], 5], 16]],
                                        sym("done")
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8, sym("done")],
                    [sym("ret"), sym("u8v")]
                ]
            ]
        ]
    ]

# Returns fd-pwrite-u8 routine: writes len bytes from u8-vec at buf-off to file at file-off.
def xa_air_rt_w1f_fd_pwrite_u8_routine():
    return [
        sym("routine"),
        "rt_b_fd_pwrite_u8",
        [
            [sym("fd_v"), sym("val")],
            [sym("buf_v"), sym("val")],
            [sym("boff_v"), sym("val")],
            [sym("blen_v"), sym("val")],
            [sym("foff_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("let"),
            [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("bw"), 7], 5],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("boff_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("blen_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("foff_v")], 7], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let"),
                [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5]]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248], 248],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8]],
                        [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3]],
                        [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("blen_v")], 3]],
                        [sym("foff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("foff_v")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("boff"), 0],
                            [sym("<"), sym("blen"), 0],
                            [sym("u>"), [sym("+"), sym("boff"), sym("blen")], sym("vlen")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("fd"), 2147483647],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
                    ],
                    [sym("if"), [sym("<"), sym("foff"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]],
                    [
                        sym("let*"),
                        [
                            [sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5], 16, sym("boff")]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("done"), sym("blen")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("sys"),
                                            sym("pwrite64"),
                                            sym("fd"),
                                            [sym("+"), sym("base"), sym("done")],
                                            [sym("-"), sym("blen"), sym("done")],
                                            [sym("+"), sym("foff"), sym("done")]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("rc"), -4], [sym("continue")]],
                                [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]],
                                [sym("if"), [sym("=="), sym("rc"), 0], [sym("break")]],
                                [sym("set!"), sym("done"), [sym("+"), sym("done"), sym("rc")]]
                            ]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("done"), 3]]]
                    ]
                ]
            ]
        ]
    ]

# Returns fd-fdatasync routine: fdatasync syscall with EINTR retry, returns 0 or -errno.
def xa_air_rt_w1f_fd_fdatasync_routine():
    return [
        sym("routine"),
        "rt_b_fd_fdatasync",
        [[sym("fd_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("rc"), sym("i64"), -4]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [
                sym("while"),
                [sym("=="), sym("rc"), -4],
                [sym("set!"), sym("rc"), [sym("sys"), sym("fdatasync"), sym("fd")]]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
        ]
    ]

# Returns fd-ftruncate routine: ftruncate syscall, returns 0 or -errno.
def xa_air_rt_w1f_fd_ftruncate_routine():
    return [
        sym("routine"),
        "rt_b_fd_ftruncate",
        [[sym("fd_v"), sym("val")], [sym("sz_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("sz_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("sz"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sz_v")], 3]],
                [sym("rc"), sym("i64"), -4]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [
                sym("while"),
                [sym("=="), sym("rc"), -4],
                [sym("set!"), sym("rc"), [sym("sys"), sym("ftruncate"), sym("fd"), sym("sz")]]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
        ]
    ]

# Shared fd-fallocate body: Linux fallocate(fd, mode, off, len) with EINTR retry, returning 0 or -errno (-EBADF for
# an fd outside 0..2^31-1, -EINVAL for off < 0 or len <= 0, -ENOSYS on the Apple/Windows PAL).
def xa_air_rt_w1f_fallocate_routine():
    return [
        sym("routine"),
        "rt_w1f_fallocate",
        [
            [sym("fd_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")],
            [sym("mode"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                [sym("n"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]],
                [sym("rc"), sym("i64"), -4]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("off"), 0], [sym("<="), sym("n"), 0]],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]
            ],
            [
                sym("while"),
                [sym("=="), sym("rc"), -4],
                [
                    sym("set!"),
                    sym("rc"),
                    [sym("sys"), sym("fallocate"), sym("fd"), sym("mode"), sym("off"), sym("n")]
                ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
        ]
    ]

# Returns fd-fallocate routine: mode 0 reserves the range and zero-extends the file size past it.
def xa_air_rt_w1f_fd_fallocate_routine():
    return [
        sym("routine"),
        "rt_b_fd_fallocate",
        [[sym("fd_v"), sym("val")], [sym("off_v"), sym("val")], [sym("len_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("tailcall"), "rt_w1f_fallocate", sym("fd_v"), sym("off_v"), sym("len_v"), 0]
    ]

# Returns fd-fallocate-keep-size routine: FALLOC_FL_KEEP_SIZE (1) reserves blocks without moving EOF.
def xa_air_rt_w1f_fd_fallocate_keep_routine():
    return [
        sym("routine"),
        "rt_b_fd_fallocate_keep_size",
        [[sym("fd_v"), sym("val")], [sym("off_v"), sym("val")], [sym("len_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("tailcall"), "rt_w1f_fallocate", sym("fd_v"), sym("off_v"), sym("len_v"), 1]
    ]

# Returns fd-fsync-dir routine: opens dir O_RDONLY|O_DIRECTORY|O_CLOEXEC, fsync, close.
def xa_air_rt_w1f_fd_fsync_dir_routine():
    return [
        sym("routine"),
        "rt_b_fd_fsync_dir",
        [[sym("path"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("path")], 7], 2],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
        ],
        [sym("call-void"), "rt_w1s_str_check_no_nul", sym("path")],
        [
            sym("let*"),
            [
                [sym("cpath"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("path")], 2], 16]],
                [sym("oflags"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 589824, 540672]],
                [sym("fd"), sym("i64"), -4]
            ],
            [
                sym("while"),
                [sym("=="), sym("fd"), -4],
                [sym("set!"), sym("fd"), [sym("sys"), sym("openat"), -100, sym("cpath"), sym("oflags"), 0]]
            ],
            [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("fd"), 3]]]],
            [
                sym("let"),
                [[sym("rc"), sym("i64"), -4]],
                [
                    sym("while"),
                    [sym("=="), sym("rc"), -4],
                    [sym("set!"), sym("rc"), [sym("sys"), sym("fsync"), sym("fd")]]
                ],
                [sym("sys-void"), sym("close"), sym("fd")],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
            ]
        ]
    ]

# Returns fd-flock routine: flock syscall with portable op mapping, EINTR retry, returns 0 or -errno.
# Portable ops: 1=LOCK_SH 2=LOCK_EX 4=LOCK_NB 8=LOCK_UN.
def xa_air_rt_w1f_fd_flock_routine():
    return [
        sym("routine"),
        "rt_b_fd_flock",
        [[sym("fd_v"), sym("val")], [sym("op_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1s_chk_cap", 4],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fd_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("op_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("fd"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("fd_v")], 3]],
                [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3]]
            ],
            [
                sym("if"),
                [sym("u>"), sym("fd"), 2147483647],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -9, 3]]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("op"), 0], [sym("!="), [sym("and"), sym("op"), -16], 0]],
                [sym("ret"), [sym("fix-word"), [sym("shl"), -22, 3]]]
            ],
            [
                sym("let*"),
                [[sym("kop"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("op"), 1], 0],
                    [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("op"), 2], 0],
                    [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 2]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("op"), 4], 0],
                    [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 4]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("op"), 8], 0],
                    [sym("set!"), sym("kop"), [sym("or"), sym("kop"), 8]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), -4]],
                    [
                        sym("while"),
                        [sym("=="), sym("rc"), -4],
                        [sym("set!"), sym("rc"), [sym("sys"), sym("flock"), sym("fd"), sym("kop")]]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]

# Fold 8 reflected CRC32C (polynomial 0x82F63B78) shift steps into c, for the build-time slicing table.
def xa_air_rt_w1f_crc_steps(c, k):
    if (k >= 8):
        return c
    else:
        return xa_air_rt_w1f_crc_steps((((c >> 1) ^ 2197175160) if al_num_eq((c & 1), 1) else (c >> 1)), al_wrap((k + 1)))

# Build the 256-entry base CRC32C table T0 (byte -> CRC) as a list, accumulating in reverse.
def xa_air_rt_w1f_crc_t0(i, acc):
    if (i >= 256):
        return reverse(acc)
    else:
        return xa_air_rt_w1f_crc_t0(al_wrap((i + 1)), cons(xa_air_rt_w1f_crc_steps(i, 0), acc))

# Derive the next slicing table Tk[i] = (Tk-1[i] >> 8) ^ T0[Tk-1[i] & 255] from the previous table list.
def xa_air_rt_w1f_crc_next(prev, t0v, acc):
    if (prev is None):
        return reverse(acc)
    else:
        x = head(prev)
        return xa_air_rt_w1f_crc_next(tail(prev), t0v, cons(((x >> 8) ^ al_at(t0v, (x & 255))), acc))

# Append the little-endian bytes of each u32 in ws onto acc (reversed), for the raw slicing-table data.
def xa_air_rt_w1f_crc_le_bytes(ws, acc):
    if (ws is None):
        return acc
    else:
        w = head(ws)
        return xa_air_rt_w1f_crc_le_bytes(tail(ws), cons(((w >> 24) & 255), cons(((w >> 16) & 255), cons(((w >> 8) & 255), cons((w & 255), acc)))))

# Return the 4 KiB slicing-by-4 CRC32C table (T0..T3, 256 LE u32 each) as a raw byte list for the portable loop.
def xa_air_rt_w1f_crc_table_bytes():
    t0 = xa_air_rt_w1f_crc_t0(0, None)
    t0v = vec(*t0)
    t1 = xa_air_rt_w1f_crc_next(t0, t0v, None)
    t2 = xa_air_rt_w1f_crc_next(t1, t0v, None)
    t3 = xa_air_rt_w1f_crc_next(t2, t0v, None)
    return reverse(xa_air_rt_w1f_crc_le_bytes(t3, xa_air_rt_w1f_crc_le_bytes(t2, xa_air_rt_w1f_crc_le_bytes(t1, xa_air_rt_w1f_crc_le_bytes(t0, None)))))

# Portable CRC32C over raw bytes, chaining a finished CRC like dbt/crc32c-update: slicing-by-4 over the
# `rt_d_w1f_crc32c_tab` table, then a byte loop. The fallback on AArch64 and on x86-64 without SSE4.2.
def xa_air_rt_w1f_crc32c_sw_routine():
    return [
        sym("routine"),
        "rt_crc32c_sw",
        [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295], 4294967295]],
                [sym("tab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32c_tab"]]],
                [sym("pos"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<="), [sym("+"), sym("pos"), 4], sym("len")],
                [
                    sym("let"),
                    [
                        [
                            sym("x"),
                            sym("i64"),
                            [
                                sym("xor"),
                                sym("crc"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("pos")]], 0]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("crc"),
                        [
                            sym("xor"),
                            [
                                sym("xor"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("tab"), 3072]],
                                        [sym("shl"), [sym("and"), sym("x"), 255], 2]
                                    ]
                                ],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("tab"), 2048]],
                                        [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 8], 255], 2]
                                    ]
                                ]
                            ],
                            [
                                sym("xor"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("tab"), 1024]],
                                        [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 16], 255], 2]
                                    ]
                                ],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tab")],
                                        [sym("shl"), [sym("and"), [sym("shr"), sym("x"), 24], 255], 2]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 4]]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("pos"), sym("len")],
                [
                    sym("let"),
                    [
                        [
                            sym("b"),
                            sym("i64"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("pos")]], 0]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("crc"),
                        [
                            sym("xor"),
                            [sym("shr"), sym("crc"), 8],
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("tab")],
                                    [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255], 2]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                ]
            ],
            [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295], 4294967295]]
        ]
    ]

# CRC32C dispatcher over raw bytes: the SSE4.2 `rt_crc32c_hw` leaf when `rt_has_sse42` is 1, else the portable
# `rt_crc32c_sw` loop (bit-identical, neither allocates). A flag still 0 (no static-ELF startup probe) is settled
# first by the leaf's probe mode; the AArch64 stub returns its first argument, 0, so it keeps the portable loop.
def xa_air_rt_w1f_crc32c_raw_routine():
    return [
        sym("routine"),
        "rt_crc32c_raw",
        [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [
                sym("static"),
                [
                    sym("let"),
                    [
                        [
                            sym("f"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("f"), 3], 0],
                        [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0, 0, -1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 1], 0],
                        [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295], sym("base"), sym("len")]
                    ],
                    [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
                ]
            ],
            [
                sym("apple"),
                [
                    sym("let"),
                    [
                        [
                            sym("f"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("f"), 3], 0],
                        [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0, 0, -1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 1], 0],
                        [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295], sym("base"), sym("len")]
                    ],
                    [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]]],
                        [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("f"), 3], 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("p_ov"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_a64_crc32"]], 14]
                                    ]
                                ],
                                [
                                    sym("dis"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("p_ov"), 0],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ov")], 0]],
                                                48
                                            ],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ov")], 1]],
                                                0
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("hw"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("dis"), 0], [sym("call-ext-raw"), "getauxval", 0, 16], 0]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("f"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("dis"), 0], [sym("!="), [sym("and"), sym("hw"), 128], 0]],
                                    1,
                                    2
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), sym("p"), 0, sym("f")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 1], 0],
                        [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295], sym("base"), sym("len")]
                    ],
                    [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("let"),
                    [
                        [
                            sym("f"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sse42"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("f"), 3], 0],
                        [sym("set!"), sym("f"), [sym("call"), "rt_crc32c_hw", 0, 0, -1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 1], 0],
                        [sym("tailcall"), "rt_crc32c_hw", [sym("and"), sym("seed"), 4294967295], sym("base"), sym("len")]
                    ],
                    [sym("tailcall"), "rt_crc32c_sw", sym("seed"), sym("base"), sym("len")]
                ]
            ]
        ]
    ]

# Pure CRC32C builtin for u8-vec: (crc32c-u8-vec seed buf off len) -> i64.
def xa_air_rt_w1f_crc32c_u8_vec_routine():
    return [
        sym("routine"),
        "rt_b_crc32c_u8_vec",
        [
            [sym("seed_v"), sym("val")],
            [sym("buf_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("bw"), 7], 5],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("seed_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let"),
                [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5]]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248], 248],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8]],
                        [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3]],
                        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                        [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("off"), 0],
                            [sym("<"), sym("blen"), 0],
                            [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("vlen")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5], 16, sym("off")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("blen"), 0],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295], 3]]]
                        ],
                        [
                            sym("let"),
                            [[sym("crc"), sym("i64"), [sym("call"), "rt_crc32c_raw", sym("seed"), sym("base"), sym("blen")]]],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("crc"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure CRC32C builtin for str: (crc32c-str seed s off len) -> i64.
def xa_air_rt_w1f_crc32c_str_routine():
    return [
        sym("routine"),
        "rt_b_crc32c_str",
        [
            [sym("seed_v"), sym("val")],
            [sym("s_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("sw"), 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("seed_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                    [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3]],
                    [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                    [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("off"), 0],
                        [sym("<"), sym("blen"), 0],
                        [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("sw"), 2], 16, sym("off")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("blen"), 0],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295], 3]]]
                    ],
                    [
                        sym("let"),
                        [[sym("crc"), sym("i64"), [sym("call"), "rt_crc32c_raw", sym("seed"), sym("base"), sym("blen")]]],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("crc"), 3]]]
                    ]
                ]
            ]
        ]
    ]

# Fold 8 reflected IEEE 802.3 CRC-32 (polynomial 0xEDB88320) shift steps into c, for build-time tables.
def xa_air_rt_w1f_crc_ieee_steps(c, k):
    if (k >= 8):
        return c
    else:
        return xa_air_rt_w1f_crc_ieee_steps((((c >> 1) ^ 3988292384) if al_num_eq((c & 1), 1) else (c >> 1)), al_wrap((k + 1)))

# Build the 256-entry base IEEE CRC-32 table T0 (byte -> CRC) as a list, accumulating in reverse.
def xa_air_rt_w1f_crc_ieee_t0(i, acc):
    if (i >= 256):
        return reverse(acc)
    else:
        return xa_air_rt_w1f_crc_ieee_t0(al_wrap((i + 1)), cons(xa_air_rt_w1f_crc_ieee_steps(i, 0), acc))

# Return the compact 1 KiB IEEE CRC-32 table T0 (256 LE u32s) for wasm32 so web/WASI bundles stay lean.
def xa_air_rt_w1f_crc_ieee_t0_bytes():
    return reverse(xa_air_rt_w1f_crc_le_bytes(xa_air_rt_w1f_crc_ieee_t0(0, None), None))

# Return the 8 KiB slicing-by-8 IEEE CRC-32 table (T0..T7, 256 LE u32 each) for the native portable fallback.
def xa_air_rt_w1f_crc_ieee_s8_bytes():
    t0 = xa_air_rt_w1f_crc_ieee_t0(0, None)
    t0v = vec(*t0)
    t1 = xa_air_rt_w1f_crc_next(t0, t0v, None)
    t2 = xa_air_rt_w1f_crc_next(t1, t0v, None)
    t3 = xa_air_rt_w1f_crc_next(t2, t0v, None)
    t4 = xa_air_rt_w1f_crc_next(t3, t0v, None)
    t5 = xa_air_rt_w1f_crc_next(t4, t0v, None)
    t6 = xa_air_rt_w1f_crc_next(t5, t0v, None)
    t7 = xa_air_rt_w1f_crc_next(t6, t0v, None)
    __th_1 = None
    __th_2 = xa_air_rt_w1f_crc_le_bytes(t0, __th_1)
    __th_3 = xa_air_rt_w1f_crc_le_bytes(t1, __th_2)
    __th_4 = xa_air_rt_w1f_crc_le_bytes(t2, __th_3)
    __th_5 = xa_air_rt_w1f_crc_le_bytes(t3, __th_4)
    __th_6 = xa_air_rt_w1f_crc_le_bytes(t4, __th_5)
    __th_7 = xa_air_rt_w1f_crc_le_bytes(t5, __th_6)
    __th_8 = xa_air_rt_w1f_crc_le_bytes(t6, __th_7)
    __th_9 = xa_air_rt_w1f_crc_le_bytes(t7, __th_8)
    return reverse(__th_9)

# Hardware leaf stubs for IEEE CRC-32 and Adler-32: replaced by hand-assembled PCLMULQDQ / AVX2 / SSSE3 leaves on
# x86-64 SysV (`x64-hw-leaf`) and PMULL / NEON leaves on AArch64 (`a64-media-hw`); portable stubs elsewhere.
def xa_air_rt_w1f_media_hw_probe_routine():
    return [
        sym("routine"),
        "rt_media_hw_probe",
        [[sym("envp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
        [sym("ret"), 1]
    ]

# Hardware IEEE CRC-32 leaf stub (len >= 16): PCLMULQDQ / VPCLMULQDQ on x86-64 SysV, PMULL on AArch64.
def xa_air_rt_w1f_crc32_ieee_hw_routine():
    return [
        sym("routine"),
        "rt_crc32_ieee_hw",
        [
            [sym("seed"), sym("i64")],
            [sym("base"), sym("i64")],
            [sym("len"), sym("i64")],
            [sym("mode"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
        [sym("ret"), 0]
    ]

# Hardware Adler-32 leaf stub (len % 32 == 0 for AVX2 mode 2; len % 16 == 0 for SSSE3/NEON mode 1).
def xa_air_rt_w1f_adler32_hw_routine():
    return [
        sym("routine"),
        "rt_adler32_hw",
        [
            [sym("state"), sym("i64")],
            [sym("base"), sym("i64")],
            [sym("len"), sym("i64")],
            [sym("mode"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
        [sym("ret"), 0]
    ]

# Lazy cached media hardware feature flags: on native targets bit 0 = probed, bit 1 = PCLMULQDQ/PMULL CRC-32,
# bit 2 = AVX2/NEON Adler-32/R4, bit 3 = SSSE3 Adler-32/R4/CRC-32 tail, bit 4 = VPCLMULQDQ+AVX2 CRC-32
# (honors ALIEN_NO_HW_MEDIA=1/2/3; uses acquire/release for thread-safe --lib init). On wasm32 returns
# rt_media_hw_probe(0): 1 when SIMD128 R4 leaves are enabled (default), 0 under --wasm-no-simd.
def xa_air_rt_w1f_media_hw_flags_routine():
    return [
        sym("routine"),
        "rt_w1f_media_hw_flags",
        None,
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [sym("wasm32"), [sym("ret"), [sym("call"), "rt_media_hw_probe", 0]]],
            [sym("windows"), [sym("ret"), 1]],
            [sym("freestanding"), [sym("ret"), 1]],
            [
                sym("apple"),
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
                        [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                    ],
                    [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("p_no"),
                                sym("i64"),
                                [
                                    sym("call-ext-raw"),
                                    "getenv",
                                    0,
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14]
                                ]
                            ],
                            [
                                sym("dis"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                            0
                                        ]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("v"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("dis"), 1], 1, [sym("if"), [sym("=="), [sym("arch-id")], 1], 7, 1]]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ],
            [
                sym("static"),
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
                        [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                    ],
                    [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                    [
                        sym("let"),
                        [
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_media_hw_probe",
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
                        [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                    ],
                    [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("envp"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                            ],
                            [sym("v"), sym("i64"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("envp"), 0],
                            [sym("set!"), sym("v"), [sym("call"), "rt_media_hw_probe", sym("envp")]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("p_no"),
                                        sym("i64"),
                                        [
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14]
                                        ]
                                    ],
                                    [
                                        sym("dis"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("p_no"), 0],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                                    49
                                                ],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                                    0
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dis"), 0],
                                    [
                                        sym("let"),
                                        [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0, 16]]],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("hw"), 0], [sym("!="), [sym("and"), sym("hw"), 2], 0]],
                                            [sym("set!"), sym("v"), [sym("if"), [sym("!="), [sym("and"), sym("hw"), 16], 0], 7, 5]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]]],
                        [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                    ],
                    [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("envp"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                            ],
                            [sym("v"), sym("i64"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("envp"), 0],
                            [sym("set!"), sym("v"), [sym("call"), "rt_media_hw_probe", sym("envp")]],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("p_no"),
                                        sym("i64"),
                                        [
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1f_no_hw_media"]], 14]
                                        ]
                                    ],
                                    [
                                        sym("c0"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("p_no"), 0],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                            0
                                        ]
                                    ],
                                    [
                                        sym("c1"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("c0"), 49], [sym("<="), sym("c0"), 51]],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                            1
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("c0"), 49], [sym("=="), sym("c1"), 0]],
                                    [sym("set!"), sym("v"), 1],
                                    [
                                        sym("let"),
                                        [[sym("hw"), sym("i64"), [sym("call"), "rt_media_hw_probe", 0]]],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("=="), sym("c0"), 50], [sym("=="), sym("c1"), 0]],
                                            [sym("set!"), sym("v"), [sym("and"), sym("hw"), -21]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("=="), sym("c0"), 51], [sym("=="), sym("c1"), 0]],
                                                [sym("set!"), sym("v"), [sym("and"), sym("hw"), -17]],
                                                [sym("set!"), sym("v"), sym("hw")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                        [sym("ret"), sym("v")]
                    ]
                ]
            ]
        ]
    ]

# Portable IEEE 802.3 CRC-32 over raw bytes: compact 1 KiB T0 table on wasm32 (4-byte unrolled Sarwate loop),
# 8 KiB slicing-by-8 table on native targets, followed by a byte tail loop.
def xa_air_rt_w1f_crc32_ieee_sw_routine():
    return [
        sym("routine"),
        "rt_crc32_ieee_sw",
        [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [
                sym("wasm32"),
                [
                    sym("let*"),
                    [
                        [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295], 4294967295]],
                        [sym("tab"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32_ieee_t0"]]],
                        [sym("p"), sym("i64"), sym("base")],
                        [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("len")]],
                        [sym("lim4"), sym("i64"), [sym("-"), sym("end"), 3]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("p"), sym("lim4")],
                        [
                            sym("set!"),
                            sym("crc"),
                            [
                                sym("xor"),
                                sym("crc"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("p")], 0]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("crc"),
                            [
                                sym("xor"),
                                [sym("shr"), sym("crc"), 8],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tab")],
                                        [sym("shl"), [sym("and"), sym("crc"), 255], 2]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("crc"),
                            [
                                sym("xor"),
                                [sym("shr"), sym("crc"), 8],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tab")],
                                        [sym("shl"), [sym("and"), sym("crc"), 255], 2]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("crc"),
                            [
                                sym("xor"),
                                [sym("shr"), sym("crc"), 8],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tab")],
                                        [sym("shl"), [sym("and"), sym("crc"), 255], 2]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("crc"),
                            [
                                sym("xor"),
                                [sym("shr"), sym("crc"), 8],
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i32"),
                                        [sym("i64->ptr"), sym("tab")],
                                        [sym("shl"), [sym("and"), sym("crc"), 255], 2]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 4]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("p"), sym("end")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("crc"),
                                [
                                    sym("xor"),
                                    [sym("shr"), sym("crc"), 8],
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), sym("tab")],
                                            [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255], 2]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                        ]
                    ],
                    [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295], 4294967295]]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("let*"),
                    [
                        [sym("crc"), sym("i64"), [sym("xor"), [sym("and"), sym("seed"), 4294967295], 4294967295]],
                        [sym("tbase"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w1f_crc32_ieee_s8"]]],
                        [sym("p"), sym("i64"), sym("base")],
                        [sym("end"), sym("i64"), [sym("+"), sym("base"), sym("len")]],
                        [sym("lim8"), sym("i64"), [sym("-"), sym("end"), 7]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("p"), sym("lim8")],
                        [
                            sym("let*"),
                            [
                                [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                                [sym("lo"), sym("i64"), [sym("xor"), sym("crc"), [sym("and"), sym("w"), 4294967295]]],
                                [sym("hi"), sym("i64"), [sym("shr"), sym("w"), 32]],
                                [
                                    sym("c7"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), sym("lo"), 255], 2]]],
                                            7168
                                        ]
                                    ]
                                ],
                                [
                                    sym("c6"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 8], 255], 2]]
                                            ],
                                            6144
                                        ]
                                    ]
                                ],
                                [
                                    sym("c5"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 16], 255], 2]]
                                            ],
                                            5120
                                        ]
                                    ]
                                ],
                                [
                                    sym("c4"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("lo"), 24], 255], 2]]
                                            ],
                                            4096
                                        ]
                                    ]
                                ],
                                [
                                    sym("c3"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), sym("hi"), 255], 2]]],
                                            3072
                                        ]
                                    ]
                                ],
                                [
                                    sym("c2"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 8], 255], 2]]
                                            ],
                                            2048
                                        ]
                                    ]
                                ],
                                [
                                    sym("c1"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 16], 255], 2]]
                                            ],
                                            1024
                                        ]
                                    ]
                                ],
                                [
                                    sym("c0"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("shr"), sym("hi"), 24], 255], 2]]
                                            ],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("crc"),
                                [
                                    sym("xor"),
                                    [sym("xor"), [sym("xor"), sym("c7"), sym("c6")], [sym("xor"), sym("c5"), sym("c4")]],
                                    [sym("xor"), [sym("xor"), sym("c3"), sym("c2")], [sym("xor"), sym("c1"), sym("c0")]]
                                ]
                            ],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("p"), sym("end")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("b"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("crc"),
                                [
                                    sym("xor"),
                                    [sym("shr"), sym("crc"), 8],
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [
                                                sym("i64->ptr"),
                                                [sym("+"), sym("tbase"), [sym("shl"), [sym("and"), [sym("xor"), sym("crc"), sym("b")], 255], 2]]
                                            ],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                        ]
                    ],
                    [sym("ret"), [sym("xor"), [sym("and"), sym("crc"), 4294967295], 4294967295]]
                ]
            ]
        ]
    ]

# Cold slow-path dispatcher for IEEE CRC-32: initializes shared `rt_media_hw_flags` on first call,
# handles AArch64 PMULL / PCLMULQDQ-without-SSSE3 (`n16` + SW remainder), or falls back to SW.
def xa_air_rt_w1f_crc32_ieee_raw_slow_routine():
    return [
        sym("routine"),
        "rt_crc32_ieee_raw_slow",
        [
            [sym("seed"), sym("i64")],
            [sym("base"), sym("i64")],
            [sym("len"), sym("i64")],
            [sym("f"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("if"),
            [sym("=="), sym("f"), 0],
            [sym("set!"), sym("f"), [sym("call"), "rt_w1f_media_hw_flags"]]
        ],
        [
            sym("if"),
            [sym("=="), [sym("and"), sym("f"), 10], 10],
            [
                sym("tailcall"),
                "rt_crc32_ieee_hw",
                [sym("and"), sym("seed"), 4294967295],
                sym("base"),
                sym("len"),
                sym("f")
            ]
        ],
        [
            sym("if"),
            [sym("!="), [sym("and"), sym("f"), 2], 0],
            [
                sym("let*"),
                [
                    [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16]],
                    [
                        sym("crc"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_crc32_ieee_hw",
                            [sym("and"), sym("seed"), 4294967295],
                            sym("base"),
                            sym("n16"),
                            sym("f")
                        ]
                    ],
                    [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
                ],
                [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("crc")]],
                [sym("tailcall"), "rt_crc32_ieee_sw", sym("crc"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
            ]
        ],
        [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]
    ]

# IEEE CRC-32 dispatcher over raw bytes: hardware PCLMULQDQ/VPCLMULQDQ or PMULL leaf for >= 16 B spans.
# Pure tailcall-only hot path reads shared `rt_media_hw_flags` directly with zero frame or spills when
# PCLMULQDQ+SSSE3 are cached; cold init, AArch64 PMULL, and SW fallback tailcall `rt_crc32_ieee_raw_slow`.
def xa_air_rt_w1f_crc32_ieee_raw_routine():
    return [
        sym("routine"),
        "rt_crc32_ieee_raw",
        [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [sym("wasm32"), [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]],
            [sym("windows"), [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]],
            [
                sym("portable"),
                [
                    sym("if"),
                    [sym("<"), sym("len"), 16],
                    [sym("tailcall"), "rt_crc32_ieee_sw", sym("seed"), sym("base"), sym("len")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("f"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_media_hw_flags"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("f"), 10], 10],
                        [
                            sym("tailcall"),
                            "rt_crc32_ieee_hw",
                            [sym("and"), sym("seed"), 4294967295],
                            sym("base"),
                            sym("len"),
                            sym("f")
                        ]
                    ],
                    [sym("tailcall"), "rt_crc32_ieee_raw_slow", sym("seed"), sym("base"), sym("len"), sym("f")]
                ]
            ]
        ]
    ]

# Cold sandbox-budget helper for IEEE CRC-32 builtins (keeps the normal hot path frameless / zero-spill).
def xa_air_rt_w1f_crc32_ieee_sb_routine():
    return [
        sym("routine"),
        "rt_w1f_crc32_ieee_sb",
        [[sym("seed"), sym("i64")], [sym("base"), sym("i64")], [sym("blen"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("blen"), 6]]],
        [
            sym("ret"),
            [
                sym("fix-word"),
                [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3]
            ]
        ]
    ]

# Pure IEEE 802.3 CRC-32 builtin for u8-vec: (crc32-ieee-u8-vec seed buf off len) -> i64.
def xa_air_rt_w1f_crc32_ieee_u8_vec_routine():
    return [
        sym("routine"),
        "rt_b_crc32_ieee_u8_vec",
        [
            [sym("seed_v"), sym("val")],
            [sym("buf_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("bw"), sym("i64"), [sym("val->i64"), sym("buf_v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("bw"), 7], 5],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let"),
                [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5]]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248], 248],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_u8v"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("or"), [sym("val->i64"), sym("seed_v")], [sym("val->i64"), sym("off_v")]],
                                [sym("val->i64"), sym("len_v")]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 8]],
                        [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3]],
                        [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                        [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), [sym("or"), sym("off"), sym("blen")], 0],
                            [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("vlen")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("blen"), 0],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295], 3]]]
                    ],
                    [
                        sym("let"),
                        [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("bw"), 5], 16, sym("off")]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("tailcall"), "rt_w1f_crc32_ieee_sb", sym("seed"), sym("base"), sym("blen")]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("fix-word"),
                                [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure IEEE 802.3 CRC-32 builtin for str: (crc32-ieee-str seed s off len) -> i64.
def xa_air_rt_w1f_crc32_ieee_str_routine():
    return [
        sym("routine"),
        "rt_b_crc32_ieee_str",
        [
            [sym("seed_v"), sym("val")],
            [sym("s_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("sw"), 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("or"), [sym("val->i64"), sym("seed_v")], [sym("val->i64"), sym("off_v")]],
                            [sym("val->i64"), sym("len_v")]
                        ],
                        7
                    ],
                    0
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]],
                    [sym("seed"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("seed_v")], 3]],
                    [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                    [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), [sym("or"), sym("off"), sym("blen")], 0],
                        [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("blen"), 0],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("and"), sym("seed"), 4294967295], 3]]]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("+"), [sym("-"), sym("sw"), 2], 16, sym("off")]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1f_crc32_ieee_sb", sym("seed"), sym("base"), sym("blen")]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [sym("shl"), [sym("call"), "rt_crc32_ieee_raw", sym("seed"), sym("base"), sym("blen")], 3]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable RFC 1950 Adler-32 over raw bytes with NMAX=5552 deferred modulo and 16-byte unrolled inner loop.
def xa_air_rt_w1f_adler32_sw_routine():
    return [
        sym("routine"),
        "rt_adler32_sw",
        [[sym("state"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("a"), sym("i64"), [sym("and"), sym("state"), 65535]],
                [sym("b"), sym("i64"), [sym("shr"), sym("state"), 16]],
                [sym("p"), sym("i64"), sym("base")],
                [sym("rem"), sym("i64"), sym("len")]
            ],
            [
                sym("while"),
                [sym(">"), sym("rem"), 0],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), [sym("if"), [sym("<"), sym("rem"), 5552], sym("rem"), 5552]]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), sym("k")]],
                    [
                        sym("while"),
                        [sym(">="), sym("k"), 16],
                        [
                            sym("let"),
                            [[sym("q"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 0]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 1]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 2]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 3]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 4]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 5]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 6]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 7]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 8]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 9]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 10]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 11]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 12]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 13]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 14]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                            [
                                sym("set!"),
                                sym("a"),
                                [sym("+"), sym("a"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("q"), 15]]]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 16]],
                        [sym("set!"), sym("k"), [sym("-"), sym("k"), 16]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("k"), 0],
                        [
                            sym("set!"),
                            sym("a"),
                            [
                                sym("+"),
                                sym("a"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                            ]
                        ],
                        [sym("set!"), sym("b"), [sym("+"), sym("b"), sym("a")]],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]],
                        [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                    ],
                    [sym("set!"), sym("a"), [sym("urem"), sym("a"), 65521]],
                    [sym("set!"), sym("b"), [sym("urem"), sym("b"), 65521]]
                ]
            ],
            [sym("ret"), [sym("or"), [sym("shl"), sym("b"), 16], sym("a")]]
        ]
    ]

# Adler-32 dispatcher over raw bytes: AVX2 32B/iter or SSSE3 16B/iter on x86-64 SysV, NEON 16B/iter on AArch64,
# and portable 16-unrolled NMAX=5552 loop for tails and other targets.
def xa_air_rt_w1f_adler32_raw_routine():
    return [
        sym("routine"),
        "rt_adler32_raw",
        [[sym("state"), sym("i64")], [sym("base"), sym("i64")], [sym("len"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [sym("wasm32"), [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]],
            [sym("windows"), [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]],
            [
                sym("aarch64"),
                [
                    sym("if"),
                    [sym("<"), sym("len"), 16],
                    [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
                ],
                [
                    sym("let"),
                    [[sym("f"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 4], 0],
                        [
                            sym("let*"),
                            [
                                [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16]],
                                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n16"), 1]],
                                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
                            ],
                            [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("st")]],
                            [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
                        ]
                    ],
                    [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("if"),
                    [sym("<"), sym("len"), 16],
                    [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
                ],
                [
                    sym("let"),
                    [[sym("f"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), [sym("and"), sym("f"), 4], 0], [sym(">="), sym("len"), 32]],
                        [
                            sym("let*"),
                            [
                                [sym("n32"), sym("i64"), [sym("and"), sym("len"), -32]],
                                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n32"), 2]],
                                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n32")]]
                            ],
                            [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("st")]],
                            [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n32")], sym("rem")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("f"), 8], 0],
                        [
                            sym("let*"),
                            [
                                [sym("n16"), sym("i64"), [sym("and"), sym("len"), -16]],
                                [sym("st"), sym("i64"), [sym("call"), "rt_adler32_hw", sym("state"), sym("base"), sym("n16"), 1]],
                                [sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("n16")]]
                            ],
                            [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("st")]],
                            [sym("tailcall"), "rt_adler32_sw", sym("st"), [sym("+"), sym("base"), sym("n16")], sym("rem")]
                        ]
                    ],
                    [sym("tailcall"), "rt_adler32_sw", sym("state"), sym("base"), sym("len")]
                ]
            ]
        ]
    ]

# Pure RFC 1950 Adler-32 update builtin for str and u8-vec slices: (adler32-update adler s off len) -> i64.
# Validates canonical state (a, b in 0..65520, no stray high bits) and bounds even when len == 0.
def xa_air_rt_w1f_adler32_update_routine():
    return [
        sym("routine"),
        "rt_b_adler32_update",
        [
            [sym("adler_v"), sym("val")],
            [sym("s_v"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("len_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("s_v")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("sw"), 7]],
                [sym("slen"), sym("i64"), 0],
                [sym("poff"), sym("i64"), 14]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 2],
                [
                    sym("set!"),
                    sym("slen"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]], 8]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("tg"), 5],
                        [
                            sym("=="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5]], 0], 248],
                            248
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("slen"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5]], 8]
                        ],
                        [sym("set!"), sym("poff"), 11]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("adler_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("off_v")], 7], 0],
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("len_v")], 7], 0]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("state"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("adler_v")], 3]],
                    [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                    [sym("blen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len_v")], 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("state"), 4294967295],
                        [sym(">="), [sym("and"), sym("state"), 65535], 65521],
                        [sym(">="), [sym("shr"), sym("state"), 16], 65521]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_state"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("off"), 0],
                        [sym("<"), sym("blen"), 0],
                        [sym("u>"), [sym("+"), sym("off"), sym("blen")], sym("slen")]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [sym("if"), [sym("=="), sym("blen"), 0], [sym("ret"), sym("adler_v")]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("blen"), 6]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("base"),
                            sym("i64"),
                            [sym("+"), [sym("+"), [sym("val->i64"), sym("s_v")], sym("poff")], sym("off")]
                        ],
                        [sym("res"), sym("i64"), [sym("call"), "rt_adler32_raw", sym("state"), sym("base"), sym("blen")]]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("res"), 3]]]
                ]
            ]
        ]
    ]

# Pure RFC 1950 Adler-32 combine builtin: (adler32-combine adler1 adler2 len2) -> i64.
# Requires canonical adler1/adler2 (a, b in 0..65520) and non-negative fixnum len2 (no 0xffffffff sentinel).
def xa_air_rt_w1f_adler32_combine_routine():
    return [
        sym("routine"),
        "rt_b_adler32_combine",
        [[sym("a1_v"), sym("val")], [sym("a2_v"), sym("val")], [sym("len2_v"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("or"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("a1_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("a2_v")], 7], 0],
                [sym("!="), [sym("and"), [sym("val->i64"), sym("len2_v")], 7], 0]
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
        ],
        [
            sym("let*"),
            [
                [sym("s1"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("a1_v")], 3]],
                [sym("s2"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("a2_v")], 3]],
                [sym("len2"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("len2_v")], 3]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u>"), sym("s1"), 4294967295],
                    [sym(">="), [sym("and"), sym("s1"), 65535], 65521],
                    [sym(">="), [sym("shr"), sym("s1"), 16], 65521],
                    [sym("u>"), sym("s2"), 4294967295],
                    [sym(">="), [sym("and"), sym("s2"), 65535], 65521],
                    [sym(">="), [sym("shr"), sym("s2"), 16], 65521]
                ],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_state"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("len2"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w1f_bad_adler_len"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("rem"), sym("i64"), [sym("urem"), sym("len2"), 65521]],
                    [sym("a1"), sym("i64"), [sym("and"), sym("s1"), 65535]],
                    [sym("sum2"), sym("i64"), [sym("urem"), [sym("*"), sym("rem"), sym("a1")], 65521]],
                    [sym("sum1"), sym("i64"), [sym("+"), [sym("+"), sym("a1"), [sym("and"), sym("s2"), 65535]], 65520]]
                ],
                [
                    sym("set!"),
                    sym("sum2"),
                    [
                        sym("-"),
                        [
                            sym("+"),
                            [sym("+"), [sym("+"), sym("sum2"), [sym("shr"), sym("s1"), 16]], [sym("shr"), sym("s2"), 16]],
                            65521
                        ],
                        sym("rem")
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("sum1"), 131042],
                    [sym("set!"), sym("sum1"), [sym("-"), sym("sum1"), 131042]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("sum1"), 65521],
                    [sym("set!"), sym("sum1"), [sym("-"), sym("sum1"), 65521]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("sum2"), 131042],
                    [sym("set!"), sym("sum2"), [sym("-"), sym("sum2"), 131042]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("sum2"), 65521],
                    [sym("set!"), sym("sum2"), [sym("-"), sym("sum2"), 65521]]
                ],
                [
                    sym("ret"),
                    [sym("fix-word"), [sym("shl"), [sym("or"), [sym("shl"), sym("sum2"), 16], sym("sum1")], 3]]
                ]
            ]
        ]
    ]

# Pure little-endian unsigned 16-bit load from a u8-vec: (u8-vec-u16-at v off) -> i64.
def xa_air_rt_w1f_u8_vec_u16_at_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_u16_at",
        [[sym("v"), sym("val")], [sym("off"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("w"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("let"),
                [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 2, [sym("-"), sym("n"), sym("o")]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]], 11]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure little-endian unsigned 32-bit load from a u8-vec: (u8-vec-u32-at v off) -> i64.
def xa_air_rt_w1f_u8_vec_u32_at_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_u32_at",
        [[sym("v"), sym("val")], [sym("off"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("w"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("let"),
                [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 4, [sym("-"), sym("n"), sym("o")]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("fix-word"),
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]], 11]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Pure little-endian unsigned 56-bit load from a u8-vec: exact 4+2+1 composition so byte off+7 is never read.
def xa_air_rt_w1f_u8_vec_u56_at_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_u56_at",
        [[sym("v"), sym("val")], [sym("off"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("w"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("let"),
                [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("u>"), sym("o"), sym("n")], [sym("u>"), 7, [sym("-"), sym("n"), sym("o")]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("o")]]],
                            [sym("lo"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 11]]],
                            [sym("mid"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("p"), 15]]],
                            [sym("hi"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 17]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("fix-word"),
                                [
                                    sym("shl"),
                                    [sym("or"), [sym("or"), sym("lo"), [sym("shl"), sym("mid"), 32]], [sym("shl"), sym("hi"), 48]],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked little-endian word store (width 2, 4, or 7) into a u8-vec; validates receiver, bounds, and fixnum val
# before any copy or write. Width 7 uses exact 4+2+1 stores so byte off+7 is never touched.
def xa_air_rt_w1f_u8_set_word_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_set_word",
        [
            [sym("v"), sym("val")],
            [sym("off"), sym("val")],
            [sym("val_v"), sym("val")],
            [sym("width"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("w"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
            ],
            [
                sym("let"),
                [[sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let"),
                    [
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("o"), sym("n")],
                            [sym("u>"), sym("width"), [sym("-"), sym("n"), sym("o")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let"),
                        [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                        [sym("if"), [sym("!="), [sym("and"), sym("wv"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                        [
                            sym("let"),
                            [
                                [sym("raw"), sym("i64"), [sym("sar"), sym("wv"), 3]],
                                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                                [sym("obj"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5]], 1]
                                ],
                                [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                [
                                    sym("let"),
                                    [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("n"), 23], -8]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sb"), 2],
                                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("total"), 6]]]
                                    ],
                                    [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                                    [
                                        sym("let"),
                                        [[sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]]],
                                        [
                                            sym("memcpy"),
                                            [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                            [sym("i64->ptr"), [sym("+"), sym("src"), 8]],
                                            [sym("-"), sym("total"), 8]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("obj")],
                                            0,
                                            [sym("or"), [sym("shl"), sym("total"), 8], 248]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("obj"), 16], sym("o")]]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("width"), 2],
                                    [sym("store"), sym("i16"), sym("dp"), 0, [sym("trunc"), sym("i16"), sym("raw")]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("width"), 4],
                                        [sym("store"), sym("i32"), sym("dp"), 0, [sym("trunc"), sym("i32"), sym("raw")]],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i32"), sym("dp"), 0, [sym("trunc"), sym("i32"), sym("raw")]],
                                            [sym("store"), sym("i16"), sym("dp"), 4, [sym("trunc"), sym("i16"), [sym("shr"), sym("raw"), 32]]],
                                            [sym("store"), sym("i8"), sym("dp"), 6, [sym("trunc"), sym("i8"), [sym("shr"), sym("raw"), 48]]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Shared copy-first entry for (u8-vec-set-u16 v off val).
def xa_air_rt_w1f_u8_vec_set_u16_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_set_u16",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 2, 0]
    ]

# Affine in-place FBIP entry for (u8-vec-set-u16 v off val).
def xa_air_rt_w1f_fbip_u8_vec_set_u16_routine():
    return [
        sym("routine"),
        "rt_fbip_u8_vec_set_u16",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 2, 1]
    ]

# Shared copy-first entry for (u8-vec-set-u32 v off val).
def xa_air_rt_w1f_u8_vec_set_u32_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_set_u32",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 4, 0]
    ]

# Affine in-place FBIP entry for (u8-vec-set-u32 v off val).
def xa_air_rt_w1f_fbip_u8_vec_set_u32_routine():
    return [
        sym("routine"),
        "rt_fbip_u8_vec_set_u32",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 4, 1]
    ]

# Shared copy-first entry for (u8-vec-set-u56 v off val).
def xa_air_rt_w1f_u8_vec_set_u56_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_set_u56",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 7, 0]
    ]

# Affine in-place FBIP entry for (u8-vec-set-u56 v off val).
def xa_air_rt_w1f_fbip_u8_vec_set_u56_routine():
    return [
        sym("routine"),
        "rt_fbip_u8_vec_set_u56",
        [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_set_word", sym("v"), sym("off"), sym("x"), 7, 1]
    ]

# SIMD non-overlapping byte copy for `u8-vec-copy` (`n >= 32`): AVX2 256B/iter on x86-64 (fallback memcpy if no AVX2)
# and 64B-unrolled NEON `(vec i32 4)` on AArch64 (`Apple Silicon`, Linux/Android ARM64).
def xa_air_rt_w1f_u8_copy_avx_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_copy_avx",
        [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("impl"),
            [
                sym("x86-64"),
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")],
                    [
                        sym("progn"),
                        [
                            sym("let"),
                            [
                                [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 32]]]],
                                [sym("sp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("n"), 32]]]]
                            ],
                            [
                                sym("if"),
                                [sym("u<"), sym("n"), 128],
                                [
                                    sym("let"),
                                    [
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                                        [sym("rem"), sym("i64"), sym("n")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("rem"), 64],
                                        [
                                            sym("let"),
                                            [
                                                [sym("v0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 0]],
                                                [sym("v1"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 32]]
                                            ],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 0, sym("v0")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 32, sym("v1")],
                                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                                            [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64]],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("rem"), 32],
                                        [
                                            sym("progn"),
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i32"), 8],
                                                sym("dp"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 0]
                                            ],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("rem"), 0],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i32"), 8],
                                            sym("dp_end"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp_end"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("adv"), sym("i64"), [sym("-"), 32, [sym("and"), sym("d"), 31]]],
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
                                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("adv")]]],
                                        [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("adv")]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i32"), 8],
                                        [sym("i64->ptr"), sym("d")],
                                        0,
                                        [sym("vload"), [sym("vec"), sym("i32"), 8], [sym("i64->ptr"), sym("s")], 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("u>="), sym("rem"), 256],
                                        [
                                            sym("let"),
                                            [
                                                [sym("v0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 0]],
                                                [sym("v1"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 32]],
                                                [sym("v2"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 64]],
                                                [sym("v3"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 96]]
                                            ],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 0, sym("v0")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 32, sym("v1")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 64, sym("v2")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 96, sym("v3")]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("v4"),
                                                    [sym("vec"), sym("i32"), 8],
                                                    [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 128]
                                                ],
                                                [
                                                    sym("v5"),
                                                    [sym("vec"), sym("i32"), 8],
                                                    [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 160]
                                                ],
                                                [
                                                    sym("v6"),
                                                    [sym("vec"), sym("i32"), 8],
                                                    [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 192]
                                                ],
                                                [
                                                    sym("v7"),
                                                    [sym("vec"), sym("i32"), 8],
                                                    [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 224]
                                                ]
                                            ],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 128, sym("v4")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 160, sym("v5")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 192, sym("v6")],
                                            [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp"), 224, sym("v7")]
                                        ],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 256]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 256]],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("u>="), sym("rem"), 32],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i32"), 8],
                                            sym("dp"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp"), 0]
                                        ],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 32]],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i32"), 8],
                                        sym("dp_end"),
                                        0,
                                        [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp_end"), 0]
                                    ]
                                ]
                            ],
                            [sym("vzeroupper")]
                        ]
                    ]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("let"),
                    [
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                        [sym("rem"), sym("i64"), sym("n")],
                        [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 16]]]],
                        [sym("sp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("n"), 16]]]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("rem"), 64],
                        [
                            sym("let"),
                            [
                                [sym("v0"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp"), 0]],
                                [sym("v1"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp"), 16]],
                                [sym("v2"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp"), 32]],
                                [sym("v3"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp"), 48]]
                            ],
                            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dp"), 0, sym("v0")],
                            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dp"), 16, sym("v1")],
                            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dp"), 32, sym("v2")],
                            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dp"), 48, sym("v3")]
                        ],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("rem"), 16],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i32"), 4],
                            sym("dp"),
                            0,
                            [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp"), 0]
                        ],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16]],
                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 16]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("rem"), 0],
                        [
                            sym("vstore"),
                            [sym("vec"), sym("i32"), 4],
                            sym("dp_end"),
                            0,
                            [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sp_end"), 0]
                        ]
                    ]
                ]
            ],
            [
                sym("portable"),
                [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")]
            ]
        ]
    ]

# Tail-call wrapper around `rt_w1f_u8_copy_avx` returning `dst` so `rt_fbip_u8_vec_copy` stays a frameless leaf.
# local
def xa_air_rt_w1f_u8_copy_avx_ret_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_copy_avx_ret",
        [[sym("dst"), sym("val")], [sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [sym("call-void"), "rt_w1f_u8_copy_avx", sym("d"), sym("s"), sym("n")],
        [sym("ret"), sym("dst")]
    ]

# Frameless x86-64 1..64-byte copy returning `dst` (the x86-64 in-place `u8-vec-copy-str` tail): overlapping 16, 8,
# 4, 2 and 1-byte copies, so every load stays in [s, s + n) and every store in [d, d + n); each size class loads all
# its words before its first store, and the ranges must not overlap.
# local
def xa_air_rt_w1f_u8_copy_short_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_copy_short",
        [[sym("dst"), sym("val")], [sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("s")]]
            ],
            [
                sym("if"),
                [sym("u>="), sym("n"), 16],
                [
                    sym("let"),
                    [
                        [sym("v0"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]],
                        [
                            sym("v1"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 16]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("n"), 32],
                        [
                            sym("let"),
                            [
                                [sym("v2"), [sym("vec"), sym("i8"), 16], [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 16]],
                                [
                                    sym("v3"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("n"), 32]]
                                ]
                            ],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 16, sym("v2")],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 32], sym("v3")]
                        ]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), 0, sym("v0")],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("dp"), [sym("-"), sym("n"), 16], sym("v1")],
                    [sym("ret"), sym("dst")]
                ]
            ],
            [
                sym("if"),
                [sym("u>="), sym("n"), 8],
                [
                    sym("let"),
                    [
                        [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                        [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("n"), 8]]]
                    ],
                    [sym("store"), sym("i64"), sym("dp"), 0, sym("w0")],
                    [sym("store"), sym("i64"), sym("dp"), [sym("-"), sym("n"), 8], sym("w1")],
                    [sym("ret"), sym("dst")]
                ]
            ],
            [
                sym("if"),
                [sym("u>="), sym("n"), 4],
                [
                    sym("let"),
                    [
                        [sym("w0"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), 0]],
                        [sym("w1"), sym("i32"), [sym("load"), sym("i32"), sym("sp"), [sym("-"), sym("n"), 4]]]
                    ],
                    [sym("store"), sym("i32"), sym("dp"), 0, sym("w0")],
                    [sym("store"), sym("i32"), sym("dp"), [sym("-"), sym("n"), 4], sym("w1")],
                    [sym("ret"), sym("dst")]
                ]
            ],
            [
                sym("if"),
                [sym("u>="), sym("n"), 2],
                [
                    sym("let"),
                    [
                        [sym("w0"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), 0]],
                        [sym("w1"), sym("i16"), [sym("load"), sym("i16"), sym("sp"), [sym("-"), sym("n"), 2]]]
                    ],
                    [sym("store"), sym("i16"), sym("dp"), 0, sym("w0")],
                    [sym("store"), sym("i16"), sym("dp"), [sym("-"), sym("n"), 2], sym("w1")],
                    [sym("ret"), sym("dst")]
                ]
            ],
            [sym("store"), sym("i8"), sym("dp"), 0, [sym("load"), sym("i8"), sym("sp"), 0]],
            [sym("ret"), sym("dst")]
        ]
    ]

# AVX2 32B-destination-aligned 256B/iter 2D row blit for `rt_w1d_blit2d_rows` (`dst != 0`, `min(dst, w) >= 32`,
# `rows >= 1`): amortizes `vzeroupper` and call overhead across all rows; portable arm uses rowwise `memcpy`.
# local
def xa_air_rt_w1f_blit2d_rows_avx_routine():
    return [
        sym("routine"),
        "rt_w1f_blit2d_rows_avx",
        [
            [sym("dp"), sym("i64")],
            [sym("dst"), sym("i64")],
            [sym("sp"), sym("i64")],
            [sym("sst"), sym("i64")],
            [sym("w"), sym("i64")],
            [sym("rows"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("impl"),
            [
                sym("x86-64"),
                [sym("if"), [sym("<="), sym("rows"), 0], [sym("ret")]],
                [
                    sym("let*"),
                    [
                        [sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]],
                        [
                            sym("nmain"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("k"), sym("w")], sym("rows"), [sym("-"), sym("rows"), 1]]
                        ],
                        [sym("r"), sym("i64"), sym("nmain")],
                        [sym("d"), sym("i64"), sym("dp")],
                        [sym("s"), sym("i64"), sym("sp")]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("k"), 128],
                        [
                            sym("while"),
                            [sym(">"), sym("r"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("dp0"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                                    [sym("sp0"), sym("ptr"), [sym("i64->ptr"), sym("s")]],
                                    [sym("rem"), sym("i64"), sym("k")]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("rem"), 64],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 0]],
                                            [
                                                sym("v1"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 32]
                                            ]
                                        ],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 0, sym("v0")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 32, sym("v1")],
                                        [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 64]],
                                        [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 64]],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("rem"), 32],
                                    [
                                        sym("progn"),
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i32"), 8],
                                            sym("dp0"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 0]
                                        ],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("rem"), 0],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i32"), 8],
                                        [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("k"), 32]]],
                                        0,
                                        [
                                            sym("vload"),
                                            [sym("vec"), sym("i32"), 8],
                                            [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("k"), 32]]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
                            [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
                            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("r"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("adv"), sym("i64"), [sym("-"), 32, [sym("and"), sym("d"), 31]]],
                                    [sym("dp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
                                    [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("adv")]]],
                                    [sym("rem"), sym("i64"), [sym("-"), sym("k"), sym("adv")]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i32"), 8],
                                    [sym("i64->ptr"), sym("d")],
                                    0,
                                    [sym("vload"), [sym("vec"), sym("i32"), 8], [sym("i64->ptr"), sym("s")], 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("u>="), sym("rem"), 256],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v0"), [sym("vec"), sym("i32"), 8], [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 0]],
                                            [
                                                sym("v1"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 32]
                                            ],
                                            [
                                                sym("v2"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 64]
                                            ],
                                            [
                                                sym("v3"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 96]
                                            ]
                                        ],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 0, sym("v0")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 32, sym("v1")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 64, sym("v2")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 96, sym("v3")]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("v4"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 128]
                                            ],
                                            [
                                                sym("v5"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 160]
                                            ],
                                            [
                                                sym("v6"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 192]
                                            ],
                                            [
                                                sym("v7"),
                                                [sym("vec"), sym("i32"), 8],
                                                [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 224]
                                            ]
                                        ],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 128, sym("v4")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 160, sym("v5")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 192, sym("v6")],
                                        [sym("vstore"), [sym("vec"), sym("i32"), 8], sym("dp0"), 224, sym("v7")]
                                    ],
                                    [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 256]],
                                    [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 256]],
                                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256]]
                                ],
                                [
                                    sym("while"),
                                    [sym("u>="), sym("rem"), 32],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i32"), 8],
                                        sym("dp0"),
                                        0,
                                        [sym("vload"), [sym("vec"), sym("i32"), 8], sym("sp0"), 0]
                                    ],
                                    [sym("set!"), sym("dp0"), [sym("ptr+"), sym("dp0"), 32]],
                                    [sym("set!"), sym("sp0"), [sym("ptr+"), sym("sp0"), 32]],
                                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i32"), 8],
                                    [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("k"), 32]]],
                                    0,
                                    [
                                        sym("vload"),
                                        [sym("vec"), sym("i32"), 8],
                                        [sym("i64->ptr"), [sym("+"), sym("s"), [sym("-"), sym("k"), 32]]],
                                        0
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
                            [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
                            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1]]
                        ]
                    ],
                    [sym("vzeroupper")],
                    [
                        sym("if"),
                        [sym("!="), sym("k"), sym("w")],
                        [sym("tailcall"), "rt_w1f_u8_copy_avx", sym("d"), sym("s"), sym("w")]
                    ]
                ]
            ],
            [
                sym("portable"),
                [
                    sym("let"),
                    [
                        [sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]],
                        [sym("r"), sym("i64"), sym("rows")],
                        [sym("d"), sym("i64"), sym("dp")],
                        [sym("s"), sym("i64"), sym("sp")]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("r"), 1],
                        [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("k")],
                        [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
                        [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
                        [sym("set!"), sym("r"), [sym("-"), sym("r"), 1]]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("w")]
                ]
            ]
        ]
    ]

# SIMD byte fill for `u8-vec-fill` (`n >= 128`): AVX2 256B/iter on x86-64 (fallback memset if no AVX2)
# and 64B-unrolled NEON `(vec i64 2)` on AArch64.
# local
def xa_air_rt_w1f_u8_fill_avx_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_fill_avx",
        [[sym("d"), sym("i64")], [sym("bv"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("impl"),
            [
                sym("x86-64"),
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("d")], [sym("trunc"), sym("i8"), sym("bv")], sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("w64"), sym("i64"), [sym("*"), [sym("and"), sym("bv"), 255], 72340172838076673]],
                            [sym("v"), [sym("vec"), sym("i64"), 4], [sym("vbcast"), [sym("vec"), sym("i64"), 4], sym("w64")]],
                            [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 32]]]],
                            [sym("adv"), sym("i64"), [sym("-"), 32, [sym("and"), sym("d"), 31]]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), sym("adv")]]],
                            [sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("adv")]]
                        ],
                        [sym("vstore"), [sym("vec"), sym("i64"), 4], [sym("i64->ptr"), sym("d")], 0, sym("v")],
                        [
                            sym("while"),
                            [sym("u>="), sym("rem"), 256],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 0, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 32, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 64, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 96, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 128, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 160, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 192, sym("v")],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 224, sym("v")],
                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 256]],
                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 256]]
                        ],
                        [
                            sym("while"),
                            [sym("u>="), sym("rem"), 32],
                            [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp"), 0, sym("v")],
                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32]],
                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                        ],
                        [sym("vstore"), [sym("vec"), sym("i64"), 4], sym("dp_end"), 0, sym("v")],
                        [sym("vzeroupper")]
                    ]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("let*"),
                    [
                        [sym("w64"), sym("i64"), [sym("*"), [sym("and"), sym("bv"), 255], 72340172838076673]],
                        [sym("v"), [sym("vec"), sym("i64"), 2], [sym("vbcast"), [sym("vec"), sym("i64"), 2], sym("w64")]],
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("d")]],
                        [sym("rem"), sym("i64"), sym("n")],
                        [sym("dp_end"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("d"), [sym("-"), sym("n"), 16]]]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("rem"), 64],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp"), 16, sym("v")],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp"), 32, sym("v")],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp"), 48, sym("v")],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 64]]
                    ],
                    [
                        sym("while"),
                        [sym("u>="), sym("rem"), 16],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp"), 0, sym("v")],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("rem"), 0],
                        [sym("vstore"), [sym("vec"), sym("i64"), 2], sym("dp_end"), 0, sym("v")]
                    ]
                ]
            ],
            [
                sym("portable"),
                [sym("memset"), [sym("i64->ptr"), sym("d")], [sym("trunc"), sym("i8"), sym("bv")], sym("n")]
            ]
        ]
    ]

# Cold overlap helper for `rt_w1f_u8_copy`: dispatches forward-safe gaps (`dp < sp && sp - dp >= 128 && cnt >= 32`)
# to 256B/iter AVX2 / 64B/iter NEON copy, falling back to `rt_w1d_u8_move` for tight or backward overlaps.
# local
def xa_air_rt_w1f_u8_copy_overlap_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_copy_overlap",
        [
            [sym("dst"), sym("val")],
            [sym("dp"), sym("i64")],
            [sym("sp"), sym("i64")],
            [sym("cnt"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("impl"),
            [
                sym("x86-64"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u<"), sym("dp"), sym("sp")],
                        [sym("u>="), [sym("-"), sym("sp"), sym("dp")], 128],
                        [sym("u>="), sym("cnt"), 32],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
                ]
            ],
            [
                sym("aarch64"),
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u<"), sym("dp"), sym("sp")],
                        [sym("u>="), [sym("-"), sym("sp"), sym("dp")], 128],
                        [sym("u>="), sym("cnt"), 32]
                    ],
                    [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
                ]
            ],
            [sym("portable"), [sym("progn")]]
        ],
        [sym("call-void"), "rt_w1d_u8_move", sym("dp"), sym("sp"), sym("cnt")],
        [sym("ret"), sym("dst")]
    ]

# Cold non-nursery / CoW slow path for `rt_w1f_u8_copy`: checks `rt_w1d_vec_writable` for writable old-gen buffers
# before allocating a fresh copy (preserving GC rooting of `dst` and `src` across `rt_alloc`).
# local
def xa_air_rt_w1f_u8_copy_slow_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_copy",
        [
            [sym("dst"), sym("val")],
            [sym("doff"), sym("i64")],
            [sym("src"), sym("val")],
            [sym("soff"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard"), sym("noinline")],
        [
            sym("let"),
            [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("affine"), 0],
                    [sym("!="), sym("sb"), 2],
                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5]], 1]
                ],
                [
                    sym("let"),
                    [
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("dst")], 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("val->i64"), sym("dst")], [sym("val->i64"), sym("src")]],
                            [
                                sym("if"),
                                [sym("u<"), sym("doff"), sym("soff")],
                                [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("cnt")],
                                [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1f_u8_copy_overlap", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("cnt"), 32],
                        [sym("tailcall"), "rt_w1f_u8_copy_avx_ret", sym("dst"), sym("dp"), sym("sp"), sym("cnt")]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("sp")], sym("cnt")],
                    [sym("ret"), sym("dst")]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("dlen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("dst")]], 3]
                    ],
                    [sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1, [sym("+"), [sym("shr"), sym("total"), 6], [sym("shr"), sym("cnt"), 6]]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
                        [sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                        [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                        [sym("-"), sym("total"), 8]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("obj")],
                        0,
                        [sym("or"), [sym("shl"), sym("total"), 8], 248]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("obj"), 16], sym("doff")]],
                        [sym("i64->ptr"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                        sym("cnt")
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
                ]
            ]
        ]
    ]

# Baseline 16-byte SIMD (SSE2 on x86-64, NEON on AArch64) inline copy for 16 <= cnt <= 192 bytes.
# Zero CPUID checks, zero vzeroupper, and zero nested call overhead.
# local
def xa_air_rt_w1f_u8_copy_v16_body():
    return [
        sym("if"),
        [sym("u>="), sym("cnt"), 128],
        [
            sym("let*"),
            [
                [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 64]]]],
                [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 64]]]],
                [
                    sym("v0"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 0]
                ],
                [
                    sym("v1"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 16]
                ],
                [
                    sym("v2"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 32]
                ],
                [
                    sym("v3"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 48]
                ],
                [
                    sym("v4"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 64]
                ],
                [
                    sym("v5"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 80]
                ],
                [
                    sym("v6"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 96]
                ],
                [
                    sym("v7"),
                    [sym("vec"), sym("i32"), 4],
                    [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 112]
                ]
            ],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 0, sym("v0")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 16, sym("v1")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 32, sym("v2")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 48, sym("v3")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 64, sym("v4")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 80, sym("v5")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 96, sym("v6")],
            [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 112, sym("v7")],
            [
                sym("let*"),
                [
                    [sym("t0"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 0]],
                    [sym("t1"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 16]],
                    [sym("t2"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 32]],
                    [sym("t3"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 48]]
                ],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 0, sym("t0")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 16, sym("t1")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 32, sym("t2")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 48, sym("t3")]
            ]
        ],
        [
            sym("if"),
            [sym("u>="), sym("cnt"), 64],
            [
                sym("let*"),
                [
                    [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 64]]]],
                    [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 64]]]],
                    [
                        sym("v0"),
                        [sym("vec"), sym("i32"), 4],
                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 0]
                    ],
                    [
                        sym("v1"),
                        [sym("vec"), sym("i32"), 4],
                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 16]
                    ],
                    [
                        sym("v2"),
                        [sym("vec"), sym("i32"), 4],
                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 32]
                    ],
                    [
                        sym("v3"),
                        [sym("vec"), sym("i32"), 4],
                        [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 48]
                    ],
                    [sym("v4"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 0]],
                    [sym("v5"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 16]],
                    [sym("v6"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 32]],
                    [sym("v7"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 48]]
                ],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 0, sym("v0")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 16, sym("v1")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 32, sym("v2")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 48, sym("v3")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 0, sym("v4")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 16, sym("v5")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 32, sym("v6")],
                [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 48, sym("v7")]
            ],
            [
                sym("if"),
                [sym("u>="), sym("cnt"), 32],
                [
                    sym("let*"),
                    [
                        [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 32]]]],
                        [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 32]]]],
                        [
                            sym("v0"),
                            [sym("vec"), sym("i32"), 4],
                            [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 0]
                        ],
                        [
                            sym("v1"),
                            [sym("vec"), sym("i32"), 4],
                            [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 16]
                        ],
                        [sym("v2"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 0]],
                        [sym("v3"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 16]]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 0, sym("v0")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 16, sym("v1")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 0, sym("v2")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 16, sym("v3")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("de"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("-"), sym("cnt"), 16]]]],
                        [sym("se"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("-"), sym("cnt"), 16]]]],
                        [
                            sym("v0"),
                            [sym("vec"), sym("i32"), 4],
                            [sym("vload"), [sym("vec"), sym("i32"), 4], sym("sptr"), 0]
                        ],
                        [sym("v1"), [sym("vec"), sym("i32"), 4], [sym("vload"), [sym("vec"), sym("i32"), 4], sym("se"), 0]]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("dptr"), 0, sym("v0")],
                    [sym("vstore"), [sym("vec"), sym("i32"), 4], sym("de"), 0, sym("v1")]
                ]
            ]
        ]
    ]

# Affine in-place FBIP entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
# True frameless zero-spill leaf on the nursery fast path (uses only dw/sw so zero callee-saved regs are needed).
def xa_air_rt_w1f_fbip_u8_vec_copy_routine():
    v16 = xa_air_rt_w1f_u8_copy_v16_body()
    return [
        sym("routine"),
        "rt_fbip_u8_vec_copy",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("cnt_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("dw"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("sw"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]]
                ],
                [
                    sym("let"),
                    [[sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("soff"), sym("slen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("cnt"), 0],
                        [sym("and"), [sym("=="), sym("dw"), sym("sw")], [sym("=="), sym("doff"), sym("soff")]]
                    ],
                    [sym("ret"), [sym("i64->val"), sym("dw")]]
                ],
                [
                    sym("let"),
                    [[sym("obj0"), sym("i64"), [sym("-"), sym("dw"), 5]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("u<"), sym("obj0"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("u<"), sym("obj0"), [sym("tc-load"), sym("arena-base")]],
                            [sym("u>="), sym("obj0"), [sym("tc-load"), sym("nursery-end")]]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1f_u8_copy",
                            [sym("i64->val"), sym("dw")],
                            sym("doff"),
                            [sym("i64->val"), sym("sw")],
                            sym("soff"),
                            sym("cnt"),
                            1
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), sym("dw"), 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), sym("sw"), 11], sym("soff")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("dw"), sym("sw")],
                        [
                            sym("if"),
                            [
                                sym("if"),
                                [sym("u<"), sym("doff"), sym("soff")],
                                [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("cnt")],
                                [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1f_u8_copy_overlap",
                                [sym("i64->val"), sym("dw")],
                                sym("dp"),
                                sym("sp"),
                                sym("cnt")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("cnt"), 192],
                        [
                            sym("tailcall"),
                            "rt_w1f_u8_copy_avx_ret",
                            [sym("i64->val"), sym("dw")],
                            sym("dp"),
                            sym("sp"),
                            sym("cnt")
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("dptr"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                            [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("sp")]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("cnt"), 16],
                            [
                                sym("impl"),
                                [sym("x86-64"), v16],
                                [sym("aarch64"), v16],
                                [sym("portable"), [sym("memcpy"), sym("dptr"), sym("sptr"), sym("cnt")]]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("cnt"), 8],
                                [
                                    sym("let"),
                                    [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 8]]],
                                    [sym("store"), sym("i64"), sym("dptr"), 0, [sym("load"), sym("i64"), sym("sptr"), 0]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("dptr"),
                                        sym("t1"),
                                        [sym("load"), sym("i64"), sym("sptr"), sym("t1")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("cnt"), 4],
                                    [
                                        sym("let"),
                                        [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 4]]],
                                        [sym("store"), sym("i32"), sym("dptr"), 0, [sym("load"), sym("i32"), sym("sptr"), 0]],
                                        [
                                            sym("store"),
                                            sym("i32"),
                                            sym("dptr"),
                                            sym("t1"),
                                            [sym("load"), sym("i32"), sym("sptr"), sym("t1")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("cnt"), 2],
                                        [
                                            sym("let"),
                                            [[sym("t1"), sym("i64"), [sym("-"), sym("cnt"), 2]]],
                                            [sym("store"), sym("i16"), sym("dptr"), 0, [sym("load"), sym("i16"), sym("sptr"), 0]],
                                            [
                                                sym("store"),
                                                sym("i16"),
                                                sym("dptr"),
                                                sym("t1"),
                                                [sym("load"), sym("i16"), sym("sptr"), sym("t1")]
                                            ]
                                        ],
                                        [sym("store"), sym("i8"), sym("dptr"), 0, [sym("load"), sym("i8"), sym("sptr"), 0]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), sym("dw")]]
                ]
            ]
        ]
    ]

# Shared copy-first entry for (u8-vec-copy dst dst-off src src-off count) -> u8-vec.
# Validates arguments, returns dst on empty/self-identity spans, otherwise tail-calls `rt_w1f_u8_copy`.
def xa_air_rt_w1f_u8_vec_copy_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_copy",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("cnt_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("dw"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("sw"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]]
                ],
                [
                    sym("let"),
                    [[sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("soff"), sym("slen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("dw"), sym("sw")], [sym("=="), sym("doff"), sym("soff")]],
                    [sym("ret"), sym("dst")]
                ],
                [sym("tailcall"), "rt_w1f_u8_copy", sym("dst"), sym("doff"), sym("src"), sym("soff"), sym("cnt"), 0]
            ]
        ]
    ]

# Checked byte-span fill on a u8-vec: (u8-vec-fill dst off count byte) -> u8-vec.
# Validates receiver, bounds, and fixnum byte before empty-span return, copy, or memset.
def xa_air_rt_w1f_u8_fill_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_fill",
        [
            [sym("dst"), sym("val")],
            [sym("off_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("byte_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]]],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("dw"), 7], 5],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("off_v")], [sym("val->i64"), sym("cnt_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("off"), sym("dlen")],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("off")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("byte_v")], 7], 0],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("let"),
                    [
                        [sym("bv"), sym("i8"), [sym("trunc"), sym("i8"), [sym("sar"), [sym("val->i64"), sym("byte_v")], 3]]],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                        [sym("obj"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("affine"), 0],
                            [sym("!="), sym("sb"), 2],
                            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5]], 1]
                        ],
                        [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5]],
                        [
                            sym("let"),
                            [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]],
                            [
                                sym("if"),
                                [sym("=="), sym("sb"), 2],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [sym("+"), 1, [sym("+"), [sym("shr"), sym("total"), 6], [sym("shr"), sym("cnt"), 6]]]
                                ]
                            ],
                            [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                            [
                                sym("let"),
                                [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                    [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                                    [sym("-"), sym("total"), 8]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("obj")],
                                    0,
                                    [sym("or"), [sym("shl"), sym("total"), 8], 248]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("dp"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16], sym("off")]]],
                        [
                            sym("if"),
                            [sym("u>="), sym("cnt"), 128],
                            [
                                sym("call-void"),
                                "rt_w1f_u8_fill_avx",
                                sym("dp"),
                                [sym("zext"), sym("i64"), sym("bv")],
                                sym("cnt")
                            ],
                            [sym("memset"), [sym("i64->ptr"), sym("dp")], sym("bv"), sym("cnt")]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
                ]
            ]
        ]
    ]

# Shared copy-first entry for (u8-vec-fill dst off count byte).
def xa_air_rt_w1f_u8_vec_fill_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_fill",
        [
            [sym("dst"), sym("val")],
            [sym("off"), sym("val")],
            [sym("cnt"), sym("val")],
            [sym("b"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_fill", sym("dst"), sym("off"), sym("cnt"), sym("b"), 0]
    ]

# Affine in-place FBIP entry for (u8-vec-fill dst off count byte).
def xa_air_rt_w1f_fbip_u8_vec_fill_routine():
    return [
        sym("routine"),
        "rt_fbip_u8_vec_fill",
        [
            [sym("dst"), sym("val")],
            [sym("off"), sym("val")],
            [sym("cnt"), sym("val")],
            [sym("b"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [sym("tailcall"), "rt_w1f_u8_fill", sym("dst"), sym("off"), sym("cnt"), sym("b"), 1]
    ]

# Cold Tier-1 sandbox fuel-charging path for `rt_b_u8_vec_eq_range` so the hot path stays a zero-spill leaf.
# local
def xa_air_rt_w1f_u8_eq_range_sb_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_eq_range_sb",
        [
            [sym("a"), sym("val")],
            [sym("aoff"), sym("i64")],
            [sym("b"), sym("val")],
            [sym("boff"), sym("i64")],
            [sym("cnt"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cnt"), 6]]],
        [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), [sym("true")]]],
        [
            sym("let"),
            [
                [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
            ],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("aw"), sym("bw")], [sym("=="), sym("aoff"), sym("boff")]],
                [sym("ret"), [sym("true")]]
            ],
            [
                sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                [sym("+"), [sym("+"), sym("aw"), 11], sym("aoff")],
                sym("cnt"),
                [sym("+"), [sym("+"), sym("bw"), 11], sym("boff")],
                sym("cnt")
            ]
        ]
    ]

# Checked byte-range equality between two u8-vecs: (u8-vec-eq-range a a-off b b-off count) -> bool.
# Validates both u8-vec receivers and unsigned bounds, delegates Tier-1 sandbox fuel to the cold tail helper, and
# tailcalls AVX2 (`rt_w1x_eq_bytes_avx_val`) directly for >= 64B on AVX2 x86-64 hosts with zero prologue/spills.
def xa_air_rt_w1f_u8_vec_eq_range_routine():
    return [
        sym("routine"),
        "rt_b_u8_vec_eq_range",
        [
            [sym("a"), sym("val")],
            [sym("aoff_v"), sym("val")],
            [sym("b"), sym("val")],
            [sym("boff_v"), sym("val")],
            [sym("cnt_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("or"), [sym("and"), sym("aw"), 7], [sym("shl"), [sym("and"), sym("bw"), 7], 3]],
                    45
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("aw"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5], 248], 248]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("aw")],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("bw")]
                ]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("or"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5], 248],
                        [sym("shl"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], -5], 248], 8]
                    ],
                    63736
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_err_not_u8v_val",
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5], 248], 248],
                        sym("aw"),
                        sym("bw")
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("aoff_v")],
                            [sym("or"), [sym("val->i64"), sym("boff_v")], [sym("val->i64"), sym("cnt_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let"),
                [
                    [sym("aoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("aoff_v")], 3]],
                    [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 3]],
                    [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 3]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("aoff"), sym("alen")],
                        [sym("u>"), sym("boff"), sym("blen")],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("alen"), sym("aoff")]],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("boff")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_w1f_u8_eq_range_sb", sym("a"), sym("aoff"), sym("b"), sym("boff"), sym("cnt")]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), [sym("true")]]],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("aw"), sym("bw")], [sym("=="), sym("aoff"), sym("boff")]],
                    [sym("ret"), [sym("true")]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pa"), sym("i64"), [sym("+"), [sym("+"), sym("aw"), 11], sym("aoff")]],
                        [sym("pb"), sym("i64"), [sym("+"), [sym("+"), sym("bw"), 11], sym("boff")]]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("x86-64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 64],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_w1x_eq_bytes_avx_val",
                                    [sym("i64->ptr"), sym("pa")],
                                    [sym("i64->ptr"), sym("pb")],
                                    sym("cnt")
                                ]
                            ],
                            [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("pa"), sym("cnt"), sym("pb"), sym("cnt")]
                        ],
                        [
                            sym("portable"),
                            [sym("tailcall"), "rt_w1d_eq_bytes_val", sym("pa"), sym("cnt"), sym("pb"), sym("cnt")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Clone a u8-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
# local
def xa_air_rt_w1f_clone_u8v_routine():
    return [
        sym("routine"),
        "rt_w1f_clone_u8v",
        [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("total"), 6]]
            ],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
                    [sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                    [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                    [sym("-"), sym("total"), 8]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("obj")],
                    0,
                    [sym("or"), [sym("shl"), sym("total"), 8], 248]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
            ]
        ]
    ]

# Clone an i32-vec (charging sandbox copy fuel when sb == 2) and return the fresh val.
# local
def xa_air_rt_w1f_clone_i32v_routine():
    return [
        sym("routine"),
        "rt_w1f_clone_i32v",
        [[sym("dst"), sym("val")], [sym("dlen"), sym("i64")], [sym("sb"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2], 23], -8]]],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("total"), 6]]
            ],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
                    [sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                    [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                    [sym("-"), sym("total"), 8]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("obj")],
                    0,
                    [sym("or"), [sym("shl"), sym("total"), 8], 184]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]
            ]
        ]
    ]

# Hardware leaf stubs for R4 byte-lane builtins (replaced by hand-assembled AVX2/SSSE3 or NEON leaves).
# local
def xa_air_rt_w1f_r4_hw_stubs():
    return [
        [
            sym("routine"),
            "rt_r4_byte_op_hw",
            [
                [sym("op"), sym("i64")],
                [sym("dst"), sym("i64")],
                [sym("a"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_swizzle4_hw",
            [
                [sym("dst"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("perm"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_deinterleave_hw",
            [
                [sym("dst"), sym("i64")],
                [sym("dstr"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("ch"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_interleave_hw",
            [
                [sym("dst"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("sstr"), sym("i64")],
                [sym("ch"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_macc_u8_hw",
            [
                [sym("dst"), sym("i64")],
                [sym("ptrs"), sym("i64")],
                [sym("spec"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_resample_h_hw",
            [
                [sym("dst16"), sym("i64")],
                [sym("src"), sym("i64")],
                [sym("tidx"), sym("i64")],
                [sym("tw"), sym("i64")],
                [sym("toff"), sym("i64")],
                [sym("params"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_r4_resample_v16_hw",
            [
                [sym("dst"), sym("i64")],
                [sym("hbuf"), sym("i64")],
                [sym("hstr"), sym("i64")],
                [sym("tidx"), sym("i64")],
                [sym("tw"), sym("i64")],
                [sym("desc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("x64-hw-leaf"), sym("a64-media-hw")],
            [sym("ret"), 0]
        ]
    ]

# Portable scalar loop for u8-vec-byte-op (ops 0..5, forward when bwd == 0 else backward).
# local
def xa_air_rt_w1f_u8_byte_op_sw_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_byte_op_sw",
        [
            [sym("op"), sym("i64")],
            [sym("dp"), sym("i64")],
            [sym("ap"), sym("i64")],
            [sym("bp"), sym("i64")],
            [sym("cnt"), sym("i64")],
            [sym("bwd"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("i"), sym("i64"), [sym("if"), [sym("!="), sym("bwd"), 0], [sym("-"), sym("cnt"), 1], 0]],
                [sym("step"), sym("i64"), [sym("if"), [sym("!="), sym("bwd"), 0], -1, 1]],
                [sym("rem"), sym("i64"), sym("cnt")]
            ],
            [
                sym("while"),
                [sym(">"), sym("rem"), 0],
                [
                    sym("let*"),
                    [
                        [
                            sym("x"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ap")], sym("i")]]
                        ],
                        [
                            sym("y"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("bp")], sym("i")]]
                        ],
                        [
                            sym("r"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("op"), 0],
                                [sym("+"), sym("x"), sym("y")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("op"), 1],
                                    [sym("-"), sym("x"), sym("y")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("op"), 2],
                                        [sym("shr"), [sym("+"), sym("x"), sym("y")], 1],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("op"), 3],
                                            [
                                                sym("if"),
                                                [sym(">="), sym("x"), sym("y")],
                                                [sym("-"), sym("x"), sym("y")],
                                                [sym("-"), sym("y"), sym("x")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("op"), 4],
                                                [sym("if"), [sym("<"), sym("x"), sym("y")], sym("x"), sym("y")],
                                                [sym("if"), [sym(">"), sym("x"), sym("y")], sym("x"), sym("y")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("dp")],
                        sym("i"),
                        [sym("trunc"), sym("i8"), sym("r")]
                    ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("step")]],
                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
            ]
        ]
    ]

# Checked byte-lane binary op: (u8-vec-byte-op op dst doff a aoff b boff count) -> u8-vec.
# Validates tags/bounds/op, handles two-source aliasing snapshots, charges sandbox fuel, and dispatches to SIMD.
# local
def xa_air_rt_w1f_u8_byte_op_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_byte_op",
        [
            [sym("op_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("a"), sym("val")],
            [sym("aoff_v"), sym("val")],
            [sym("b"), sym("val")],
            [sym("boff_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("let"),
                [
                    [sym("atg"), sym("i64"), [sym("and"), sym("aw"), 7]],
                    [sym("btg"), sym("i64"), [sym("and"), sym("bw"), 7]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("atg"), 2],
                        [
                            sym("or"),
                            [sym("!="), sym("atg"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("btg"), 2],
                        [
                            sym("or"),
                            [sym("!="), sym("btg"), 5],
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], -5], 248], 248]
                        ]
                    ],
                    [sym("tailcall"), "rt_err_type_val"]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("val->i64"), sym("op_v")], 7], 0],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("doff_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("aoff_v")],
                                    [sym("or"), [sym("val->i64"), sym("boff_v")], [sym("val->i64"), sym("cnt_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("op"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("op_v")], 3]],
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("aoff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("aoff_v")], 3]],
                        [sym("boff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("boff_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [
                            sym("alen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("atg"), 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("aw")], 3]
                            ]
                        ],
                        [
                            sym("blen"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("btg"), 2],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 6],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bw")], 3]
                            ]
                        ],
                        [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("op"), 5],
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("aoff"), sym("alen")],
                            [sym("u>"), sym("boff"), sym("blen")],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("alen"), sym("aoff")]],
                            [sym("u>"), sym("cnt"), [sym("-"), sym("blen"), sym("boff")]]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cnt"), 6]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("bwd_a"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("aw")],
                                        [sym("u<"), sym("aoff"), sym("doff")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("aoff")], sym("cnt")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("fwd_a"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("aw")],
                                        [sym("u<"), sym("doff"), sym("aoff")],
                                        [sym("u<"), [sym("-"), sym("aoff"), sym("doff")], sym("cnt")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("bwd_b"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("bw")],
                                        [sym("u<"), sym("boff"), sym("doff")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("boff")], sym("cnt")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("fwd_b"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("dw"), sym("bw")],
                                        [sym("u<"), sym("doff"), sym("boff")],
                                        [sym("u<"), [sym("-"), sym("boff"), sym("doff")], sym("cnt")]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [sym("any_bwd"), sym("i64"), [sym("or"), sym("bwd_a"), sym("bwd_b")]],
                            [sym("any_fwd"), sym("i64"), [sym("or"), sym("fwd_a"), sym("fwd_b")]],
                            [sym("conflict"), sym("i64"), [sym("and"), sym("any_bwd"), sym("any_fwd")]],
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("conflict"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [
                                sym("ap"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), sym("a")], [sym("if"), [sym("=="), sym("atg"), 2], 14, 11]],
                                    sym("aoff")
                                ]
                            ],
                            [
                                sym("bp"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), sym("b")], [sym("if"), [sym("=="), sym("btg"), 2], 14, 11]],
                                    sym("boff")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("in_p"), 0], [sym("!="), sym("any_bwd"), 0]],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1f_u8_byte_op_sw",
                                    sym("op"),
                                    sym("dp"),
                                    sym("ap"),
                                    sym("bp"),
                                    sym("cnt"),
                                    1
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("done"), sym("i64"), 0]],
                            [
                                sym("impl"),
                                [
                                    sym("wasm32"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("cnt"), 16],
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                            [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1]
                                        ]
                                    ]
                                ],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("aarch64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("cnt"), 16],
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                            [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1]
                                        ]
                                    ]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("if"),
                                        [sym(">="), sym("cnt"), 16],
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), [sym("and"), sym("fl"), 4], 0], [sym(">="), sym("cnt"), 32]],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -32]],
                                                    [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 2]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), sym("fl"), 8], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                                        [sym("call"), "rt_r4_byte_op_hw", sym("op"), sym("dp"), sym("ap"), sym("bp"), sym("done"), 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("done"), sym("cnt")],
                                [
                                    sym("call-void"),
                                    "rt_w1f_u8_byte_op_sw",
                                    sym("op"),
                                    [sym("+"), sym("dp"), sym("done")],
                                    [sym("+"), sym("ap"), sym("done")],
                                    [sym("+"), sym("bp"), sym("done")],
                                    [sym("-"), sym("cnt"), sym("done")],
                                    0
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Checked 256-entry byte LUT lookup: (u8-vec-lut256 dst doff src soff lut count) -> u8-vec.
# Uses an 8x-unrolled byte lookup loop after validating tags, bounds, overlap, and sandbox fuel.
# local
def xa_air_rt_w1f_u8_lut256_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_lut256",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("lut"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
                [sym("lw"), sym("i64"), [sym("val->i64"), sym("lut")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("lw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("lw")]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("llen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("llen"), 256],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("cnt"), 6]]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("ov_lut"),
                            sym("i64"),
                            [sym("if"), [sym("and"), [sym("=="), sym("dw"), sym("lw")], [sym("u<"), sym("doff"), 256]], 1, 0]
                        ],
                        [
                            sym("ov_src"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("dw"), sym("sw")],
                                    [sym("u<"), sym("soff"), sym("doff")],
                                    [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("cnt")]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), sym("ov_lut"), 0],
                                    [sym("=="), sym("ov_src"), 0],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                        [sym("lp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("lut")], 11]],
                        [sym("i"), sym("i64"), 0],
                        [sym("lim8"), sym("i64"), [sym("and"), sym("cnt"), -8]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("lim8")],
                        [
                            sym("let"),
                            [
                                [sym("sptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("i")]]],
                                [sym("dptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("i")]]],
                                [sym("lptr"), sym("ptr"), [sym("i64->ptr"), sym("lp")]]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                0,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 0]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                1,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 1]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                2,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 2]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                3,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 3]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                4,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 4]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                5,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 5]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                6,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 6]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("dptr"),
                                7,
                                [
                                    sym("load"),
                                    sym("i8"),
                                    sym("lptr"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 7]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cnt")],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("i"),
                            [
                                sym("load"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("lp")],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp")], sym("i")]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Portable scalar loop for u8-vec-swizzle4 (4-byte pixel lane permutation with 0x00 / 0xff constants).
# local
def xa_air_rt_w1f_u8_swizzle4_sw_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_swizzle4_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("sp"), sym("i64")],
            [sym("perm"), sym("i64")],
            [sym("cnt"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("s0"), sym("i64"), [sym("and"), sym("perm"), 7]],
                [sym("s1"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 3], 7]],
                [sym("s2"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 6], 7]],
                [sym("s3"), sym("i64"), [sym("and"), [sym("shr"), sym("perm"), 9], 7]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("let*"),
                    [
                        [sym("off"), sym("i64"), [sym("shl"), sym("i"), 2]],
                        [sym("sptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("off")]]],
                        [sym("dptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("off")]]],
                        [
                            sym("b0"),
                            sym("i8"),
                            [
                                sym("if"),
                                [sym("<"), sym("s0"), 4],
                                [sym("load"), sym("i8"), sym("sptr"), sym("s0")],
                                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s0"), 4], 0, 255]]
                            ]
                        ],
                        [
                            sym("b1"),
                            sym("i8"),
                            [
                                sym("if"),
                                [sym("<"), sym("s1"), 4],
                                [sym("load"), sym("i8"), sym("sptr"), sym("s1")],
                                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s1"), 4], 0, 255]]
                            ]
                        ],
                        [
                            sym("b2"),
                            sym("i8"),
                            [
                                sym("if"),
                                [sym("<"), sym("s2"), 4],
                                [sym("load"), sym("i8"), sym("sptr"), sym("s2")],
                                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s2"), 4], 0, 255]]
                            ]
                        ],
                        [
                            sym("b3"),
                            sym("i8"),
                            [
                                sym("if"),
                                [sym("<"), sym("s3"), 4],
                                [sym("load"), sym("i8"), sym("sptr"), sym("s3")],
                                [sym("trunc"), sym("i8"), [sym("if"), [sym("=="), sym("s3"), 4], 0, 255]]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i8"), sym("dptr"), 0, sym("b0")],
                    [sym("store"), sym("i8"), sym("dptr"), 1, sym("b1")],
                    [sym("store"), sym("i8"), sym("dptr"), 2, sym("b2")],
                    [sym("store"), sym("i8"), sym("dptr"), 3, sym("b3")]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ]

# Checked 4-byte pixel swizzle: (u8-vec-swizzle4 dst doff src soff perm count-px) -> u8-vec.
# local
def xa_air_rt_w1f_u8_swizzle4_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_swizzle4",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("perm_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("perm_v")], 7], 0],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("perm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("perm_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("shr"), sym("perm"), 12], 0],
                        [sym("u>"), [sym("and"), sym("perm"), 7], 5],
                        [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 3], 7], 5],
                        [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 6], 7], 5],
                        [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 9], 7], 5],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2]],
                        [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("slen"), sym("soff")], 2]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("shl"), sym("cnt"), 2], 6]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("nb"), sym("i64"), [sym("shl"), sym("cnt"), 2]],
                        [
                            sym("ov"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("dw"), sym("sw")],
                                    [sym("!="), sym("doff"), sym("soff")],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("doff"), sym("soff")],
                                        [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("nb")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("nb")]
                                    ]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), sym("ov"), 0],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                        [sym("done"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 4],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                    [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 4],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                    [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [sym(">="), sym("cnt"), 4],
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), [sym("and"), sym("fl"), 4], 0], [sym(">="), sym("cnt"), 8]],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -8]],
                                            [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 2]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 8], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                                [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("done"), sym("cnt")],
                        [
                            sym("call-void"),
                            "rt_w1f_u8_swizzle4_sw",
                            [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2]],
                            [sym("+"), sym("sp"), [sym("shl"), sym("done"), 2]],
                            sym("perm"),
                            [sym("-"), sym("cnt"), sym("done")]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Portable scalar deinterleave/interleave loops for ch in {2, 3, 4}.
# local
def xa_air_rt_w1f_u8_interleave_sw_routines():
    return [
        [
            sym("routine"),
            "rt_w1f_u8_deinterleave_sw",
            [
                [sym("dp"), sym("i64")],
                [sym("dstr"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("ch"), sym("i64")],
                [sym("cnt"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [
                            [sym("c"), sym("i64"), 0],
                            [sym("sb"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), sym("i"), sym("ch")]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("c"), sym("ch")],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("*"), sym("c"), sym("dstr")]]],
                                sym("i"),
                                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb")], sym("c")]
                            ],
                            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1f_u8_interleave_sw",
            [
                [sym("dp"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("sstr"), sym("i64")],
                [sym("ch"), sym("i64")],
                [sym("cnt"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [
                            [sym("c"), sym("i64"), 0],
                            [sym("db"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("i"), sym("ch")]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("c"), sym("ch")],
                            [
                                sym("store"),
                                sym("i8"),
                                [sym("i64->ptr"), sym("db")],
                                sym("c"),
                                [
                                    sym("load"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("*"), sym("c"), sym("sstr")]]],
                                    sym("i")
                                ]
                            ],
                            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ]
    ]

# Checked deinterleave: (u8-vec-deinterleave dst doff dstride src soff ch count-px) -> u8-vec.
# local
def xa_air_rt_w1f_u8_deinterleave_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_deinterleave",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("dstr_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("ch_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("ch_v")], 7], 0],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("dstr_v")],
                                [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("dstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dstr_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("ch"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ch_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("ch"), 2],
                        [sym(">"), sym("ch"), 4],
                        [sym("<"), sym("cnt"), 0],
                        [sym("<"), sym("dstr"), sym("cnt")],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("u>"), sym("cnt"), [sym("udiv"), [sym("-"), sym("slen"), sym("soff")], sym("ch")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("cnt"), 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]],
                            [
                                sym("u>"),
                                [sym("-"), sym("ch"), 1],
                                [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("cnt")], sym("dstr")]
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1, [sym("shr"), [sym("*"), sym("ch"), sym("cnt")], 6]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("dspan"),
                            sym("i64"),
                            [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1], sym("dstr")], sym("cnt")]
                        ],
                        [sym("sspan"), sym("i64"), [sym("*"), sym("ch"), sym("cnt")]],
                        [
                            sym("ov"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("dw"), sym("sw")],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("doff"), sym("soff")],
                                        [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("dspan")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("sspan")]
                                    ]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), sym("ov"), 0],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                        [sym("done"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_deinterleave_hw", sym("dp"), sym("dstr"), sym("sp"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_deinterleave_hw", sym("dp"), sym("dstr"), sym("sp"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_deinterleave_hw", sym("dp"), sym("dstr"), sym("sp"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("done"), sym("cnt")],
                        [
                            sym("call-void"),
                            "rt_w1f_u8_deinterleave_sw",
                            [sym("+"), sym("dp"), sym("done")],
                            sym("dstr"),
                            [sym("+"), sym("sp"), [sym("*"), sym("done"), sym("ch")]],
                            sym("ch"),
                            [sym("-"), sym("cnt"), sym("done")]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Checked interleave: (u8-vec-interleave dst doff src soff sstride ch count-px) -> u8-vec.
# local
def xa_air_rt_w1f_u8_interleave_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_interleave",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("sstr_v"), sym("val")],
            [sym("ch_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("ch_v")], 7], 0],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("or"),
                            [sym("val->i64"), sym("doff_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("soff_v")],
                                [sym("or"), [sym("val->i64"), sym("sstr_v")], [sym("val->i64"), sym("cnt_v")]]
                            ]
                        ],
                        7
                    ],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("sstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sstr_v")], 3]],
                    [sym("ch"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ch_v")], 3]],
                    [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("ch"), 2],
                        [sym(">"), sym("ch"), 4],
                        [sym("<"), sym("cnt"), 0],
                        [sym("<"), sym("sstr"), sym("cnt")],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("u>"), sym("cnt"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("ch")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("cnt"), 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("cnt"), [sym("-"), sym("slen"), sym("soff")]],
                            [
                                sym("u>"),
                                [sym("-"), sym("ch"), 1],
                                [sym("udiv"), [sym("-"), [sym("-"), sym("slen"), sym("soff")], sym("cnt")], sym("sstr")]
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("if"),
                    [sym("=="), sym("sb"), 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1, [sym("shr"), [sym("*"), sym("ch"), sym("cnt")], 6]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("dspan"), sym("i64"), [sym("*"), sym("ch"), sym("cnt")]],
                        [
                            sym("sspan"),
                            sym("i64"),
                            [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1], sym("sstr")], sym("cnt")]
                        ],
                        [
                            sym("ov"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("dw"), sym("sw")],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("doff"), sym("soff")],
                                        [sym("u<"), [sym("-"), sym("soff"), sym("doff")], sym("dspan")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("soff")], sym("sspan")]
                                    ]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("in_p"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [sym("=="), sym("ov"), 0],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("out"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("!="), sym("in_p"), 0],
                                sym("dst"),
                                [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                            ]
                        ],
                        [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                        [sym("done"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("cnt"), 16],
                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 12], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -16]],
                                    [sym("call"), "rt_r4_interleave_hw", sym("dp"), sym("sp"), sym("sstr"), sym("ch"), sym("done"), 1]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("done"), sym("cnt")],
                        [
                            sym("call-void"),
                            "rt_w1f_u8_interleave_sw",
                            [sym("+"), sym("dp"), [sym("*"), sym("done"), sym("ch")]],
                            [sym("+"), sym("sp"), sym("done")],
                            sym("sstr"),
                            sym("ch"),
                            [sym("-"), sym("cnt"), sym("done")]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Portable scalar loop for u8-vec-macc-u8: exact signed 32-bit multiply-accumulate over 1..4 u8 lanes.
# local
def xa_air_rt_w1f_u8_macc_sw_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_macc_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("ptrs"), sym("i64")],
            [sym("spec"), sym("i64")],
            [sym("start"), sym("i64")],
            [sym("cnt"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 0]],
                [sym("bias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 80]],
                [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], 88]],
                [sym("i"), sym("i64"), sym("start")],
                [sym("end"), sym("i64"), [sym("+"), sym("start"), sym("cnt")]]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("end")],
                [
                    sym("let"),
                    [[sym("acc"), sym("i64"), sym("bias")], [sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("nl")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("sp"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ptrs")], [sym("shl"), sym("k"), 3]]
                                ],
                                [
                                    sym("ck"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], [sym("shl"), [sym("+"), 2, sym("k")], 3]]
                                ],
                                [
                                    sym("stk"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("spec")], [sym("shl"), [sym("+"), 6, sym("k")], 3]]
                                ],
                                [
                                    sym("idx"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("stk"), 0],
                                        0,
                                        [
                                            sym("if"),
                                            [sym(">"), sym("stk"), 0],
                                            [sym("*"), sym("stk"), sym("i")],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("stk"), -2],
                                                [sym("shr"), sym("i"), 1],
                                                [sym("shl"), [sym("shr"), sym("i"), 1], 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("bv"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp")], sym("idx")]]
                                ]
                            ],
                            [sym("set!"), sym("acc"), [sym("+"), sym("acc"), [sym("*"), sym("ck"), sym("bv")]]]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("v"), sym("i64"), [sym("sar"), sym("acc"), sym("sh")]],
                            [
                                sym("cl"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("v"), 0], 0, [sym("if"), [sym(">"), sym("v"), 255], 255, sym("v")]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("i"),
                            [sym("trunc"), sym("i8"), sym("cl")]
                        ]
                    ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ]
    ]

# Validate one lane of u8-vec-macc-u8; returns required source span (>= 0) or -1 on error.
# local
def xa_air_rt_w1f_u8_macc_lane_chk_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_macc_lane_chk",
        [
            [sym("ck"), sym("i64")],
            [sym("stk"), sym("i64")],
            [sym("ok"), sym("i64")],
            [sym("slen"), sym("i64")],
            [sym("cnt"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("or"),
                [sym("<"), sym("ck"), -65535],
                [sym(">"), sym("ck"), 65535],
                [sym("u>"), sym("ok"), sym("slen")]
            ],
            [sym("ret"), -1]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), sym("stk"), 0],
                [sym("!="), sym("stk"), 1],
                [sym("!="), sym("stk"), 2],
                [sym("!="), sym("stk"), 3],
                [sym("!="), sym("stk"), 4],
                [sym("!="), sym("stk"), -2],
                [sym("!="), sym("stk"), -4]
            ],
            [sym("ret"), -1]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), 0]],
        [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("slen"), sym("ok")]]],
            [
                sym("if"),
                [sym("=="), sym("stk"), 0],
                [sym("ret"), [sym("if"), [sym("u>="), sym("rem"), 1], 1, -1]]
            ],
            [
                sym("if"),
                [sym(">"), sym("stk"), 0],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("rem"), 0],
                        [sym("u>"), [sym("-"), sym("cnt"), 1], [sym("udiv"), [sym("-"), sym("rem"), 1], sym("stk")]]
                    ],
                    [sym("ret"), -1],
                    [sym("ret"), [sym("+"), [sym("*"), [sym("-"), sym("cnt"), 1], sym("stk")], 1]]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("req"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("=="), sym("stk"), -2],
                            [sym("+"), [sym("shr"), [sym("-"), sym("cnt"), 1], 1], 1],
                            [sym("+"), [sym("shl"), [sym("shr"), [sym("-"), sym("cnt"), 1], 1], 1], 1]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("u<="), sym("req"), sym("rem")], sym("req"), -1]]
            ]
        ]
    ]

# Checked 1..4 lane u8 multiply-accumulate: (u8-vec-macc-u8 dst doff s0 s1 s2 s3 offs spec) -> u8-vec.
# local
def xa_air_rt_w1f_u8_macc_routine():
    return [
        sym("routine"),
        "rt_w1f_u8_macc",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("s0"), sym("val")],
            [sym("s1"), sym("val")],
            [sym("s2"), sym("val")],
            [sym("s3"), sym("val")],
            [sym("offs"), sym("val")],
            [sym("spec"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("w0"), sym("i64"), [sym("val->i64"), sym("s0")]],
                [sym("w1"), sym("i64"), [sym("val->i64"), sym("s1")]],
                [sym("w2"), sym("i64"), [sym("val->i64"), sym("s2")]],
                [sym("w3"), sym("i64"), [sym("val->i64"), sym("s3")]],
                [sym("ow"), sym("i64"), [sym("val->i64"), sym("offs")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("spec")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("w0"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w0")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("w1"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w1")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w1")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("w2"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w2")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("w3"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w3")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w3")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("ow"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("doff_v")], 7], 0],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3], 4],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3], 12]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("sp_p"), sym("i64"), [sym("+"), sym("pw"), 11]],
                    [sym("op_p"), sym("i64"), [sym("+"), sym("ow"), 11]],
                    [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 0]],
                    [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 8]],
                    [sym("bias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 80]],
                    [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], 88]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("nl"), 1],
                        [sym(">"), sym("nl"), 4],
                        [sym("<"), sym("cnt"), 0],
                        [sym("<"), sym("bias"), -536870912],
                        [sym(">"), sym("bias"), 536870912],
                        [sym("<"), sym("sh"), 0],
                        [sym(">"), sym("sh"), 31],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("cnt"), [sym("-"), sym("dlen"), sym("doff")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("ov"), sym("i64"), 0],
                        [sym("wide"), sym("i64"), 0],
                        [sym("hw_done"), sym("i64"), [sym("and"), sym("cnt"), -16]],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("nl")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("skw"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("k"), 0],
                                        sym("w0"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("k"), 1],
                                            sym("w1"),
                                            [sym("if"), [sym("=="), sym("k"), 2], sym("w2"), sym("w3")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("ck"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], [sym("shl"), [sym("+"), 2, sym("k")], 3]]
                                ],
                                [
                                    sym("stk"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp_p")], [sym("shl"), [sym("+"), 6, sym("k")], 3]]
                                ],
                                [
                                    sym("ok"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_p")], [sym("shl"), sym("k"), 3]]
                                ],
                                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("skw")], 3]],
                                [
                                    sym("req"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1f_u8_macc_lane_chk", sym("ck"), sym("stk"), sym("ok"), sym("slen"), sym("cnt")]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("req"), 0], [sym("tailcall"), "rt_prim_oob_val"]],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("ck"), -32767], [sym(">"), sym("ck"), 32767]],
                                [sym("set!"), sym("wide"), 1]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("hw_done"), 0],
                                    [sym("or"), [sym("=="), sym("stk"), -4], [sym(">="), sym("stk"), 2]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("need"),
                                            sym("i64"),
                                            [sym("if"), [sym("=="), sym("stk"), -4], sym("hw_done"), [sym("*"), sym("hw_done"), sym("stk")]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u<"), [sym("-"), sym("slen"), sym("ok")], sym("need")],
                                        [sym("set!"), sym("hw_done"), [sym("and"), [sym("-"), sym("cnt"), 1], -16]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("dw"), sym("skw")],
                                    [sym(">"), sym("cnt"), 0],
                                    [sym("or"), [sym("!="), sym("stk"), 1], [sym("!="), sym("doff"), sym("ok")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("doff"), sym("ok")],
                                        [sym("u<"), [sym("-"), sym("ok"), sym("doff")], sym("cnt")],
                                        [sym("u<"), [sym("-"), sym("doff"), sym("ok")], sym("req")]
                                    ],
                                    [sym("set!"), sym("ov"), 1]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("*"), sym("nl"), sym("cnt")], 6]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), sym("ov"), 0],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("dw"), 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst"),
                                    [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                            [sym("o2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("offs")], 11]],
                            [sym("p2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("spec")], 11]],
                            [sym("ptrs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32]]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ptrs")],
                            0,
                            [
                                sym("+"),
                                [sym("+"), [sym("val->i64"), sym("s0")], 11],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 0]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ptrs")],
                            8,
                            [
                                sym("+"),
                                [sym("+"), [sym("val->i64"), sym("s1")], 11],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 8]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ptrs")],
                            16,
                            [
                                sym("+"),
                                [sym("+"), [sym("val->i64"), sym("s2")], 11],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 16]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ptrs")],
                            24,
                            [
                                sym("+"),
                                [sym("+"), [sym("val->i64"), sym("s3")], 11],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("o2")], 24]
                            ]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("hw_done"), 16],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("done"), sym("hw_done")],
                                        [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1]
                                    ]
                                ]
                            ],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("hw_done"), 16],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("done"), sym("hw_done")],
                                        [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("hw_done"), 16],
                                    [
                                        sym("let"),
                                        [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("done"), sym("hw_done")],
                                                [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 2]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("!="), [sym("and"), sym("fl"), 8], 0], [sym("=="), sym("wide"), 0]],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("done"), sym("hw_done")],
                                                    [sym("call"), "rt_r4_macc_u8_hw", sym("dp"), sym("ptrs"), sym("p2"), sym("done"), 1]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("done"), sym("cnt")],
                            [
                                sym("call-void"),
                                "rt_w1f_u8_macc_sw",
                                sym("dp"),
                                sym("ptrs"),
                                sym("p2"),
                                sym("done"),
                                [sym("-"), sym("cnt"), sym("done")]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Portable scalar horizontal resampler (64-bit exact accumulators, deterministic clamp_i32 store).
# local
def xa_air_rt_w1f_resample_h_sw_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_h_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("sp"), sym("i64")],
            [sym("tidx"), sym("i64")],
            [sym("tw"), sym("i64")],
            [sym("toff"), sym("i64")],
            [sym("pp"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("ocnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0]],
                [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8]],
                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16]],
                [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24]],
                [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32]],
                [sym("d"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("d"), sym("ocnt")],
                [
                    sym("let"),
                    [
                        [
                            sym("t0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("d"), 3]]
                        ],
                        [
                            sym("t1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), [sym("+"), sym("d"), 1], 3]]
                        ],
                        [sym("c"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("c"), sym("ch")],
                        [
                            sym("let"),
                            [[sym("sum"), sym("i64"), 0], [True, sym("i64"), sym("t0")]],
                            [
                                sym("while"),
                                [sym("<"), True, sym("t1")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("ti"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), True, 3]]
                                        ],
                                        [
                                            sym("w"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), True, 3]]
                                        ],
                                        [
                                            sym("px"),
                                            sym("i64"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [
                                                    sym("load"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), sym("sp")],
                                                    [sym("+"), [sym("*"), sym("ti"), sym("ch")], sym("c")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("w"), sym("px")]]]
                                ],
                                [sym("set!"), True, [sym("+"), True, 1]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("res"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("mode"), 0],
                                            [sym("sar"), [sym("+"), sym("sum"), sym("rbias")], sym("sdiv")],
                                            [sym("udiv"), [sym("+"), [sym("shl"), sym("sum"), 8], sym("rbias")], sym("sdiv")]
                                        ]
                                    ],
                                    [
                                        sym("cl"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("<"), sym("res"), -2147483648],
                                            -2147483648,
                                            [sym("if"), [sym(">"), sym("res"), 2147483647], 2147483647, sym("res")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    [sym("i64->ptr"), sym("dp")],
                                    [sym("shl"), [sym("+"), [sym("*"), sym("d"), sym("ch")], sym("c")], 2],
                                    [sym("trunc"), sym("i32"), sym("cl")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ]
                ],
                [sym("set!"), sym("d"), [sym("+"), sym("d"), 1]]
            ]
        ]
    ]

# Metered tap-table validator for u8-vec-resample-h; returns saturated total_taps (>= 0) or -1 on error.
# local
def xa_air_rt_w1f_resample_h_chk_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_h_chk",
        [
            [sym("ocnt"), sym("i64")],
            [sym("mode"), sym("i64")],
            [sym("max_px"), sym("i64")],
            [sym("tidx"), sym("i64")],
            [sym("tw"), sym("i64")],
            [sym("toff"), sym("i64")],
            [sym("min_t"), sym("i64")],
            [sym("sb"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [
            sym("if"),
            [sym("=="), sym("sb"), 2],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("+"), sym("ocnt"), 1], 6]]]
        ],
        [
            sym("let"),
            [
                [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], 0]],
                [sym("tot"), sym("i64"), 0],
                [sym("d"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("prev"), 0], [sym("u>"), sym("prev"), sym("min_t")]],
                [sym("ret"), -1]
            ],
            [
                sym("while"),
                [sym("<"), sym("d"), sym("ocnt")],
                [
                    sym("let"),
                    [
                        [
                            sym("nxt"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), [sym("+"), sym("d"), 1], 3]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("nxt"), sym("prev")],
                            [sym("u>"), sym("nxt"), sym("min_t")],
                            [sym("u>"), [sym("-"), sym("nxt"), sym("prev")], 65536]
                        ],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let"),
                        [[sym("nt"), sym("i64"), [sym("-"), sym("nxt"), sym("prev")]]],
                        [
                            sym("if"),
                            [sym("u>"), [sym("-"), 4611686018427387903, sym("tot")], sym("nt")],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nt")]],
                            [sym("set!"), sym("tot"), 4611686018427387903]
                        ]
                    ],
                    [sym("set!"), sym("prev"), sym("nxt")]
                ],
                [sym("set!"), sym("d"), [sym("+"), sym("d"), 1]]
            ],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("tot"), 6]]]
            ],
            [sym("set!"), sym("d"), 0],
            [
                sym("while"),
                [sym("<"), sym("d"), sym("ocnt")],
                [
                    sym("let"),
                    [
                        [
                            True,
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("d"), 3]]
                        ],
                        [
                            sym("t1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), [sym("+"), sym("d"), 1], 3]]
                        ],
                        [sym("saw"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), True, sym("t1")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ti"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), True, 3]]
                                ],
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), True, 3]]
                                ],
                                [sym("aw"), sym("i64"), [sym("if"), [sym("<"), sym("w"), 0], [sym("-"), 0, sym("w")], sym("w")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("ti"), 0],
                                    [sym("u>="), sym("ti"), sym("max_px")],
                                    [sym("u>"), sym("aw"), 1048576],
                                    [sym("and"), [sym("=="), sym("mode"), 1], [sym("<"), sym("w"), 0]]
                                ],
                                [sym("ret"), -1]
                            ],
                            [sym("set!"), sym("saw"), [sym("+"), sym("saw"), sym("aw")]],
                            [sym("if"), [sym("u>"), sym("saw"), 1073741824], [sym("ret"), -1]]
                        ],
                        [sym("set!"), True, [sym("+"), True, 1]]
                    ]
                ],
                [sym("set!"), sym("d"), [sym("+"), sym("d"), 1]]
            ],
            [sym("ret"), sym("tot")]
        ]
    ]

# Checked horizontal resampler: (u8-vec-resample-h dst16 doff16 src soff taps-idx taps-w taps-off params) -> i32-vec.
# local
def xa_air_rt_w1f_resample_h_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_h",
        [
            [sym("dst16"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("tidx"), sym("val")],
            [sym("tw"), sym("val")],
            [sym("toff"), sym("val")],
            [sym("params"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst16")]],
                [sym("sw"), sym("i64"), [sym("val->i64"), sym("src")]],
                [sym("iw"), sym("i64"), [sym("val->i64"), sym("tidx")]],
                [sym("ww"), sym("i64"), [sym("val->i64"), sym("tw")]],
                [sym("ow"), sym("i64"), [sym("val->i64"), sym("toff")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("params")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 184]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("iw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("ww"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("ow"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("soff_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3], 5],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                    [sym("pp"), sym("i64"), [sym("+"), sym("pw"), 11]],
                    [sym("ocnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0]],
                    [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8]],
                    [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16]],
                    [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24]],
                    [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("ch"), 1],
                        [sym(">"), sym("ch"), 4],
                        [sym("<"), sym("ocnt"), 0],
                        [sym("<"), sym("mode"), 0],
                        [sym(">"), sym("mode"), 1],
                        [sym("u>"), sym("soff"), sym("slen")],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("u>"), sym("ocnt"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("ch")]],
                        [sym("<"), sym("rbias"), -536870912],
                        [sym(">"), sym("rbias"), 536870912],
                        [
                            sym("if"),
                            [sym("=="), sym("mode"), 0],
                            [sym("or"), [sym("<"), sym("sdiv"), 0], [sym(">"), sym("sdiv"), 30]],
                            [sym("or"), [sym("<"), sym("sdiv"), 1], [sym("<"), sym("rbias"), 0]]
                        ],
                        [sym("u>="), sym("ocnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("il"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], 3]],
                        [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3]],
                        [sym("min_t"), sym("i64"), [sym("if"), [sym("<"), sym("il"), sym("wl")], sym("il"), sym("wl")]],
                        [
                            sym("tot"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_w1f_resample_h_chk",
                                sym("ocnt"),
                                sym("mode"),
                                [sym("udiv"), [sym("-"), sym("slen"), sym("soff")], sym("ch")],
                                [sym("+"), sym("iw"), 11],
                                [sym("+"), sym("ww"), 11],
                                [sym("+"), sym("ow"), 11],
                                sym("min_t"),
                                sym("sb")
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("tot"), 0], [sym("tailcall"), "rt_prim_oob_val"]],
                    [sym("if"), [sym("=="), sym("ocnt"), 0], [sym("ret"), sym("dst16")]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [
                            sym("let"),
                            [[sym("m"), sym("i64"), [sym("if"), [sym("u>"), sym("tot"), sym("ocnt")], sym("tot"), sym("ocnt")]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("m"), [sym("udiv"), 72057594037927935, sym("ch")]],
                                [sym("call-void"), "rt_w1d_sb_charge", 72057594037927935],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [sym("+"), 1, [sym("shr"), [sym("*"), sym("ch"), sym("m")], 6]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("in_p"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("affine"), 0],
                                        [sym("!="), sym("sb"), 2],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst16")], 5]], 1]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("out"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("in_p"), 0],
                                    sym("dst16"),
                                    [sym("call"), "rt_w1f_clone_i32v", sym("dst16"), sym("dlen"), sym("sb")]
                                ]
                            ],
                            [
                                sym("dp"),
                                sym("i64"),
                                [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], [sym("shl"), sym("doff"), 2]]
                            ],
                            [sym("sp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("src")], 11], sym("soff")]],
                            [sym("ip2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tidx")], 11]],
                            [sym("wp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tw")], 11]],
                            [sym("op2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("toff")], 11]],
                            [sym("pp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("params")], 11]],
                            [sym("ran_hw"), sym("i64"), 0]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ch"), 4],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("call"),
                                            "rt_r4_resample_h_hw",
                                            sym("dp"),
                                            sym("sp"),
                                            sym("ip2"),
                                            sym("wp2"),
                                            sym("op2"),
                                            sym("pp2")
                                        ],
                                        [sym("set!"), sym("ran_hw"), 1]
                                    ]
                                ]
                            ],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("portable"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ch"), 4],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("call"),
                                            "rt_r4_resample_h_hw",
                                            sym("dp"),
                                            sym("sp"),
                                            sym("ip2"),
                                            sym("wp2"),
                                            sym("op2"),
                                            sym("pp2")
                                        ],
                                        [sym("set!"), sym("ran_hw"), 1]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ran_hw"), 0],
                            [
                                sym("call-void"),
                                "rt_w1f_resample_h_sw",
                                sym("dp"),
                                sym("sp"),
                                sym("ip2"),
                                sym("wp2"),
                                sym("op2"),
                                sym("pp2")
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Portable scalar vertical resampler row loop (exact signed 64-bit accumulators for all i32 hbuf values).
# local
def xa_air_rt_w1f_resample_v16_sw_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_v16_sw",
        [
            [sym("dp"), sym("i64")],
            [sym("hp"), sym("i64")],
            [sym("hstr"), sym("i64")],
            [sym("tidx"), sym("i64")],
            [sym("tw"), sym("i64")],
            [sym("desc"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("k0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0]],
                [sym("re"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8]],
                [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 16]],
                [sym("t1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 24]],
                [sym("sy0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 32]],
                [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 40]],
                [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 48]],
                [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("desc")], 56]],
                [sym("k"), sym("i64"), sym("k0")]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("re")],
                [
                    sym("let"),
                    [[sym("sum"), sym("i64"), 0], [True, sym("i64"), sym("t0")]],
                    [
                        sym("while"),
                        [sym("<"), True, sym("t1")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ty"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), True, 3]],
                                        sym("sy0")
                                    ]
                                ],
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), True, 3]]
                                ],
                                [
                                    sym("hv"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i32"),
                                            [sym("i64->ptr"), sym("hp")],
                                            [sym("shl"), [sym("+"), [sym("*"), sym("ty"), sym("hstr")], sym("k")], 2]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("sum"), [sym("+"), sym("sum"), [sym("*"), sym("w"), sym("hv")]]]
                        ],
                        [sym("set!"), True, [sym("+"), True, 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("num"), sym("i64"), [sym("+"), sym("sum"), sym("rbias")]],
                            [
                                sym("v"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("mode"), 0],
                                    [sym("sar"), sym("num"), sym("sdiv")],
                                    [sym("if"), [sym("<="), sym("num"), 0], 0, [sym("udiv"), sym("num"), sym("sdiv")]]
                                ]
                            ],
                            [
                                sym("cl"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("v"), 0], 0, [sym("if"), [sym(">"), sym("v"), 255], 255, sym("v")]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("dp")],
                            sym("k"),
                            [sym("trunc"), sym("i8"), sym("cl")]
                        ]
                    ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ]
        ]
    ]

# Metered tap-table validator for u8-vec-resample-v16; returns saturated total_taps (>= 0) or -1 on error.
# local
def xa_air_rt_w1f_resample_v16_chk_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_v16_chk",
        [
            [sym("dh"), sym("i64")],
            [sym("dw_pos"), sym("i64")],
            [sym("sy0"), sym("i64")],
            [sym("y0"), sym("i64")],
            [sym("h_rows"), sym("i64")],
            [sym("tidx"), sym("i64")],
            [sym("tw"), sym("i64")],
            [sym("toff"), sym("i64")],
            [sym("min_t"), sym("i64")],
            [sym("sb"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [
            sym("if"),
            [sym("=="), sym("sb"), 2],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), [sym("+"), sym("dh"), 1], 6]]]
        ],
        [
            sym("let"),
            [
                [
                    sym("prev"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("toff")], [sym("shl"), sym("y0"), 3]]
                ],
                [sym("tot"), sym("i64"), 0],
                [sym("r"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("prev"), 0], [sym("u>"), sym("prev"), sym("min_t")]],
                [sym("ret"), -1]
            ],
            [
                sym("while"),
                [sym("<"), sym("r"), sym("dh")],
                [
                    sym("let"),
                    [
                        [
                            sym("nxt"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("toff")],
                                [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1], 3]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("nxt"), sym("prev")],
                            [sym("u>"), sym("nxt"), sym("min_t")],
                            [sym("u>"), [sym("-"), sym("nxt"), sym("prev")], 65536]
                        ],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let"),
                        [[sym("nt"), sym("i64"), [sym("-"), sym("nxt"), sym("prev")]]],
                        [
                            sym("if"),
                            [sym("u>"), [sym("-"), 4611686018427387903, sym("tot")], sym("nt")],
                            [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("nt")]],
                            [sym("set!"), sym("tot"), 4611686018427387903]
                        ]
                    ],
                    [sym("set!"), sym("prev"), sym("nxt")]
                ],
                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
            ],
            [
                sym("if"),
                [sym("=="), sym("sb"), 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("tot"), 6]]]
            ],
            [sym("set!"), sym("r"), 0],
            [
                sym("while"),
                [sym("<"), sym("r"), sym("dh")],
                [
                    sym("let"),
                    [
                        [
                            True,
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("toff")],
                                [sym("shl"), [sym("+"), sym("y0"), sym("r")], 3]
                            ]
                        ],
                        [
                            sym("t1"),
                            sym("i64"),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("toff")],
                                [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1], 3]
                            ]
                        ],
                        [sym("saw"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), True, sym("t1")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ti"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tidx")], [sym("shl"), True, 3]]
                                ],
                                [
                                    sym("w"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tw")], [sym("shl"), True, 3]]
                                ],
                                [sym("aw"), sym("i64"), [sym("if"), [sym("<"), sym("w"), 0], [sym("-"), 0, sym("w")], sym("w")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("dw_pos"), 0],
                                    [
                                        sym("or"),
                                        [sym("<"), sym("ti"), sym("sy0")],
                                        [sym("u>="), [sym("-"), sym("ti"), sym("sy0")], sym("h_rows")]
                                    ]
                                ],
                                [sym("ret"), -1]
                            ],
                            [sym("if"), [sym("u>"), sym("aw"), 1048576], [sym("ret"), -1]],
                            [sym("set!"), sym("saw"), [sym("+"), sym("saw"), sym("aw")]],
                            [sym("if"), [sym("u>"), sym("saw"), 1073741824], [sym("ret"), -1]]
                        ],
                        [sym("set!"), True, [sym("+"), True, 1]]
                    ]
                ],
                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
            ],
            [sym("ret"), sym("tot")]
        ]
    ]

# Checked vertical resampler: (u8-vec-resample-v16 dst doff hbuf hstride taps-idx taps-w taps-off params) -> u8-vec.
# local
def xa_air_rt_w1f_resample_v16_routine():
    return [
        sym("routine"),
        "rt_w1f_resample_v16",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("hbuf"), sym("val")],
            [sym("hstr_v"), sym("val")],
            [sym("tidx"), sym("val")],
            [sym("tw"), sym("val")],
            [sym("toff"), sym("val")],
            [sym("params"), sym("val")],
            [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                [sym("hw"), sym("i64"), [sym("val->i64"), sym("hbuf")]],
                [sym("iw"), sym("i64"), [sym("val->i64"), sym("tidx")]],
                [sym("ww"), sym("i64"), [sym("val->i64"), sym("tw")]],
                [sym("ow"), sym("i64"), [sym("val->i64"), sym("toff")]],
                [sym("pw"), sym("i64"), [sym("val->i64"), sym("params")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248]
                ],
                [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("hw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hw")], -5], 248], 184]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), sym("iw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("ww"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("ow"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], -5], 248], 136],
                    [sym("!="), [sym("and"), sym("pw"), 7], 5],
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 136]
                ],
                [sym("tailcall"), "rt_err_type_val"]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("and"), [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("hstr_v")]], 7],
                    0
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3], 9],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                    [sym("hstr"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hstr_v")], 3]],
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hw")], 3]],
                    [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 3]],
                    [sym("pp"), sym("i64"), [sym("+"), sym("pw"), 11]],
                    [sym("dst_w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0]],
                    [sym("dst_h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 8]],
                    [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 16]],
                    [sym("sy0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 24]],
                    [sym("y0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 32]],
                    [sym("dstr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 40]],
                    [sym("mode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 48]],
                    [sym("rbias"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 56]],
                    [sym("sdiv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 64]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("ch"), 1],
                        [sym(">"), sym("ch"), 4],
                        [sym("<"), sym("dst_w"), 0],
                        [sym("<"), sym("dst_h"), 0],
                        [sym("<"), sym("sy0"), 0],
                        [sym("<"), sym("y0"), 0],
                        [sym("<"), sym("mode"), 0],
                        [sym(">"), sym("mode"), 1],
                        [sym("u>"), sym("doff"), sym("dlen")],
                        [sym("<"), sym("rbias"), -536870912],
                        [sym(">"), sym("rbias"), 536870912],
                        [
                            sym("if"),
                            [sym("=="), sym("mode"), 0],
                            [sym("or"), [sym("<"), sym("sdiv"), 0], [sym(">"), sym("sdiv"), 30]],
                            [sym("<"), sym("sdiv"), 1]
                        ],
                        [
                            sym("and"),
                            [sym(">"), sym("dst_w"), 0],
                            [sym("u>"), sym("dst_w"), [sym("udiv"), 268435456, sym("ch")]]
                        ],
                        [sym("u>="), sym("y0"), sym("olen")],
                        [sym("u>"), sym("dst_h"), [sym("-"), [sym("-"), sym("olen"), 1], sym("y0")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [[sym("re"), sym("i64"), [sym("*"), sym("dst_w"), sym("ch")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("hstr"), sym("re")], [sym("<"), sym("dstr"), sym("re")]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym(">"), sym("dst_h"), 0], [sym(">"), sym("dst_w"), 0]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("re"), [sym("-"), sym("dlen"), sym("doff")]],
                                [
                                    sym("u>"),
                                    [sym("-"), sym("dst_h"), 1],
                                    [sym("udiv"), [sym("-"), [sym("-"), sym("dlen"), sym("doff")], sym("re")], sym("dstr")]
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("h_rows"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("dst_w"), 0], [sym("u<"), sym("hlen"), sym("re")]],
                                    0,
                                    [
                                        sym("+"),
                                        1,
                                        [
                                            sym("if"),
                                            [sym("=="), sym("hstr"), 0],
                                            0,
                                            [sym("udiv"), [sym("-"), sym("hlen"), sym("re")], sym("hstr")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("il"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("iw")], 3]],
                            [sym("wl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ww")], 3]],
                            [sym("min_t"), sym("i64"), [sym("if"), [sym("<"), sym("il"), sym("wl")], sym("il"), sym("wl")]],
                            [
                                sym("tot"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1f_resample_v16_chk",
                                    sym("dst_h"),
                                    [sym("if"), [sym(">"), sym("dst_w"), 0], 1, 0],
                                    sym("sy0"),
                                    sym("y0"),
                                    sym("h_rows"),
                                    [sym("+"), sym("iw"), 11],
                                    [sym("+"), sym("ww"), 11],
                                    [sym("+"), sym("ow"), 11],
                                    sym("min_t"),
                                    sym("sb")
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("tot"), 0], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("dst_h"), 0], [sym("=="), sym("dst_w"), 0]],
                            [sym("ret"), sym("dst")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("let"),
                                [[sym("m"), sym("i64"), [sym("if"), [sym("u>"), sym("tot"), sym("dst_h")], sym("tot"), sym("dst_h")]]],
                                [
                                    sym("if"),
                                    [sym("u>"), sym("m"), [sym("udiv"), 72057594037927935, sym("re")]],
                                    [sym("call-void"), "rt_w1d_sb_charge", 72057594037927935],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        [sym("+"), 1, [sym("shr"), [sym("*"), sym("re"), sym("m")], 6]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("in_p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("affine"), 0],
                                            [sym("!="), sym("sb"), 2],
                                            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5]], 1]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("out"),
                                    sym("val"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("in_p"), 0],
                                        sym("dst"),
                                        [sym("call"), "rt_w1f_clone_u8v", sym("dst"), sym("dlen"), sym("sb")]
                                    ]
                                ],
                                [sym("dp"), sym("i64"), [sym("+"), [sym("+"), [sym("val->i64"), sym("out")], 11], sym("doff")]],
                                [sym("hp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("hbuf")], 11]],
                                [sym("ip2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tidx")], 11]],
                                [sym("wp2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("tw")], 11]],
                                [sym("op2"), sym("i64"), [sym("+"), [sym("val->i64"), sym("toff")], 11]],
                                [sym("desc"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64]]],
                                [sym("use_hw"), sym("i64"), 0],
                                [sym("r"), sym("i64"), 0]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("wasm32"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("re"), 4],
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                        ],
                                        [sym("set!"), sym("use_hw"), 1]
                                    ]
                                ],
                                [sym("windows"), [sym("progn")]],
                                [
                                    sym("portable"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("re"), 4],
                                            [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                        ],
                                        [sym("set!"), sym("use_hw"), 1]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 32, sym("sy0")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 40, sym("mode")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 48, sym("rbias")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 56, sym("sdiv")],
                            [
                                sym("while"),
                                [sym("<"), sym("r"), sym("dst_h")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("t0"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("op2")],
                                                [sym("shl"), [sym("+"), sym("y0"), sym("r")], 3]
                                            ]
                                        ],
                                        [
                                            sym("t1"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("op2")],
                                                [sym("shl"), [sym("+"), [sym("+"), sym("y0"), sym("r")], 1], 3]
                                            ]
                                        ],
                                        [sym("rdp"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("r"), sym("dstr")]]],
                                        [sym("done"), sym("i64"), 0]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 16, sym("t0")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 24, sym("t1")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("use_hw"), 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("done"), [sym("and"), sym("re"), -4]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8, sym("done")],
                                            [
                                                sym("call"),
                                                "rt_r4_resample_v16_hw",
                                                sym("rdp"),
                                                sym("hp"),
                                                sym("hstr"),
                                                sym("ip2"),
                                                sym("wp2"),
                                                sym("desc")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("done"), sym("re")],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 0, sym("done")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("desc")], 8, sym("re")],
                                            [
                                                sym("call-void"),
                                                "rt_w1f_resample_v16_sw",
                                                sym("rdp"),
                                                sym("hp"),
                                                sym("hstr"),
                                                sym("ip2"),
                                                sym("wp2"),
                                                sym("desc")
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Shared and affine FBIP entrypoints for all 8 R4 byte-lane builtins.
# local
def xa_air_rt_w1f_r4_entries():
    return [
        [
            sym("routine"),
            "rt_b_u8_vec_byte_op",
            [
                [sym("op"), sym("val")],
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("a"), sym("val")],
                [sym("aoff"), sym("val")],
                [sym("b"), sym("val")],
                [sym("boff"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_byte_op",
                sym("op"),
                sym("dst"),
                sym("doff"),
                sym("a"),
                sym("aoff"),
                sym("b"),
                sym("boff"),
                sym("cnt"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_byte_op",
            [
                [sym("op"), sym("val")],
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("a"), sym("val")],
                [sym("aoff"), sym("val")],
                [sym("b"), sym("val")],
                [sym("boff"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_byte_op",
                sym("op"),
                sym("dst"),
                sym("doff"),
                sym("a"),
                sym("aoff"),
                sym("b"),
                sym("boff"),
                sym("cnt"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_lut256",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("lut"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_lut256",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("lut"),
                sym("cnt"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_lut256",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("lut"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_lut256",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("lut"),
                sym("cnt"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_swizzle4",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("perm"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_swizzle4",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("perm"),
                sym("cnt"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_swizzle4",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("perm"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_swizzle4",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("perm"),
                sym("cnt"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_deinterleave",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("dstr"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("ch"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_deinterleave",
                sym("dst"),
                sym("doff"),
                sym("dstr"),
                sym("src"),
                sym("soff"),
                sym("ch"),
                sym("cnt"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_deinterleave",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("dstr"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("ch"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_deinterleave",
                sym("dst"),
                sym("doff"),
                sym("dstr"),
                sym("src"),
                sym("soff"),
                sym("ch"),
                sym("cnt"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_interleave",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("sstr"), sym("val")],
                [sym("ch"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_interleave",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("sstr"),
                sym("ch"),
                sym("cnt"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_interleave",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("sstr"), sym("val")],
                [sym("ch"), sym("val")],
                [sym("cnt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_interleave",
                sym("dst"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("sstr"),
                sym("ch"),
                sym("cnt"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_macc_u8",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("s0"), sym("val")],
                [sym("s1"), sym("val")],
                [sym("s2"), sym("val")],
                [sym("s3"), sym("val")],
                [sym("offs"), sym("val")],
                [sym("spec"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_macc",
                sym("dst"),
                sym("doff"),
                sym("s0"),
                sym("s1"),
                sym("s2"),
                sym("s3"),
                sym("offs"),
                sym("spec"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_macc_u8",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("s0"), sym("val")],
                [sym("s1"), sym("val")],
                [sym("s2"), sym("val")],
                [sym("s3"), sym("val")],
                [sym("offs"), sym("val")],
                [sym("spec"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_u8_macc",
                sym("dst"),
                sym("doff"),
                sym("s0"),
                sym("s1"),
                sym("s2"),
                sym("s3"),
                sym("offs"),
                sym("spec"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_resample_h",
            [
                [sym("dst16"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("tidx"), sym("val")],
                [sym("tw"), sym("val")],
                [sym("toff"), sym("val")],
                [sym("params"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_resample_h",
                sym("dst16"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("tidx"),
                sym("tw"),
                sym("toff"),
                sym("params"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_resample_h",
            [
                [sym("dst16"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("src"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("tidx"), sym("val")],
                [sym("tw"), sym("val")],
                [sym("toff"), sym("val")],
                [sym("params"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_resample_h",
                sym("dst16"),
                sym("doff"),
                sym("src"),
                sym("soff"),
                sym("tidx"),
                sym("tw"),
                sym("toff"),
                sym("params"),
                1
            ]
        ],
        [
            sym("routine"),
            "rt_b_u8_vec_resample_v16",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("hbuf"), sym("val")],
                [sym("hstr"), sym("val")],
                [sym("tidx"), sym("val")],
                [sym("tw"), sym("val")],
                [sym("toff"), sym("val")],
                [sym("params"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_resample_v16",
                sym("dst"),
                sym("doff"),
                sym("hbuf"),
                sym("hstr"),
                sym("tidx"),
                sym("tw"),
                sym("toff"),
                sym("params"),
                0
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_u8_vec_resample_v16",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("hbuf"), sym("val")],
                [sym("hstr"), sym("val")],
                [sym("tidx"), sym("val")],
                [sym("tw"), sym("val")],
                [sym("toff"), sym("val")],
                [sym("params"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1f_resample_v16",
                sym("dst"),
                sym("doff"),
                sym("hbuf"),
                sym("hstr"),
                sym("tidx"),
                sym("tw"),
                sym("toff"),
                sym("params"),
                1
            ]
        ]
    ]

# Zero-copy SIMD pixel/codec output directly into borrowed `mut-bytes` (caller-owned C output slice).
# Reuses the exact R4/R5 AVX2/SSSE3/NEON/SIMD128 + SW engines on raw `(dp, rp, pp)` with wrap-free bounds & overlap checks.
# local
def xa_air_rt_w1f_mb_swizzle4_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_swizzle4",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("src"), sym("val")],
            [sym("soff_v"), sym("val")],
            [sym("perm_v"), sym("val")],
            [sym("cnt_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("perm_v")], 7], 0],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
            sym("if"),
            [
                sym("!="),
                [
                    sym("and"),
                    [
                        sym("or"),
                        [sym("val->i64"), sym("doff_v")],
                        [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("cnt_v")]]
                    ],
                    7
                ],
                0
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
            sym("let-mv"),
            [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
            [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
            [
                sym("let-mv"),
                [[sym("sbase"), sym("i64")], [sym("slen"), sym("i64")]],
                [sym("call"), "rt_mut_bytes_src_resolve", sym("src")],
                [
                    sym("let*"),
                    [
                        [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                        [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                        [sym("perm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("perm_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("nb"), sym("i64"), [sym("shl"), sym("cnt"), 2]],
                        [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                        [sym("sp"), sym("i64"), [sym("+"), sym("sbase"), sym("soff")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("shr"), sym("perm"), 12], 0],
                            [sym("u>"), [sym("and"), sym("perm"), 7], 5],
                            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 3], 7], 5],
                            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 6], 7], 5],
                            [sym("u>"), [sym("and"), [sym("shr"), sym("perm"), 9], 7], 5],
                            [sym("u>"), sym("doff"), sym("dlen")],
                            [sym("u>"), sym("soff"), sym("slen")],
                            [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("dlen"), sym("doff")], 2]],
                            [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("slen"), sym("soff")], 2]],
                            [
                                sym("and"),
                                [sym("!="), sym("dp"), sym("sp")],
                                [
                                    sym("if"),
                                    [sym("u<"), sym("dp"), sym("sp")],
                                    [sym("u<"), [sym("-"), sym("sp"), sym("dp")], sym("nb")],
                                    [sym("u<"), [sym("-"), sym("dp"), sym("sp")], sym("nb")]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("if"), [sym("=="), sym("cnt"), 0], [sym("ret"), sym("dst")]],
                    [
                        sym("let"),
                        [[sym("done"), sym("i64"), 0]],
                        [
                            sym("impl"),
                            [
                                sym("wasm32"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("cnt"), 4],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                        [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                    ]
                                ]
                            ],
                            [sym("windows"), [sym("progn")]],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("cnt"), 4],
                                        [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                        [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                    ]
                                ]
                            ],
                            [
                                sym("portable"),
                                [
                                    sym("let"),
                                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("cnt"), 8], [sym("!="), [sym("and"), sym("fl"), 4], 0]],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -8]],
                                            [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 2]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym(">="), sym("cnt"), 4], [sym("!="), [sym("and"), sym("fl"), 8], 0]],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("done"), [sym("and"), sym("cnt"), -4]],
                                                [sym("call"), "rt_r4_swizzle4_hw", sym("dp"), sym("sp"), sym("perm"), sym("done"), 1]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("done"), sym("cnt")],
                            [
                                sym("call-void"),
                                "rt_w1f_u8_swizzle4_sw",
                                [sym("+"), sym("dp"), [sym("shl"), sym("done"), 2]],
                                [sym("+"), sym("sp"), [sym("shl"), sym("done"), 2]],
                                sym("perm"),
                                [sym("-"), sym("cnt"), sym("done")]
                            ]
                        ],
                        [sym("ret"), sym("dst")]
                    ]
                ]
            ]
        ]
    ]

# Zero-copy 16-row VP8 fancy/nearest YUV420->RGBA8 strip into `mut-bytes` (`flt=10, bpp=15`, bit 18 = no_fancy).
# local
def xa_air_rt_w1f_mb_vp8_fancy_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_vp8_fancy_strip",
        [
            [sym("dst"), sym("val")],
            [sym("dbase"), sym("i64")],
            [sym("dlen"), sym("i64")],
            [sym("doff"), sym("i64")],
            [sym("rbase"), sym("i64")],
            [sym("rlen"), sym("i64")],
            [sym("roff"), sym("i64")],
            [sym("pbase"), sym("i64")],
            [sym("plen"), sym("i64")],
            [sym("poff"), sym("i64")],
            [sym("rb"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("slot"), sym("i64"), [sym("and"), sym("roff"), 255]],
                [sym("rend"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8], 255]],
                [sym("hnext"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16], 1]],
                [sym("htop"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 17], 1]],
                [sym("nf"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 18], 1]],
                [sym("yst"), sym("i64"), [sym("shr"), sym("roff"), 24]],
                [sym("uvst"), sym("i64"), sym("poff")]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("roff"), 0],
                    [sym("<"), sym("rb"), 1],
                    [sym(">"), sym("rb"), 16384],
                    [sym("<"), sym("yst"), sym("rb")],
                    [sym(">"), sym("yst"), 32768],
                    [sym("<"), sym("uvst"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                    [sym(">"), sym("uvst"), 16384],
                    [sym("<"), sym("slot"), 0],
                    [sym(">"), sym("slot"), 1],
                    [sym("<"), sym("rend"), 1],
                    [sym(">"), sym("rend"), 16],
                    [sym("u>"), sym("doff"), sym("dlen")]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("dreq"), sym("i64"), [sym("*"), sym("rend"), [sym("shl"), sym("rb"), 2]]],
                    [
                        sym("rreq"),
                        sym("i64"),
                        [sym("*"), [sym("+"), [sym("shl"), sym("slot"), 4], sym("rend")], sym("yst")]
                    ],
                    [sym("preq"), sym("i64"), [sym("*"), 20, sym("uvst")]],
                    [sym("dp_b"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                    [
                        sym("yp_b"),
                        sym("i64"),
                        [sym("+"), sym("rbase"), [sym("*"), [sym("shl"), sym("slot"), 4], sym("yst")]]
                    ],
                    [sym("uv_b"), sym("i64"), sym("pbase")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
                        [sym("u>"), sym("rreq"), sym("rlen")],
                        [sym("u>"), sym("preq"), sym("plen")],
                        [
                            sym("if"),
                            [sym("u<"), sym("dp_b"), sym("rbase")],
                            [sym("u<"), [sym("-"), sym("rbase"), sym("dp_b")], sym("dreq")],
                            [sym("u<"), [sym("-"), sym("dp_b"), sym("rbase")], sym("rreq")]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), sym("dp_b"), sym("uv_b")],
                            [sym("u<"), [sym("-"), sym("uv_b"), sym("dp_b")], sym("dreq")],
                            [sym("u<"), [sym("-"), sym("dp_b"), sym("uv_b")], sym("preq")]
                        ]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("v_off"), sym("i64"), [sym("*"), 10, sym("uvst")]],
                        [sym("use_avx"), sym("i64"), 0],
                        [sym("r"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_avx"), 1]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_avx"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("r"), sym("rend")],
                        [
                            sym("let*"),
                            [
                                [sym("dp_r"), sym("i64"), [sym("+"), sym("dp_b"), [sym("*"), sym("r"), [sym("shl"), sym("rb"), 2]]]],
                                [sym("yp_r"), sym("i64"), [sym("+"), sym("yp_b"), [sym("*"), sym("r"), sym("yst")]]],
                                [
                                    sym("u0p"),
                                    sym("i64"),
                                    [sym("+"), sym("uv_b"), [sym("*"), [sym("+"), 1, [sym("shr"), sym("r"), 1]], sym("uvst")]]
                                ],
                                [
                                    sym("dmode"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("nf"), 0],
                                        3,
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("r"), 1], 0],
                                            [sym("if"), [sym("or"), [sym(">"), sym("r"), 0], [sym("!="), sym("htop"), 0]], 2, 0],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<"), [sym("+"), sym("r"), 1], sym("rend")], [sym("!="), sym("hnext"), 0]],
                                                1,
                                                0
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("u1p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("dmode"), 1],
                                        [sym("+"), sym("u0p"), sym("uvst")],
                                        [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("u0p"), sym("uvst")], sym("u0p")]
                                    ]
                                ],
                                [sym("v0p"), sym("i64"), [sym("+"), sym("u0p"), sym("v_off")]],
                                [sym("v1p"), sym("i64"), [sym("+"), sym("u1p"), sym("v_off")]],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("use_avx"), 1],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [
                                        sym("aarch64"),
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    [
                                                        sym("or"),
                                                        10,
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), 15, 4],
                                                            [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("uvst"), 16]]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    [
                                                        sym("or"),
                                                        10,
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), 15, 4],
                                                            [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("uvst"), 16]]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("u0p"), sym("rb")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("done"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d2"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                                [sym("-"), sym("rb"), 2],
                                                sym("done")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1r5_vp8_fancy_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("u0p"),
                                        sym("u1p"),
                                        sym("v0p"),
                                        sym("v1p"),
                                        sym("rb"),
                                        0,
                                        2,
                                        sym("nf")
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                        [
                                            sym("call-void"),
                                            "rt_w1r5_vp8_fancy_dir_sw",
                                            sym("dp_r"),
                                            sym("yp_r"),
                                            sym("u0p"),
                                            sym("u1p"),
                                            sym("v0p"),
                                            sym("v1p"),
                                            sym("rb"),
                                            [sym("+"), sym("d2"), 2],
                                            sym("rb"),
                                            sym("nf")
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_vp8_fancy_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("u0p"),
                                    sym("u1p"),
                                    sym("v0p"),
                                    sym("v1p"),
                                    sym("rb"),
                                    0,
                                    sym("rb"),
                                    sym("nf")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ],
                    [sym("ret"), sym("dst")]
                ]
            ]
        ]
    ]

# Zero-copy 16-row JPEG 4:2:0 YCbCr->RGB24 strip into `mut-bytes` (`flt=10, bpp=11`).
# local
def xa_air_rt_w1f_mb_strip420_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_color_strip420",
        [
            [sym("dst"), sym("val")],
            [sym("dbase"), sym("i64")],
            [sym("dlen"), sym("i64")],
            [sym("doff"), sym("i64")],
            [sym("rbase"), sym("i64")],
            [sym("rlen"), sym("i64")],
            [sym("roff"), sym("i64")],
            [sym("pbase"), sym("i64")],
            [sym("plen"), sym("i64")],
            [sym("poff"), sym("i64")],
            [sym("rb"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("r0"), sym("i64"), [sym("and"), sym("roff"), 255]],
                [sym("r1"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 8], 255]],
                [sym("hprev"), sym("i64"), [sym("and"), [sym("shr"), sym("roff"), 16], 1]],
                [sym("pw_s"), sym("i64"), [sym("shr"), sym("roff"), 24]],
                [sym("cw_s"), sym("i64"), sym("poff")],
                [sym("nr"), sym("i64"), [sym("-"), sym("r1"), sym("r0")]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("roff"), 0],
                    [sym("<"), sym("rb"), 1],
                    [sym(">"), sym("rb"), 65536],
                    [sym("<"), sym("pw_s"), sym("rb")],
                    [sym(">"), sym("pw_s"), 65536],
                    [sym("<"), sym("cw_s"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                    [sym(">"), sym("cw_s"), 32768],
                    [sym("<"), sym("r0"), 0],
                    [sym(">"), sym("r1"), 16],
                    [sym("<"), sym("nr"), 0],
                    [sym("u>"), sym("doff"), sym("dlen")]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("dreq"), sym("i64"), [sym("*"), sym("nr"), [sym("*"), sym("rb"), 3]]],
                    [sym("rreq"), sym("i64"), [sym("+"), [sym("shl"), sym("pw_s"), 4], [sym("shl"), sym("cw_s"), 4]]],
                    [sym("preq"), sym("i64"), [sym("+"), sym("pw_s"), [sym("shl"), sym("cw_s"), 1]]],
                    [sym("dp_b"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
                        [sym("u>"), sym("rreq"), sym("rlen")],
                        [sym("and"), [sym("!="), sym("hprev"), 0], [sym("u>"), sym("preq"), sym("plen")]],
                        [
                            sym("and"),
                            [sym(">"), sym("nr"), 0],
                            [
                                sym("if"),
                                [sym("u<"), sym("dp_b"), sym("rbase")],
                                [sym("u<"), [sym("-"), sym("rbase"), sym("dp_b")], sym("dreq")],
                                [sym("u<"), [sym("-"), sym("dp_b"), sym("rbase")], sym("rreq")]
                            ]
                        ],
                        [
                            sym("and"),
                            [sym(">"), sym("nr"), 0],
                            [sym("!="), sym("hprev"), 0],
                            [
                                sym("if"),
                                [sym("u<"), sym("dp_b"), sym("pbase")],
                                [sym("u<"), [sym("-"), sym("pbase"), sym("dp_b")], sym("dreq")],
                                [sym("u<"), [sym("-"), sym("dp_b"), sym("pbase")], sym("preq")]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [sym("if"), [sym("=="), sym("nr"), 0], [sym("ret"), sym("dst")]],
                [
                    sym("let"),
                    [
                        [sym("cb_b"), sym("i64"), [sym("+"), sym("rbase"), [sym("shl"), sym("pw_s"), 4]]],
                        [
                            sym("cr_b"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("rbase"), [sym("shl"), sym("pw_s"), 4]], [sym("shl"), sym("cw_s"), 3]]
                        ],
                        [sym("use_avx"), sym("i64"), 0],
                        [sym("r"), sym("i64"), sym("r0")]
                    ],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [sym("windows"), [sym("progn")]],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_avx"), 1]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                [sym("set!"), sym("use_avx"), 1]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("r"), sym("r1")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("dp_r"),
                                    sym("i64"),
                                    [sym("+"), sym("dp_b"), [sym("*"), [sym("-"), sym("r"), sym("r0")], [sym("*"), sym("rb"), 3]]]
                                ],
                                [sym("yp_r"), sym("i64"), [sym("+"), sym("rbase"), [sym("*"), sym("r"), sym("pw_s")]]],
                                [
                                    sym("cb0p"),
                                    sym("i64"),
                                    [sym("+"), sym("cb_b"), [sym("*"), [sym("shr"), sym("r"), 1], sym("cw_s")]]
                                ],
                                [
                                    sym("cr0p"),
                                    sym("i64"),
                                    [sym("+"), sym("cr_b"), [sym("*"), [sym("shr"), sym("r"), 1], sym("cw_s")]]
                                ],
                                [
                                    sym("is_r0p"),
                                    sym("i64"),
                                    [sym("if"), [sym("and"), [sym("=="), sym("r"), 0], [sym("!="), sym("hprev"), 0]], 1, 0]
                                ],
                                [
                                    sym("dmode"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("is_r0p"), 0],
                                        3,
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("r"), 1], 0],
                                            [sym("if"), [sym(">"), sym("r"), 0], 2, 0],
                                            [sym("if"), [sym("<"), [sym("+"), sym("r"), 1], sym("r1")], 1, 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("cb1p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("is_r0p"), 1],
                                        [sym("+"), sym("pbase"), sym("pw_s")],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("dmode"), 1],
                                            [sym("+"), sym("cb0p"), sym("cw_s")],
                                            [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("cb0p"), sym("cw_s")], sym("cb0p")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("cr1p"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("is_r0p"), 1],
                                        [sym("+"), [sym("+"), sym("pbase"), sym("pw_s")], sym("cw_s")],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("dmode"), 1],
                                            [sym("+"), sym("cr0p"), sym("cw_s")],
                                            [sym("if"), [sym("=="), sym("dmode"), 2], [sym("-"), sym("cr0p"), sym("cw_s")], sym("cr0p")]
                                        ]
                                    ]
                                ],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("use_avx"), 1], [sym("<"), sym("dmode"), 3]],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [
                                        sym("aarch64"),
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    [
                                                        sym("or"),
                                                        10,
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), 11, 4],
                                                            [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("cw_s"), 16]]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_color_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("fbm"),
                                                    sym("i64"),
                                                    [
                                                        sym("or"),
                                                        10,
                                                        [
                                                            sym("or"),
                                                            [sym("shl"), 11, 4],
                                                            [sym("or"), 512, [sym("or"), [sym("shl"), sym("dmode"), 12], [sym("shl"), sym("cw_s"), 16]]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("hd"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp_r"), sym("yp_r"), sym("cb0p"), sym("rb")]
                                                ]
                                            ],
                                            [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("done"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d2"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                                [sym("-"), sym("rb"), 2],
                                                sym("done")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1r5_color420_dir_sw",
                                        sym("dp_r"),
                                        sym("yp_r"),
                                        sym("cb0p"),
                                        sym("cb1p"),
                                        sym("cr0p"),
                                        sym("cr1p"),
                                        sym("rb"),
                                        0,
                                        2
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                        [
                                            sym("call-void"),
                                            "rt_w1r5_color420_dir_sw",
                                            sym("dp_r"),
                                            sym("yp_r"),
                                            sym("cb0p"),
                                            sym("cb1p"),
                                            sym("cr0p"),
                                            sym("cr1p"),
                                            sym("rb"),
                                            [sym("+"), sym("d2"), 2],
                                            sym("rb")
                                        ]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_color420_dir_sw",
                                    sym("dp_r"),
                                    sym("yp_r"),
                                    sym("cb0p"),
                                    sym("cb1p"),
                                    sym("cr0p"),
                                    sym("cr1p"),
                                    sym("rb"),
                                    0,
                                    sym("rb")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ],
                    [sym("ret"), sym("dst")]
                ]
            ]
        ]
    ]

# Zero-copy color conversion directly into `mut-bytes` (`flt` 9/10/11 row modes + strip420 + vp8_fancy_strip).
# local
def xa_air_rt_w1f_mb_color_conv_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_color_conv",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("!="),
                [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                0
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
            sym("if"),
            [
                sym("!="),
                [
                    sym("and"),
                    [
                        sym("or"),
                        [sym("val->i64"), sym("doff_v")],
                        [
                            sym("or"),
                            [sym("val->i64"), sym("roff_v")],
                            [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                        ]
                    ],
                    7
                ],
                0
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
            sym("let-mv"),
            [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
            [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
            [
                sym("let-mv"),
                [[sym("rbase"), sym("i64")], [sym("rlen"), sym("i64")]],
                [sym("call"), "rt_mut_bytes_src_resolve", sym("raw")],
                [
                    sym("let-mv"),
                    [[sym("pbase"), sym("i64")], [sym("plen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_src_resolve", sym("prev")],
                    [
                        sym("let*"),
                        [
                            [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                            [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("flt"), 10], [sym("=="), sym("bpp"), 11]],
                            [
                                sym("tailcall"),
                                "rt_mut_bytes_color_strip420",
                                sym("dst"),
                                sym("dbase"),
                                sym("dlen"),
                                sym("doff"),
                                sym("rbase"),
                                sym("rlen"),
                                sym("roff"),
                                sym("pbase"),
                                sym("plen"),
                                sym("poff"),
                                sym("rb")
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("flt"), 10], [sym("=="), sym("bpp"), 15]],
                            [
                                sym("tailcall"),
                                "rt_mut_bytes_vp8_fancy_strip",
                                sym("dst"),
                                sym("dbase"),
                                sym("dlen"),
                                sym("doff"),
                                sym("rbase"),
                                sym("rlen"),
                                sym("roff"),
                                sym("pbase"),
                                sym("plen"),
                                sym("poff"),
                                sym("rb")
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("rb"), 0],
                                [sym("u>"), sym("doff"), sym("dlen")],
                                [sym("u>"), sym("roff"), sym("rlen")],
                                [sym("u>"), sym("poff"), sym("plen")]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let"),
                            [[sym("dreq"), sym("i64"), 0], [sym("rreq"), sym("i64"), 0], [sym("preq"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 9],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("bpp"), 3], [sym("!="), sym("bpp"), 4], [sym("!="), sym("bpp"), 5]],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3], 3, 4]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                                [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                                [sym("u>"), sym("rb"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 1]]
                                            ],
                                            [sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                                        [sym("set!"), sym("rreq"), sym("rb")],
                                        [sym("set!"), sym("preq"), [sym("shl"), sym("rb"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("flt"), 10],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("bpp"), 3], [sym("!="), sym("bpp"), 4], [sym("!="), sym("bpp"), 5]],
                                            [sym("tailcall"), "rt_prim_oob_val"]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("rb"), 1], 1]],
                                                [sym("db"), sym("i64"), [sym("if"), [sym("=="), sym("bpp"), 3], 3, 4]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("dlen"), sym("doff")], sym("db")]],
                                                    [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                                    [sym("u>"), sym("cw"), [sym("shr"), [sym("-"), sym("plen"), sym("poff")], 2]]
                                                ],
                                                [sym("tailcall"), "rt_prim_oob_val"]
                                            ],
                                            [sym("set!"), sym("dreq"), [sym("*"), sym("rb"), sym("db")]],
                                            [sym("set!"), sym("rreq"), sym("rb")],
                                            [sym("set!"), sym("preq"), [sym("shl"), sym("cw"), 2]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("flt"), 11],
                                        [
                                            sym("progn"),
                                            [sym("if"), [sym("!="), sym("bpp"), 3], [sym("tailcall"), "rt_prim_oob_val"]],
                                            [
                                                sym("let"),
                                                [[sym("w2"), sym("i64"), [sym("shr"), sym("rb"), 1]]],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("rlen"), sym("roff")], 3]],
                                                        [sym("u>"), sym("rb"), [sym("udiv"), [sym("-"), sym("plen"), sym("poff")], 3]],
                                                        [
                                                            sym("u>"),
                                                            [sym("+"), [sym("shl"), sym("rb"), 1], [sym("shl"), sym("w2"), 1]],
                                                            [sym("-"), sym("dlen"), sym("doff")]
                                                        ]
                                                    ],
                                                    [sym("tailcall"), "rt_prim_oob_val"]
                                                ],
                                                [sym("set!"), sym("dreq"), [sym("+"), [sym("shl"), sym("rb"), 1], [sym("shl"), sym("w2"), 1]]],
                                                [sym("set!"), sym("rreq"), [sym("*"), sym("rb"), 3]],
                                                [sym("set!"), sym("preq"), [sym("*"), sym("rb"), 3]]
                                            ]
                                        ],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                                    [sym("rp"), sym("i64"), [sym("+"), sym("rbase"), sym("roff")]],
                                    [sym("pp"), sym("i64"), [sym("+"), sym("pbase"), sym("poff")]],
                                    [sym("done"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("dp"), sym("rp")],
                                            [sym("u<"), [sym("-"), sym("rp"), sym("dp")], sym("dreq")],
                                            [sym("u<"), [sym("-"), sym("dp"), sym("rp")], sym("rreq")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("dp"), sym("pp")],
                                            [sym("u<"), [sym("-"), sym("pp"), sym("dp")], sym("dreq")],
                                            [sym("u<"), [sym("-"), sym("dp"), sym("pp")], sym("preq")]
                                        ]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("impl"),
                                    [sym("wasm32"), [sym("progn")]],
                                    [sym("windows"), [sym("progn")]],
                                    [sym("aarch64"), [sym("progn")]],
                                    [
                                        sym("portable"),
                                        [
                                            sym("let"),
                                            [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), sym("fl"), 4], 0],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("fbm"), sym("i64"), [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], 512]]],
                                                        [
                                                            sym("hd"),
                                                            sym("i64"),
                                                            [sym("call"), "rt_r5_png_unfilter_hw", sym("fbm"), sym("dp"), sym("rp"), sym("pp"), sym("rb")]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("flt"), 10], [sym(">"), sym("done"), 0]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d2"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym(">"), [sym("+"), sym("done"), 2], sym("rb")],
                                                    [sym("-"), sym("rb"), 2],
                                                    sym("done")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_w1r5_color_sw",
                                            sym("flt"),
                                            sym("bpp"),
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb"),
                                            0,
                                            2
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), [sym("+"), sym("d2"), 2], sym("rb")],
                                            [
                                                sym("call-void"),
                                                "rt_w1r5_color_sw",
                                                sym("flt"),
                                                sym("bpp"),
                                                sym("dp"),
                                                sym("rp"),
                                                sym("pp"),
                                                sym("rb"),
                                                [sym("+"), sym("d2"), 2],
                                                sym("rb")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("done"), sym("rb")],
                                        [
                                            sym("call-void"),
                                            "rt_w1r5_color_sw",
                                            sym("flt"),
                                            sym("bpp"),
                                            sym("dp"),
                                            sym("rp"),
                                            sym("pp"),
                                            sym("rb"),
                                            sym("done"),
                                            sym("rb")
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("dst")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Zero-copy PNG row unfilter (`flt` 0..6) directly into `mut-bytes` (`prev` may alias non-overlapping row of `dst`).
# local
def xa_air_rt_w1f_mb_png_unfilter_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_png_unfilter",
        [
            [sym("flt_v"), sym("val")],
            [sym("bpp_v"), sym("val")],
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("raw"), sym("val")],
            [sym("roff_v"), sym("val")],
            [sym("prev"), sym("val")],
            [sym("poff_v"), sym("val")],
            [sym("rb_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("!="),
                [sym("and"), [sym("or"), [sym("val->i64"), sym("flt_v")], [sym("val->i64"), sym("bpp_v")]], 7],
                0
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
            sym("if"),
            [
                sym("!="),
                [
                    sym("and"),
                    [
                        sym("or"),
                        [sym("val->i64"), sym("doff_v")],
                        [
                            sym("or"),
                            [sym("val->i64"), sym("roff_v")],
                            [sym("or"), [sym("val->i64"), sym("poff_v")], [sym("val->i64"), sym("rb_v")]]
                        ]
                    ],
                    7
                ],
                0
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
            sym("let-mv"),
            [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
            [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
            [
                sym("let-mv"),
                [[sym("rbase"), sym("i64")], [sym("rlen"), sym("i64")]],
                [sym("call"), "rt_mut_bytes_src_resolve", sym("raw")],
                [
                    sym("let-mv"),
                    [[sym("pbase"), sym("i64")], [sym("plen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_src_resolve", sym("prev")],
                    [
                        sym("let*"),
                        [
                            [sym("flt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("flt_v")], 3]],
                            [sym("bpp"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("bpp_v")], 3]],
                            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                            [sym("roff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("roff_v")], 3]],
                            [sym("poff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("poff_v")], 3]],
                            [sym("rb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rb_v")], 3]],
                            [
                                sym("bpp_ok"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("bpp"), 1],
                                        [sym("=="), sym("bpp"), 2],
                                        [sym("=="), sym("bpp"), 3],
                                        [sym("=="), sym("bpp"), 4],
                                        [sym("=="), sym("bpp"), 6],
                                        [sym("=="), sym("bpp"), 8]
                                    ],
                                    1,
                                    0
                                ]
                            ],
                            [
                                sym("uprev"),
                                sym("i64"),
                                [sym("if"), [sym("and"), [sym(">="), sym("flt"), 2], [sym("<="), sym("flt"), 4]], 1, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>"), sym("flt"), 6],
                                [sym("=="), sym("bpp_ok"), 0],
                                [sym("u>"), sym("doff"), sym("dlen")],
                                [sym("u>"), sym("rb"), [sym("-"), sym("dlen"), sym("doff")]],
                                [sym("u>"), sym("roff"), sym("rlen")],
                                [sym("u>"), sym("rb"), [sym("-"), sym("rlen"), sym("roff")]],
                                [sym("u>"), sym("poff"), sym("plen")],
                                [
                                    sym("and"),
                                    [sym("!="), sym("uprev"), 0],
                                    [sym("u>"), sym("rb"), [sym("-"), sym("plen"), sym("poff")]]
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [sym("if"), [sym("=="), sym("rb"), 0], [sym("ret"), sym("dst")]],
                        [
                            sym("let"),
                            [
                                [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                                [sym("rp"), sym("i64"), [sym("+"), sym("rbase"), sym("roff")]],
                                [sym("pp"), sym("i64"), [sym("+"), sym("pbase"), sym("poff")]],
                                [sym("done"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("uprev"), 0],
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("dp"), sym("pp")],
                                            [sym("u<"), [sym("-"), sym("pp"), sym("dp")], sym("rb")],
                                            [sym("u<"), [sym("-"), sym("dp"), sym("pp")], sym("rb")]
                                        ]
                                    ],
                                    [
                                        sym("and"),
                                        [sym("!="), sym("dp"), sym("rp")],
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("dp"), sym("rp")],
                                            [sym("u<"), [sym("-"), sym("rp"), sym("dp")], sym("rb")],
                                            [sym("u<"), [sym("-"), sym("dp"), sym("rp")], sym("rb")]
                                        ]
                                    ]
                                ],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("flt"), 0],
                                [
                                    sym("if"),
                                    [sym("=="), sym("dp"), sym("rp")],
                                    [sym("set!"), sym("done"), sym("rb")],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("u<="), [sym("+"), sym("dp"), sym("rb")], sym("rp")],
                                            [sym("u<="), [sym("+"), sym("rp"), sym("rb")], sym("dp")]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("rp")], sym("rb")],
                                            [sym("set!"), sym("done"), sym("rb")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("disj"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("u<="), [sym("+"), sym("dp"), sym("rb")], sym("rp")],
                                                    [sym("u<="), [sym("+"), sym("rp"), sym("rb")], sym("dp")]
                                                ],
                                                4096,
                                                0
                                            ]
                                        ],
                                        [
                                            sym("fb"),
                                            sym("i64"),
                                            [sym("or"), sym("flt"), [sym("or"), [sym("shl"), sym("bpp"), 4], sym("disj")]]
                                        ]
                                    ],
                                    [
                                        sym("impl"),
                                        [
                                            sym("wasm32"),
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 1], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("hd"),
                                                            sym("i64"),
                                                            [
                                                                sym("call"),
                                                                "rt_r5_png_unfilter_hw",
                                                                [sym("or"), sym("fb"), 256],
                                                                sym("dp"),
                                                                sym("rp"),
                                                                sym("pp"),
                                                                sym("rb")
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                ]
                                            ]
                                        ],
                                        [sym("windows"), [sym("progn")]],
                                        [
                                            sym("aarch64"),
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("hd"),
                                                            sym("i64"),
                                                            [
                                                                sym("call"),
                                                                "rt_r5_png_unfilter_hw",
                                                                [sym("or"), sym("fb"), 256],
                                                                sym("dp"),
                                                                sym("rp"),
                                                                sym("pp"),
                                                                sym("rb")
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("portable"),
                                            [
                                                sym("let"),
                                                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1f_media_hw_flags"]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), sym("fl"), 12], 0],
                                                    [
                                                        sym("let*"),
                                                        [
                                                            [sym("hm"), sym("i64"), [sym("if"), [sym("!="), [sym("and"), sym("fl"), 4], 0], 2, 1]],
                                                            [
                                                                sym("hd"),
                                                                sym("i64"),
                                                                [
                                                                    sym("call"),
                                                                    "rt_r5_png_unfilter_hw",
                                                                    [sym("or"), sym("fb"), [sym("shl"), sym("hm"), 8]],
                                                                    sym("dp"),
                                                                    sym("rp"),
                                                                    sym("pp"),
                                                                    sym("rb")
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("done"), sym("rb")],
                                [
                                    sym("call-void"),
                                    "rt_w1r5_png_unfilter_sw",
                                    sym("flt"),
                                    sym("bpp"),
                                    sym("dp"),
                                    sym("rp"),
                                    sym("pp"),
                                    sym("rb"),
                                    sym("done")
                                ]
                            ],
                            [sym("ret"), sym("dst")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Whole-frame zero-copy strided planar I420 -> RGBA32 (mode 0, VP8 fancy) or RGB24 (mode 1, JPEG fancy) into `mut-bytes`.
# yost = y_off | (y_stride << 30), uost = u_off | (uv_stride << 30), vods = v_off | (dst_stride << 30),
# whm = w | (h << 16) | (mode << 32). Zero sub/pack copies, zero GC alloc, full NEON st4/st3 + AVX2 + SW parity!
# local
def xa_air_rt_w1f_mb_yuv420_routine():
    return [
        sym("routine"),
        "rt_mut_bytes_yuv420_to_rgba",
        [
            [sym("dst"), sym("val")],
            [sym("doff_v"), sym("val")],
            [sym("y_v"), sym("val")],
            [sym("u_v"), sym("val")],
            [sym("v_v"), sym("val")],
            [sym("yost_v"), sym("val")],
            [sym("uost_v"), sym("val")],
            [sym("vods_v"), sym("val")],
            [sym("whm_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [
                sym("!="),
                [
                    sym("and"),
                    [
                        sym("or"),
                        [sym("val->i64"), sym("doff_v")],
                        [
                            sym("or"),
                            [sym("val->i64"), sym("yost_v")],
                            [
                                sym("or"),
                                [sym("val->i64"), sym("uost_v")],
                                [sym("or"), [sym("val->i64"), sym("vods_v")], [sym("val->i64"), sym("whm_v")]]
                            ]
                        ]
                    ],
                    7
                ],
                0
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
            sym("let*"),
            [
                [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                [sym("yost"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("yost_v")], 3]],
                [sym("uost"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("uost_v")], 3]],
                [sym("vods"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("vods_v")], 3]],
                [sym("whm"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("whm_v")], 3]],
                [sym("w"), sym("i64"), [sym("and"), sym("whm"), 65535]],
                [sym("h"), sym("i64"), [sym("and"), [sym("shr"), sym("whm"), 16], 65535]],
                [sym("mode"), sym("i64"), [sym("shr"), sym("whm"), 32]],
                [sym("yoff"), sym("i64"), [sym("and"), sym("yost"), 1073741823]],
                [sym("yst0"), sym("i64"), [sym("shr"), sym("yost"), 30]],
                [sym("uoff"), sym("i64"), [sym("and"), sym("uost"), 1073741823]],
                [sym("uvst0"), sym("i64"), [sym("shr"), sym("uost"), 30]],
                [sym("voff"), sym("i64"), [sym("and"), sym("vods"), 1073741823]],
                [sym("dst_st0"), sym("i64"), [sym("shr"), sym("vods"), 30]]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("<"), sym("doff"), 0],
                    [sym("<"), sym("yost"), 0],
                    [sym("<"), sym("uost"), 0],
                    [sym("<"), sym("vods"), 0],
                    [sym("<"), sym("whm"), 0],
                    [sym("u>"), sym("mode"), 1],
                    [sym("<"), sym("w"), 1],
                    [sym(">"), sym("w"), 16384],
                    [sym("<"), sym("h"), 1],
                    [sym(">"), sym("h"), 16384]
                ],
                [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("dbpp"), sym("i64"), [sym("if"), [sym("=="), sym("mode"), 0], 4, 3]],
                    [sym("cw"), sym("i64"), [sym("shr"), [sym("+"), sym("w"), 1], 1]],
                    [sym("ch"), sym("i64"), [sym("shr"), [sym("+"), sym("h"), 1], 1]],
                    [sym("yst"), sym("i64"), [sym("if"), [sym("=="), sym("yst0"), 0], sym("w"), sym("yst0")]],
                    [sym("uvst"), sym("i64"), [sym("if"), [sym("=="), sym("uvst0"), 0], sym("cw"), sym("uvst0")]],
                    [
                        sym("dst_st"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("dst_st0"), 0], [sym("*"), sym("w"), sym("dbpp")], sym("dst_st0")]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<"), sym("yst"), sym("w")],
                        [sym(">"), sym("yst"), 65536],
                        [sym("<"), sym("uvst"), sym("cw")],
                        [sym(">"), sym("uvst"), 32768],
                        [sym("<"), sym("dst_st"), [sym("*"), sym("w"), sym("dbpp")]],
                        [sym(">"), sym("dst_st"), 262144]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let-mv"),
                    [[sym("dbase"), sym("i64")], [sym("dlen"), sym("i64")]],
                    [sym("call"), "rt_mut_bytes_resolve", sym("dst")],
                    [
                        sym("let-mv"),
                        [[sym("ybase"), sym("i64")], [sym("ylen"), sym("i64")]],
                        [sym("call"), "rt_mut_bytes_src_resolve", sym("y_v")],
                        [
                            sym("let-mv"),
                            [[sym("ubase"), sym("i64")], [sym("ulen"), sym("i64")]],
                            [sym("call"), "rt_mut_bytes_src_resolve", sym("u_v")],
                            [
                                sym("let-mv"),
                                [[sym("vbase"), sym("i64")], [sym("vlen"), sym("i64")]],
                                [sym("call"), "rt_mut_bytes_src_resolve", sym("v_v")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("dreq"),
                                            sym("i64"),
                                            [sym("+"), [sym("*"), [sym("-"), sym("h"), 1], sym("dst_st")], [sym("*"), sym("w"), sym("dbpp")]]
                                        ],
                                        [sym("yreq"), sym("i64"), [sym("+"), [sym("*"), [sym("-"), sym("h"), 1], sym("yst")], sym("w")]],
                                        [sym("uvreq"), sym("i64"), [sym("+"), [sym("*"), [sym("-"), sym("ch"), 1], sym("uvst")], sym("cw")]],
                                        [sym("dp"), sym("i64"), [sym("+"), sym("dbase"), sym("doff")]],
                                        [sym("yp"), sym("i64"), [sym("+"), sym("ybase"), sym("yoff")]],
                                        [sym("up"), sym("i64"), [sym("+"), sym("ubase"), sym("uoff")]],
                                        [sym("vp"), sym("i64"), [sym("+"), sym("vbase"), sym("voff")]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("u>"), sym("doff"), sym("dlen")],
                                            [sym("u>"), sym("dreq"), [sym("-"), sym("dlen"), sym("doff")]],
                                            [sym("u>"), sym("yoff"), sym("ylen")],
                                            [sym("u>"), sym("yreq"), [sym("-"), sym("ylen"), sym("yoff")]],
                                            [sym("u>"), sym("uoff"), sym("ulen")],
                                            [sym("u>"), sym("uvreq"), [sym("-"), sym("ulen"), sym("uoff")]],
                                            [sym("u>"), sym("voff"), sym("vlen")],
                                            [sym("u>"), sym("uvreq"), [sym("-"), sym("vlen"), sym("voff")]],
                                            [
                                                sym("if"),
                                                [sym("u<"), sym("dp"), sym("yp")],
                                                [sym("u<"), [sym("-"), sym("yp"), sym("dp")], sym("dreq")],
                                                [sym("u<"), [sym("-"), sym("dp"), sym("yp")], sym("yreq")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u<"), sym("dp"), sym("up")],
                                                [sym("u<"), [sym("-"), sym("up"), sym("dp")], sym("dreq")],
                                                [sym("u<"), [sym("-"), sym("dp"), sym("up")], sym("uvreq")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u<"), sym("dp"), sym("vp")],
                                                [sym("u<"), [sym("-"), sym("vp"), sym("dp")], sym("dreq")],
                                                [sym("u<"), [sym("-"), sym("dp"), sym("vp")], sym("uvreq")]
                                            ]
                                        ],
                                        [sym("tailcall"), "rt_prim_oob_val"]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("ptrs"), sym("ptr"), [sym("alloca"), 32]],
                                            [sym("use_hw"), sym("i64"), 0],
                                            [
                                                sym("fbm"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("mode"), 0],
                                                    [sym("or"), 10, [sym("or"), [sym("shl"), 14, 4], 512]],
                                                    [sym("or"), 10, [sym("or"), [sym("shl"), 12, 4], 512]]
                                                ]
                                            ],
                                            [sym("r"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("impl"),
                                            [sym("wasm32"), [sym("progn")]],
                                            [sym("windows"), [sym("progn")]],
                                            [
                                                sym("aarch64"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                    [sym("set!"), sym("use_hw"), 1]
                                                ]
                                            ],
                                            [
                                                sym("portable"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("call"), "rt_w1f_media_hw_flags"], 4], 0],
                                                    [sym("set!"), sym("use_hw"), 1]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("r"), sym("h")],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("cy"), sym("i64"), [sym("shr"), sym("r"), 1]],
                                                    [
                                                        sym("cy1"),
                                                        sym("i64"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("and"), sym("r"), 1], 0],
                                                            [sym("if"), [sym(">"), sym("cy"), 0], [sym("-"), sym("cy"), 1], 0],
                                                            [sym("if"), [sym("<"), [sym("+"), sym("cy"), 1], sym("ch")], [sym("+"), sym("cy"), 1], sym("cy")]
                                                        ]
                                                    ],
                                                    [sym("dp_r"), sym("i64"), [sym("+"), sym("dp"), [sym("*"), sym("r"), sym("dst_st")]]],
                                                    [sym("yp_r"), sym("i64"), [sym("+"), sym("yp"), [sym("*"), sym("r"), sym("yst")]]],
                                                    [sym("u0p"), sym("i64"), [sym("+"), sym("up"), [sym("*"), sym("cy"), sym("uvst")]]],
                                                    [sym("u1p"), sym("i64"), [sym("+"), sym("up"), [sym("*"), sym("cy1"), sym("uvst")]]],
                                                    [sym("v0p"), sym("i64"), [sym("+"), sym("vp"), [sym("*"), sym("cy"), sym("uvst")]]],
                                                    [sym("v1p"), sym("i64"), [sym("+"), sym("vp"), [sym("*"), sym("cy1"), sym("uvst")]]],
                                                    [sym("done"), sym("i64"), 0]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("use_hw"), 1],
                                                    [
                                                        sym("progn"),
                                                        [sym("store"), sym("i64"), sym("ptrs"), 0, sym("u0p")],
                                                        [sym("store"), sym("i64"), sym("ptrs"), 8, sym("u1p")],
                                                        [sym("store"), sym("i64"), sym("ptrs"), 16, sym("v0p")],
                                                        [sym("store"), sym("i64"), sym("ptrs"), 24, sym("v1p")],
                                                        [
                                                            sym("impl"),
                                                            [sym("wasm32"), [sym("progn")]],
                                                            [sym("windows"), [sym("progn")]],
                                                            [
                                                                sym("aarch64"),
                                                                [
                                                                    sym("let"),
                                                                    [
                                                                        [
                                                                            sym("hd"),
                                                                            sym("i64"),
                                                                            [
                                                                                sym("call"),
                                                                                "rt_r5_color_hw",
                                                                                sym("fbm"),
                                                                                sym("dp_r"),
                                                                                sym("yp_r"),
                                                                                [sym("ptr->i64"), sym("ptrs")],
                                                                                sym("w")
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                                ]
                                                            ],
                                                            [
                                                                sym("portable"),
                                                                [
                                                                    sym("let"),
                                                                    [
                                                                        [
                                                                            sym("hd"),
                                                                            sym("i64"),
                                                                            [
                                                                                sym("call"),
                                                                                "rt_r5_png_unfilter_hw",
                                                                                sym("fbm"),
                                                                                sym("dp_r"),
                                                                                sym("yp_r"),
                                                                                [sym("ptr->i64"), sym("ptrs")],
                                                                                sym("w")
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    [sym("if"), [sym(">"), sym("hd"), 0], [sym("set!"), sym("done"), sym("hd")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("done"), 0],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("d2"),
                                                                sym("i64"),
                                                                [sym("if"), [sym(">"), [sym("+"), sym("done"), 2], sym("w")], [sym("-"), sym("w"), 2], sym("done")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("mode"), 0],
                                                            [
                                                                sym("progn"),
                                                                [
                                                                    sym("call-void"),
                                                                    "rt_w1r5_vp8_fancy_dir_sw",
                                                                    sym("dp_r"),
                                                                    sym("yp_r"),
                                                                    sym("u0p"),
                                                                    sym("u1p"),
                                                                    sym("v0p"),
                                                                    sym("v1p"),
                                                                    sym("w"),
                                                                    0,
                                                                    2,
                                                                    0
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("<"), [sym("+"), sym("d2"), 2], sym("w")],
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_w1r5_vp8_fancy_dir_sw",
                                                                        sym("dp_r"),
                                                                        sym("yp_r"),
                                                                        sym("u0p"),
                                                                        sym("u1p"),
                                                                        sym("v0p"),
                                                                        sym("v1p"),
                                                                        sym("w"),
                                                                        [sym("+"), sym("d2"), 2],
                                                                        sym("w"),
                                                                        0
                                                                    ]
                                                                ]
                                                            ],
                                                            [
                                                                sym("progn"),
                                                                [
                                                                    sym("call-void"),
                                                                    "rt_w1r5_color420_dir_sw",
                                                                    sym("dp_r"),
                                                                    sym("yp_r"),
                                                                    sym("u0p"),
                                                                    sym("u1p"),
                                                                    sym("v0p"),
                                                                    sym("v1p"),
                                                                    sym("w"),
                                                                    0,
                                                                    2
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("<"), [sym("+"), sym("d2"), 2], sym("w")],
                                                                    [
                                                                        sym("call-void"),
                                                                        "rt_w1r5_color420_dir_sw",
                                                                        sym("dp_r"),
                                                                        sym("yp_r"),
                                                                        sym("u0p"),
                                                                        sym("u1p"),
                                                                        sym("v0p"),
                                                                        sym("v1p"),
                                                                        sym("w"),
                                                                        [sym("+"), sym("d2"), 2],
                                                                        sym("w")
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("mode"), 0],
                                                        [
                                                            sym("call-void"),
                                                            "rt_w1r5_vp8_fancy_dir_sw",
                                                            sym("dp_r"),
                                                            sym("yp_r"),
                                                            sym("u0p"),
                                                            sym("u1p"),
                                                            sym("v0p"),
                                                            sym("v1p"),
                                                            sym("w"),
                                                            0,
                                                            sym("w"),
                                                            0
                                                        ],
                                                        [
                                                            sym("call-void"),
                                                            "rt_w1r5_color420_dir_sw",
                                                            sym("dp_r"),
                                                            sym("yp_r"),
                                                            sym("u0p"),
                                                            sym("u1p"),
                                                            sym("v0p"),
                                                            sym("v1p"),
                                                            sym("w"),
                                                            0,
                                                            sym("w")
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                                        ],
                                        [sym("ret"), sym("dst")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Assembles all fd I/O, CRC32C, IEEE CRC-32, Adler-32, u8-vec word/copy/fill, and R4 byte-lane routines into one flat list.
def xa_air_rt_w1f_routines():
    return append(
        [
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
        ],
        append(
            xa_air_rt_w1f_r4_hw_stubs(),
            append(
                xa_air_rt_w1f_u8_interleave_sw_routines(),
                append(xa_air_rt_w1f_r4_entries(), xa_air_rt_w1r5_routines())
            )
        )
    )

