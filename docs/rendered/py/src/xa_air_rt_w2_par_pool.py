# [Alien pure view (python) | 33 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Part 1 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_in_jit_call_p .. rt_w2p_call_clo_barrier (8 routines).
# local
def xa_air_rt_w2p_pool_part_01():
    return [
        [
            sym("routine"),
            "rt_w2p_in_jit_call_p",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("node"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 400]], 0]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("node"), 0],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352]], 0], 2],
                        [sym("ret"), 1]
                    ],
                    [
                        sym("set!"),
                        sym("node"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_run_fresh_arena",
            [[sym("th"), sym("val")], [sym("direct"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("d"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                [
                    sym("if"),
                    [sym("=="), sym("d"), 0],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("!="), sym("direct"), 0],
                            [sym("call"), "rt_w2p_call_clo_barrier", sym("th"), 0, 0],
                            [sym("call-rt"), "rt_b_xa_try", sym("th")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("cd"), sym("i64"), [sym("if"), [sym("u>"), sym("d"), 64], 64, sym("d")]],
                        [sym("nb"), sym("i64"), [sym("shl"), sym("cd"), 5]],
                        [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2560]]],
                        [sym("abase"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                        [sym("aep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]],
                        [
                            sym("ep0"),
                            sym("i64"),
                            [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
                        ]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("sbuf")],
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                        sym("nb")
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("cd"), 1],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2048]],
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                            [sym("shl"), sym("cd"), 3]
                        ]
                    ],
                    [sym("tc-store"), sym("arena-depth"), 0],
                    [sym("tc-store"), sym("arena-base"), 0],
                    [sym("tc-store"), sym("arena-epoch"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("res"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("direct"), 0],
                                    [sym("call"), "rt_w2p_call_clo_barrier", sym("th"), 0, 0],
                                    [sym("call-rt"), "rt_b_xa_try", sym("th")]
                                ]
                            ]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                            [sym("i64->ptr"), sym("sbuf")],
                            sym("nb")
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cd"), 1],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2048]],
                                [sym("shl"), sym("cd"), 3]
                            ]
                        ],
                        [sym("tc-store"), sym("arena-depth"), sym("cd")],
                        [sym("tc-store"), sym("arena-epoch"), sym("aep")],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                sym("ep0")
                            ],
                            [
                                sym("let"),
                                [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]], [sym("i"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("cd")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), sym("i"), 5]]],
                                        0,
                                        sym("ns")
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("tc-store"), sym("arena-base"), sym("ns")]
                            ],
                            [sym("tc-store"), sym("arena-base"), sym("abase")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("top"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), [sym("-"), sym("cd"), 1], 5]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("top")],
                                16,
                                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("top")], 16], 1]
                            ]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_try_fresh_arena",
            [[sym("th"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w2p_run_fresh_arena", sym("th"), 0]
        ],
        [
            sym("routine"),
            "rt_w2p_task_fresh_arena",
            [[sym("th"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 0],
                [sym("tailcall"), "rt_w2p_run_fresh_arena", sym("th"), 1]
            ],
            [
                sym("let*"),
                [
                    [sym("res"), sym("val"), [sym("call"), "rt_w2p_run_fresh_arena", sym("th"), 0]],
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]]],
                    [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16]],
                    [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0],
                    [sym("ret"), sym("payload")]
                ],
                [sym("call-void"), "rt_fatal_str", sym("payload")],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_task_vec_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [sym("av"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48]]
                ],
                [sym("ret"), [sym("call-rt"), "rt_call_clo_vec", sym("fn"), sym("av")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_task_fresh_p",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), [sym("tc-load"), sym("arena-depth")], 0], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                [sym("ret"), [sym("if"), [sym("or"), [sym("=="), sym("sb"), 0], [sym("=="), sym("sb"), 3]], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_call_clo_task",
            [[sym("clo"), sym("val")], [sym("argc"), sym("i64")], [sym("argv_i"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("and"), [sym("=="), sym("argc"), 0], [sym("!="), [sym("call"), "rt_w2p_task_fresh_p"], 0]],
                [sym("tailcall"), "rt_w2p_task_fresh_arena", sym("clo")]
            ],
            [sym("tailcall"), "rt_w2p_call_clo_barrier", sym("clo"), sym("argc"), sym("argv_i")]
        ],
        [
            sym("routine"),
            "rt_w2p_call_clo_barrier",
            [[sym("clo"), sym("val")], [sym("argc"), sym("i64")], [sym("argv_i"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]]],
                [
                    sym("if"),
                    [sym("=="), sym("saved_ct"), 0],
                    [sym("ret"), [sym("call-rt"), "rt_call_clo", sym("clo"), sym("argc"), sym("argv_i")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392]],
                        [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624]],
                        [
                            sym("if"),
                            [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632]],
                            [sym("progn"), [sym("call-void"), "rt_err_catch_depth"], [sym("ret"), [None]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
                        [sym("store"), sym("i64"), sym("rp"), 0, sym("saved_ct")],
                        [sym("store"), sym("i64"), sym("rp"), 8, [sym("fp-get")]],
                        [sym("store"), sym("i64"), sym("rp"), 16, [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("store"), sym("i64"), sym("rp"), 24, [sym("sym-addr"), "rt_bad_ret"]],
                        [sym("tc-store"), sym("catch-top"), sym("rec")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("call-rt"), "rt_call_clo", sym("clo"), sym("argc"), sym("argv_i")]]],
                            [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 2 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_call_clo_task_vec .. rt_w2p_actor_reclaim_heap (3 routines).
# local
def xa_air_rt_w2p_pool_part_02():
    return [
        [
            sym("routine"),
            "rt_call_clo_task_vec",
            [[sym("clo"), sym("val")], [sym("args_vec"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w2p_task_fresh_p"], 0],
                [
                    sym("let"),
                    [
                        [
                            sym("th"),
                            sym("val"),
                            [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_task_vec_entry"], 0, 2, [None]]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("th")], 4]],
                        40,
                        sym("clo")
                    ],
                    [
                        sym("store"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("th")], 4]],
                        48,
                        sym("args_vec")
                    ],
                    [sym("tailcall"), "rt_w2p_task_fresh_arena", sym("th")]
                ]
            ],
            [
                sym("let"),
                [[sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]]],
                [
                    sym("if"),
                    [sym("=="), sym("saved_ct"), 0],
                    [sym("ret"), [sym("call-rt"), "rt_call_clo_vec", sym("clo"), sym("args_vec")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392]],
                        [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624]],
                        [
                            sym("if"),
                            [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632]],
                            [sym("progn"), [sym("call-void"), "rt_err_catch_depth"], [sym("ret"), [None]]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
                        [sym("store"), sym("i64"), sym("rp"), 0, sym("saved_ct")],
                        [sym("store"), sym("i64"), sym("rp"), 8, [sym("fp-get")]],
                        [sym("store"), sym("i64"), sym("rp"), 16, [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("store"), sym("i64"), sym("rp"), 24, [sym("sym-addr"), "rt_bad_ret"]],
                        [sym("tc-store"), sym("catch-top"), sym("rec")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("call-rt"), "rt_call_clo_vec", sym("clo"), sym("args_vec")]]],
                            [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_apply1_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [sym("arg"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48]]
                ],
                [sym("ret"), [sym("call-clo"), sym("fn"), sym("arg")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_actor_reclaim_heap",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w2p_pool_reset_scratch"],
            [sym("tc-store"), sym("is-major"), 0],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0], 0],
                [
                    sym("let"),
                    [
                        [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                        [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
                        [sym("alt_s"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                        [sym("alt_e"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]],
                        [sym("rb"), sym("i64"), [sym("tc-load"), sym("remset-buf")]],
                        [sym("rc"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                        [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                    ],
                    [sym("tc-store"), sym("old-start"), 0],
                    [sym("tc-store"), sym("old-end"), 0],
                    [sym("tc-store"), sym("old-bump"), 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("alt_s"), 0],
                            [sym("!="), sym("alt_s"), sym("os")],
                            [sym("!="), sym("alt_s"), sym("ns")],
                            [sym("u>"), sym("alt_e"), sym("alt_s")]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("alt_s"), [sym("-"), sym("alt_e"), sym("alt_s")]]
                    ],
                    [sym("tc-store"), sym("old-alt-start"), 0],
                    [sym("tc-store"), sym("old-alt-end"), 0],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("rb"), 0], [sym(">"), sym("rc"), 0]],
                        [sym("sys-void"), sym("munmap"), sym("rb"), [sym("shl"), sym("rc"), 3]]
                    ],
                    [sym("tc-store"), sym("remset-buf"), 0],
                    [sym("tc-store"), sym("remset-count"), 0],
                    [sym("tc-store"), sym("remset-cap"), 0],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("ns"), 0],
                            [sym("u>"), sym("ne"), sym("ns")],
                            [sym("u>"), [sym("-"), sym("ne"), sym("ns")], 65536]
                        ],
                        [
                            sym("let"),
                            [[sym("nend"), sym("i64"), [sym("+"), sym("ns"), 65536]]],
                            [sym("sys-void"), sym("munmap"), sym("nend"), [sym("-"), sym("ne"), sym("nend")]],
                            [sym("tc-store"), sym("nursery-end"), sym("nend")],
                            [sym("tc-store"), sym("nursery-size"), 65536],
                            [sym("hl-set"), sym("nend")]
                        ]
                    ],
                    [sym("tc-store"), sym("semi-size"), 65536]
                ]
            ]
        ]
    ]

# Part 3 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_actor_catch (1 routine).
# local
def xa_air_rt_w2p_pool_part_03():
    return [
        [
            sym("routine"),
            "rt_w2p_actor_catch",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0]
                    ],
                    [
                        sym("sv"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("act"), 0],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 96],
                            0
                        ]
                    ],
                    [sym("cur_msg"), sym("val"), sym("msg")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63392]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, 0],
                [
                    sym("if"),
                    [sym("=="), sym("sv"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
                        [sym("call-void"), "rt_write_cstr", 2, sym("cur_msg")],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
                        [sym("sys-void"), sym("exit_group"), 1],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 344]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 352]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 8]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 360]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 16]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 376]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 24]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 384]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 32]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 392]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sv")], 40]
                ],
                [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0], 0],
                    [sym("call-void"), "rt_sb_unlock_locks", sym("cur_msg")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("sb_ptr"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0]
                            ],
                            [sym("is_n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb_ptr")], 2376]],
                            [sym("in_sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]],
                            [sym("out_sblim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb_ptr")], 216]],
                            [sym("mw"), sym("i64"), [sym("val->i64"), sym("cur_msg")]],
                            [sym("mobj"), sym("i64"), [sym("and"), sym("mw"), -8]],
                            [sym("ns0"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne0"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("os0"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                            [sym("oe0"), sym("i64"), [sym("tc-load"), sym("old-end")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("in_sblim"), 0], [sym("!="), sym("in_sblim"), sym("out_sblim")]],
                            [
                                sym("progn"),
                                [sym("tc-store"), sym("sb-stack-limit"), 0],
                                [sym("sys-void"), sym("munmap"), [sym("-"), sym("in_sblim"), 131072], 16777216]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("ns0"), 0],
                                    [sym("u>="), sym("mobj"), sym("ns0")],
                                    [sym("u<"), sym("mobj"), sym("ne0")]
                                ],
                                [
                                    sym("and"),
                                    [sym("!="), sym("os0"), 0],
                                    [sym("u>="), sym("mobj"), sym("os0")],
                                    [sym("u<"), sym("mobj"), sym("oe0")]
                                ]
                            ],
                            [sym("set!"), sym("cur_msg"), [sym("data"), "rt_d_msg_user"]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("is_n"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("j0"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("j0"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 8]],
                                            [
                                                sym("nw"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                            ],
                                            [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]]
                                        ],
                                        [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("j0")], 16, sym("jn")],
                                        [
                                            sym("while"),
                                            [sym("=="), 1, 1],
                                            [
                                                sym("let"),
                                                [[sym("d"), sym("i64"), [sym("load-acq"), sym("i64"), sym("done_p"), 0]]],
                                                [sym("if"), [sym("u>="), sym("d"), sym("nw")], [sym("break")]],
                                                [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 128, sym("d"), 0, 0, 0]
                                            ]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0, 0],
                                        [
                                            sym("let"),
                                            [
                                                [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 40]],
                                                [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 48]],
                                                [sym("k"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("out_a"), 0],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("k"), sym("jn")],
                                                    [
                                                        sym("let"),
                                                        [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8, 0]]],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("=="), [sym("and"), sym("e"), 7], 1], [sym("=="), [sym("and"), sym("e"), 7], 3]],
                                                            [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8]]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("mbytes"), 0],
                                                [sym("sys-void"), sym("munmap"), sym("j0"), sym("mbytes")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("j1"),
                                        sym("i64"),
                                        [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("j1"), 0],
                                    [
                                        sym("xchg"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("j1")],
                                        16,
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 8]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("h"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("h"), 0], [sym("break")]],
                                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_helpers"], 128, sym("h"), 0, 0, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("j1"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("jn1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 8]],
                                            [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1")], 40]],
                                            [sym("k"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("out_a"), 0],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("k"), sym("jn1")],
                                                [
                                                    sym("let"),
                                                    [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8, 0]]],
                                                    [
                                                        sym("if"),
                                                        [sym("or"), [sym("=="), [sym("and"), sym("e"), 7], 1], [sym("=="), [sym("and"), sym("e"), 7], 3]],
                                                        [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8]]
                                                    ]
                                                ],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w2p_pool_exit_steal", sym("sb_ptr")]
                    ]
                ],
                [sym("call-void"), "rt_sb_unlock_locks", sym("cur_msg")],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("node"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("node"), 0], [sym("break")]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 400]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, 0],
                [
                    sym("let"),
                    [[sym("sblim"), sym("i64"), [sym("tc-load"), sym("sb-stack-limit")]]],
                    [
                        sym("if"),
                        [sym("!="), sym("sblim"), 0],
                        [
                            sym("progn"),
                            [sym("tc-store"), sym("sb-stack-limit"), 0],
                            [sym("sys-void"), sym("munmap"), [sym("-"), sym("sblim"), 131072], 16777216]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w2p_actor_reclaim_heap", sym("tc")],
                [sym("call-void"), "rt_sb_longjmp", [None]],
                [sym("ret")]
            ]
        ]
    ]

# Part 4 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_apply_list_entry .. rt_w2p_coll_elem (3 routines).
# local
def xa_air_rt_w2p_pool_part_04():
    return [
        [
            sym("routine"),
            "rt_w2p_apply_list_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 264]], 0]
                    ],
                    [sym("sv"), sym("ptr"), [sym("alloca"), 48]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 344]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    8,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 352]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    16,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 360]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    24,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 376]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    32,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 384]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("sv"),
                    40,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 392]], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 96, [sym("ptr->i64"), sym("sv")]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc0"), 63392]],
                    0,
                    [sym("sym-addr"), "rt_w2p_actor_catch"]
                ],
                [sym("tc-store"), sym("sandbox"), 0],
                [
                    sym("let*"),
                    [
                        [sym("fn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("act")], 80]],
                        [sym("amsg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 88]]
                    ],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("act")], 80, [None]],
                    [
                        sym("let"),
                        [[sym("args"), sym("val"), [None]]],
                        [
                            sym("if"),
                            [sym("!="), sym("amsg"), 0],
                            [
                                sym("let-mv"),
                                [[sym("dec"), sym("val")], [sym("ok"), sym("i64")]],
                                [sym("call"), "rt_wire_decode", sym("amsg")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 88, 0],
                                [sym("call-void"), "rt_w2p_msg_free", sym("amsg")],
                                [sym("if"), [sym("!="), sym("ok"), 0], [sym("set!"), sym("args"), sym("dec")]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("_ign"), sym("val"), [sym("call-rt"), "rt_apply_list", sym("fn"), sym("args")]]],
                            [
                                sym("let*"),
                                [
                                    [sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [
                                        sym("act1"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 264]], 0]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 63392]], 0, 0],
                                [
                                    sym("if"),
                                    [sym("!="), sym("act1"), 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act1")], 96, 0]
                                ],
                                [sym("call-void"), "rt_w2p_actor_reclaim_heap", sym("tc1")]
                            ],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pmap_chunk_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [sym("v"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48]],
                    [
                        sym("lo"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 56]], 3]
                    ],
                    [
                        sym("hi"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 64]], 3]
                    ],
                    [sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                    [sym("+"), sym("lo"), sym("i")],
                                    8,
                                    16
                                ]
                            ],
                            [sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("el")]],
                            [sym("oobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 5]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>="), sym("oobj"), sym("ns")], [sym("u<"), sym("oobj"), sym("ne")]],
                            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("oobj")], sym("i"), 8, 16, sym("res")],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("oobj"), [sym("+"), 16, [sym("shl"), sym("i"), 3]]],
                                [sym("val->i64"), sym("res")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_coll_elem",
            [[sym("coll"), sym("val")], [sym("idx"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("coll")]],
                    [
                        sym("sub"),
                        sym("i64"),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248]
                    ],
                    [sym("iv"), sym("val"), [sym("fix-word"), [sym("shl"), sym("idx"), 3]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 104],
                    [
                        sym("ret"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], sym("idx"), 8, 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 136],
                    [sym("ret"), [sym("call"), "rt_b_i64_vec_ref", sym("coll"), sym("iv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 56],
                    [sym("ret"), [sym("call"), "rt_b_f64_vec_ref", sym("coll"), sym("iv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 88],
                    [sym("ret"), [sym("call"), "rt_b_f32_vec_ref", sym("coll"), sym("iv")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 184],
                    [sym("ret"), [sym("call"), "rt_b_i32_vec_ref", sym("coll"), sym("iv")]]
                ],
                [sym("ret"), [sym("call"), "rt_b_u8_vec_ref", sym("coll"), sym("iv")]]
            ]
        ]
    ]

# Part 5 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pfold_chunk_entry .. rt_w2p_count_allowed_cpus (3 routines).
# local
def xa_air_rt_w2p_pool_part_05():
    return [
        [
            sym("routine"),
            "rt_w2p_pfold_chunk_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("map_fn"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [sym("comb"), sym("val"), [sym("load"), sym("val"), sym("sp"), 48]],
                    [sym("acc"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56]],
                    [sym("xs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 64]],
                    [
                        sym("lo"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 72]], 3]
                    ],
                    [
                        sym("hi"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 80]], 3]
                    ],
                    [
                        sym("sub"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5]], 0],
                            248
                        ]
                    ],
                    [sym("i"), sym("i64"), sym("lo")]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("sub"), 104],
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("comb")], 4]], 8],
                            [sym("sym-addr"), "rt_b_add"]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("hi")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [
                                            sym("loadx"),
                                            sym("val"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5]],
                                            sym("i"),
                                            8,
                                            16
                                        ]
                                    ],
                                    [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]],
                                    [sym("aw"), sym("i64"), [sym("val->i64"), sym("acc")]],
                                    [sym("mw"), sym("i64"), [sym("val->i64"), sym("mv")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), [sym("or"), sym("aw"), sym("mw")], 7], 0],
                                    [
                                        sym("let-mv"),
                                        [[sym("sw"), sym("i64")], [sym("ov"), sym("b1")]],
                                        [sym("add-ovf"), sym("aw"), sym("mw")],
                                        [
                                            sym("if"),
                                            sym("ov"),
                                            [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]],
                                            [sym("set!"), sym("acc"), [sym("i64->val"), sym("sw")]]
                                        ]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 104],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("hi")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("el"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                            ],
                            [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sub"), 136],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("hi")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("raw"),
                                        sym("i64"),
                                        [
                                            sym("loadx"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5]],
                                            sym("i"),
                                            8,
                                            16
                                        ]
                                    ],
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("sar"), [sym("shl"), sym("raw"), 3], 3], sym("raw")],
                                            [sym("fix-word"), [sym("shl"), sym("raw"), 3]],
                                            [sym("call"), "rt_i64_to_val", sym("raw")]
                                        ]
                                    ],
                                    [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                                ],
                                [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 248],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("hi")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("el"),
                                            sym("val"),
                                            [
                                                sym("fix-word"),
                                                [
                                                    sym("shl"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [
                                                            sym("load"),
                                                            sym("i8"),
                                                            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("xs")], 5], 16]],
                                                            sym("i")
                                                        ]
                                                    ],
                                                    3
                                                ]
                                            ]
                                        ],
                                        [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 184],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("hi")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("el"),
                                                sym("val"),
                                                [
                                                    sym("fix-word"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("sext"),
                                                            sym("i64"),
                                                            [
                                                                sym("loadx"),
                                                                sym("i32"),
                                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 5]],
                                                                sym("i"),
                                                                4,
                                                                16
                                                            ]
                                                        ],
                                                        3
                                                    ]
                                                ]
                                            ],
                                            [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                                        ],
                                        [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("hi")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("el"), sym("val"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("i")]],
                                            [sym("mv"), sym("val"), [sym("call-clo"), sym("map_fn"), sym("el")]]
                                        ],
                                        [sym("set!"), sym("acc"), [sym("call-clo"), sym("comb"), sym("acc"), sym("mv")]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_alloc_vec_nil",
            [[sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("n"), 0], [sym(">"), sym("n"), 33554432]],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
            ],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("n"), 8]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 16, [None]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_count_allowed_cpus",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("fd"),
                        sym("i64"),
                        [sym("sys"), sym("openat"), -100, [sym("val->i64"), [sym("data"), "rt_d_w2p_thread_status"]], 0, 0]
                    ]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("buf"), sym("ptr"), [sym("alloca"), 4096]],
                        [sym("nr"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("ptr->i64"), sym("buf")], 4096]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("i"), 13], sym("nr")],
                        [
                            sym("let"),
                            [[sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("i")]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("p"), 0], 7812726516167831619],
                                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8]], 1684371311],
                                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 12]], 58]
                                ],
                                [
                                    sym("let"),
                                    [[sym("cnt"), sym("i64"), 0]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 13]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("nr")],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]]],
                                                [sym("lc"), sym("i64"), [sym("or"), sym("c"), 32]]
                                            ],
                                            [sym("if"), [sym("=="), sym("c"), 10], [sym("ret"), sym("cnt")]],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym(">="), sym("c"), 48], [sym("<="), sym("c"), 57]],
                                                [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("popcnt"), [sym("-"), sym("c"), 48]]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">="), sym("lc"), 97], [sym("<="), sym("lc"), 102]],
                                                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("popcnt"), [sym("-"), sym("lc"), 87]]]],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("!="), sym("c"), 44], [sym("!="), sym("c"), 9], [sym("!="), sym("c"), 32]],
                                                        [sym("ret"), 0]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ]
                                    ],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("i"), sym("nr")],
                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 10]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Part 6 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_count_online_cpus .. rt_w2p_pool_alloc_scratch (4 routines).
# local
def xa_air_rt_w2p_pool_part_06():
    return [
        [
            sym("routine"),
            "rt_w2p_count_online_cpus",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("fd"),
                        sym("i64"),
                        [sym("sys"), sym("openat"), -100, [sym("val->i64"), [sym("data"), "rt_d_w2p_cpu_online"]], 0, 0]
                    ]
                ],
                [sym("if"), [sym("<"), sym("fd"), 0], [sym("ret"), 4]],
                [
                    sym("let*"),
                    [
                        [sym("buf"), sym("ptr"), [sym("alloca"), 128]],
                        [sym("nr"), sym("i64"), [sym("sys"), sym("read"), sym("fd"), [sym("ptr->i64"), sym("buf")], 127]]
                    ],
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("if"), [sym("<="), sym("nr"), 0], [sym("ret"), 4]],
                    [
                        sym("let"),
                        [[sym("cnt"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("nr")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">="), sym("c"), 48], [sym("<="), sym("c"), 57]],
                                    [
                                        sym("let"),
                                        [[sym("a"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [
                                                sym("and"),
                                                [sym("<"), sym("i"), sym("nr")],
                                                [sym(">="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48],
                                                [sym("<="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 57]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("a"),
                                                [
                                                    sym("+"),
                                                    [sym("*"), sym("a"), 10],
                                                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48]
                                                ]
                                            ],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("<"), sym("i"), sym("nr")],
                                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 45]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("b"), sym("i64"), 0]],
                                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                                [
                                                    sym("while"),
                                                    [
                                                        sym("and"),
                                                        [sym("<"), sym("i"), sym("nr")],
                                                        [sym(">="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48],
                                                        [sym("<="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 57]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("b"),
                                                        [
                                                            sym("+"),
                                                            [sym("*"), sym("b"), 10],
                                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("buf"), sym("i")]], 48]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("b"), sym("a")],
                                                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), [sym("+"), [sym("-"), sym("b"), sym("a")], 1]]]
                                                ]
                                            ],
                                            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]
                                        ]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("if"), [sym(">"), sym("cnt"), 0], sym("cnt"), 4]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_env_max_workers",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
                [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_max_workers"]], 23],
                [sym("if"), [sym("or"), [sym("=="), sym("vp"), 0], [sym("=="), sym("vl"), 0]], [sym("ret"), -1]],
                [
                    sym("let"),
                    [[sym("acc"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("vl")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ch"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                                ]
                            ],
                            [sym("if"), [sym("or"), [sym("<"), sym("ch"), 48], [sym(">"), sym("ch"), 57]], [sym("ret"), 1]],
                            [
                                sym("let"),
                                [[sym("d"), sym("i64"), [sym("-"), sym("ch"), 48]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u>"), sym("acc"), 922337203685477580],
                                        [sym("and"), [sym("=="), sym("acc"), 922337203685477580], [sym(">"), sym("d"), 7]]
                                    ],
                                    [sym("ret"), 1]
                                ],
                                [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], sym("d")]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("if"), [sym("=="), sym("acc"), 0], [sym("ret"), 1]],
                    [sym("ret"), [sym("if"), [sym(">"), sym("acc"), 1024], 1024, sym("acc")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_worker_count",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ncpu0"), sym("i64"), [sym("call"), "rt_w2p_count_allowed_cpus"]],
                    [
                        sym("ncpu"),
                        sym("i64"),
                        [sym("if"), [sym("<="), sym("ncpu0"), 0], [sym("call"), "rt_w2p_count_online_cpus"], sym("ncpu0")]
                    ],
                    [sym("base"), sym("i64"), [sym("call"), "rt_w2p_pool_cap_of", sym("ncpu")]],
                    [sym("env_tot"), sym("i64"), [sym("call"), "rt_w2p_env_max_workers"]]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("env_tot"), 1],
                    [
                        sym("let"),
                        [[sym("ecap"), sym("i64"), [sym("-"), sym("env_tot"), 1]]],
                        [sym("ret"), [sym("if"), [sym("<"), sym("ecap"), sym("base")], sym("ecap"), sym("base")]]
                    ]
                ],
                [sym("ret"), sym("base")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_nursery_sz",
            None,
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("semi"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]],
                    [sym("wsz"), sym("i64"), [sym("if"), [sym("u>"), sym("semi"), 16777216], 16777216, sym("semi")]]
                ],
                [sym("if"), [sym("u<"), sym("semi"), 16777216], [sym("ret"), sym("wsz"), 34]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0],
                            0
                        ],
                        [sym("!="), [sym("call"), "rt_w1s_rlim_ge2", -1], 0]
                    ],
                    [sym("ret"), sym("wsz"), 16418]
                ],
                [sym("ret"), sym("wsz"), 34]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_alloc_scratch",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sc"), sym("i64"), [sym("call"), "rt_perm_alloc", 2688]]],
                [sym("if"), [sym("=="), sym("sc"), 0], [sym("ret"), 0]],
                [
                    sym("let-mv"),
                    [[sym("ssz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
                    [sym("call"), "rt_w2p_pool_nursery_sz"],
                    [
                        sym("let*"),
                        [
                            [sym("ssz"), sym("i64"), sym("ssz0")],
                            [sym("mfl"), sym("i64"), sym("mfl0")],
                            [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("ssz"), 3, sym("mfl"), -1, 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]],
                                [sym("!="), sym("mfl"), 34]
                            ],
                            [
                                sym("progn"),
                                [sym("set!"), sym("ssz"), 16777216],
                                [sym("set!"), sym("mfl"), 34],
                                [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0, sym("ssz"), 3, 34, -1, 0]]
                            ]
                        ],
                        [sym("if"), [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("mfl"), 16418],
                            [sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("ssz"), 0]
                        ],
                        [
                            sym("let"),
                            [[sym("os"), sym("i64"), 0], [sym("oe"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("mfl"), 16418],
                                [
                                    sym("let*"),
                                    [
                                        [sym("osz"), sym("i64"), [sym("shl"), sym("ssz"), 1]],
                                        [sym("om"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("osz"), 3, 16418, -1, 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">"), sym("om"), 0], [sym("u<="), sym("om"), -4096]],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("os"), sym("om")],
                                            [sym("set!"), sym("oe"), [sym("+"), sym("om"), sym("osz")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]]],
                                [sym("store"), sym("i64"), sym("sp"), 0, sym("ns")],
                                [sym("store"), sym("i64"), sym("sp"), 8, [sym("+"), sym("ns"), sym("ssz")]],
                                [sym("store"), sym("i64"), sym("sp"), 16, sym("ssz")],
                                [sym("store"), sym("i64"), sym("sp"), 24, sym("os")],
                                [sym("store"), sym("i64"), sym("sp"), 32, sym("oe")],
                                [sym("store"), sym("i64"), sym("sp"), 40, sym("os")],
                                [sym("store"), sym("i64"), sym("sp"), 48, 0],
                                [sym("store"), sym("i64"), sym("sp"), 56, 0],
                                [sym("store"), sym("i64"), sym("sp"), 64, sym("ssz")],
                                [sym("store"), sym("i64"), sym("sp"), 72, [sym("+"), sym("sc"), 80]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2128]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2672]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2680]], 0, 0],
                                [sym("ret"), sym("sc")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 7 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_reset_scratch (1 routine).
# local
def xa_air_rt_w2p_pool_part_07():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_reset_scratch",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("sc"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), sym("sc"), 0], 0],
                    [sym("call-void"), "rt_w2p_sbin_release_all", 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("sc"), 56, 0],
                        [sym("store"), sym("i64"), sym("sc"), 64, 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), sym("sc"), 72], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                        [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")]
                    ]
                ],
                [sym("store"), sym("i64"), sym("sc"), 104, 0],
                [sym("store"), sym("i64"), sym("sc"), 112, 0],
                [sym("store"), sym("i64"), sym("sc"), 120, 0],
                [sym("store"), sym("i64"), sym("sc"), 128, 0],
                [sym("store"), sym("i64"), sym("sc"), 136, 0],
                [sym("store"), sym("i64"), sym("sc"), 144, 0]
            ],
            [
                sym("let"),
                [
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]]
                ],
                [sym("hp-set"), sym("ns")],
                [sym("hl-set"), sym("ne")],
                [sym("tc-store"), sym("old-bump"), sym("os")],
                [sym("tc-store"), sym("remset-count"), 0],
                [sym("tc-store"), sym("arena-depth"), 0],
                [sym("tc-store"), sym("arena-base"), 0],
                [sym("tc-store"), sym("mv-count"), 0],
                [sym("tc-store"), sym("mv-marker"), 0],
                [sym("tc-store"), sym("catch-top"), 0],
                [sym("tc-store"), sym("mv-roots"), 0, [None]],
                [sym("tc-store"), sym("mv-roots"), 1, [None]],
                [sym("tc-store"), sym("mv-roots"), 2, [None]],
                [sym("tc-store"), sym("mv-roots"), 3, [None]],
                [sym("tc-store"), sym("root-stash"), [None]]
            ]
        ]
    ]

# Part 8 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_enter_steal (1 routine).
# local
def xa_air_rt_w2p_pool_part_08():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_enter_steal",
            [[sym("save_buf"), sym("i64")], [sym("is_nest"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("sc"), sym("i64"), 0], [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [sym("=="), sym("is_nest"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("sc0"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        [sym("set!"), sym("sc"), sym("sc0")],
                        [
                            sym("if"),
                            [sym("=="), sym("sc"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("sc"), [sym("call"), "rt_w2p_pool_alloc_scratch"]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sc"), 0],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]],
                                    0,
                                    sym("sc")
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("sc"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640]], 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sc"), 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("sc"), [sym("call"), "rt_w2p_pool_alloc_scratch"]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sc"), 0],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640]], 0, sym("sc")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("sb"), sym("ptr"), [sym("i64->ptr"), sym("save_buf")]]],
                    [sym("store"), sym("i64"), sym("sb"), 0, [sym("hp-get")]],
                    [sym("store"), sym("i64"), sym("sb"), 8, [sym("hl-get")]],
                    [sym("store"), sym("i64"), sym("sb"), 16, [sym("tc-load"), sym("nursery-start")]],
                    [sym("store"), sym("i64"), sym("sb"), 24, [sym("tc-load"), sym("nursery-end")]],
                    [sym("store"), sym("i64"), sym("sb"), 32, [sym("tc-load"), sym("nursery-size")]],
                    [sym("store"), sym("i64"), sym("sb"), 40, [sym("tc-load"), sym("old-start")]],
                    [sym("store"), sym("i64"), sym("sb"), 48, [sym("tc-load"), sym("old-end")]],
                    [sym("store"), sym("i64"), sym("sb"), 56, [sym("tc-load"), sym("old-bump")]],
                    [sym("store"), sym("i64"), sym("sb"), 64, [sym("tc-load"), sym("old-alt-start")]],
                    [sym("store"), sym("i64"), sym("sb"), 72, [sym("tc-load"), sym("old-alt-end")]],
                    [sym("store"), sym("i64"), sym("sb"), 80, [sym("tc-load"), sym("semi-size")]],
                    [sym("store"), sym("i64"), sym("sb"), 88, [sym("tc-load"), sym("remset-buf")]],
                    [sym("store"), sym("i64"), sym("sb"), 96, [sym("tc-load"), sym("remset-count")]],
                    [sym("store"), sym("i64"), sym("sb"), 104, [sym("tc-load"), sym("remset-cap")]],
                    [sym("store"), sym("i64"), sym("sb"), 112, [sym("tc-load"), sym("arena-base")]],
                    [sym("store"), sym("i64"), sym("sb"), 120, [sym("tc-load"), sym("arena-depth")]],
                    [sym("store"), sym("i64"), sym("sb"), 128, [sym("tc-load"), sym("non-main")]],
                    [sym("store"), sym("val"), sym("sb"), 136, [sym("tc-load"), sym("mv-roots"), 0]],
                    [sym("store"), sym("val"), sym("sb"), 144, [sym("tc-load"), sym("mv-roots"), 1]],
                    [sym("store"), sym("val"), sym("sb"), 152, [sym("tc-load"), sym("mv-roots"), 2]],
                    [sym("store"), sym("val"), sym("sb"), 160, [sym("tc-load"), sym("mv-roots"), 3]],
                    [sym("store"), sym("val"), sym("sb"), 168, [sym("tc-load"), sym("root-stash")]],
                    [sym("store"), sym("i64"), sym("sb"), 176, [sym("tc-load"), sym("catch-top")]],
                    [sym("store"), sym("i64"), sym("sb"), 184, [sym("tc-load"), sym("mv-count")]],
                    [sym("store"), sym("i64"), sym("sb"), 192, [sym("tc-load"), sym("mv-marker")]],
                    [sym("store"), sym("i64"), sym("sb"), 200, sym("sc")],
                    [sym("store"), sym("i64"), sym("sb"), 208, [sym("tc-load"), sym("sandbox")]],
                    [sym("store"), sym("i64"), sym("sb"), 216, [sym("tc-load"), sym("sb-stack-limit")]],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        224,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        232,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        240,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        248,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2304,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2312,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2320,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2328,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2336,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2344,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2352,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2360,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("sb"),
                        2368,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792]], 0]
                    ],
                    [sym("store"), sym("i64"), sym("sb"), 2376, sym("is_nest")],
                    [sym("store"), sym("i64"), sym("sb"), 2384, [sym("tc-load"), sym("arena-epoch")]],
                    [
                        sym("let"),
                        [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                        [
                            sym("if"),
                            [sym(">"), sym("ad"), 0],
                            [
                                sym("let"),
                                [[sym("cad"), sym("i64"), [sym("if"), [sym(">"), sym("ad"), 64], 64, sym("ad")]]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("save_buf"), 256]],
                                    [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                                    [sym("shl"), sym("cad"), 5]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("cad"), 1],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("save_buf"), 2392]],
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                                        [sym("shl"), sym("cad"), 3]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("scp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]]],
                        [sym("hp-set"), [sym("load"), sym("i64"), sym("scp"), 0]],
                        [sym("hl-set"), [sym("load"), sym("i64"), sym("scp"), 8]],
                        [sym("tc-store"), sym("nursery-start"), [sym("load"), sym("i64"), sym("scp"), 0]],
                        [sym("tc-store"), sym("nursery-end"), [sym("load"), sym("i64"), sym("scp"), 8]],
                        [sym("tc-store"), sym("nursery-size"), [sym("load"), sym("i64"), sym("scp"), 16]],
                        [sym("tc-store"), sym("old-start"), [sym("load"), sym("i64"), sym("scp"), 24]],
                        [sym("tc-store"), sym("old-end"), [sym("load"), sym("i64"), sym("scp"), 32]],
                        [sym("tc-store"), sym("old-bump"), [sym("load"), sym("i64"), sym("scp"), 40]],
                        [sym("tc-store"), sym("old-alt-start"), 0],
                        [sym("tc-store"), sym("old-alt-end"), 0],
                        [sym("tc-store"), sym("remset-buf"), [sym("load"), sym("i64"), sym("scp"), 48]],
                        [sym("tc-store"), sym("remset-count"), 0],
                        [sym("tc-store"), sym("remset-cap"), [sym("load"), sym("i64"), sym("scp"), 56]],
                        [sym("tc-store"), sym("semi-size"), [sym("load"), sym("i64"), sym("scp"), 64]],
                        [sym("tc-store"), sym("arena-base"), 0],
                        [sym("tc-store"), sym("arena-depth"), 0],
                        [sym("tc-store"), sym("arena-epoch"), 0],
                        [sym("tc-store"), sym("non-main"), 2],
                        [sym("tc-store"), sym("sandbox"), 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0, sym("save_buf")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69752]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69760]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69768]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69776]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69784]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69792]], 0, 0],
                        [sym("tc-store"), sym("catch-top"), 0],
                        [sym("tc-store"), sym("mv-count"), 0],
                        [sym("tc-store"), sym("mv-marker"), 0],
                        [sym("tc-store"), sym("mv-roots"), 0, [None]],
                        [sym("tc-store"), sym("mv-roots"), 1, [None]],
                        [sym("tc-store"), sym("mv-roots"), 2, [None]],
                        [sym("tc-store"), sym("mv-roots"), 3, [None]],
                        [sym("tc-store"), sym("root-stash"), [None]]
                    ]
                ]
            ]
        ]
    ]

# Part 9 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_exit_steal .. rt_w2p_pool_dec_out (3 routines).
# local
def xa_air_rt_w2p_pool_part_09():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_exit_steal",
            [[sym("save_buf"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sb"), sym("ptr"), [sym("i64->ptr"), sym("save_buf")]],
                    [sym("sc"), sym("i64"), [sym("load"), sym("i64"), sym("sb"), 200]],
                    [sym("scp"), sym("ptr"), [sym("i64->ptr"), sym("sc")]],
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]], 0], 0],
                    [sym("call-void"), "rt_w2p_sbin_release_all", 1],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712]], 0, 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]], 0], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                        [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                        [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")]
                    ]
                ],
                [sym("store"), sym("i64"), sym("scp"), 0, [sym("tc-load"), sym("nursery-start")]],
                [sym("store"), sym("i64"), sym("scp"), 8, [sym("tc-load"), sym("nursery-end")]],
                [sym("store"), sym("i64"), sym("scp"), 16, [sym("tc-load"), sym("nursery-size")]],
                [sym("store"), sym("i64"), sym("scp"), 24, [sym("tc-load"), sym("old-start")]],
                [sym("store"), sym("i64"), sym("scp"), 32, [sym("tc-load"), sym("old-end")]],
                [sym("store"), sym("i64"), sym("scp"), 40, [sym("tc-load"), sym("old-start")]],
                [sym("store"), sym("i64"), sym("scp"), 48, [sym("tc-load"), sym("remset-buf")]],
                [sym("store"), sym("i64"), sym("scp"), 56, [sym("tc-load"), sym("remset-cap")]],
                [sym("store"), sym("i64"), sym("scp"), 64, [sym("tc-load"), sym("semi-size")]],
                [
                    sym("let"),
                    [
                        [sym("sa"), sym("i64"), [sym("tc-load"), sym("old-alt-start")]],
                        [sym("se"), sym("i64"), [sym("tc-load"), sym("old-alt-end")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("sa"), 0],
                            [sym("u>"), sym("se"), sym("sa")],
                            [sym("!="), sym("sa"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("!="), sym("sa"), [sym("tc-load"), sym("old-start")]]
                        ],
                        [sym("sys-void"), sym("munmap"), sym("sa"), [sym("-"), sym("se"), sym("sa")]]
                    ]
                ],
                [sym("hp-set"), [sym("load"), sym("i64"), sym("sb"), 0]],
                [sym("hl-set"), [sym("load"), sym("i64"), sym("sb"), 8]],
                [sym("tc-store"), sym("nursery-start"), [sym("load"), sym("i64"), sym("sb"), 16]],
                [sym("tc-store"), sym("nursery-end"), [sym("load"), sym("i64"), sym("sb"), 24]],
                [sym("tc-store"), sym("nursery-size"), [sym("load"), sym("i64"), sym("sb"), 32]],
                [sym("tc-store"), sym("old-start"), [sym("load"), sym("i64"), sym("sb"), 40]],
                [sym("tc-store"), sym("old-end"), [sym("load"), sym("i64"), sym("sb"), 48]],
                [sym("tc-store"), sym("old-bump"), [sym("load"), sym("i64"), sym("sb"), 56]],
                [sym("tc-store"), sym("old-alt-start"), [sym("load"), sym("i64"), sym("sb"), 64]],
                [sym("tc-store"), sym("old-alt-end"), [sym("load"), sym("i64"), sym("sb"), 72]],
                [sym("tc-store"), sym("semi-size"), [sym("load"), sym("i64"), sym("sb"), 80]],
                [sym("tc-store"), sym("remset-buf"), [sym("load"), sym("i64"), sym("sb"), 88]],
                [sym("tc-store"), sym("remset-count"), [sym("load"), sym("i64"), sym("sb"), 96]],
                [sym("tc-store"), sym("remset-cap"), [sym("load"), sym("i64"), sym("sb"), 104]],
                [sym("tc-store"), sym("arena-base"), [sym("load"), sym("i64"), sym("sb"), 112]],
                [sym("tc-store"), sym("arena-epoch"), [sym("load"), sym("i64"), sym("sb"), 2384]],
                [
                    sym("let"),
                    [[sym("ad"), sym("i64"), [sym("load"), sym("i64"), sym("sb"), 120]]],
                    [sym("tc-store"), sym("arena-depth"), sym("ad")],
                    [
                        sym("if"),
                        [sym(">"), sym("ad"), 0],
                        [
                            sym("let"),
                            [[sym("cad"), sym("i64"), [sym("if"), [sym(">"), sym("ad"), 64], 64, sym("ad")]]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                                [sym("i64->ptr"), [sym("+"), sym("save_buf"), 256]],
                                [sym("shl"), sym("cad"), 5]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("cad"), 1],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                                    [sym("i64->ptr"), [sym("+"), sym("save_buf"), 2392]],
                                    [sym("shl"), sym("cad"), 3]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("tc-store"), sym("non-main"), [sym("load"), sym("i64"), sym("sb"), 128]],
                [sym("tc-store"), sym("mv-roots"), 0, [sym("load"), sym("val"), sym("sb"), 136]],
                [sym("tc-store"), sym("mv-roots"), 1, [sym("load"), sym("val"), sym("sb"), 144]],
                [sym("tc-store"), sym("mv-roots"), 2, [sym("load"), sym("val"), sym("sb"), 152]],
                [sym("tc-store"), sym("mv-roots"), 3, [sym("load"), sym("val"), sym("sb"), 160]],
                [sym("tc-store"), sym("root-stash"), [sym("load"), sym("val"), sym("sb"), 168]],
                [sym("tc-store"), sym("catch-top"), [sym("load"), sym("i64"), sym("sb"), 176]],
                [sym("tc-store"), sym("mv-count"), [sym("load"), sym("i64"), sym("sb"), 184]],
                [sym("tc-store"), sym("mv-marker"), [sym("load"), sym("i64"), sym("sb"), 192]],
                [sym("tc-store"), sym("sandbox"), [sym("load"), sym("i64"), sym("sb"), 208]],
                [sym("tc-store"), sym("sb-stack-limit"), [sym("load"), sym("i64"), sym("sb"), 216]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 224]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 432]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 232]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69648]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 240]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 248]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69704]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2304]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69712]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2312]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69720]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2320]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69752]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2328]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69760]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2336]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69768]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2344]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69776]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2352]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69784]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2360]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69792]],
                    0,
                    [sym("load"), sym("i64"), sym("sb"), 2368]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_enc_out",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), [sym("and"), sym("w"), 7], 0], [sym("=="), sym("w"), 7]],
                    [sym("ret"), sym("w")]
                ],
                [
                    sym("let-mv"),
                    [[sym("m"), sym("i64")], [sym("st"), sym("i64")]],
                    [sym("call"), "rt_w2p_xfer_pack", sym("v")],
                    [sym("if"), [sym("=="), sym("m"), 0], [sym("call-void"), "rt_w2p_xfer_raise", sym("st")]],
                    [sym("ret"), [sym("or"), sym("m"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_dec_out",
            [[sym("enc"), sym("i64")], [sym("keep"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("or"), [sym("=="), [sym("and"), sym("enc"), 7], 0], [sym("=="), sym("enc"), 7]],
                [sym("ret"), [sym("i64->val"), sym("enc")]]
            ],
            [
                sym("let*"),
                [
                    [sym("msg"), sym("i64"), [sym("and"), sym("enc"), -8]],
                    [sym("v"), sym("val"), [sym("call"), "rt_w2p_xfer_unpack", sym("msg")]]
                ],
                [sym("if"), [sym("=="), sym("keep"), 0], [sym("call-void"), "rt_w2p_msg_free", sym("msg")]],
                [sym("ret"), sym("v")]
            ]
        ]
    ]

# Part 10 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_check_traps .. rt_w2p_is_ok_sym (5 routines).
# local
def xa_air_rt_w2p_pool_part_10():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_check_traps",
            [
                [sym("out_arr"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("free_job"), sym("i64")],
                [sym("job"), sym("i64")],
                [sym("lock_addr"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("found"), sym("i64"), -1]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [
                            [
                                sym("e"),
                                sym("i64"),
                                [
                                    sym("load-acq"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("out_arr"), [sym("shl"), sym("i"), 3]]],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("e"), 7], 3],
                            [sym("progn"), [sym("set!"), sym("found"), sym("i")], [sym("break")]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("if"), [sym("<"), sym("found"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [
                            sym("err_enc"),
                            sym("i64"),
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_arr")], sym("found"), 8, 0]
                        ],
                        [sym("j"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("n")],
                        [
                            sym("if"),
                            [sym("!="), sym("j"), sym("found")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("e"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("out_arr")], sym("j"), 8, 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), [sym("and"), sym("e"), 7], 1], [sym("=="), [sym("and"), sym("e"), 7], 3]],
                                    [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("free_job"), 0],
                        [
                            sym("sys-void"),
                            sym("munmap"),
                            sym("job"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("lock_addr"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_tc_lock_clr", 12],
                            [sym("call-void"), "rt_spin_unlock", sym("lock_addr")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0, sym("err_enc")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672]], 0, sym("one")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680]], 0, 1],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688]], 0, 0]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("err_enc"), 0]],
                            [sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]],
                            [
                                sym("emsg"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7], 2],
                                    sym("err_msg"),
                                    [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                                ]
                            ],
                            [sym("av"), sym("ptr"), [sym("alloca"), 8]]
                        ],
                        [sym("store"), sym("val"), sym("av"), 0, sym("emsg")],
                        [sym("call-void"), "rt_b_error", 1, sym("av")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pfold_take_err",
            [
                [sym("res_arr"), sym("i64")],
                [sym("errj"), sym("i64")],
                [sym("nchunks"), sym("i64")],
                [sym("mbytes"), sym("i64")],
                [sym("job"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("err_enc"),
                        sym("i64"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("errj"), 8, 0]
                    ],
                    [sym("j"), sym("i64"), [sym("+"), sym("errj"), 1]]
                ],
                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("errj"), 8, 0, 0],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("nchunks")],
                    [
                        sym("let"),
                        [
                            [
                                sym("e"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("j"), 8, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), [sym("and"), sym("e"), 7], 1], [sym("=="), [sym("and"), sym("e"), 7], 3]],
                            [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8]]
                        ],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("j"), 8, 0, 0]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mbytes"), 0],
                    [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                ],
                [
                    sym("let"),
                    [
                        [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0, sym("err_enc")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672]], 0, sym("one")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680]], 0, 1],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688]], 0, 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("err_enc"), 0]],
                        [sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]]
                    ],
                    [sym("ret"), sym("err_msg")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_rec_clear",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688]], 0, 0],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_prep_job",
            [[sym("kind"), sym("i64")], [sym("n"), sym("i64")], [sym("lock_to_unlk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("j"), sym("i64"), 0],
                    [sym("in_a"), sym("i64"), 0],
                    [sym("out_a"), sym("i64"), 0],
                    [sym("mbytes"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("<="), sym("n"), 126],
                    [
                        sym("progn"),
                        [sym("set!"), sym("j"), [sym("sym-addr"), "rt_pool_l0_inline_job"]],
                        [sym("set!"), sym("in_a"), [sym("+"), sym("j"), 64]],
                        [sym("set!"), sym("out_a"), [sym("+"), sym("j"), 1088]]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("u>"), sym("n"), 1048576],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("lock_to_unlk"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                        [sym("call-void"), "rt_spin_unlock", sym("lock_to_unlk")]
                                    ]
                                ],
                                [sym("call-void"), "rt_prim_oob"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("set!"), sym("mbytes"), [sym("and"), [sym("+"), [sym("shl"), sym("n"), 4], 4159], -4096]],
                        [sym("set!"), sym("j"), [sym("sys"), sym("mmap"), 0, sym("mbytes"), 3, 34, -1, 0]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("j"), 0], [sym("u>"), sym("j"), -4096]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("lock_to_unlk"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                        [sym("call-void"), "rt_spin_unlock", sym("lock_to_unlk")]
                                    ]
                                ],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("set!"), sym("in_a"), [sym("+"), sym("j"), 64]],
                        [sym("set!"), sym("out_a"), [sym("+"), sym("in_a"), [sym("shl"), sym("n"), 3]]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("j")]]],
                    [sym("store"), sym("i64"), sym("jp"), 0, sym("kind")],
                    [sym("store"), sym("i64"), sym("jp"), 8, sym("n")],
                    [sym("store"), sym("i64"), sym("jp"), 16, 0],
                    [sym("store"), sym("i64"), sym("jp"), 24, 0],
                    [sym("store"), sym("i64"), sym("jp"), 32, sym("in_a")],
                    [sym("store"), sym("i64"), sym("jp"), 40, sym("out_a")],
                    [sym("store"), sym("i64"), sym("jp"), 48, sym("mbytes")],
                    [sym("store"), sym("val"), sym("jp"), 56, [None]],
                    [
                        sym("memset"),
                        [sym("i64->ptr"), sym("out_a")],
                        [sym("trunc"), sym("i8"), 0],
                        [sym("shl"), sym("n"), 3]
                    ],
                    [sym("ret"), sym("j")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_enc_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [
                        sym("is_err"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 48]], 3]
                    ],
                    [sym("enc_box"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56]],
                    [sym("enc"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("is_err"), 0],
                    [sym("set!"), sym("enc"), [sym("call"), "rt_w2p_pool_enc_out", sym("payload")]],
                    [
                        sym("let-mv"),
                        [[sym("e"), sym("i64")], [sym("eok"), sym("i64")]],
                        [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), 1],
                        [sym("set!"), sym("enc"), sym("e")]
                    ]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("enc_box")], 5]],
                    16,
                    sym("enc")
                ],
                [sym("ret"), [sym("true")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_is_ok_sym",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 3], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("sn"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 3]], 8]],
                        [sym("sw"), sym("i64"), [sym("val->i64"), sym("sn")]]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("sw"), 7], 2], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 2]]]],
                        [sym("if"), [sym("!="), [sym("load"), sym("i64"), sym("sp"), 8], 2], [sym("ret"), 0]],
                        [
                            sym("ret"),
                            [
                                sym("select"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("sp"), 16]], 27503],
                                1,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 11 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_try_enc_opt .. rt_w2p_fut_build_clo (5 routines).
# local
def xa_air_rt_w2p_pool_part_11():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_try_enc_opt",
            [[sym("payload"), sym("val")], [sym("is_err"), sym("i64")], [sym("allow_small"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [
                sym("if"),
                [sym("=="), sym("is_err"), 0],
                [
                    sym("let"),
                    [[sym("pw"), sym("i64"), [sym("val->i64"), sym("payload")]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), [sym("and"), sym("pw"), 7], 0], [sym("=="), sym("pw"), 7]],
                        [sym("ret"), sym("pw"), 1]
                    ]
                ]
            ],
            [
                sym("let-mv"),
                [[sym("msg"), sym("i64")], [sym("st"), sym("i64")]],
                [sym("call"), "rt_w2p_xfer_pack_opt", sym("payload"), sym("allow_small")],
                [
                    sym("if"),
                    [sym("!="), sym("msg"), 0],
                    [sym("ret"), [sym("or"), sym("msg"), [sym("if"), [sym("=="), sym("is_err"), 0], 1, 3]], 1]
                ],
                [sym("if"), [sym("=="), sym("st"), 2], [sym("ret"), 3, 0]],
                [
                    sym("let"),
                    [[sym("why"), sym("val"), [sym("call"), "rt_w2p_xfer_fail_msg", sym("st")]]],
                    [
                        sym("let-mv"),
                        [[sym("fmsg"), sym("i64")], [sym("fst"), sym("i64")]],
                        [sym("call"), "rt_w2p_xfer_pack_opt", sym("why"), sym("allow_small")],
                        [sym("ret"), [sym("or"), sym("fmsg"), 3], 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_try_enc",
            [[sym("payload"), sym("val")], [sym("is_err"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("tailcall"), "rt_w2p_pool_try_enc_opt", sym("payload"), sym("is_err"), 0]
        ],
        [
            sym("routine"),
            "rt_pool_exec_task",
            [[sym("job"), sym("i64")], [sym("idx"), sym("i64")]],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("jp"), sym("ptr"), [sym("i64->ptr"), sym("job")]],
                    [sym("kind"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 0]],
                    [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), sym("jp"), 32]],
                    [sym("wclo"), sym("val"), [None]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 5],
                    [
                        sym("let"),
                        [
                            [
                                sym("msg"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("msg"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("dst"),
                                        sym("i64"),
                                        [
                                            sym("loadx"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("load"), sym("i64"), sym("jp"), 40]],
                                            sym("idx"),
                                            8,
                                            0
                                        ]
                                    ],
                                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32]]
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("msg"), 48]],
                                    sym("n")
                                ],
                                [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("kind"), 0],
                    [
                        sym("let"),
                        [
                            [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56]],
                            [
                                sym("el"),
                                sym("val"),
                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8, 0]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("wclo"),
                            [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_apply1_entry"], 0, 2, [None]]
                        ],
                        [
                            sym("store"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                            40,
                            sym("fn")
                        ],
                        [
                            sym("store"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                            48,
                            sym("el")
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("kind"), 1],
                        [
                            sym("set!"),
                            sym("wclo"),
                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8, 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("kind"), 3],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("bounds"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8, 0]
                                    ],
                                    [sym("lo"), sym("i64"), [sym("shr"), sym("bounds"), 32]],
                                    [sym("hi"), sym("i64"), [sym("and"), sym("bounds"), 4294967295]],
                                    [sym("fn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56]],
                                    [sym("vv"), sym("val"), [sym("load"), sym("val"), sym("jp"), 24]]
                                ],
                                [
                                    sym("set!"),
                                    sym("wclo"),
                                    [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pmap_chunk_entry"], 0, 4, [None]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    40,
                                    sym("fn")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    48,
                                    sym("vv")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    56,
                                    [sym("fix-word"), [sym("shl"), sym("lo"), 3]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    64,
                                    [sym("fix-word"), [sym("shl"), sym("hi"), 3]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("bounds"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("idx"), 8, 0]
                                    ],
                                    [sym("lo"), sym("i64"), [sym("shr"), sym("bounds"), 32]],
                                    [sym("hi"), sym("i64"), [sym("and"), sym("bounds"), 4294967295]],
                                    [sym("mfn"), sym("val"), [sym("load"), sym("val"), sym("jp"), 56]],
                                    [sym("ctxp"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("jp"), 24]]],
                                    [sym("xs"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 0]],
                                    [sym("comb"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 8]],
                                    [sym("init_v"), sym("val"), [sym("load"), sym("val"), sym("ctxp"), 16]]
                                ],
                                [
                                    sym("set!"),
                                    sym("wclo"),
                                    [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pfold_chunk_entry"], 0, 6, [None]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    40,
                                    sym("mfn")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    48,
                                    sym("comb")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    56,
                                    sym("init_v")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    64,
                                    sym("xs")
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    72,
                                    [sym("fix-word"), [sym("shl"), sym("lo"), 3]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    80,
                                    [sym("fix-word"), [sym("shl"), sym("hi"), 3]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("wclo")]],
                        [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]]],
                        [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16]],
                        [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24]],
                        [
                            sym("is_err"),
                            sym("i64"),
                            [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0], 0, 1]
                        ],
                        [sym("pw"), sym("i64"), [sym("val->i64"), sym("payload")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("is_err"), 0],
                            [sym("or"), [sym("=="), [sym("and"), sym("pw"), 7], 0], [sym("=="), sym("pw"), 7]]
                        ],
                        [
                            sym("let"),
                            [[sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]]],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("out_a"), [sym("shl"), sym("idx"), 3]]],
                                0,
                                sym("pw")
                            ],
                            [sym("call-void"), "rt_w2p_pool_reset_scratch"]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
                            [sym("call"), "rt_w2p_pool_try_enc_opt", sym("payload"), sym("is_err"), 1],
                            [
                                sym("let"),
                                [[sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]]],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("out_a"), [sym("shl"), sym("idx"), 3]]],
                                    0,
                                    sym("enc")
                                ]
                            ],
                            [sym("call-void"), "rt_w2p_pool_reset_scratch"]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_fut_release_blk",
            [[sym("blk"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("blk"), 2], [sym("ret")]],
            [
                sym("let"),
                [
                    [
                        sym("old"),
                        sym("i64"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 56]], 0, -1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("old"), 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("enc"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 40]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), [sym("and"), sym("enc"), 7], 0], [sym("!="), sym("enc"), 7]],
                            [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("enc"), -8]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("blk")],
                            8,
                            [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16, 0],
                        [sym("call-void"), "rt_w2p_msg_free", sym("blk")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_fut_build_clo",
            [[sym("blk"), sym("i64")], [sym("clear_env_first"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                    [
                        sym("env_msg"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("clear_env_first"), 0],
                            [sym("xchg"), sym("i64"), sym("bp"), 32, 0],
                            [sym("load"), sym("i64"), sym("bp"), 32]
                        ]
                    ],
                    [sym("env_lst"), sym("val"), [None]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("env_msg"), 0],
                    [
                        sym("let"),
                        [[sym("ev"), sym("val"), [sym("call"), "rt_w2p_xfer_unpack", sym("env_msg")]]],
                        [
                            sym("if"),
                            [sym("=="), sym("clear_env_first"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32, 0]
                        ],
                        [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")],
                        [sym("set!"), sym("env_lst"), sym("ev")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bp2"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                        [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 8]],
                        [sym("ar"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 16]],
                        [sym("nenv"), sym("i64"), [sym("load"), sym("i64"), sym("bp2"), 24]],
                        [
                            sym("sv"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("val->i64"), sym("env_lst")], 7], 1],
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env_lst")], 1]], 8],
                                [None]
                            ]
                        ],
                        [
                            sym("clo"),
                            sym("val"),
                            [sym("call"), "rt_alloc_clo", sym("fn_p"), sym("ar"), sym("nenv"), sym("sv")]
                        ],
                        [
                            sym("cur"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), [sym("val->i64"), sym("env_lst")], 7], 1],
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("env_lst")], 1]], 16],
                                [None]
                            ]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("nenv")],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ev"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ],
                                    [
                                        sym("nx"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                    ]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("clo")], 4], [sym("+"), 40, [sym("*"), sym("i"), 8]]],
                                    [sym("val->i64"), sym("ev")]
                                ],
                                [sym("set!"), sym("cur"), sym("nx")]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), sym("clo")]
                ]
            ]
        ]
    ]

# Part 12 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_run_entry .. rt_w2p_exec_future_inline_try (3 routines).
# local
def xa_air_rt_w2p_pool_part_12():
    return [
        [
            sym("routine"),
            "rt_w2p_fut_run_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [
                        sym("blk"),
                        sym("i64"),
                        [
                            sym("val->i64"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]], 40]
                        ]
                    ],
                    [sym("clo"), sym("val"), [sym("call"), "rt_w2p_fut_build_clo", sym("blk"), 0]]
                ],
                [sym("ret"), [sym("call-rt"), "rt_call_clo", sym("clo"), 0, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_pool_exec_future",
            [[sym("blk"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [
                        sym("wclo"),
                        sym("val"),
                        [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_fut_run_entry"], 0, 1, [None]]
                    ]
                ],
                [
                    sym("store"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                    40,
                    [sym("i64->val"), sym("blk")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("res"), sym("val"), [sym("call"), "rt_w2p_try_fresh_arena", sym("wclo")]],
                        [sym("left"), sym("i64"), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32, 0]]
                    ],
                    [sym("if"), [sym("!="), sym("left"), 0], [sym("call-void"), "rt_w2p_msg_free", sym("left")]],
                    [
                        sym("let*"),
                        [
                            [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]]],
                            [sym("tag"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16]],
                            [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24]],
                            [
                                sym("is_err"),
                                sym("i64"),
                                [sym("if"), [sym("!="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0], 0, 1]
                            ]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
                            [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), sym("is_err")],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("is_err"), 0], [sym("!="), sym("eok"), 0]],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("enc")],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 2],
                                    [sym("sys-void"), sym("futex"), sym("blk"), 129, 2147483647, 0, 0, 0],
                                    [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                                    [sym("ret"), sym("payload")]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("enc")],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 3],
                                    [sym("sys-void"), sym("futex"), sym("blk"), 129, 2147483647, 0, 0, 0],
                                    [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                                    [sym("ret"), sym("payload")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_exec_future_inline_try",
            [[sym("blk"), sym("i64")], [sym("prev_blk"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("clo"), sym("val"), [sym("call"), "rt_w2p_fut_build_clo", sym("blk"), 0]],
                    [sym("payload"), sym("val"), [sym("call"), "rt_call_clo_task", sym("clo"), 0, 0]]
                ],
                [
                    sym("let-mv"),
                    [[sym("enc"), sym("i64")], [sym("eok"), sym("i64")]],
                    [sym("call"), "rt_w2p_pool_try_enc", sym("payload"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69696]],
                        0,
                        sym("prev_blk")
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 72, 0],
                    [
                        sym("if"),
                        [sym("!="), sym("eok"), 0],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("enc")],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 2],
                            [sym("sys-void"), sym("futex"), sym("blk"), 129, 2147483647, 0, 0, 0],
                            [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                            [sym("ret"), sym("payload")]
                        ],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("enc")],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 3],
                            [sym("sys-void"), sym("futex"), sym("blk"), 129, 2147483647, 0, 0, 0],
                            [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")],
                            [sym("ret"), sym("payload")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 13 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_pool_worker_entry (1 routine).
# local
def xa_air_rt_w2p_pool_part_13():
    return [
        [
            sym("routine"),
            "rt_pool_worker_entry",
            [[sym("arg"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("l0_gen_seen"), sym("i64"), 0],
                    [
                        sym("trim_gen"),
                        sym("i64"),
                        [sym("if"), [sym("!="), [sym("tc-load"), sym("old-start")], 0], 0, -1]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("impl"),
                        [sym("static"), [sym("progn")]],
                        [
                            sym("linux"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ],
                        [
                            sym("android"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ],
                        [
                            sym("apple"),
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                                    0
                                ],
                                [sym("break")]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("l0_gen"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0]
                            ],
                            [sym("did_work"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("l0_gen"), sym("l0_gen_seen")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("j0"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0]
                                    ]
                                ],
                                [sym("set!"), sym("l0_gen_seen"), sym("l0_gen")],
                                [
                                    sym("if"),
                                    [sym("!="), sym("j0"), 0],
                                    [
                                        sym("let"),
                                        [[sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j0")], 8]]],
                                        [
                                            sym("while"),
                                            [sym("=="), 1, 1],
                                            [
                                                sym("let"),
                                                [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j0")], 16, 1]]],
                                                [sym("if"), [sym("u>="), sym("idx"), sym("jn")], [sym("break")]],
                                                [sym("call-void"), "rt_pool_exec_task", sym("j0"), sym("idx")],
                                                [sym("set!"), sym("did_work"), 1]
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]],
                                                [sym("prev"), sym("i64"), [sym("xadd"), sym("i64"), sym("done_p"), 0, 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u>="),
                                                    [sym("+"), sym("prev"), 1],
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                                ],
                                                [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 129, 2147483647, 0, 0, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("j1"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("j1"), 0],
                                [
                                    sym("progn"),
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0, 1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("j1b"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("j1b"), 0],
                                            [
                                                sym("let"),
                                                [[sym("jn1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("j1b")], 8]]],
                                                [
                                                    sym("while"),
                                                    [sym("=="), 1, 1],
                                                    [
                                                        sym("let"),
                                                        [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j1b")], 16, 1]]],
                                                        [sym("if"), [sym("u>="), sym("idx"), sym("jn1")], [sym("break")]],
                                                        [sym("call-void"), "rt_pool_exec_task", sym("j1b"), sym("idx")],
                                                        [sym("set!"), sym("did_work"), 1],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [
                                                                    sym("p1"),
                                                                    sym("i64"),
                                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0, 1]
                                                                ]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("u>="), [sym("+"), sym("p1"), 1], sym("jn1")],
                                                                [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 129, 2147483647, 0, 0, 0]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hp"),
                                                sym("i64"),
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0, -1]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("hp"), 1],
                                            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_helpers"], 129, 2147483647, 0, 0, 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ring"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ring"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hd"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0]
                                        ],
                                        [
                                            sym("tl"),
                                            sym("i64"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hd"), sym("tl")],
                                        [
                                            sym("let"),
                                            [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]], [sym("blk"), sym("i64"), 0]],
                                            [sym("call-void"), "rt_spin_lock", sym("flk")],
                                            [sym("call-void"), "rt_w2p_tc_lock_set", 32],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hd2"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0]
                                                    ],
                                                    [
                                                        sym("tl2"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hd2"), sym("tl2")],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("set!"),
                                                            sym("blk"),
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ring")], [sym("and"), sym("hd2"), 255], 8, 0]
                                                        ],
                                                        [
                                                            sym("store-rel"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]],
                                                            0,
                                                            [sym("+"), sym("hd2"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                                            [sym("call-void"), "rt_spin_unlock", sym("flk")],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("blk"), 0],
                                                [
                                                    sym("let-mv"),
                                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 0, 1],
                                                    [
                                                        sym("if"),
                                                        sym("ok"),
                                                        [
                                                            sym("progn"),
                                                            [sym("call"), "rt_pool_exec_future", sym("blk")],
                                                            [sym("call-void"), "rt_w2p_pool_reset_scratch"],
                                                            [sym("set!"), sym("did_work"), 1]
                                                        ],
                                                        [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")]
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
                            [sym("=="), sym("did_work"), 0],
                            [
                                sym("let"),
                                [[sym("sp"), sym("i64"), 0], [sym("got_w"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("sp"), 256],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0],
                                            sym("l0_gen_seen")
                                        ],
                                        [sym("progn"), [sym("set!"), sym("got_w"), 1], [sym("break")]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0],
                                            0
                                        ],
                                        [sym("progn"), [sym("set!"), sym("got_w"), 1], [sym("break")]]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r2"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("r2"), 0],
                                                [
                                                    sym("!="),
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0],
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0]
                                                ]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("got_w"), 1], [sym("break")]]
                                        ]
                                    ],
                                    [sym("spin-hint")],
                                    [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("got_w"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("ws2"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [
                                                    sym("=="),
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0],
                                                    sym("l0_gen_seen")
                                                ],
                                                [
                                                    sym("=="),
                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0],
                                                    0
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("r3"),
                                                        sym("i64"),
                                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("r3"), 0],
                                                        [
                                                            sym("=="),
                                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0],
                                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0]
                                                        ]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("trim_gen"),
                                                        [sym("call"), "rt_w2p_pool_park", sym("ws2"), sym("trim_gen"), sym("l0_gen_seen")]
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
                [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), [sym("tc-load"), sym("base")], 69952]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_park",
            [[sym("ws2"), sym("i64")], [sym("trim_gen"), sym("i64")], [sym("gen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("and"), [sym(">="), sym("trim_gen"), 0], [sym("!="), sym("trim_gen"), sym("gen")]],
                [
                    sym("progn"),
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_w2p_pool_park_grace", sym("ws2")], 0],
                        [sym("ret"), [sym("call"), "rt_w2p_pool_park_trim", sym("trim_gen"), sym("gen")]]
                    ],
                    [sym("ret"), sym("trim_gen")]
                ]
            ],
            [
                sym("impl"),
                [
                    sym("static"),
                    [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128, sym("ws2"), 0, 0, 0]
                ],
                [
                    sym("linux"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                            0
                        ],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128, sym("ws2"), 0, 0, 0]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                            0
                        ],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128, sym("ws2"), 0, 0, 0]
                    ]
                ],
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0],
                            0
                        ],
                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128, sym("ws2"), 0, 0, 0]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 128, sym("ws2"), 0, 0, 0]
                ]
            ],
            [sym("ret"), sym("trim_gen")]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_park_grace",
            [[sym("ws"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [
                        sym("let"),
                        [[sym("ts"), sym("ptr"), [sym("alloca"), 16]]],
                        [sym("store"), sym("i64"), sym("ts"), 0, 0],
                        [sym("store"), sym("i64"), sym("ts"), 8, 50000000],
                        [
                            sym("ret"),
                            [
                                sym("select"),
                                [
                                    sym("=="),
                                    [
                                        sym("sys"),
                                        sym("futex"),
                                        [sym("sym-addr"), "rt_pool_wake_seq"],
                                        128,
                                        sym("ws"),
                                        [sym("ptr->i64"), sym("ts")],
                                        0,
                                        0
                                    ],
                                    -110
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), 1]]
            ]
        ]
    ]

# Part 14 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_init_abort (1 routine).
# local
def xa_air_rt_w2p_pool_part_14():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_init_abort",
            [[sym("spawned"), sym("i64")], [sym("plk"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                0,
                sym("spawned")
            ],
            [
                sym("if"),
                [sym(">"), sym("spawned"), 0],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
                    0,
                    [sym("or"), 1, [sym("shl"), sym("spawned"), 8]]
                ]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("plk")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]]
        ]
    ]

# Piece 1 of rt_pool_ensure_init: worker slot allocation and TC setup loop.
# local
def xa_air_rt_w2p_pool_init_piece_1():
    return [
        sym("let*"),
        [
            [sym("cap"), sym("i64"), [sym("call"), "rt_w2p_pool_worker_count"]],
            [sym("nw"), sym("i64"), [sym("if"), [sym(">"), sym("cap"), 7], 7, sym("cap")]],
            [
                sym("nid"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0]
            ],
            [sym("descs"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 280]]],
            [sym("i"), sym("i64"), 0]
        ],
        [
            sym("if"),
            [sym("<="), sym("cap"), 0],
            [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0, 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0, 1],
                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                [sym("ret")]
            ]
        ],
        [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
            0,
            sym("nw")
        ],
        [
            sym("while"),
            [sym("<"), sym("i"), sym("nw")],
            [
                sym("let"),
                [[sym("blk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2228224, 3, 34, -1, 0]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("blk"), 0], [sym("u>"), sym("blk"), -4096]],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("i")],
                            [
                                sym("let*"),
                                [
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                    [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                                    [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8]],
                                    [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16]],
                                    [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24]],
                                    [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                    [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("call-void"), "rt_w2p_pool_init_abort", 0, sym("plk")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), [sym("sys"), sym("mprotect"), sym("blk"), 4096, 0], 0],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0]],
                        [sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("i")],
                            [
                                sym("let*"),
                                [
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                    [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                                    [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8]],
                                    [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16]],
                                    [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24]],
                                    [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                    [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("call-void"), "rt_w2p_pool_init_abort", 0, sym("plk")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("wsz"), sym("i64"), sym("wsz0")],
                        [sym("mfl"), sym("i64"), sym("mfl0")],
                        [sym("ns"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("wsz"), 3, sym("mfl"), -1, 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]],
                            [sym("!="), sym("mfl"), 34]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("wsz"), 16777216],
                            [sym("set!"), sym("mfl"), 34],
                            [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0, sym("wsz"), 3, 34, -1, 0]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("ns"), 0], [sym("u>"), sym("ns"), -4096]],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), 0]],
                            [sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                            [
                                sym("while"),
                                [sym("<"), sym("k"), sym("i")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                        [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                                        [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8]],
                                        [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 16]],
                                        [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 24]],
                                        [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 32]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                        [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                    ],
                                    [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                    [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ],
                            [sym("call-void"), "rt_w2p_pool_init_abort", 0, sym("plk")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("mfl"), 16418],
                        [sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("wsz"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("os"), sym("i64"), 0], [sym("oe"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("mfl"), 16418],
                            [
                                sym("let*"),
                                [
                                    [sym("osz"), sym("i64"), [sym("shl"), sym("wsz"), 1]],
                                    [sym("om"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("osz"), 3, 16418, -1, 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym(">"), sym("om"), 0], [sym("u<="), sym("om"), -4096]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("os"), sym("om")],
                                        [sym("set!"), sym("oe"), [sym("+"), sym("om"), sym("osz")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]],
                                [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152]],
                                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40]]]]
                            ],
                            [sym("store"), sym("i64"), sym("tp"), 0, sym("tc")],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("tp"),
                                8,
                                [sym("or"), [sym("shl"), sym("nid"), 32], [sym("and"), sym("lid"), 4294967295]]
                            ],
                            [sym("store"), sym("i64"), sym("tp"), 16, sym("ns")],
                            [sym("store"), sym("i64"), sym("tp"), 24, [sym("+"), sym("ns"), sym("wsz")]],
                            [sym("store"), sym("i64"), sym("tp"), 32, sym("wsz")],
                            [sym("store"), sym("i64"), sym("tp"), 40, sym("os")],
                            [sym("store"), sym("i64"), sym("tp"), 48, sym("oe")],
                            [sym("store"), sym("i64"), sym("tp"), 56, sym("os")],
                            [sym("store"), sym("i64"), sym("tp"), 64, 0],
                            [sym("store"), sym("i64"), sym("tp"), 72, 0],
                            [sym("store"), sym("i64"), sym("tp"), 80, sym("wsz")],
                            [sym("store"), sym("i64"), sym("tp"), 120, 0],
                            [sym("store"), sym("i64"), sym("tp"), 136, 0],
                            [sym("store"), sym("val"), sym("tp"), 232, [None]],
                            [sym("store"), sym("val"), sym("tp"), 240, [None]],
                            [sym("store"), sym("val"), sym("tp"), 248, [None]],
                            [sym("store"), sym("val"), sym("tp"), 256, [None]],
                            [sym("store"), sym("i64"), sym("tp"), 272, 2],
                            [sym("store"), sym("i64"), sym("tp"), 504, [sym("+"), sym("blk"), 131072]],
                            [sym("store"), sym("val"), sym("tp"), 65480, [None]],
                            [sym("store"), sym("i64"), sym("tp"), 69648, 0],
                            [sym("store"), sym("i64"), sym("dp"), 0, sym("blk")],
                            [sym("store"), sym("i64"), sym("dp"), 8, sym("ns")],
                            [sym("store"), sym("i64"), sym("dp"), 16, sym("wsz")],
                            [sym("store"), sym("i64"), sym("dp"), 24, sym("os")],
                            [sym("store"), sym("i64"), sym("dp"), 32, sym("oe")]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
        ]
    ]

# Piece 2 of rt_pool_ensure_init: thread spawn loop and pool publication.
# local
def xa_air_rt_w2p_pool_init_piece_2():
    return [
        [sym("set!"), sym("i"), 0],
        [
            sym("while"),
            [sym("<"), sym("i"), sym("nw")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40]]]],
                            [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                            [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152]],
                            [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("tid"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc_lib",
                                    [sym("sym-addr"), "rt_pool_worker_entry"],
                                    0,
                                    sym("tc"),
                                    sym("hout"),
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">="), sym("tid"), 0],
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                                    0
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ep"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4]]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ep"),
                                    0,
                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0], [sym("shl"), 1, 63]]
                                ],
                                [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("tid"), 0],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), sym("i")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("nw")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                            [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0]],
                                            [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8]],
                                            [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16]],
                                            [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24]],
                                            [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                            [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                        ],
                                        [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                        [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("call-void"), "rt_w2p_pool_init_abort", sym("i"), sym("plk")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let*"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40]]]],
                            [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                            [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152]],
                            [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("tid"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    [sym("sym-addr"), "rt_pool_worker_entry"],
                                    0,
                                    sym("tc"),
                                    sym("hout")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("tid"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ep"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4]]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ep"),
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0]
                                ],
                                [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("tid"), 0],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), sym("i")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("nw")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                            [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0]],
                                            [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8]],
                                            [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16]],
                                            [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24]],
                                            [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                            [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                        ],
                                        [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                        [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                                    0,
                                    sym("i")
                                ],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
                                    0,
                                    [sym("or"), 1, [sym("shl"), sym("i"), 8]]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("plk")],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("i"), 40]]]],
                            [sym("blk"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                            [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152]],
                            [
                                sym("tid"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_pal_spawn_thread",
                                    [sym("sym-addr"), "rt_pool_worker_entry"],
                                    0,
                                    sym("blk"),
                                    2097152,
                                    sym("tc"),
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("impl"),
                            [sym("static"), [sym("progn")]],
                            [
                                sym("linux"),
                                [
                                    sym("if"),
                                    [sym("u<="), sym("tid"), -4096],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("ep"),
                                                sym("ptr"),
                                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("i"), 4]]]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                        [sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("tid"), -4096],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), sym("i")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("nw")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("dp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("descs"), [sym("*"), sym("k"), 40]]]],
                                            [sym("kb"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 0]],
                                            [sym("kn"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 8]],
                                            [sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 16]],
                                            [sym("ko"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 24]],
                                            [sym("ke"), sym("i64"), [sym("load"), sym("i64"), sym("dp2"), 32]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("ko"), 0], [sym("u>"), sym("ke"), sym("ko")]],
                                            [sym("sys-void"), sym("munmap"), sym("ko"), [sym("-"), sym("ke"), sym("ko")]]
                                        ],
                                        [sym("sys-void"), sym("munmap"), sym("kn"), sym("kw")],
                                        [sym("sys-void"), sym("munmap"), sym("kb"), 2228224]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("call-void"), "rt_w2p_pool_init_abort", sym("i"), sym("plk")]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
        ],
        [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
            0,
            [sym("or"), 1, [sym("shl"), [sym("if"), [sym("=="), sym("mfl0"), 16418], sym("cap"), sym("nw")], 8]]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("plk")]
    ]

# Rebuilds rt_pool_ensure_init from quoted pieces so every helper stays under the size cap.
# local
def xa_air_rt_w2p_pool_ensure_init_form():
    return xa_air_rt_w2p_concat(
        [
            [
                sym("routine"),
                "rt_pool_ensure_init",
                None,
                sym("->"),
                None,
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                        0
                    ],
                    [sym("ret")]
                ]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            sym("let"),
                            [[sym("plk"), sym("i64"), [sym("sym-addr"), "rt_pool_lock"]]],
                            [sym("call-void"), "rt_spin_lock", sym("plk")],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                                    0
                                ],
                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("plk")], [sym("ret")]]
                            ]
                        ],
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    [
                                        sym("let-mv"),
                                        [[sym("wsz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
                                        [sym("call"), "rt_w2p_pool_nursery_sz"]
                                    ],
                                    [xa_air_rt_w2p_concat([xa_air_rt_w2p_pool_init_piece_1(), xa_air_rt_w2p_pool_init_piece_2()])]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )

# Part 15 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_pool_run_l0 .. rt_b_pmap (2 routines).
# local
def xa_air_rt_w2p_pool_part_15():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_run_l0",
            [[sym("job"), sym("i64")]],
            sym("->"),
            None,
            [
                sym("let"),
                [
                    [sym("save_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 3088]]],
                    [sym("jn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 8]]
                ],
                [sym("call-void"), "rt_w2p_pool_enter_steal", sym("save_buf"), 0],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]], 0, 0],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]],
                    0,
                    sym("job")
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_gen"]], 0, 1],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                [
                    sym("sys-void"),
                    sym("futex"),
                    [sym("sym-addr"), "rt_pool_wake_seq"],
                    129,
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                    0,
                    0,
                    0
                ],
                [sym("call-void"), "rt_w2p_pool_grow", [sym("-"), sym("jn"), 1]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("job")], 16, 1]]],
                        [sym("if"), [sym("u>="), sym("idx"), sym("jn")], [sym("break")]],
                        [sym("call-void"), "rt_pool_exec_task", sym("job"), sym("idx")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("nw"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                        ],
                        [sym("done_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_done"]]],
                        [sym("sp"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("sp"), 1024],
                        [
                            sym("if"),
                            [sym("u>="), [sym("load-acq"), sym("i64"), sym("done_p"), 0], sym("nw")],
                            [sym("break")]
                        ],
                        [sym("spin-hint")],
                        [sym("set!"), sym("sp"), [sym("+"), sym("sp"), 1]]
                    ],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [[sym("d"), sym("i64"), [sym("load-acq"), sym("i64"), sym("done_p"), 0]]],
                            [sym("if"), [sym("u>="), sym("d"), sym("nw")], [sym("break")]],
                            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l0_done"], 128, sym("d"), 0, 0, 0]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_job"]], 0, 0],
                [sym("call-void"), "rt_w2p_pool_exit_steal", sym("save_buf")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_pmap",
            [[sym("fn"), sym("val")], [sym("xs"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("progn"), [sym("call-void"), "rt_sb_cap_err"], [sym("ret"), [None]]]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7], 4],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
            ],
            [
                sym("impl"),
                [sym("wasm32"), [sym("progn")]],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
                    [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]]
                ]
            ],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7], [sym("ret"), [None]]],
            [
                sym("let"),
                [[sym("cur"), sym("val"), sym("xs")], [sym("cnt"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                        [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
                    ],
                    [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                    ]
                ],
                [
                    sym("impl"),
                    [
                        sym("wasm32"),
                        [
                            sym("let"),
                            [[sym("racc"), sym("val"), [None]], [sym("c3"), sym("val"), sym("xs")]],
                            [
                                sym("while"),
                                [sym("=="), [sym("and"), [sym("val->i64"), sym("c3")], 7], 1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hd"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1]], 8]
                                        ],
                                        [
                                            sym("tl"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1]], 16]
                                        ]
                                    ],
                                    [sym("set!"), sym("c3"), sym("tl")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("rv"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                                    [sym("call-clo"), sym("fn"), sym("hd")],
                                                    [sym("call"), "rt_w2p_wasm_call1", sym("fn"), sym("hd")]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("racc"), [sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("call"), "rt_b_reverse", sym("racc")]]
                        ]
                    ],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("=="), sym("cnt"), 1],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("xs")], 1]], 8]
                                    ],
                                    [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5], 16],
                                    [sym("val->i64"), sym("el")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("r"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                    [sym("ret"), [sym("call"), "rt_b_cons", sym("r"), [None]]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("use_pool"), sym("i64"), 0], [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), [sym("tc-load"), sym("non-main")], 2],
                                    [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2p_enter_multicore"],
                                    [sym("call-void"), "rt_pool_ensure_init"],
                                    [
                                        sym("if"),
                                        [
                                            sym(">"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                                            0
                                        ],
                                        [
                                            sym("let-mv"),
                                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0, 0, 1],
                                            [
                                                sym("if"),
                                                sym("ok"),
                                                [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4], [sym("set!"), sym("use_pool"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("use_pool"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 0, sym("cnt"), sym("l0lk")]],
                                        [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                                        [sym("c2"), sym("val"), sym("xs")],
                                        [sym("i"), sym("i64"), 0]
                                    ],
                                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56, sym("fn")],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("cnt")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("hd"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 8]
                                                ],
                                                [
                                                    sym("tl"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 16]
                                                ]
                                            ],
                                            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("in_a")], sym("i"), 8, 0, sym("hd")],
                                            [sym("set!"), sym("c2"), sym("tl")],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                                            [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]],
                                            [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008]]],
                                            [sym("res_arr"), sym("i64"), sym("out_a")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("mbytes"), 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("memcpy"),
                                                    [sym("i64->ptr"), sym("local_out")],
                                                    [sym("i64->ptr"), sym("out_a")],
                                                    [sym("shl"), sym("cnt"), 3]
                                                ],
                                                [sym("set!"), sym("res_arr"), sym("local_out")]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                        [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                                        [
                                            sym("call-void"),
                                            "rt_w2p_pool_check_traps",
                                            sym("res_arr"),
                                            sym("cnt"),
                                            [sym("if"), [sym("!="), sym("mbytes"), 0], 1, 0],
                                            sym("job"),
                                            0
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656]],
                                                0,
                                                [sym("if"), [sym("!="), sym("mbytes"), 0], sym("job"), 0]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664]], 0, sym("mbytes")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672]], 0, sym("res_arr")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680]], 0, sym("cnt")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688]], 0, 0]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("acc"), sym("val"), [None]], [sym("k"), sym("i64"), [sym("-"), sym("cnt"), 1]]],
                                            [
                                                sym("while"),
                                                [sym(">="), sym("k"), 0],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [
                                                            sym("enc"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("k"), 8, 0]
                                                        ],
                                                        [sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 0]]
                                                    ],
                                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("k"), 8, 0, 0],
                                                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("dv"), sym("acc")]]
                                                ],
                                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("mbytes"), 0],
                                                [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69656]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69664]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680]], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688]], 0, 0]
                                            ],
                                            [sym("ret"), sym("acc")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("racc"), sym("val"), [None]],
                                    [sym("c3"), sym("val"), sym("xs")],
                                    [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("c3")], 7], 1],
                                    [sym("call-void"), "rt_w1s_sb_tick"],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hd"),
                                                sym("val"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1]], 8]
                                            ],
                                            [
                                                sym("tl"),
                                                sym("val"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c3")], 1]], 16]
                                            ]
                                        ],
                                        [sym("set!"), sym("c3"), sym("tl")],
                                        [
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5], 16],
                                            [sym("val->i64"), sym("hd")]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                            [sym("set!"), sym("racc"), [sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("call"), "rt_b_reverse", sym("racc")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 16 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_pmap_vec (1 routine).
# local
def xa_air_rt_w2p_pool_part_16():
    return [
        [
            sym("routine"),
            "rt_b_pmap_vec",
            [[sym("fn"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7], 4],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
            ],
            [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 0], 248],
                            104
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [
                        sym("portable"),
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wv")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 8]]],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        sym("impl"),
                        [
                            sym("wasm32"),
                            [
                                sym("let"),
                                [
                                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                    [sym("i"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("n")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("el"),
                                                sym("val"),
                                                [
                                                    sym("loadx"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("rv"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                                    [sym("call-clo"), sym("fn"), sym("el")],
                                                    [sym("call"), "rt_w2p_wasm_call1", sym("fn"), sym("el")]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("shl"), sym("i"), 3]]],
                                            [sym("val->i64"), sym("rv")]
                                        ]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ],
                        [
                            sym("portable"),
                            [
                                sym("let"),
                                [[sym("use_pool"), sym("i64"), 0], [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("!="), [sym("tc-load"), sym("non-main")], 2],
                                        [sym(">="), sym("n"), 4],
                                        [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_w2p_enter_multicore"],
                                        [sym("call-void"), "rt_pool_ensure_init"],
                                        [
                                            sym("if"),
                                            [
                                                sym(">"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                                                0
                                            ],
                                            [
                                                sym("let-mv"),
                                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                                [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0, 0, 1],
                                                [
                                                    sym("if"),
                                                    sym("ok"),
                                                    [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4], [sym("set!"), sym("use_pool"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("use_pool"), 0],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("n"), 126],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 0, sym("n"), sym("l0lk")]],
                                                [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                                                [sym("i"), sym("i64"), 0]
                                            ],
                                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56, sym("fn")],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("i"), sym("n")],
                                                [
                                                    sym("storex"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), sym("in_a")],
                                                    sym("i"),
                                                    8,
                                                    0,
                                                    [
                                                        sym("loadx"),
                                                        sym("val"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                                        sym("i"),
                                                        8,
                                                        16
                                                    ]
                                                ],
                                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                            ],
                                            [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                                                    [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008]]]
                                                ],
                                                [
                                                    sym("memcpy"),
                                                    [sym("i64->ptr"), sym("local_out")],
                                                    [sym("i64->ptr"), sym("out_a")],
                                                    [sym("shl"), sym("n"), 3]
                                                ],
                                                [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                                [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                                                [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("n"), 0, 0, 0],
                                                [sym("ret"), [sym("call"), "rt_w2p_pmap_vec_dec_direct", sym("local_out"), sym("n")]]
                                            ]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("nw"), sym("i64"), [sym("call"), "rt_w2p_pool_chunk_workers"]],
                                                [sym("nchunks"), sym("i64"), [sym("shl"), [sym("+"), sym("nw"), 1], 1]],
                                                [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 3, sym("nchunks"), sym("l0lk")]],
                                                [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                                                [sym("c"), sym("i64"), 0],
                                                [sym("prev"), sym("i64"), 0]
                                            ],
                                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56, sym("fn")],
                                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 24, sym("v")],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("c"), sym("nchunks")],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("hi"),
                                                            sym("i64"),
                                                            [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("storex"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), sym("in_a")],
                                                        sym("c"),
                                                        8,
                                                        0,
                                                        [sym("or"), [sym("shl"), sym("prev"), 32], sym("hi")]
                                                    ],
                                                    [sym("set!"), sym("prev"), sym("hi")]
                                                ],
                                                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                                            ],
                                            [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                                                    [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256]]]
                                                ],
                                                [
                                                    sym("memcpy"),
                                                    [sym("i64->ptr"), sym("local_out")],
                                                    [sym("i64->ptr"), sym("out_a")],
                                                    [sym("shl"), sym("nchunks"), 3]
                                                ],
                                                [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                                [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                                                [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("nchunks"), 0, 0, 0],
                                                [
                                                    sym("ret"),
                                                    [sym("call"), "rt_w2p_pmap_vec_dec_chunks", sym("local_out"), sym("nchunks"), sym("n")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                        [sym("i"), sym("i64"), 0],
                                        [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("n")],
                                        [sym("call-void"), "rt_w1s_sb_tick"],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("el"),
                                                    sym("val"),
                                                    [
                                                        sym("loadx"),
                                                        sym("val"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                                        sym("i"),
                                                        8,
                                                        16
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("av")], 5], 16],
                                                [sym("val->i64"), sym("el")]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                                [
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("i"), 8]]],
                                                    [sym("val->i64"), sym("rv")]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 16b of the work-steal pool routine bundle: parallel decode of pmap-vec task images into the caller's heap.
# local
def xa_air_rt_w2p_pool_part_16b():
    return [
        [
            sym("routine"),
            "rt_w2p_pool_rec_set",
            [[sym("arr"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672]], 0, sym("arr")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680]], 0, sym("m")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688]], 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_dec_par_p",
            [[sym("e"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("!="), [sym("and"), sym("e"), 7], 1], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("msg"), sym("i64"), [sym("and"), sym("e"), -8]]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 40], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("ret"),
                    [sym("select"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32], 0], 1, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_decode_par",
            [[sym("arr"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [
                sym("if"),
                [
                    sym("<"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                    2
                ],
                [sym("ret"), 0]
            ],
            [
                sym("let"),
                [
                    [sym("total"), sym("i64"), 0],
                    [sym("k"), sym("i64"), 0],
                    [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("m")],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0],
                            [
                                sym("set!"),
                                sym("total"),
                                [
                                    sym("+"),
                                    sym("total"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8]], 32]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u<"), sym("total"), 65536], [sym("u>"), sym("total"), 536870912]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0, 0, 1],
                    [sym("if"), [sym("not"), sym("ok")], [sym("ret"), 0]]
                ],
                [sym("call-void"), "rt_w2p_tc_lock_set", 4],
                [
                    sym("let*"),
                    [
                        [sym("base"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
                        [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 5, sym("m"), sym("l0lk")]],
                        [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                        [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                        [sym("off"), sym("i64"), sym("base")]
                    ],
                    [sym("set!"), sym("k"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("m")],
                        [
                            sym("let"),
                            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("storex"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("in_a")],
                                        sym("k"),
                                        8,
                                        0,
                                        [sym("and"), sym("e"), -8]
                                    ],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("out_a")], sym("k"), 8, 0, sym("off")],
                                    [
                                        sym("set!"),
                                        sym("off"),
                                        [sym("+"), sym("off"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8]], 32]]
                                    ]
                                ],
                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("in_a")], sym("k"), 8, 0, 0]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                    [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                    [sym("ret"), sym("base")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pool_dec_at",
            [[sym("e"), sym("i64")], [sym("dst"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("msg"), sym("i64"), [sym("and"), sym("e"), -8]],
                    [sym("root"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 24]]
                ],
                [sym("call-void"), "rt_w2p_msg_free", sym("msg")],
                [
                    sym("if"),
                    [sym("and"), [sym("<"), sym("root"), 0], [sym("!="), [sym("and"), sym("root"), 7], 0]],
                    [
                        sym("ret"),
                        [sym("i64->val"), [sym("+"), sym("root"), [sym("xor"), sym("dst"), -9223372036854775808]]]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), sym("root")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pmap_vec_dec_direct",
            [[sym("arr"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w2p_pool_rec_set", sym("arr"), sym("n")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_w2p_pool_decode_par", sym("arr"), sym("n")]],
                    [sym("k"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("off"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("n")],
                        [
                            sym("let"),
                            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("sz"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8]], 32]
                                        ]
                                    ],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0, 5],
                                    [
                                        sym("let"),
                                        [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_at", sym("e"), sym("off")]]],
                                        [
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("shl"), sym("k"), 3]]],
                                            [sym("val->i64"), sym("dv")]
                                        ]
                                    ],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("sz")]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ]
                ],
                [sym("set!"), sym("k"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("e"), 5],
                            [
                                sym("let"),
                                [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("e"), 0]]],
                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("k"), 8, 0, 5],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("shl"), sym("k"), 3]]],
                                    [sym("val->i64"), sym("dv")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [sym("call"), "rt_w2p_pool_rec_clear"],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pmap_vec_put_chunk",
            [[sym("out"), sym("val")], [sym("subv"), sym("val")], [sym("lo"), sym("i64")]],
            sym("->"),
            None,
            [
                sym("let"),
                [
                    [
                        sym("sn"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5]], 8]
                    ],
                    [sym("si"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("si"), sym("sn")],
                    [
                        sym("let"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5]],
                                    sym("si"),
                                    8,
                                    16
                                ]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [
                                sym("+"),
                                [sym("-"), [sym("val->i64"), sym("out")], 5],
                                [sym("+"), 16, [sym("shl"), [sym("+"), sym("lo"), sym("si")], 3]]
                            ],
                            [sym("val->i64"), sym("el")]
                        ]
                    ],
                    [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_pmap_vec_dec_chunks",
            [[sym("arr"), sym("i64")], [sym("nchunks"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w2p_pool_rec_set", sym("arr"), sym("nchunks")],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                    [sym("off"), sym("i64"), [sym("call"), "rt_w2p_pool_decode_par", sym("arr"), sym("nchunks")]],
                    [sym("ci"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("off"), 0],
                    [
                        sym("while"),
                        [sym("<"), sym("ci"), sym("nchunks")],
                        [
                            sym("let"),
                            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8, 0]]],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w2p_pool_dec_par_p", sym("e")], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("sz"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("e"), -8]], 32]
                                        ]
                                    ],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8, 0, 5],
                                    [
                                        sym("let"),
                                        [[sym("subv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_at", sym("e"), sym("off")]]],
                                        [
                                            sym("call-void"),
                                            "rt_w2p_pmap_vec_put_chunk",
                                            sym("out"),
                                            sym("subv"),
                                            [sym("udiv"), [sym("*"), sym("ci"), sym("n")], sym("nchunks")]
                                        ]
                                    ],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("sz")]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                    ]
                ],
                [sym("set!"), sym("ci"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("ci"), sym("nchunks")],
                    [
                        sym("let"),
                        [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("e"), 5],
                            [
                                sym("let"),
                                [[sym("subv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("e"), 0]]],
                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("arr")], sym("ci"), 8, 0, 5],
                                [
                                    sym("call-void"),
                                    "rt_w2p_pmap_vec_put_chunk",
                                    sym("out"),
                                    sym("subv"),
                                    [sym("udiv"), [sym("*"), sym("ci"), sym("n")], sym("nchunks")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                ],
                [sym("call"), "rt_w2p_pool_rec_clear"],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Piece 1 of rt_b_pfold: parallel chunk dispatch and work-steal execution.
# local
def xa_air_rt_w2p_pfold_piece_1():
    return [
        sym("let*"),
        [
            [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5]],
            [
                sym("nchunks"),
                sym("i64"),
                [sym("if"), [sym("<"), sym("k0"), 1], 1, [sym("if"), [sym(">"), sym("k0"), 4096], 4096, sym("k0")]]
            ],
            [sym("use_pool"), sym("i64"), 0],
            [sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("!="), [sym("tc-load"), sym("non-main")], 2],
                [sym(">="), sym("nchunks"), 2],
                [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0]
            ],
            [
                sym("progn"),
                [sym("call-void"), "rt_w2p_enter_multicore"],
                [sym("call-void"), "rt_pool_ensure_init"],
                [
                    sym("if"),
                    [
                        sym(">"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                        0
                    ],
                    [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0, 0, 1],
                        [
                            sym("if"),
                            sym("ok"),
                            [sym("progn"), [sym("call-void"), "rt_w2p_tc_lock_set", 4], [sym("set!"), sym("use_pool"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("use_pool"), 0],
            [
                sym("let"),
                [[sym("coll"), sym("val"), sym("xs")]],
                [
                    sym("if"),
                    [sym("!="), sym("is_list"), 0],
                    [
                        sym("let"),
                        [
                            [sym("v"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                            [sym("c2"), sym("val"), sym("xs")],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("hd"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 8]
                                    ],
                                    [
                                        sym("tl"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1]], 16]
                                    ]
                                ],
                                [
                                    sym("storex"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                    sym("i"),
                                    8,
                                    16,
                                    sym("hd")
                                ],
                                [sym("set!"), sym("c2"), sym("tl")]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("set!"), sym("coll"), sym("v")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ctx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
                        [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 4, sym("nchunks"), sym("l0lk")]],
                        [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                        [sym("c"), sym("i64"), 0],
                        [sym("prev"), sym("i64"), 0]
                    ],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 0, sym("coll")],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 8, sym("combine")],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("ctx")], 16, sym("init")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("job")], 24, sym("ctx")],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("job")], 56, sym("map_fn")],
                    [
                        sym("while"),
                        [sym("<"), sym("c"), sym("nchunks")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hi"),
                                    sym("i64"),
                                    [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                ]
                            ],
                            [
                                sym("storex"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("in_a")],
                                sym("c"),
                                8,
                                0,
                                [sym("or"), [sym("shl"), sym("prev"), 32], sym("hi")]
                            ],
                            [sym("set!"), sym("prev"), sym("hi")]
                        ],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ],
                    [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                    [
                        sym("let*"),
                        [
                            [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                            [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]],
                            [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008]]],
                            [sym("res_arr"), sym("i64"), sym("out_a")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("mbytes"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("local_out")],
                                    [sym("i64->ptr"), sym("out_a")],
                                    [sym("shl"), sym("nchunks"), 3]
                                ],
                                [sym("set!"), sym("res_arr"), sym("local_out")]
                            ]
                        ],
                        [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                        [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                        [
                            sym("let"),
                            [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656]],
                                0,
                                [sym("if"), [sym("!="), sym("mbytes"), 0], sym("job"), 0]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664]], 0, sym("mbytes")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672]], 0, sym("res_arr")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680]], 0, sym("nchunks")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688]], 0, 0]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("cvec"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                                [sym("ci"), sym("i64"), 0],
                                [sym("errj"), sym("i64"), -1],
                                [sym("err_msg"), sym("val"), [None]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("ci"), sym("nchunks")],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("and"),
                                            [
                                                sym("load-acq"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("res_arr"), [sym("shl"), sym("ci"), 3]]],
                                                0
                                            ],
                                            7
                                        ],
                                        3
                                    ],
                                    [sym("progn"), [sym("set!"), sym("errj"), sym("ci")], [sym("break")]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("dv"),
                                            sym("val"),
                                            [
                                                sym("call"),
                                                "rt_w2p_pool_dec_out",
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("ci"), 8, 0],
                                                0
                                            ]
                                        ]
                                    ],
                                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("ci"), 8, 0, 0],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688]],
                                        0,
                                        [sym("+"), sym("ci"), 1]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("cvec")], 5], [sym("+"), 16, [sym("*"), sym("ci"), 8]]],
                                        [sym("val->i64"), sym("dv")]
                                    ]
                                ],
                                [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("errj"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("mbytes"), 0],
                                        [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("_clr"), sym("i64"), [sym("call"), "rt_w2p_pool_rec_clear"]]],
                                        [sym("set!"), sym("_clr"), 0]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("err_msg"),
                                    [
                                        sym("call"),
                                        "rt_w2p_pfold_take_err",
                                        sym("res_arr"),
                                        sym("errj"),
                                        sym("nchunks"),
                                        sym("mbytes"),
                                        sym("job")
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("acc"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cvec")], 5]], 16]
                                    ],
                                    [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2]],
                                    [sym("k"), sym("i64"), 1],
                                    [sym("kend"), sym("i64"), [sym("if"), [sym("<"), sym("errj"), 0], sym("nchunks"), sym("errj")]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("kend")],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 16],
                                        [sym("val->i64"), sym("acc")]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 24],
                                        [
                                            sym("val->i64"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cvec")], 5]],
                                                sym("k"),
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("errj"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("emsg"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7], 2],
                                                    sym("err_msg"),
                                                    [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                                                ]
                                            ],
                                            [sym("av"), sym("ptr"), [sym("alloca"), 8]]
                                        ],
                                        [sym("store"), sym("val"), sym("av"), 0, sym("emsg")],
                                        [sym("call-void"), "rt_b_error", 1, sym("av")]
                                    ]
                                ],
                                [sym("ret"), sym("acc")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Piece 2 of rt_b_pfold: deterministic binary tree reduction of chunk results.
# local
def xa_air_rt_w2p_pfold_piece_2():
    return [
        [
            sym("let"),
            [
                [sym("c"), sym("i64"), 0],
                [sym("idx"), sym("i64"), 0],
                [sym("cur"), sym("val"), sym("xs")],
                [sym("total"), sym("val"), sym("init")],
                [sym("av1"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2]]
            ],
            [
                sym("while"),
                [sym("<"), sym("c"), sym("nchunks")],
                [
                    sym("let"),
                    [
                        [
                            sym("hi"),
                            sym("i64"),
                            [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                        ],
                        [sym("cacc"), sym("val"), sym("init")]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("idx"), sym("hi")],
                        [sym("call-void"), "rt_w1s_sb_tick"],
                        [
                            sym("let"),
                            [[sym("el"), sym("val"), [None]]],
                            [
                                sym("if"),
                                [sym("!="), sym("is_list"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("el"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("cur"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                    ]
                                ],
                                [sym("set!"), sym("el"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("av1")], 5], 16],
                                [sym("val->i64"), sym("el")]
                            ],
                            [
                                sym("let"),
                                [[sym("mv"), sym("val"), [sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 16],
                                    [sym("val->i64"), sym("cacc")]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 24],
                                    [sym("val->i64"), sym("mv")]
                                ],
                                [sym("set!"), sym("cacc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                            ]
                        ],
                        [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("c"), 0],
                        [sym("set!"), sym("total"), sym("cacc")],
                        [
                            sym("progn"),
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 16],
                                [sym("val->i64"), sym("total")]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 24],
                                [sym("val->i64"), sym("cacc")]
                            ],
                            [sym("set!"), sym("total"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                        ]
                    ]
                ],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
            ],
            [sym("ret"), sym("total")]
        ]
    ]

# Wasm32 single-threaded pfold body matching rt_b_pfold's exact chunk reduction tree and error precedence.
# local
def xa_air_rt_w2p_pfold_wasm_piece():
    return [
        [
            sym("let*"),
            [
                [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5]],
                [
                    sym("nchunks"),
                    sym("i64"),
                    [sym("if"), [sym("<"), sym("k0"), 1], 1, [sym("if"), [sym(">"), sym("k0"), 4096], 4096, sym("k0")]]
                ],
                [sym("c"), sym("i64"), 0],
                [sym("idx"), sym("i64"), 0],
                [sym("cur"), sym("val"), sym("xs")],
                [sym("total"), sym("val"), sym("init")]
            ],
            [
                sym("while"),
                [sym("<"), sym("c"), sym("nchunks")],
                [
                    sym("let"),
                    [
                        [
                            sym("hi"),
                            sym("i64"),
                            [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                        ],
                        [sym("cacc"), sym("val"), sym("init")]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("idx"), sym("hi")],
                        [
                            sym("let"),
                            [[sym("el"), sym("val"), [None]]],
                            [
                                sym("if"),
                                [sym("!="), sym("is_list"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("el"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("cur"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                    ]
                                ],
                                [sym("set!"), sym("el"), [sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("mv"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                            [sym("call-clo"), sym("map_fn"), sym("el")],
                                            [sym("call"), "rt_w2p_wasm_call1", sym("map_fn"), sym("el")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("cacc"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                        [sym("call-clo"), sym("combine"), sym("cacc"), sym("mv")],
                                        [sym("call"), "rt_w2p_wasm_call2", sym("combine"), sym("cacc"), sym("mv")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("c"), 0],
                        [sym("set!"), sym("total"), sym("cacc")],
                        [
                            sym("set!"),
                            sym("total"),
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("call-clo"), sym("combine"), sym("total"), sym("cacc")],
                                [sym("call"), "rt_w2p_wasm_call2", sym("combine"), sym("total"), sym("cacc")]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
            ],
            [sym("ret"), sym("total")]
        ]
    ]

# Rebuilds rt_b_pfold from quoted pieces so every helper stays under the size cap.
# local
def xa_air_rt_w2p_pfold_form():
    return xa_air_rt_w2p_concat(
        [
            [
                sym("routine"),
                "rt_b_pfold",
                [
                    [sym("map_fn"), sym("val")],
                    [sym("combine"), sym("val")],
                    [sym("init"), sym("val")],
                    [sym("xs"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("map_fn")], 7], 4],
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("combine")], 7], 4]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
                ],
                [
                    sym("impl"),
                    [sym("wasm32"), [sym("progn")]],
                    [
                        sym("portable"),
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("map_fn")]],
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("combine")]],
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("init")]],
                        [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]]
                    ]
                ],
                [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7], [sym("ret"), sym("init")]]
            ],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            sym("let"),
                            [
                                [sym("is_list"), sym("i64"), 0],
                                [sym("n"), sym("i64"), 0],
                                [sym("wx"), sym("i64"), [sym("val->i64"), sym("xs")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("wx"), 7], 1],
                                [
                                    sym("let"),
                                    [[sym("cur"), sym("val"), sym("xs")]],
                                    [sym("set!"), sym("is_list"), 1],
                                    [
                                        sym("while"),
                                        [sym("!="), [sym("val->i64"), sym("cur")], 7],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                                            [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [None]]]
                                        ],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                                        [
                                            sym("set!"),
                                            sym("cur"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("wx"), 7], 5],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("sub"),
                                                sym("i64"),
                                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 0], 248]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("or"),
                                                [sym("=="), sym("sub"), 104],
                                                [sym("=="), sym("sub"), 136],
                                                [sym("=="), sym("sub"), 56],
                                                [sym("=="), sym("sub"), 88],
                                                [sym("=="), sym("sub"), 184],
                                                [sym("=="), sym("sub"), 248]
                                            ],
                                            [sym("set!"), sym("n"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 8]],
                                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                                        ]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), sym("init")]]
                        ],
                        [
                            [
                                sym("impl"),
                                cons(sym("wasm32"), xa_air_rt_w2p_pfold_wasm_piece()),
                                [
                                    sym("portable"),
                                    xa_air_rt_w2p_concat([xa_air_rt_w2p_pfold_piece_1(), xa_air_rt_w2p_pfold_piece_2()])
                                ]
                            ]
                        ]
                    ]
                )
            ]
        ]
    )

# Piece 1 of rt_b_par_run: L0 pool batch dispatch branch.
# local
def xa_air_rt_w2p_par_run_piece_1():
    return [
        sym("if"),
        [sym("!="), [sym("tc-load"), sym("non-main")], 2],
        [
            sym("let"),
            [[sym("l0lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l0_lock"]]],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [sym("call-void"), "rt_pool_ensure_init"],
            [
                sym("if"),
                [
                    sym(">"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                    0
                ],
                [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l0lk")], 0, 0, 1],
                    [
                        sym("if"),
                        sym("ok"),
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_tc_lock_set", 4],
                            [
                                sym("let*"),
                                [
                                    [sym("job"), sym("i64"), [sym("call"), "rt_w2p_pool_prep_job", 1, sym("n"), sym("l0lk")]],
                                    [sym("in_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 32]],
                                    [sym("k"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("storex"),
                                        sym("val"),
                                        [sym("i64->ptr"), sym("in_a")],
                                        sym("k"),
                                        8,
                                        0,
                                        [
                                            sym("loadx"),
                                            sym("val"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]],
                                            sym("k"),
                                            8,
                                            16
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("call-void"), "rt_w2p_pool_run_l0", sym("job")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("out_a"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 40]],
                                        [sym("mbytes"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("job")], 48]],
                                        [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1008]]],
                                        [sym("res_arr"), sym("i64"), sym("out_a")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mbytes"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), sym("local_out")],
                                                [sym("i64->ptr"), sym("out_a")],
                                                [sym("shl"), sym("n"), 3]
                                            ],
                                            [sym("set!"), sym("res_arr"), sym("local_out")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_w2p_tc_lock_clr", 4],
                                    [sym("call-void"), "rt_spin_unlock", sym("l0lk")],
                                    [
                                        sym("call-void"),
                                        "rt_w2p_pool_check_traps",
                                        sym("res_arr"),
                                        sym("n"),
                                        [sym("if"), [sym("!="), sym("mbytes"), 0], 1, 0],
                                        sym("job"),
                                        0
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656]],
                                            0,
                                            [sym("if"), [sym("!="), sym("mbytes"), 0], sym("job"), 0]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664]], 0, sym("mbytes")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672]], 0, sym("res_arr")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680]], 0, sym("n")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688]], 0, 0]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                            [sym("m"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("m"), sym("n")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("dv"),
                                                        sym("val"),
                                                        [
                                                            sym("call"),
                                                            "rt_w2p_pool_dec_out",
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("m"), 8, 0],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("res_arr")], sym("m"), 8, 0, 0],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688]],
                                                    0,
                                                    [sym("+"), sym("m"), 1]
                                                ],
                                                [
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("m"), 8]]],
                                                    [sym("val->i64"), sym("dv")]
                                                ]
                                            ],
                                            [sym("set!"), sym("m"), [sym("+"), sym("m"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("mbytes"), 0],
                                            [sym("sys-void"), sym("munmap"), sym("job"), sym("mbytes")]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69656]], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69664]], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672]], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680]], 0, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688]], 0, 0]
                                        ],
                                        [sym("ret"), sym("out")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Piece 2 of rt_b_par_run: L1 nested pool dispatch branch.
# local
def xa_air_rt_w2p_par_run_piece_2():
    return [
        [
            sym("if"),
            [
                sym("and"),
                [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69632]], 0],
                    0
                ],
                [sym("<="), sym("n"), 16]
            ],
            [
                sym("let"),
                [[sym("l1lk"), sym("i64"), [sym("sym-addr"), "rt_pool_l1_lock"]]],
                [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("l1lk")], 0, 0, 1],
                    [
                        sym("if"),
                        sym("ok"),
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2p_tc_lock_set", 8],
                            [
                                sym("let*"),
                                [
                                    [sym("j1"), sym("i64"), [sym("sym-addr"), "rt_pool_l1_inline_job"]],
                                    [sym("j1p"), sym("ptr"), [sym("i64->ptr"), sym("j1")]],
                                    [sym("in_a"), sym("i64"), [sym("+"), sym("j1"), 64]],
                                    [sym("out_a"), sym("i64"), [sym("+"), sym("j1"), 192]],
                                    [sym("save_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 3088]]],
                                    [sym("local_out"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 128]]],
                                    [sym("k"), sym("i64"), 0]
                                ],
                                [sym("store"), sym("i64"), sym("j1p"), 0, 1],
                                [sym("store"), sym("i64"), sym("j1p"), 8, sym("n")],
                                [sym("store"), sym("i64"), sym("j1p"), 16, 0],
                                [sym("store"), sym("i64"), sym("j1p"), 24, 0],
                                [sym("store"), sym("i64"), sym("j1p"), 32, sym("in_a")],
                                [sym("store"), sym("i64"), sym("j1p"), 40, sym("out_a")],
                                [sym("store"), sym("i64"), sym("j1p"), 48, 0],
                                [sym("store"), sym("val"), sym("j1p"), 56, [None]],
                                [
                                    sym("memset"),
                                    [sym("i64->ptr"), sym("out_a")],
                                    [sym("trunc"), sym("i8"), 0],
                                    [sym("shl"), sym("n"), 3]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("n")],
                                    [
                                        sym("storex"),
                                        sym("val"),
                                        [sym("i64->ptr"), sym("in_a")],
                                        sym("k"),
                                        8,
                                        0,
                                        [
                                            sym("loadx"),
                                            sym("val"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]],
                                            sym("k"),
                                            8,
                                            16
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("call-void"), "rt_w2p_pool_enter_steal", sym("save_buf"), 1],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0, 0],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0, sym("j1")],
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                                [
                                    sym("sys-void"),
                                    sym("futex"),
                                    [sym("sym-addr"), "rt_pool_wake_seq"],
                                    129,
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                                    0,
                                    0,
                                    0
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let"),
                                        [[sym("idx"), sym("i64"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("j1")], 16, 1]]],
                                        [sym("if"), [sym("u>="), sym("idx"), sym("n")], [sym("break")]],
                                        [sym("call-void"), "rt_pool_exec_task", sym("j1"), sym("idx")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("p1"),
                                                    sym("i64"),
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0, 1]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u>="), [sym("+"), sym("p1"), 1], sym("n")],
                                                [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 129, 2147483647, 0, 0, 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_done"]], 0]
                                            ]
                                        ],
                                        [sym("if"), [sym("u>="), sym("d"), sym("n")], [sym("break")]],
                                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_done"], 128, sym("d"), 0, 0, 0]
                                    ]
                                ],
                                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_job"]], 0, 0],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("h"),
                                                sym("i64"),
                                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_helpers"]], 0]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("h"), 0], [sym("break")]],
                                        [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_l1_helpers"], 128, sym("h"), 0, 0, 0]
                                    ]
                                ],
                                [sym("call-void"), "rt_w2p_pool_exit_steal", sym("save_buf")],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("local_out")],
                                    [sym("i64->ptr"), sym("out_a")],
                                    [sym("shl"), sym("n"), 3]
                                ],
                                [sym("call-void"), "rt_w2p_tc_lock_clr", 8],
                                [sym("call-void"), "rt_spin_unlock", sym("l1lk")],
                                [sym("call-void"), "rt_w2p_pool_check_traps", sym("local_out"), sym("n"), 0, 0, 0],
                                [
                                    sym("let"),
                                    [[sym("tc0"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69656]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69664]], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69672]], 0, sym("local_out")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69680]], 0, sym("n")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc0"), 69688]], 0, 0]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                        [sym("m"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("m"), sym("n")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("dv"),
                                                    sym("val"),
                                                    [
                                                        sym("call"),
                                                        "rt_w2p_pool_dec_out",
                                                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("local_out")], sym("m"), 8, 0],
                                                        0
                                                    ]
                                                ]
                                            ],
                                            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("local_out")], sym("m"), 8, 0, 0],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69688]],
                                                0,
                                                [sym("+"), sym("m"), 1]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("m"), 8]]],
                                                [sym("val->i64"), sym("dv")]
                                            ]
                                        ],
                                        [sym("set!"), sym("m"), [sym("+"), sym("m"), 1]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("tc1"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69672]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69680]], 0, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc1"), 69688]], 0, 0]
                                    ],
                                    [sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wasm32 single-threaded par-run body executing thunks[0..n-1] sequentially with fresh arena budgets and GC rooting.
# local
def xa_air_rt_w2p_par_run_wasm_piece():
    return [
        [
            sym("let"),
            [
                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                [sym("k"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("n")],
                [
                    sym("let*"),
                    [
                        [
                            sym("th"),
                            sym("val"),
                            [
                                sym("loadx"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]],
                                sym("k"),
                                8,
                                16
                            ]
                        ],
                        [
                            sym("rv"),
                            sym("val"),
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("call-clo"), sym("th")],
                                [sym("call"), "rt_w2p_wasm_call0", sym("th")]
                            ]
                        ]
                    ],
                    [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("shl"), sym("k"), 3]]],
                        [sym("val->i64"), sym("rv")]
                    ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ],
            [sym("ret"), sym("out")]
        ]
    ]

# Rebuilds rt_b_par_run from quoted pieces so every helper stays under the size cap.
# local
def xa_air_rt_w2p_par_run_form():
    return xa_air_rt_w2p_concat(
        [
            [sym("routine"), "rt_b_par_run", [[sym("thunks"), sym("val")]], sym("->"), [sym("val")]],
            [
                xa_air_rt_w2p_concat(
                    [
                        [
                            sym("let"),
                            [[sym("wt"), sym("i64"), [sym("val->i64"), sym("thunks")]]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("wt"), 7], 5],
                                    [
                                        sym("!="),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5]], 0], 248],
                                        104
                                    ]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [sym("portable"), [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wt")]]
                            ]
                        ],
                        [
                            xa_air_rt_w2p_concat(
                                [
                                    [
                                        sym("let"),
                                        [
                                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wt"), 5]], 8]],
                                            [sym("i"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("i"), sym("n")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("th"),
                                                        sym("val"),
                                                        [
                                                            sym("loadx"),
                                                            sym("val"),
                                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]],
                                                            sym("i"),
                                                            8,
                                                            16
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), [sym("val->i64"), sym("th")], 7], 4],
                                                    [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
                                                ]
                                            ],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ],
                                        [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0]]]
                                    ],
                                    [
                                        [
                                            sym("impl"),
                                            cons(sym("wasm32"), xa_air_rt_w2p_par_run_wasm_piece()),
                                            cons(
                                                sym("portable"),
                                                [
                                                    xa_air_rt_w2p_concat(
                                                        [
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("and"),
                                                                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                                                                    [sym(">"), sym("n"), 1],
                                                                    [sym("=="), [sym("call"), "rt_w2p_in_jit_call_p"], 0]
                                                                ]
                                                            ],
                                                            [xa_air_rt_w2p_concat([xa_air_rt_w2p_par_run_piece_1(), xa_air_rt_w2p_par_run_piece_2()])]
                                                        ]
                                                    ),
                                                    [
                                                        sym("let"),
                                                        [
                                                            [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                                            [sym("k"), sym("i64"), 0]
                                                        ],
                                                        [
                                                            sym("while"),
                                                            [sym("<"), sym("k"), sym("n")],
                                                            [sym("call-void"), "rt_w1s_sb_tick"],
                                                            [
                                                                sym("let*"),
                                                                [
                                                                    [
                                                                        sym("th"),
                                                                        sym("val"),
                                                                        [
                                                                            sym("loadx"),
                                                                            sym("val"),
                                                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]],
                                                                            sym("k"),
                                                                            8,
                                                                            16
                                                                        ]
                                                                    ],
                                                                    [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0, 0]]
                                                                ],
                                                                [
                                                                    sym("call-void"),
                                                                    "rt_rem_slot",
                                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("k"), 8]]],
                                                                    [sym("val->i64"), sym("rv")]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                        ],
                                                        [sym("ret"), sym("out")]
                                                    ]
                                                ]
                                            )
                                        ]
                                    ]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )

# Part 17 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_future .. rt_b_futurep (2 routines).
# local
def xa_air_rt_w2p_pool_part_17():
    return [
        [
            sym("routine"),
            "rt_b_future",
            [[sym("thunk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("thunk")], 7], 4],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
            ],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, 6320],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16, 1],
                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8], [sym("val->i64"), sym("thunk")]],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5]]]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("thunk")]],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("!="), [sym("call"), "rt_w2p_in_jit_call_p"], 0]
                        ],
                        [
                            sym("let"),
                            [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, 6320],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16, 1],
                            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8], [sym("val->i64"), sym("thunk")]],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5]]]
                        ]
                    ],
                    [sym("call-void"), "rt_w2p_enter_multicore"],
                    [sym("call-void"), "rt_pool_ensure_init"],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0],
                            0
                        ],
                        [
                            sym("let"),
                            [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, 6320],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16, 1],
                            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8], [sym("val->i64"), sym("thunk")]],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5]]]
                        ]
                    ],
                    [sym("call-void"), "rt_w2p_fut_gc_pressure"],
                    [
                        sym("let*"),
                        [
                            [sym("fp0"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                            [sym("fval"), sym("val"), [sym("i64->val"), [sym("or"), sym("fp0"), 5]]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 0, 6320],
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("fp0")], 8, [None]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp0")], 16, 1],
                        [
                            sym("let*"),
                            [
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunk")], 4]]],
                                [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8]],
                                [sym("ar"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 16]],
                                [sym("nenv"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 24]],
                                [sym("sv"), sym("val"), [sym("load"), sym("val"), sym("cp"), 32]],
                                [sym("env_msg"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym(">"), sym("nenv"), 0], [sym("!="), [sym("val->i64"), sym("sv")], 7]],
                                [
                                    sym("let"),
                                    [[sym("acc"), sym("val"), [None]], [sym("i"), sym("i64"), [sym("-"), sym("nenv"), 1]]],
                                    [
                                        sym("while"),
                                        [sym(">="), sym("i"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("ev"),
                                                    sym("val"),
                                                    [
                                                        sym("loadx"),
                                                        sym("val"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunk")], 4]],
                                                        sym("i"),
                                                        8,
                                                        40
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("ev"), sym("acc")]]
                                        ],
                                        [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("sv"), sym("acc")]],
                                    [
                                        sym("let-mv"),
                                        [[sym("em"), sym("i64")], [sym("es"), sym("i64")]],
                                        [sym("call"), "rt_w2p_xfer_pack", sym("acc")],
                                        [sym("if"), [sym("=="), sym("em"), 0], [sym("call-void"), "rt_w2p_xfer_raise", sym("es")]],
                                        [sym("set!"), sym("env_msg"), sym("em")]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("blk"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("blk"), 0],
                                    [
                                        sym("progn"),
                                        [sym("if"), [sym("!="), sym("env_msg"), 0], [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")]],
                                        [sym("call-void"), "rt_gc_oom"],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]]],
                                    [sym("store"), sym("i64"), sym("bp"), 0, 0],
                                    [sym("store"), sym("i64"), sym("bp"), 8, sym("fn_p")],
                                    [sym("store"), sym("i64"), sym("bp"), 16, sym("ar")],
                                    [sym("store"), sym("i64"), sym("bp"), 24, sym("nenv")],
                                    [sym("store"), sym("i64"), sym("bp"), 32, sym("env_msg")],
                                    [sym("store"), sym("i64"), sym("bp"), 40, 0],
                                    [sym("store"), sym("i64"), sym("bp"), 48, [sym("tc-load"), sym("base")]],
                                    [sym("store"), sym("i64"), sym("bp"), 56, 2],
                                    [sym("store"), sym("i64"), sym("bp"), 64, 0],
                                    [sym("store"), sym("i64"), sym("bp"), 72, 0]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("wreg"),
                                            sym("i64"),
                                            [sym("call"), "rt_w1s_fut_weak_reg", [sym("-"), [sym("val->i64"), sym("fval")], 5], sym("blk"), 0]
                                        ],
                                        [sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]],
                                        [sym("pushed"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("wreg"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_spin_lock", sym("flk")],
                                            [sym("call-void"), "rt_w2p_tc_lock_set", 32],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("ring"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]], 0]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("ring"), 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("ring"), [sym("call"), "rt_perm_alloc_try", 2048]],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("ring"), 0],
                                                            [
                                                                sym("store-rel"),
                                                                sym("i64"),
                                                                [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_ring"]],
                                                                0,
                                                                sym("ring")
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("ring"), 0],
                                                    [
                                                        sym("let*"),
                                                        [
                                                            [
                                                                sym("hd"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_head"]], 0]
                                                            ],
                                                            [
                                                                sym("tl"),
                                                                sym("i64"),
                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]], 0]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("<"), [sym("-"), sym("tl"), sym("hd")], 256],
                                                            [
                                                                sym("progn"),
                                                                [
                                                                    sym("storex"),
                                                                    sym("i64"),
                                                                    [sym("i64->ptr"), sym("ring")],
                                                                    [sym("and"), sym("tl"), 255],
                                                                    8,
                                                                    0,
                                                                    sym("blk")
                                                                ],
                                                                [
                                                                    sym("store-rel"),
                                                                    sym("i64"),
                                                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_tail"]],
                                                                    0,
                                                                    [sym("+"), sym("tl"), 1]
                                                                ],
                                                                [sym("set!"), sym("pushed"), 1]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                                            [sym("call-void"), "rt_spin_unlock", sym("flk")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("pushed"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("fval")], 5]],
                                                16,
                                                sym("blk")
                                            ],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                                            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 129, 1, 0, 0, 0],
                                            [sym("ret"), sym("fval")]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("if"), [sym("!="), sym("wreg"), 0], [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("blk")]],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("blk")],
                                                8,
                                                [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16, 0],
                                            [sym("call-void"), "rt_w2p_msg_free", sym("blk")],
                                            [sym("if"), [sym("!="), sym("env_msg"), 0], [sym("call-void"), "rt_w2p_msg_free", sym("env_msg")]],
                                            [
                                                sym("let"),
                                                [[sym("fp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fval")], 5]]],
                                                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8], [sym("val->i64"), sym("thunk")]],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16, 1],
                                                [sym("ret"), sym("fval")]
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
            sym("routine"),
            "rt_b_futurep",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                        176
                    ],
                    [sym("ret"), [sym("true")]]
                ],
                [sym("ret"), [None]]
            ]
        ]
    ]

# Part 18 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_w2p_fut_gc_pressure .. rt_w2p_fut_cache_and_free (4 routines).
# local
def xa_air_rt_w2p_pool_part_18():
    return [
        [
            sym("routine"),
            "rt_w2p_fut_gc_pressure",
            None,
            sym("->"),
            None,
            [
                sym("let"),
                [
                    [
                        sym("tab"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69720]], 0]
                    ],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
                ],
                [sym("if"), [sym("=="), sym("tab"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8]],
                        [sym("fhd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 24]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("sb"), 1],
                            [sym("!="), sym("sb"), 2],
                            [sym(">="), sym("flen"), 64],
                            [sym(">="), sym("flen"), [sym("shl"), [sym("shr"), sym("fhd"), 32], 1]]
                        ],
                        [sym("progn"), [sym("tc-store"), sym("is-major"), 1], [sym("call-void"), "rt_gc_entry"]]
                    ]
                ]
            ],
            [sym("call-void"), "rt_w2p_fut_drain_dead", [sym("tc-load"), sym("base")]]
        ],
        [
            sym("routine"),
            "rt_w2p_hold_gc_pressure",
            None,
            sym("->"),
            None,
            [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("sb"), 1], [sym("!="), sym("sb"), 2]],
                    [
                        sym("let"),
                        [[sym("stats"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 69704]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("u>="), [sym("load"), sym("i64"), sym("stats"), 0], 134217728],
                                [sym("u>="), [sym("load"), sym("i64"), sym("stats"), 8], 256]
                            ],
                            [sym("progn"), [sym("tc-store"), sym("is-major"), 1], [sym("call-void"), "rt_gc_entry"]]
                        ]
                    ]
                ]
            ],
            [sym("tailcall"), "rt_w2p_fut_gc_pressure"]
        ],
        [
            sym("routine"),
            "rt_w2p_fut_can_cache",
            [[sym("fobj"), sym("i64")], [sym("blk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]], 0], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("blk"), 0],
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48], sym("tc")],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 64]], 0], 0]
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                        [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                        [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("!="), sym("ns"), 0],
                                [sym("u>="), sym("fobj"), sym("ns")],
                                [sym("u<"), sym("fobj"), sym("ne")]
                            ],
                            [
                                sym("and"),
                                [sym("!="), sym("os"), 0],
                                [sym("u>="), sym("fobj"), sym("os")],
                                [sym("u<"), sym("fobj"), sym("oe")]
                            ]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_fut_cache_and_free",
            [
                [sym("fut"), sym("val")],
                [sym("res"), sym("val")],
                [sym("blk"), sym("i64")],
                [sym("is_err"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]]],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w2p_fut_can_cache", sym("fobj0"), sym("blk")], 0],
                    [sym("ret"), sym("res")]
                ],
                [
                    sym("let"),
                    [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]], [sym("freed"), sym("i64"), 0]],
                    [sym("call-void"), "rt_spin_lock", sym("flk")],
                    [sym("call-void"), "rt_w2p_tc_lock_set", 32],
                    [
                        sym("let"),
                        [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16], sym("blk")],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 64]], 0], 0]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8], [sym("val->i64"), sym("res")]],
                                [
                                    sym("store-rel"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("fobj")],
                                    16,
                                    [sym("if"), [sym("=="), sym("is_err"), 0], 0, 2]
                                ],
                                [sym("set!"), sym("freed"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                    [sym("call-void"), "rt_spin_unlock", sym("flk")],
                    [
                        sym("if"),
                        [sym("!="), sym("freed"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("blk")],
                            [sym("call-void"), "rt_w2p_fut_release_blk", sym("blk")]
                        ]
                    ],
                    [sym("ret"), sym("res")]
                ]
            ]
        ]
    ]

# Part 19 of the work-steal pool routine bundle assembled by xa-air-rt-w2p-pool-routines: rt_b_force (1 routine).
# local
def xa_air_rt_w2p_pool_part_19():
    return [
        [
            sym("routine"),
            "rt_b_force",
            [[sym("fut"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("val->i64"), sym("fut")]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("w"), 7], 5],
                                [
                                    sym("!="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                    176
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_fut"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("st"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 16]]],
                            [
                                sym("if"),
                                [sym("=="), sym("st"), 0],
                                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("st"), 2],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_fatal_str",
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]
                                    ],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("th"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]],
                                    [
                                        sym("rv"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                                            [sym("call-clo"), sym("th")],
                                            [sym("call"), "rt_w2p_wasm_call0", sym("th")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]],
                                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                                        [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                                        [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("ns"), 0],
                                                [sym("u>="), sym("fobj"), sym("ns")],
                                                [sym("u<"), sym("fobj"), sym("ne")]
                                            ],
                                            [
                                                sym("and"),
                                                [sym("!="), sym("os"), 0],
                                                [sym("u>="), sym("fobj"), sym("os")],
                                                [sym("u<"), sym("fobj"), sym("oe")]
                                            ]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8], [sym("val->i64"), sym("rv")]],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16, 0]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("rv")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_w2p_fut_drain_dead", [sym("tc-load"), sym("base")]],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("val->i64"), sym("fut")]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("w"), 7], 5],
                                [
                                    sym("!="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                    176
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_not_fut"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("st"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 16]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("st"), 0],
                                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("st"), 2],
                                [
                                    sym("let"),
                                    [[sym("av"), sym("ptr"), [sym("alloca"), 8]]],
                                    [
                                        sym("store"),
                                        sym("val"),
                                        sym("av"),
                                        0,
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]
                                    ],
                                    [sym("call-void"), "rt_b_error", 1, sym("av")],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("st"), 1],
                                [
                                    sym("let*"),
                                    [
                                        [sym("th"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]],
                                        [sym("rv"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th"), 0, 0]],
                                        [sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_w2p_fut_can_cache", sym("fobj0"), 0], 0],
                                        [
                                            sym("let"),
                                            [[sym("flk"), sym("i64"), [sym("sym-addr"), "rt_pool_fut_lock"]]],
                                            [sym("call-void"), "rt_spin_lock", sym("flk")],
                                            [sym("call-void"), "rt_w2p_tc_lock_set", 32],
                                            [
                                                sym("let"),
                                                [[sym("fobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16], 1],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fobj"), 8], [sym("val->i64"), sym("rv")]],
                                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16, 0]
                                                    ]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                                            [sym("call-void"), "rt_spin_unlock", sym("flk")]
                                        ]
                                    ],
                                    [sym("ret"), sym("rv")]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("blk"), sym("i64"), sym("st")],
                                    [sym("bst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("bst"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_sb_fut"]],
                                                [sym("ret"), [None]]
                                            ]
                                        ],
                                        [
                                            sym("let-mv"),
                                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0, 0, 1],
                                            [
                                                sym("if"),
                                                sym("ok"),
                                                [
                                                    sym("let"),
                                                    [[sym("saved_sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]], [sym("rv"), sym("val"), [None]]],
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("blk"), 56]], 0, 1],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("saved_sb"), 3],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                                                [
                                                                    sym("prev_blk"),
                                                                    sym("i64"),
                                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0]
                                                                ]
                                                            ],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 72, sym("prev_blk")],
                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0, sym("blk")],
                                                            [
                                                                sym("set!"),
                                                                sym("rv"),
                                                                [sym("call"), "rt_w2p_exec_future_inline_try", sym("blk"), sym("prev_blk")]
                                                            ]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [sym("tc-store"), sym("sandbox"), 0],
                                                            [sym("set!"), sym("rv"), [sym("call"), "rt_pool_exec_future", sym("blk")]],
                                                            [sym("tc-store"), sym("sandbox"), sym("saved_sb")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0], 3],
                                                        [
                                                            sym("let*"),
                                                            [
                                                                [
                                                                    sym("err_v"),
                                                                    sym("val"),
                                                                    [
                                                                        sym("call"),
                                                                        "rt_w2p_pool_dec_out",
                                                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40],
                                                                        1
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("emsg"),
                                                                    sym("val"),
                                                                    [
                                                                        sym("if"),
                                                                        [sym("=="), [sym("and"), [sym("val->i64"), sym("err_v")], 7], 2],
                                                                        sym("err_v"),
                                                                        [sym("call"), "rt_b_format_sexp", sym("err_v")]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("call"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("emsg"), sym("blk"), 1],
                                                            [
                                                                sym("let"),
                                                                [[sym("av"), sym("ptr"), [sym("alloca"), 8]]],
                                                                [sym("store"), sym("val"), sym("av"), 0, sym("emsg")],
                                                                [sym("call-void"), "rt_b_error", 1, sym("av")],
                                                                [sym("ret"), [None]]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("dv"),
                                                                sym("val"),
                                                                [
                                                                    sym("call"),
                                                                    "rt_w2p_pool_dec_out",
                                                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40],
                                                                    1
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("tailcall"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("dv"), sym("blk"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("=="), 1, 1],
                                    [sym("set!"), sym("bst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0]],
                                    [sym("if"), [sym("or"), [sym("=="), sym("bst"), 2], [sym("=="), sym("bst"), 3]], [sym("break")]],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_sb_fut"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [sym("sys-void"), sym("futex"), sym("blk"), 128, sym("bst"), 0, 0, 0]
                                ],
                                [
                                    sym("let"),
                                    [[sym("enc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("bst"), 2],
                                        [
                                            sym("let"),
                                            [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1]]],
                                            [sym("tailcall"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("dv"), sym("blk"), 0]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("err_msg"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1]],
                                            [
                                                sym("emsg"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("err_msg")], 7], 2],
                                                    sym("err_msg"),
                                                    [sym("call"), "rt_b_format_sexp", sym("err_msg")]
                                                ]
                                            ]
                                        ],
                                        [sym("call"), "rt_w2p_fut_cache_and_free", sym("fut"), sym("emsg"), sym("blk"), 1],
                                        [
                                            sym("let"),
                                            [[sym("av"), sym("ptr"), [sym("alloca"), 8]]],
                                            [sym("store"), sym("val"), sym("av"), 0, sym("emsg")],
                                            [sym("call-void"), "rt_b_error", 1, sym("av")],
                                            [sym("ret"), [None]]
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

# Part 20 of the work-steal pool routine bundle: wasm32 fresh-arena task helpers and unwind hooks (6 routines).
# local
def xa_air_rt_w2p_pool_part_20():
    return [
        [
            sym("routine"),
            "rt_w2p_wasm_arena_save",
            [[sym("sbuf"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("if"),
                        [sym("=="), sym("sbuf"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w2p_wasm_arena_unwind", 0], [sym("ret")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [sym("d"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
                            [sym("cd"), sym("i64"), [sym("if"), [sym("u>"), sym("d"), 64], 64, sym("d")]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("sbuf")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088]], 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 8, sym("cd")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 16, [sym("tc-load"), sym("arena-base")]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("sbuf")],
                            24,
                            [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 32, [sym("tc-load"), sym("arena-epoch")]],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("sbuf"), 40]],
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                            [sym("shl"), sym("cd"), 5]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cd"), 1],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2088]],
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                                [sym("shl"), sym("cd"), 3]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088]], 0, sym("sbuf")],
                        [sym("tc-store"), sym("arena-depth"), 0],
                        [sym("tc-store"), sym("arena-base"), 0],
                        [sym("tc-store"), sym("arena-epoch"), 0],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_wasm_arena_restore",
            [[sym("sbuf"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [sym("prev"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 0]],
                            [sym("cd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 8]],
                            [sym("abase"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 16]],
                            [sym("ep0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 24]],
                            [sym("aep"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sbuf")], 32]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088]], 0, sym("prev")],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 63424]],
                            [sym("i64->ptr"), [sym("+"), sym("sbuf"), 40]],
                            [sym("shl"), sym("cd"), 5]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("cd"), 1],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 72192]],
                                [sym("i64->ptr"), [sym("+"), sym("sbuf"), 2088]],
                                [sym("shl"), sym("cd"), 3]
                            ]
                        ],
                        [sym("tc-store"), sym("arena-depth"), sym("cd")],
                        [sym("tc-store"), sym("arena-epoch"), sym("aep")],
                        [
                            sym("if"),
                            [sym("=="), sym("cd"), 0],
                            [sym("progn"), [sym("tc-store"), sym("arena-base"), 0], [sym("ret")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]],
                                sym("ep0")
                            ],
                            [
                                sym("let"),
                                [[sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]], [sym("i"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("cd")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), sym("i"), 5]]],
                                        0,
                                        sym("ns")
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("tc-store"), sym("arena-base"), sym("ns")]
                            ],
                            [sym("tc-store"), sym("arena-base"), sym("abase")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("top"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), sym("tc"), 63424], [sym("shl"), [sym("-"), sym("cd"), 1], 5]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("top")],
                                16,
                                [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("top")], 16], 1]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_wasm_arena_unwind",
            [[sym("limit_ssp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let*"),
                        [
                            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                            [
                                sym("node"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088]], 0]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("node"), 0], [sym("u<"), sym("node"), sym("limit_ssp")]],
                            [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("node")],
                            [
                                sym("set!"),
                                sym("node"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70088]], 0]
                            ]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_wasm_call0",
            [[sym("th"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600]]]],
                        [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("call-clo"), sym("th")]]],
                            [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_wasm_call1",
            [[sym("fn"), sym("val")], [sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600]]]],
                        [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("a")]]],
                            [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2p_wasm_call2",
            [[sym("fn"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [
                        sym("let"),
                        [[sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2600]]]],
                        [sym("call-void"), "rt_w2p_wasm_arena_save", sym("sbuf")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("call-clo"), sym("fn"), sym("a"), sym("b")]]],
                            [sym("call-void"), "rt_w2p_wasm_arena_restore", sym("sbuf")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ]
    ]

# Returns Wave 2 Parallel work-stealing pool, pmap/pfold/par-run, and future routines.
def xa_air_rt_w2p_pool_routines():
    return xa_air_rt_w2p_concat(
        [
            xa_air_rt_w2p_pool_part_01(),
            xa_air_rt_w2p_pool_part_02(),
            xa_air_rt_w2p_pool_part_03(),
            xa_air_rt_w2p_pool_part_04(),
            xa_air_rt_w2p_pool_part_05(),
            xa_air_rt_w2p_pool_part_06(),
            xa_air_rt_w2p_pool_part_07(),
            xa_air_rt_w2p_pool_part_08(),
            xa_air_rt_w2p_pool_part_09(),
            xa_air_rt_w2p_pool_part_10(),
            xa_air_rt_w2p_pool_part_11(),
            xa_air_rt_w2p_pool_part_12(),
            xa_air_rt_w2p_pool_part_13(),
            xa_air_rt_w2p_pool_part_14(),
            [xa_air_rt_w2p_pool_ensure_init_form()],
            xa_air_rt_w2p_pool_part_15(),
            xa_air_rt_w2p_pool_part_16(),
            xa_air_rt_w2p_pool_part_16b(),
            [xa_air_rt_w2p_pfold_form()],
            [xa_air_rt_w2p_par_run_form()],
            xa_air_rt_w2p_pool_part_17(),
            xa_air_rt_w2p_pool_part_18(),
            xa_air_rt_w2p_pool_part_19(),
            xa_air_rt_w2p_pool_part_20()
        ]
    )

