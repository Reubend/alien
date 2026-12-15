# [Alien pure view (python) | 21 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks.
# local
def xa_air_rt_w2s_guard_part_01():
    return [[sym("routine"), "rt_sb_unlock_locks", [[sym("msg"), sym("val")]], sym("->"), None, [sym("attrs"), sym("noguard")], [
        sym("let*"),
        [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
                sym("locks"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("locks"), 0],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 1], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 2], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 4], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 8], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 16], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 32], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_lock"]], 0, 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("locks"), 64], 0],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_lock"]], 0, 0]
                ]
            ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 440]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 456]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 464]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63400]], 0, 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0, 0],
        [
            sym("let"),
            [
                [
                    sym("jht"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0]
                ],
                [
                    sym("jhsz"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0, 0],
            [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0, [None]],
            [sym("if"), [sym("!="), sym("jht"), 0], [sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]]
        ],
        [sym("tc-store"), sym("is-major"), 0],
        [sym("tc-store"), sym("mv-count"), 0],
        [
            sym("let"),
            [[sym("mv"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 232]]]],
            [sym("store"), sym("val"), sym("mv"), 0, [None]],
            [sym("store"), sym("val"), sym("mv"), 8, [None]],
            [sym("store"), sym("val"), sym("mv"), 16, [None]],
            [sym("store"), sym("val"), sym("mv"), 24, [None]]
        ],
        [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 3],
            [
                sym("let"),
                [
                    [
                        sym("stop_node"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63408]], 0]
                    ]
                ],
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
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("node"), 0], [sym("=="), sym("node"), sym("stop_node")]],
                            [sym("break")]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352]], 0], 1],
                            [sym("break")]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 280]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 288]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 296]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 304]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 480]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 488]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400]], 0]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nxt"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                            [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("maddr"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0]
                ],
                [
                    sym("msz"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("maddr"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                    [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("ebuf"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0]
                ],
                [
                    sym("esz"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, 0],
            [sym("if"), [sym("!="), sym("ebuf"), 0], [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]]
        ],
        [
            sym("let"),
            [
                [
                    sym("fdp1"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("fdp1"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                    [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1]]
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("pjob"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656]], 0]
                ],
                [
                    sym("pmbytes"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664]], 0]
                ],
                [
                    sym("pout"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672]], 0]
                ],
                [
                    sym("pcnt"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680]], 0]
                ],
                [
                    sym("pidx"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688]], 0]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69656]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69664]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69672]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69680]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69688]], 0, 0],
            [
                sym("if"),
                [sym("!="), sym("pout"), 0],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), sym("pidx")]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("pcnt")],
                        [
                            sym("let"),
                            [[sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pout")], sym("i"), 8, 0]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), [sym("and"), sym("e"), 7], 1], [sym("=="), [sym("and"), sym("e"), 7], 3]],
                                [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("e"), -8]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("pjob"), 0], [sym("!="), sym("pmbytes"), 0]],
                [sym("sys-void"), sym("munmap"), sym("pjob"), sym("pmbytes")]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("fblk"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69696]], 0, 0],
            [
                sym("while"),
                [sym("!="), sym("fblk"), 0],
                [
                    sym("let"),
                    [
                        [sym("nxt_fblk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 72]],
                        [sym("fenv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 32]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 72, 0],
                    [
                        sym("if"),
                        [sym("!="), sym("fenv"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 32, 0],
                            [sym("call-void"), "rt_w2p_msg_free", sym("fenv")]
                        ]
                    ],
                    [
                        sym("let-mv"),
                        [[sym("fenc"), sym("i64")], [sym("fok"), sym("i64")]],
                        [sym("call"), "rt_w2p_pool_try_enc", sym("msg"), 1],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 40, sym("fenc")]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("fblk")], 0, 3],
                    [sym("sys-void"), sym("futex"), sym("fblk"), 129, 2147483647, 0, 0, 0],
                    [sym("call-void"), "rt_w2p_fut_release_blk", sym("fblk")],
                    [sym("set!"), sym("fblk"), sym("nxt_fblk")]
                ]
            ]
        ]
    ]]]

# Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str.
# local
def xa_air_rt_w2s_guard_part_02():
    return [[sym("routine"), "rt_w2s_unwind_try_jit", [[sym("msg_in"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("call-void"), "rt_w2s_jev_memo_end"], [
        sym("let"),
        [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
                sym("stop_node"),
                sym("i64"),
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 3],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 63408]], 0],
                    0
                ]
            ],
            [sym("msg"), sym("val"), sym("msg_in")]
        ],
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
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("node"), 0], [sym("=="), sym("node"), sym("stop_node")]],
                    [sym("break")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352]], 0], 1],
                    [sym("break")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 280]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 288]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 296]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 304]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 480]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 488]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400]], 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("nxt"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("nxt")]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("maddr"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0]
                        ],
                        [
                            sym("msz"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("maddr"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                            [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("ebuf"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0]
                        ],
                        [
                            sym("esz"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("ebuf"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, 0],
                            [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("fdp1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("fdp1"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                            [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1]]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("node")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 33554432],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0, 0],
                [
                    sym("let"),
                    [[sym("stash0"), sym("val"), [sym("tc-load"), sym("root-stash")]]],
                    [sym("tc-store"), sym("root-stash"), [None]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("msg")], 7], 4],
                        [sym("set!"), sym("msg"), [sym("data"), "rt_d_w2s_msg_clo_jit"]]
                    ],
                    [
                        sym("set!"),
                        sym("msg"),
                        [sym("call"), "rt_jit_evacuate_val", sym("msg"), sym("node"), [sym("+"), sym("node"), 33554432]]
                    ],
                    [
                        sym("let"),
                        [[sym("sw"), sym("i64"), [sym("val->i64"), sym("stash0")]]],
                        [
                            sym("if"),
                            [sym("!="), sym("sw"), 7],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("sw"), 7], 0],
                                [sym("tc-store"), sym("root-stash"), sym("stash0")],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("sw"), 7], 4],
                                    [
                                        sym("tc-store"),
                                        sym("root-stash"),
                                        [sym("call"), "rt_jit_evacuate_val", sym("stash0"), sym("node"), [sym("+"), sym("node"), 33554432]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
            ]
        ],
        [sym("ret"), sym("msg")]
    ]], [
        sym("routine"),
        "rt_fatal_str",
        [[sym("msg"), sym("val")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard"), sym("noreturn")],
        [sym("call-void"), "rt_restore_heap_regs"],
        [
            sym("let"),
            [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
            [
                sym("if"),
                [sym("!="), sym("sb"), 0],
                [
                    sym("let"),
                    [[sym("tc"), sym("ptr"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]]]],
                    [sym("tc-store"), sym("stack-limit"), 0],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 2],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("tc"), 416, [sym("hp-get")]],
                            [
                                sym("let"),
                                [[sym("orig_hl"), sym("i64"), [sym("load"), sym("i64"), sym("tc"), 368]]],
                                [sym("if"), [sym("!="), sym("orig_hl"), 0], [sym("hl-set"), sym("orig_hl")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 3],
                        [
                            sym("let"),
                            [[sym("node"), sym("i64"), [sym("val->i64"), [sym("tc-load"), sym("jit-chain")]]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("node"), 0],
                                    [sym("!="), sym("node"), [sym("load"), sym("i64"), sym("tc"), 63408]]
                                ],
                                [sym("set!"), sym("msg"), [sym("call"), "rt_w2s_unwind_try_jit", sym("msg")]]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_sb_unlock_locks", sym("msg")],
                    [sym("call-void"), "rt_sb_longjmp", sym("msg")],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("let"),
            [
                [
                    sym("act_catch"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63392]
                ]
            ],
            [sym("call-void"), "rt_w2s_jev_memo_end"],
            [
                sym("if"),
                [sym("!="), sym("act_catch"), 0],
                [
                    sym("let"),
                    [[sym("av"), sym("ptr"), [sym("alloca"), 8]]],
                    [sym("store"), sym("val"), sym("av"), 0, sym("msg")],
                    [
                        sym("let"),
                        [
                            [
                                sym("_ign"),
                                sym("val"),
                                [
                                    sym("call-rt"),
                                    "rt_jit_invoke_tramp",
                                    sym("act_catch"),
                                    1,
                                    [sym("ptr->i64"), sym("av")],
                                    0,
                                    0,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        [sym("sys-void"), sym("exit_group"), 1],
                        [sym("ret")]
                    ]
                ]
            ]
        ],
        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
        [sym("call-void"), "rt_write_cstr", 2, sym("msg")],
        [sym("call-void"), "rt_fatal_nl", sym("msg")],
        [sym("call-void"), "rt_print_backtrace"],
        [sym("sys-void"), sym("exit_group"), 1],
        [sym("ret")]
    ]]

# Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught.
# local
def xa_air_rt_w2s_guard_part_03():
    return [
        [
            sym("routine"),
            "rt_b_error",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]]],
                [sym("call-void"), "rt_restore_heap_regs"],
                [
                    sym("let"),
                    [[sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]],
                    [
                        sym("if"),
                        [sym("=="), sym("sb"), 0],
                        [sym("tailcall"), "rt_w2s_error_uncaught", sym("argc"), [sym("i64->ptr"), sym("av")]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), sym("argc"), 0],
                        [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_error"]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("argc"), 1],
                        [sym("tailcall"), "rt_w2s_error_join_fatal", sym("argc"), [sym("i64->ptr"), sym("av")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("msg"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0]],
                            [sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("msg")], 7]]
                        ],
                        [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_fatal_str", sym("msg")]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("sb"), 2],
                                [sym("!="), sym("tg"), 0],
                                [sym("!="), sym("tg"), 3],
                                [sym("!="), sym("tg"), 7]
                            ],
                            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_err"]]
                        ],
                        [sym("tailcall"), "rt_w2s_error_format", sym("msg")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_error_format",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("msg")]]],
                [sym("tailcall"), "rt_fatal_str", sym("s")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_error_join_fatal",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [[sym("s"), sym("val"), [sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
                [sym("tailcall"), "rt_fatal_str", sym("s")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_error_join",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            [sym("val")],
            [sym("if"), [sym("<="), sym("argc"), 0], [sym("ret"), [sym("data"), "rt_d_msg_error"]]],
            [
                sym("let"),
                [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("argc")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("tg"),
                                    sym("i64"),
                                    [
                                        sym("and"),
                                        [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8, 0]],
                                        7
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("tg"), 0],
                                    [sym("!="), sym("tg"), 2],
                                    [sym("!="), sym("tg"), 3],
                                    [sym("!="), sym("tg"), 7]
                                ],
                                [sym("ret"), [sym("data"), "rt_d_w2s_msg_sb_err"]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("acc"),
                            sym("val"),
                            [sym("call"), "rt_w2s_error_part", [sym("load"), sym("val"), [sym("i64->ptr"), sym("av")], 0]]
                        ],
                        [sym("j"), sym("i64"), 1]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("argc")],
                        [
                            sym("let*"),
                            [
                                [sym("sp"), sym("val"), [sym("call"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_sp"]]],
                                [
                                    sym("part"),
                                    sym("val"),
                                    [
                                        sym("call"),
                                        "rt_w2s_error_part",
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("j"), 8, 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("sp"), sym("part")]]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ],
                    [sym("ret"), sym("acc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_error_part",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("if"), [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7], 2], [sym("ret"), sym("x")]],
            [sym("tailcall"), "rt_b_format_sexp", sym("x")]
        ],
        [
            sym("routine"),
            "rt_w2s_error_uncaught",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [
                    [
                        sym("act_catch"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63392]
                    ]
                ],
                [sym("call-void"), "rt_w2s_jev_memo_end"],
                [
                    sym("if"),
                    [sym("!="), sym("act_catch"), 0],
                    [
                        sym("let"),
                        [[sym("msg"), sym("val"), [sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
                        [
                            sym("let"),
                            [[sym("av"), sym("ptr"), [sym("alloca"), 8]]],
                            [sym("store"), sym("val"), sym("av"), 0, sym("msg")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_ign"),
                                        sym("val"),
                                        [
                                            sym("call-rt"),
                                            "rt_jit_invoke_tramp",
                                            sym("act_catch"),
                                            1,
                                            [sym("ptr->i64"), sym("av")],
                                            0,
                                            0,
                                            0,
                                            0
                                        ]
                                    ]
                                ],
                                [sym("sys-void"), sym("exit_group"), 1],
                                [sym("ret")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("av_i"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0]],
                [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_err_pfx"]],
                [
                    sym("if"),
                    [sym("<="), sym("argc"), 0],
                    [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_msg_error"]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("argc")],
                    [
                        sym("if"),
                        [sym(">"), sym("i"), 0],
                        [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_sp"]]
                    ],
                    [
                        sym("let"),
                        [[sym("arg"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av_i")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("arg")], 7], 2],
                            [sym("call-void"), "rt_write_cstr", 2, sym("arg")],
                            [
                                sym("let"),
                                [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("arg")]]],
                                [sym("call-void"), "rt_write_cstr", 2, sym("s")]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_write_cstr", 2, [sym("data"), "rt_d_nl"]],
                [sym("call-void"), "rt_print_backtrace"],
                [sym("sys-void"), sym("exit_group"), 1],
                [sym("ret")]
            ]
        ]
    ]

# Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap.
# local
def xa_air_rt_w2s_guard_part_04():
    return [
        [
            sym("routine"),
            "rt_sb_stack_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_stack"]]
            ],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_msg_stk_ovf"]]
        ],
        [
            sym("routine"),
            "rt_sandbox_stack_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_stack"]]
        ],
        [
            sym("routine"),
            "rt_sandbox_fuel_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_fuel"]]
        ],
        [
            sym("routine"),
            "rt_sandbox_mem_err",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424]], 0, 1]
            ],
            [sym("tailcall"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_mem"]]
        ],
        [
            sym("routine"),
            "rt_sandbox_tick",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("ptr"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]]],
                        [sym("f"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("tc"), 328], 1]]
                    ],
                    [sym("store"), sym("i64"), sym("tc"), 328, sym("f")],
                    [sym("if"), [sym("<"), sym("f"), 0], [sym("tailcall"), "rt_sandbox_fuel_err"]]
                ]
            ],
            [
                sym("let"),
                [[sym("slim"), sym("i64"), [sym("tc-load"), sym("stack-limit")]]],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("slim"), 0], [sym("u<="), [sym("fp-get")], sym("slim")]],
                    [sym("call-void"), "rt_sb_stack_err"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_sb_chk_cap",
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
        ]
    ]

# Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow.
# local
def xa_air_rt_w2s_guard_part_05():
    return [[sym("routine"), "rt_alloc_slow", [[sym("nbytes"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [
        sym("if"),
        [sym("u>"), sym("nbytes"), 536870912],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
    ], [sym("let*"), [
        [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("nbytes"), 0], 8, [sym("and"), [sym("+"), sym("nbytes"), 7], -8]]
        ],
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]
    ], [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
        [
            sym("let*"),
            [
                [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                [sym("sbhp"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 408]],
                [sym("used"), sym("i64"), [sym("-"), sym("cur_hp"), sym("sbhp")]],
                [sym("mlft"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336]]
            ],
            [
                sym("if"),
                [sym("u>"), sym("used"), sym("mlft")],
                [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0]]
            ],
            [
                sym("let"),
                [[sym("rem"), sym("i64"), [sym("-"), sym("mlft"), sym("used")]]],
                [
                    sym("if"),
                    [sym("u>"), sym("sz"), sym("rem")],
                    [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), sym("sz")]],
                        [sym("orig_hl"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 368]],
                        [sym("avail"), sym("i64"), [sym("-"), sym("orig_hl"), sym("cur_hp")]]
                    ],
                    [sym("store"), sym("i64"), sym("tc_p"), 336, sym("nrem")],
                    [
                        sym("if"),
                        [sym("u<="), sym("sz"), sym("avail")],
                        [
                            sym("let"),
                            [[sym("nhp"), sym("i64"), [sym("+"), sym("cur_hp"), sym("sz")]]],
                            [sym("hp-set"), sym("nhp")],
                            [sym("store"), sym("i64"), sym("tc_p"), 408, sym("nhp")],
                            [sym("store"), sym("i64"), sym("tc_p"), 416, sym("nhp")],
                            [
                                sym("hl-set"),
                                [
                                    sym("if"),
                                    [sym("u<"), sym("nrem"), [sym("-"), sym("avail"), sym("sz")]],
                                    [sym("+"), sym("nhp"), sym("nrem")],
                                    sym("orig_hl")
                                ]
                            ],
                            [sym("ret"), sym("cur_hp")]
                        ]
                    ],
                    [sym("hl-set"), sym("orig_hl")]
                ]
            ]
        ]
    ], [
        sym("let*"),
        [
            [sym("c0"), sym("i64"), [sym("hp-get")]],
            [sym("l0"), sym("i64"), [sym("hl-get")]],
            [sym("n0"), sym("i64"), [sym("+"), sym("c0"), sym("sz")]]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym("not"), [sym("and"), [sym("u>="), sym("n0"), sym("c0")], [sym("u<="), sym("n0"), sym("l0")]]],
                [
                    sym("or"),
                    [sym("u<"), sym("n0"), sym("c0")],
                    [sym("=="), [sym("call"), "rt_w1s_arena_grow", sym("n0")], 0]
                ]
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_w2s_large_old_p", sym("sz")], 0],
                    [
                        sym("let*"),
                        [
                            [sym("sbm"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [
                                sym("ac"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992]], 0],
                                    1048575
                                ]
                            ],
                            [sym("nsz0"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                            [sym("adep"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
                            [
                                sym("ac_lim"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("adep"), 0],
                                    [sym("-"), sym("ac"), [sym("shr"), sym("ac"), 2]],
                                    [sym("shr"), sym("ac"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0],
                                [sym("!="), sym("ac"), 0],
                                [sym("u<"), sym("nsz0"), sym("ac")],
                                [sym("u<="), sym("sz"), 131072],
                                [sym("u<="), sym("sz"), sym("ac_lim")],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122904]], 0], 0],
                                [sym("or"), [sym("=="), sym("sbm"), 0], [sym("=="), sym("sbm"), 3]]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000]], 0, sym("sz")],
                                [sym("call-void"), "rt_gc_entry"],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000]], 0, 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("cg"), sym("i64"), [sym("hp-get")]],
                                        [sym("lg"), sym("i64"), [sym("hl-get")]],
                                        [sym("ng"), sym("i64"), [sym("+"), sym("cg"), sym("sz")]],
                                        [sym("nsz1"), sym("i64"), [sym("tc-load"), sym("nursery-size")]],
                                        [
                                            sym("nlim"),
                                            sym("i64"),
                                            [
                                                sym("if"),
                                                [sym(">"), sym("adep"), 0],
                                                [sym("-"), sym("nsz1"), [sym("shr"), sym("nsz1"), 2]],
                                                [sym("shr"), sym("nsz1"), 1]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("u>="), sym("ng"), sym("cg")],
                                            [sym("u<="), sym("ng"), sym("lg")],
                                            [sym("u<="), sym("sz"), sym("nlim")]
                                        ],
                                        [sym("progn"), [sym("hp-set"), sym("ng")], [sym("ret"), sym("cg")]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sbm"), 2],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 408, [sym("hp-get")]]
                        ],
                        [
                            sym("let"),
                            [[sym("lp"), sym("i64"), [sym("call"), "rt_w2s_alloc_old_large", sym("sz")]]],
                            [
                                sym("if"),
                                [sym("=="), sym("sbm"), 2],
                                [
                                    sym("let*"),
                                    [
                                        [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                                        [sym("lhp"), sym("i64"), [sym("hp-get")]],
                                        [sym("lhl0"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 368]],
                                        [sym("lhl"), sym("i64"), [sym("if"), [sym("=="), sym("lhl0"), 0], [sym("hl-get")], sym("lhl0")]],
                                        [sym("lmlft"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336]],
                                        [
                                            sym("lavail"),
                                            sym("i64"),
                                            [sym("if"), [sym("u>="), sym("lhl"), sym("lhp")], [sym("-"), sym("lhl"), sym("lhp")], 0]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("tc_p"), 368, sym("lhl")],
                                    [sym("store"), sym("i64"), sym("tc_p"), 408, sym("lhp")],
                                    [sym("store"), sym("i64"), sym("tc_p"), 416, sym("lhp")],
                                    [
                                        sym("hl-set"),
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("lmlft"), sym("lavail")],
                                            [sym("+"), sym("lhp"), sym("lmlft")],
                                            sym("lhl")
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("lp")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_gc_entry"],
                [
                    sym("let*"),
                    [
                        [sym("c1"), sym("i64"), [sym("hp-get")]],
                        [sym("l1"), sym("i64"), [sym("hl-get")]],
                        [sym("n1"), sym("i64"), [sym("+"), sym("c1"), sym("sz")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("not"), [sym("and"), [sym("u>="), sym("n1"), sym("c1")], [sym("u<="), sym("n1"), sym("l1")]]],
                            [sym("=="), [sym("call"), "rt_w1s_nursery_lift", sym("n1")], 0]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_gc_grow_for", sym("sz")],
                            [
                                sym("let*"),
                                [
                                    [sym("c2"), sym("i64"), [sym("hp-get")]],
                                    [sym("l2"), sym("i64"), [sym("hl-get")]],
                                    [sym("n2"), sym("i64"), [sym("+"), sym("c2"), sym("sz")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("not"), [sym("and"), [sym("u>="), sym("n2"), sym("c2")], [sym("u<="), sym("n2"), sym("l2")]]],
                                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], [
        sym("let*"),
        [[sym("p"), sym("i64"), [sym("hp-get")]], [sym("np"), sym("i64"), [sym("+"), sym("p"), sym("sz")]]],
        [sym("hp-set"), sym("np")],
        [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
            [
                sym("let*"),
                [
                    [sym("tc_p"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
                    [sym("nhl"), sym("i64"), [sym("hl-get")]],
                    [sym("mlft2"), sym("i64"), [sym("load"), sym("i64"), sym("tc_p"), 336]],
                    [sym("avail2"), sym("i64"), [sym("-"), sym("nhl"), sym("np")]]
                ],
                [sym("store"), sym("i64"), sym("tc_p"), 368, sym("nhl")],
                [sym("store"), sym("i64"), sym("tc_p"), 408, sym("np")],
                [sym("store"), sym("i64"), sym("tc_p"), 416, sym("np")],
                [
                    sym("if"),
                    [sym("u<"), sym("mlft2"), sym("avail2")],
                    [sym("hl-set"), [sym("+"), sym("np"), sym("mlft2")]]
                ]
            ]
        ],
        [sym("ret"), sym("p")]
    ]]]]

# Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj.
# local
def xa_air_rt_w2s_guard_part_06():
    return [
        [
            sym("routine"),
            "rt_w2s_large_old_p",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("nsz"), sym("i64"), [sym("tc-load"), sym("nursery-size")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("nsz"), 0], [sym("=="), [sym("tc-load"), sym("nursery-start")], 0]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [
                            sym("lim"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), [sym("tc-load"), sym("arena-depth")], 0],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                                ],
                                [sym("-"), sym("nsz"), [sym("shr"), sym("nsz"), 2]],
                                [sym("shr"), sym("nsz"), 1]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("u<="), sym("sz"), sym("lim")], [sym("ret"), 0]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("or"), [sym("u<"), sym("nsz"), 4194304], [sym("u>"), sym("sz"), [sym("shl"), sym("nsz"), 2]]],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_alloc_old_large",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("i64"), [sym("call"), "rt_old_alloc", sym("sz")]]],
                [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                    [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0], sym("sz")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("p")],
                    0,
                    [sym("or"), [sym("shl"), sym("sz"), 8], 16]
                ],
                [sym("call-void"), "rt_w2s_rem_push_obj", sym("p")],
                [
                    sym("let"),
                    [[sym("ad"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                    [
                        sym("if"),
                        [sym(">"), sym("ad"), 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ent"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("tc-load"), sym("base")], 63424],
                                        [sym("shl"), [sym("-"), sym("ad"), 1], 5]
                                    ]
                                ],
                                [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16, [sym("or"), sym("fl"), 2]]
                        ]
                    ]
                ],
                [sym("ret"), sym("p")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_rem_push_obj",
            [[sym("obj"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cnt"), sym("i64"), [sym("tc-load"), sym("remset-count")]],
                    [sym("cap"), sym("i64"), [sym("tc-load"), sym("remset-cap")]],
                    [sym("buf"), sym("i64"), [sym("tc-load"), sym("remset-buf")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("buf"), 0], [sym(">="), sym("cnt"), sym("cap")]],
                    [
                        sym("let*"),
                        [
                            [sym("ncap"), sym("i64"), [sym("if"), [sym("<="), sym("cap"), 0], 512, [sym("shl"), sym("cap"), 1]]],
                            [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3]],
                            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("buf"), 0], [sym(">"), sym("cnt"), 0]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), sym("m")],
                                [sym("i64->ptr"), sym("buf")],
                                [sym("shl"), sym("cnt"), 3]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("buf"), 0], [sym(">"), sym("cap"), 0]],
                            [sym("sys-void"), sym("munmap"), sym("buf"), [sym("shl"), sym("cap"), 3]]
                        ],
                        [sym("set!"), sym("buf"), sym("m")],
                        [sym("tc-store"), sym("remset-buf"), sym("m")],
                        [sym("tc-store"), sym("remset-cap"), sym("ncap")]
                    ]
                ],
                [
                    sym("storex"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("buf")],
                    sym("cnt"),
                    8,
                    0,
                    [sym("or"), sym("obj"), 1]
                ],
                [sym("tc-store"), sym("remset-count"), [sym("+"), sym("cnt"), 1]]
            ]
        ]
    ]

# Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
# fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
def xa_air_rt_w2s_guard_routines():
    return xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_guard_part_01(),
            xa_air_rt_w2s_guard_part_02(),
            xa_air_rt_w2s_guard_part_03(),
            xa_air_rt_w2s_guard_part_04(),
            xa_air_rt_w2s_guard_part_05(),
            xa_air_rt_w2s_guard_part_06()
        ]
    )

# Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync.
# local
def xa_air_rt_w2s_jev_part_01():
    return [
        [
            sym("routine"),
            "rt_w2s_jev_charge",
            [[sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("left"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("left"), 0],
                    [
                        sym("if"),
                        [sym("u>="), sym("nbytes"), sym("left")],
                        [sym("progn"), [sym("call-void"), "rt_w2s_jev_memo_end"], [sym("call-void"), "rt_sandbox_mem_err"]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]],
                            0,
                            [sym("-"), sym("left"), sym("nbytes")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_depth_inc",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("d"),
                        sym("i64"),
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0], 1]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("d"), 256],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                        [sym("call-void"), "rt_w2s_jev_memo_end"],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_depth"]],
                        [sym("ret")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, sym("d")]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_depth_dec",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("d"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("d"), 0],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 448]],
                        0,
                        [sym("-"), sym("d"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_memo_end",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("ht"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0]
                    ],
                    [
                        sym("hbytes"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0, 0],
                [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0, [None]],
                [sym("if"), [sym("!="), sym("ht"), 0], [sym("sys-void"), sym("munmap"), sym("ht"), sym("hbytes")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_memo_sync",
            [[sym("ht"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("ep"),
                        sym("i64"),
                        [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ep"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32]],
                    [sym("ret")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                        [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0]],
                        [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16]],
                        [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48]],
                        [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                        [
                            sym("vv"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0]
                        ],
                        [sym("vv_p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("vv")], 5]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("slots")], 0, [sym("shl"), sym("cap"), 4]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("vlen")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("orig"),
                                    sym("val"),
                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("vv_p")], [sym("shl"), sym("i"), 1], 8, 16]
                                ],
                                [sym("ek"), sym("i64"), [sym("val->i64"), sym("orig")]],
                                [sym("k"), sym("i64"), [sym("shr"), sym("ek"), 3]],
                                [
                                    sym("j"),
                                    sym("i64"),
                                    [
                                        sym("and"),
                                        [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30]], -7046029254386353131],
                                        sym("mask")
                                    ]
                                ]
                            ],
                            [
                                sym("while"),
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("shl"), sym("j"), 4]],
                                    0
                                ],
                                [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("mask")]]
                            ],
                            [
                                sym("let"),
                                [[sym("off"), sym("i64"), [sym("shl"), sym("j"), 4]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off"), sym("ek")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("slots")],
                                    [sym("+"), sym("off"), 8],
                                    [sym("+"), sym("i"), 1]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32, sym("ep")]
                ]
            ]
        ]
    ]

# Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put.
# local
def xa_air_rt_w2s_jev_part_02():
    return [[
        sym("routine"),
        "rt_w2s_jev_memo_get",
        [[sym("src_val"), sym("val")]],
        sym("->"),
        [sym("val"), sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                    sym("ht"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0]
                ]
            ],
            [sym("if"), [sym("=="), sym("ht"), 0], [sym("ret"), [None], 0]],
            [sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
            [
                sym("let*"),
                [
                    [sym("key"), sym("i64"), [sym("val->i64"), sym("src_val")]],
                    [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0]],
                    [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                    [sym("k"), sym("i64"), [sym("shr"), sym("key"), 3]],
                    [
                        sym("idx"),
                        sym("i64"),
                        [
                            sym("and"),
                            [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30]], -7046029254386353131],
                            sym("mask")
                        ]
                    ],
                    [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48]]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("off"), sym("i64"), [sym("shl"), sym("idx"), 4]],
                            [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off")]]
                        ],
                        [sym("if"), [sym("=="), sym("ek"), 0], [sym("ret"), [None], 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("ek"), sym("key")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("sidx"),
                                        sym("i64"),
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("+"), sym("off"), 8]], 1]
                                    ],
                                    [
                                        sym("vv"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vv")], 5]],
                                        [sym("+"), [sym("shl"), sym("sidx"), 1], 1],
                                        8,
                                        16
                                    ],
                                    1
                                ]
                            ]
                        ],
                        [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1], sym("mask")]]
                    ]
                ],
                [sym("ret"), [None], 0]
            ]
        ]
    ], [sym("routine"), "rt_w2s_jev_memo_put", [[sym("src_val"), sym("val")], [sym("ev_val"), sym("val")]], sym("->"), None, [sym("let*"), [
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [
            sym("ht"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0]
        ]
    ], [
        sym("if"),
        [sym("=="), sym("ht"), 0],
        [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
            [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0, 128],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 24, 64],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("m")],
                32,
                [sym("+"), [sym("tc-load"), sym("gc-minor-cnt")], [sym("tc-load"), sym("gc-major-cnt")]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 40, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0, sym("m")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0, 4096],
            [sym("set!"), sym("ht"), sym("m")],
            [
                sym("let*"),
                [
                    [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 1040]],
                    [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), sym("vpp"), 0, [sym("or"), [sym("shl"), 1040, 8], 104]],
                [sym("store"), sym("i64"), sym("vpp"), 8, 128],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 128],
                    [sym("storex"), sym("val"), sym("vpp"), sym("i"), 8, 16, [None]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("store"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]],
                    0,
                    [sym("i64->val"), [sym("or"), sym("vp"), 5]]
                ]
            ]
        ]
    ], [
        sym("let"),
        [
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 0]],
            [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 8]],
            [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16]],
            [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24]]
        ],
        [
            sym("if"),
            [sym(">="), sym("vlen"), sym("vcap")],
            [
                sym("let*"),
                [
                    [sym("nvcap"), sym("i64"), [sym("shl"), sym("vcap"), 1]],
                    [sym("nlen"), sym("i64"), [sym("shl"), sym("nvcap"), 1]],
                    [sym("ntot"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("nvcap"), 4]]],
                    [sym("nvp"), sym("i64"), [sym("call"), "rt_alloc", sym("ntot")]],
                    [sym("nvpp"), sym("ptr"), [sym("i64->ptr"), sym("nvp")]],
                    [
                        sym("old_vv"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0]
                    ],
                    [sym("old_p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("old_vv")], 5]],
                    [sym("copy_cnt"), sym("i64"), [sym("shl"), sym("vlen"), 1]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), sym("nvpp"), 0, [sym("or"), [sym("shl"), sym("ntot"), 8], 104]],
                [sym("store"), sym("i64"), sym("nvpp"), 8, sym("nlen")],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nlen")],
                    [sym("storex"), sym("val"), sym("nvpp"), sym("i"), 8, 16, [None]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("set!"), sym("i"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("copy_cnt")],
                    [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), sym("nvp"), [sym("+"), 16, [sym("shl"), sym("i"), 3]]],
                        [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("old_p")], sym("i"), 8, 16]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("store"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]],
                    0,
                    [sym("i64->val"), [sym("or"), sym("nvp"), 5]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24, sym("nvcap")]
            ]
        ],
        [sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
        [
            sym("if"),
            [sym(">="), [sym("shl"), sym("cnt"), 1], sym("cap")],
            [
                sym("let*"),
                [
                    [
                        sym("old_bytes"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0]
                    ],
                    [sym("new_bytes"), sym("i64"), [sym("shl"), sym("old_bytes"), 1]],
                    [sym("new_cap"), sym("i64"), [sym("shl"), sym("cap"), 1]],
                    [sym("nmask"), sym("i64"), [sym("-"), sym("new_cap"), 1]],
                    [sym("nht"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("new_bytes"), 3, 34, -1, 0]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("nht"), 0], [sym("u>"), sym("nht"), -4096]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w2s_jev_memo_end"],
                        [sym("call-void"), "rt_gc_oom"],
                        [sym("ret")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 0, sym("new_cap")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 8, sym("cnt")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 16, sym("vlen")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("nht")],
                    24,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 24]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("nht")],
                    32,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ht")], 32]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nht")], 40, 0],
                [
                    sym("let"),
                    [
                        [sym("oslots"), sym("i64"), [sym("+"), sym("ht"), 48]],
                        [sym("nslots"), sym("i64"), [sym("+"), sym("nht"), 48]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cap")],
                        [
                            sym("let*"),
                            [
                                [sym("off"), sym("i64"), [sym("shl"), sym("i"), 4]],
                                [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oslots")], sym("off")]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ek"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("ev"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oslots")], [sym("+"), sym("off"), 8]]
                                        ],
                                        [sym("k"), sym("i64"), [sym("shr"), sym("ek"), 3]],
                                        [
                                            sym("j"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30]], -7046029254386353131],
                                                sym("nmask")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [
                                            sym("!="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("nslots")], [sym("shl"), sym("j"), 4]],
                                            0
                                        ],
                                        [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1], sym("nmask")]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("noff"), sym("i64"), [sym("shl"), sym("j"), 4]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nslots")], sym("noff"), sym("ek")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nslots")], [sym("+"), sym("noff"), 8], sym("ev")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("sys-void"), sym("munmap"), sym("ht"), sym("old_bytes")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0, sym("nht")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0, sym("new_bytes")],
                [sym("set!"), sym("ht"), sym("nht")],
                [sym("set!"), sym("cap"), sym("new_cap")]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("sk"), sym("i64"), [sym("val->i64"), sym("src_val")]],
                [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1]],
                [sym("k"), sym("i64"), [sym("shr"), sym("sk"), 3]],
                [
                    sym("idx"),
                    sym("i64"),
                    [
                        sym("and"),
                        [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 30]], -7046029254386353131],
                        sym("mask")
                    ]
                ],
                [sym("slots"), sym("i64"), [sym("+"), sym("ht"), 48]],
                [
                    sym("vv"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0]
                ],
                [sym("vp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("vv")], 5]]
            ],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let*"),
                    [
                        [sym("off"), sym("i64"), [sym("shl"), sym("idx"), 4]],
                        [sym("ek"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ek"), sym("sk")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sidx"),
                                    sym("i64"),
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slots")], [sym("+"), sym("off"), 8]], 1]
                                ]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("vp"), [sym("+"), 24, [sym("shl"), sym("sidx"), 4]]],
                                [sym("val->i64"), sym("ev_val")]
                            ],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ek"), 0],
                        [
                            sym("progn"),
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("vp"), [sym("+"), 16, [sym("shl"), sym("vlen"), 4]]],
                                sym("sk")
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("vp"), [sym("+"), 24, [sym("shl"), sym("vlen"), 4]]],
                                [sym("val->i64"), sym("ev_val")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 16, [sym("+"), sym("vlen"), 1]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slots")], sym("off"), sym("sk")],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("slots")],
                                [sym("+"), sym("off"), 8],
                                [sym("+"), sym("vlen"), 1]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ht")], 8, [sym("+"), sym("cnt"), 1]],
                            [sym("ret")]
                        ]
                    ],
                    [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1], sym("mask")]]
                ]
            ]
        ]
    ]]]]

# Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map.
# local
def xa_air_rt_w2s_jev_part_03():
    return [
        [
            sym("routine"),
            "rt_w2s_jev_rawbox",
            [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]],
                    [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u<"), sym("obj"), sym("lo")], [sym("u>="), sym("obj"), sym("hi")]],
                    [sym("ret"), sym("v")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                        [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]]
                    ],
                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    [
                        sym("let*"),
                        [
                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], sym("tg")]]
                        ],
                        [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("totb")],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), sym("tg")]]]],
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_tagbox1",
            [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w2s_jev_depth_inc"],
            [
                sym("let*"),
                [
                    [sym("w0"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("obj0"), sym("i64"), [sym("-"), sym("w0"), 5]],
                    [
                        sym("in_jit"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("in_jit"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("hdr0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0]],
                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr0"), 8]]
                        ],
                        [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                        [
                            sym("let*"),
                            [
                                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("dv"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj0")], sym("totb")],
                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("dst")], 8, [None]],
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
                            [
                                sym("let*"),
                                [
                                    [sym("f0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 8]],
                                    [sym("f1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("dv")], 5], 8],
                                    [sym("val->i64"), sym("f1")]
                                ],
                                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                                [sym("ret"), sym("dv")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("f0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 8]],
                        [sym("f1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]],
                        [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("val->i64"), sym("f1")],
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
                            [sym("call-void"), "rt_w2s_jev_depth_dec"],
                            [sym("ret"), sym("v")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("totb"),
                                sym("i64"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 8]
                            ]
                        ],
                        [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                        [
                            sym("let*"),
                            [
                                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("totb")],
                            [sym("call-void"), "rt_rem_slot", [sym("+"), sym("dst"), 8], [sym("val->i64"), sym("f1")]],
                            [
                                sym("let"),
                                [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]]],
                                [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                                [sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_jev_map",
            [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_w2s_jev_depth_inc"],
            [
                sym("let*"),
                [
                    [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                    [
                        sym("in_jit"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("in_jit"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w2s_jev_charge", 24],
                        [
                            sym("let*"),
                            [
                                [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                                [sym("dv"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0, 6312],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                8,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8]
                            ],
                            [sym("store"), sym("val"), sym("dp"), 16, [None]],
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
                            [
                                sym("let*"),
                                [
                                    [sym("r0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 16]],
                                    [sym("r1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("dv")], 5], 16],
                                    [sym("val->i64"), sym("r1")]
                                ],
                                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                                [sym("ret"), sym("dv")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("r0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj0")], 16]],
                        [sym("r1"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]],
                        [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("val->i64"), sym("r1")],
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 16]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
                            [sym("call-void"), "rt_w2s_jev_depth_dec"],
                            [sym("ret"), sym("v")]
                        ]
                    ],
                    [sym("call-void"), "rt_w2s_jev_charge", 24],
                    [
                        sym("let*"),
                        [
                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                            [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]]
                        ],
                        [sym("store"), sym("i64"), sym("dp"), 0, 6312],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            8,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 8]
                        ],
                        [sym("call-void"), "rt_rem_slot", [sym("+"), sym("dst"), 16], [sym("val->i64"), sym("r1")]],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]]],
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                            [sym("call-void"), "rt_w2s_jev_depth_dec"],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec.
# local
def xa_air_rt_w2s_jev_part_04():
    return [[
        sym("routine"),
        "rt_w2s_jev_hnode",
        [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w2s_jev_depth_inc"],
        [
            sym("let*"),
            [
                [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                [sym("hdr0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 0]],
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr0"), 8]],
                [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("totb"), 16], 3]],
                [
                    sym("in_jit"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
                        1,
                        0
                    ]
                ],
                [sym("dv"), sym("val"), sym("v")],
                [sym("cloned"), sym("i64"), 0],
                [sym("k"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("!="), sym("in_jit"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    [
                        sym("let*"),
                        [
                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            8,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("nslots")],
                            [sym("storex"), sym("val"), sym("dp"), sym("i"), 8, 16, [None]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]],
                        [sym("set!"), sym("cloned"), 1],
                        [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("nslots")],
                [
                    sym("let*"),
                    [
                        [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                        [
                            sym("ov"),
                            sym("val"),
                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src_i")], sym("k"), 8, 16]
                        ],
                        [sym("nv"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("cloned"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ov2"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("val->i64"), sym("nv")], [sym("val->i64"), sym("ov2")]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                            [sym("src2"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                                            [sym("j"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("dp"),
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src2")], 0]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("dp"),
                                            8,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src2")], 8]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("j"), sym("nslots")],
                                            [sym("storex"), sym("val"), sym("dp"), sym("j"), 8, 16, [None]],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ],
                                        [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]],
                                        [sym("set!"), sym("cloned"), 1],
                                        [sym("set!"), sym("j"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("j"), sym("k")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("el_j"),
                                                        sym("val"),
                                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src2")], sym("j"), 8, 16]
                                                    ],
                                                    [sym("dst_j"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5]]
                                                ],
                                                [
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    [sym("+"), sym("dst_j"), 16, [sym("*"), sym("j"), 8]],
                                                    [sym("val->i64"), sym("el_j")]
                                                ]
                                            ],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cloned"), 0],
                        [
                            sym("let"),
                            [[sym("dst_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5]]],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("dst_i"), 16, [sym("*"), sym("k"), 8]],
                                [sym("val->i64"), sym("nv")]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ],
            [
                sym("if"),
                [sym("=="), sym("in_jit"), 0],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
            ],
            [sym("call-void"), "rt_w2s_jev_depth_dec"],
            [sym("ret"), sym("dv")]
        ]
    ], [
        sym("routine"),
        "rt_w2s_jev_vec",
        [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("call-void"), "rt_w2s_jev_depth_inc"],
        [
            sym("let*"),
            [
                [sym("obj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj0")], 8]],
                [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("n"), 8]]],
                [
                    sym("in_jit"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("obj0"), sym("lo")], [sym("u<"), sym("obj0"), sym("hi")]],
                        1,
                        0
                    ]
                ],
                [sym("dv"), sym("val"), sym("v")],
                [sym("cloned"), sym("i64"), 0],
                [sym("k"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("!="), sym("in_jit"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    [
                        sym("let*"),
                        [
                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("store"), sym("i64"), sym("dp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                        [sym("store"), sym("i64"), sym("dp"), 8, sym("n")],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [sym("storex"), sym("val"), sym("dp"), sym("i"), 8, 16, [None]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]],
                        [sym("set!"), sym("cloned"), 1],
                        [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("k"), sym("n")],
                [
                    sym("let*"),
                    [
                        [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                        [
                            sym("ov"),
                            sym("val"),
                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src_i")], sym("k"), 8, 16]
                        ],
                        [sym("nv"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("cloned"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ov2"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("val->i64"), sym("nv")], [sym("val->i64"), sym("ov2")]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                            [sym("src2"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                                            [sym("j"), sym("i64"), 0]
                                        ],
                                        [sym("store"), sym("i64"), sym("dp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                                        [sym("store"), sym("i64"), sym("dp"), 8, sym("n")],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("j"), sym("n")],
                                            [sym("storex"), sym("val"), sym("dp"), sym("j"), 8, 16, [None]],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ],
                                        [sym("set!"), sym("dv"), [sym("i64->val"), [sym("or"), sym("dst"), 5]]],
                                        [sym("set!"), sym("cloned"), 1],
                                        [sym("set!"), sym("j"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("j"), sym("k")],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("el_j"),
                                                        sym("val"),
                                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("src2")], sym("j"), 8, 16]
                                                    ],
                                                    [sym("dst_j"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5]]
                                                ],
                                                [
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    [sym("+"), sym("dst_j"), 16, [sym("*"), sym("j"), 8]],
                                                    [sym("val->i64"), sym("el_j")]
                                                ]
                                            ],
                                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("cloned"), 0],
                        [
                            sym("let"),
                            [[sym("dst_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dv")], 5]]],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), sym("dst_i"), 16, [sym("*"), sym("k"), 8]],
                                [sym("val->i64"), sym("nv")]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
            ],
            [
                sym("if"),
                [sym("=="), sym("in_jit"), 0],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
            ],
            [sym("call-void"), "rt_w2s_jev_depth_dec"],
            [sym("ret"), sym("dv")]
        ]
    ]]

# Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair.
# local
def xa_air_rt_w2s_jev_part_05():
    return [[
        sym("routine"),
        "rt_w2s_jev_pair_mark_clean",
        [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("p"), sym("val"), sym("v")], [sym("i"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("clean_cnt")],
                [sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("p")],
                [
                    sym("set!"),
                    sym("p"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1]], 16]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ]
        ],
        [sym("call-void"), "rt_w2s_jev_depth_dec"],
        [sym("ret"), sym("v")]
    ], [
        sym("routine"),
        "rt_w2s_jev_pair_copy_prefix",
        [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")]],
        sym("->"),
        [sym("val"), sym("val")],
        [
            sym("let"),
            [
                [sym("head_res"), sym("val"), [None]],
                [sym("prev"), sym("val"), [None]],
                [sym("p"), sym("val"), sym("v")],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("clean_cnt")],
                [sym("call-void"), "rt_w2s_jev_charge", 24],
                [
                    sym("let*"),
                    [
                        [
                            sym("hd"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1]], 8]
                        ],
                        [sym("nc"), sym("val"), [sym("call"), "rt_b_cons", sym("hd"), [None]]]
                    ],
                    [sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("nc")],
                    [
                        sym("set!"),
                        sym("p"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p")], 1]], 16]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("val->i64"), sym("prev")], 7],
                        [sym("set!"), sym("head_res"), sym("nc")],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                            [sym("val->i64"), sym("nc")]
                        ]
                    ],
                    [sym("set!"), sym("prev"), sym("nc")]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
            ],
            [sym("ret"), sym("head_res"), sym("prev")]
        ]
    ], [
        sym("routine"),
        "rt_w2s_jev_pair_finish_prefix",
        [[sym("v"), sym("val")], [sym("clean_cnt"), sym("i64")], [sym("tail"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("head_res"), sym("val"), [None]], [sym("prev"), sym("val"), [None]]],
            [
                sym("let-mv"),
                [[sym("hp"), sym("val")], [sym("pv"), sym("val")]],
                [sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
                [sym("set!"), sym("head_res"), sym("hp")],
                [sym("set!"), sym("prev"), sym("pv")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("prev")], 7],
                [sym("set!"), sym("head_res"), sym("tail")],
                [
                    sym("call-void"),
                    "rt_rem_slot",
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                    [sym("val->i64"), sym("tail")]
                ]
            ],
            [sym("call-void"), "rt_w2s_jev_depth_dec"],
            [sym("ret"), sym("head_res")]
        ]
    ], [sym("routine"), "rt_w2s_jev_pair", [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]], sym("->"), [sym("val")], [sym("call-void"), "rt_w2s_jev_depth_inc"], [
        sym("let"),
        [
            [sym("cur"), sym("val"), sym("v")],
            [sym("clean_cnt"), sym("i64"), 0],
            [sym("dirty_has_eh"), sym("i64"), 0],
            [sym("first_eh"), sym("val"), [None]]
        ],
        [
            sym("while"),
            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
            [
                sym("let"),
                [[sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cur")], 1]]],
                [
                    sym("if"),
                    [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("hi")]],
                    [sym("break")]
                ],
                [
                    sym("let-mv"),
                    [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                    [sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
                    [
                        sym("if"),
                        [sym("!="), sym("hit"), 0],
                        [
                            sym("if"),
                            [sym("=="), [sym("val->i64"), sym("cached")], [sym("val->i64"), sym("cur")]],
                            [sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
                            [sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("cached")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("eh"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]],
                        [
                            sym("hd2"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("val->i64"), sym("eh")], [sym("val->i64"), sym("hd2")]],
                        [
                            sym("progn"),
                            [sym("set!"), sym("first_eh"), sym("eh")],
                            [sym("set!"), sym("dirty_has_eh"), 1],
                            [sym("break")]
                        ]
                    ],
                    [sym("set!"), sym("clean_cnt"), [sym("+"), sym("clean_cnt"), 1]],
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
            [sym("!="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
            [
                sym("let"),
                [[sym("acc"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("acc")], [sym("val->i64"), sym("cur")]],
                    [sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
                    [sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("acc")]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("head_res"), sym("val"), [None]], [sym("prev"), sym("val"), [None]]],
            [
                sym("let-mv"),
                [[sym("hp"), sym("val")], [sym("pv"), sym("val")]],
                [sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
                [sym("set!"), sym("head_res"), sym("hp")],
                [sym("set!"), sym("prev"), sym("pv")]
            ],
            [
                sym("if"),
                [sym("!="), sym("dirty_has_eh"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_w2s_jev_charge", 24],
                    [
                        sym("let"),
                        [[sym("nc"), sym("val"), [sym("call"), "rt_b_cons", sym("first_eh"), [None]]]],
                        [sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
                        [
                            sym("if"),
                            [sym("=="), [sym("val->i64"), sym("prev")], 7],
                            [sym("set!"), sym("head_res"), sym("nc")],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                                [sym("val->i64"), sym("nc")]
                            ]
                        ],
                        [sym("set!"), sym("prev"), sym("nc")],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                        ]
                    ]
                ]
            ],
            [
                sym("while"),
                [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                [
                    sym("let-mv"),
                    [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                    [sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
                    [
                        sym("if"),
                        [sym("!="), sym("hit"), 0],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("val->i64"), sym("prev")], 7],
                                [sym("set!"), sym("head_res"), sym("cached")],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                                    [sym("val->i64"), sym("cached")]
                                ]
                            ],
                            [sym("call-void"), "rt_w2s_jev_depth_dec"],
                            [sym("ret"), sym("head_res")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w2s_jev_charge", 24],
                [
                    sym("let"),
                    [[sym("nc"), sym("val"), [sym("call"), "rt_b_cons", [None], [None]]]],
                    [sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
                    [
                        sym("if"),
                        [sym("=="), [sym("val->i64"), sym("prev")], 7],
                        [sym("set!"), sym("head_res"), sym("nc")],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                            [sym("val->i64"), sym("nc")]
                        ]
                    ],
                    [sym("set!"), sym("prev"), sym("nc")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hd"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                            ],
                            [sym("eh"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("nc")], 1], 8],
                            [sym("val->i64"), sym("eh")]
                        ],
                        [
                            sym("set!"),
                            sym("cur"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                        ]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("acc"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
                [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("prev")], 7],
                    [sym("set!"), sym("head_res"), sym("acc")],
                    [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 1], 16],
                        [sym("val->i64"), sym("acc")]
                    ]
                ],
                [sym("call-void"), "rt_w2s_jev_depth_dec"],
                [sym("ret"), sym("head_res")]
            ]
        ]
    ]]]

# Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain.
# local
def xa_air_rt_w2s_jev_part_06():
    return [[sym("routine"), "rt_w2s_jev_rec", [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]], sym("->"), [sym("val")], [
        sym("let*"),
        [
            [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
        ],
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("w"), 7]],
            [sym("ret"), sym("v")]
        ],
        [
            sym("let*"),
            [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                    sym("bud"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("bud"), 0],
                [
                    sym("let"),
                    [[sym("nb"), sym("i64"), [sym("-"), sym("bud"), 1]]],
                    [
                        sym("if"),
                        [sym("<="), sym("nb"), 0],
                        [sym("progn"), [sym("call-void"), "rt_w2s_jev_memo_end"], [sym("call-void"), "rt_sandbox_mem_err"]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, sym("nb")]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 4],
            [
                sym("progn"),
                [sym("call-void"), "rt_w2s_jev_memo_end"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_clo_jit"]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
                [
                    sym("in_jit"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("obj"), sym("lo")], [sym("u<"), sym("obj"), sym("hi")]],
                        1,
                        0
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 3],
                [
                    sym("let*"),
                    [
                        [sym("sv"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("so"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sv")], 2]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), sym("in_jit"), 0],
                            [sym("and"), [sym("u>="), sym("so"), sym("lo")], [sym("u<"), sym("so"), sym("hi")]]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("let-mv"),
                                [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                                [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                                [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8]],
                                    [sym("chgb"), sym("i64"), [sym("+"), 32, [sym("and"), [sym("+"), sym("slen"), 24], -8]]]
                                ],
                                [sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
                                [
                                    sym("let"),
                                    [[sym("res"), sym("val"), [sym("call"), "rt_b_string_to_symbol", sym("sv")]]],
                                    [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                                    [sym("ret"), sym("res")]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), sym("v")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 6],
                [
                    sym("progn"),
                    [sym("if"), [sym("=="), sym("in_jit"), 0], [sym("ret"), sym("v")]],
                    [
                        sym("let-mv"),
                        [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                        [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                        [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                    ],
                    [sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 2],
                [
                    sym("progn"),
                    [sym("if"), [sym("=="), sym("in_jit"), 0], [sym("ret"), sym("v")]],
                    [
                        sym("let-mv"),
                        [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                        [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                        [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                            [sym("chgb"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 24], -8]]
                        ],
                        [sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("res"),
                                    sym("val"),
                                    [sym("call"), "rt_w2s_str_from_buf", [sym("+"), sym("obj"), 16], sym("slen")]
                                ]
                            ],
                            [sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 1],
                [
                    sym("progn"),
                    [
                        sym("let-mv"),
                        [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                        [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                        [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                    ],
                    [sym("tailcall"), "rt_w2s_jev_pair", sym("v"), sym("lo"), sym("hi")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("tg"), 5],
                [
                    sym("let"),
                    [
                        [
                            sym("sub"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sub"), 56],
                            [sym("=="), sym("sub"), 72],
                            [sym("=="), sym("sub"), 88],
                            [sym("=="), sym("sub"), 136],
                            [sym("=="), sym("sub"), 184],
                            [sym("=="), sym("sub"), 208],
                            [sym("=="), sym("sub"), 216],
                            [sym("=="), sym("sub"), 248]
                        ],
                        [
                            sym("progn"),
                            [sym("if"), [sym("=="), sym("in_jit"), 0], [sym("ret"), sym("v")]],
                            [
                                sym("let-mv"),
                                [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                                [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                                [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                            ],
                            [sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), sym("sub"), 104],
                            [sym("=="), sym("sub"), 232],
                            [sym("=="), sym("sub"), 168],
                            [sym("=="), sym("sub"), 40],
                            [sym("=="), sym("sub"), 64],
                            [sym("=="), sym("sub"), 120],
                            [sym("=="), sym("sub"), 152],
                            [sym("=="), sym("sub"), 176],
                            [sym("=="), sym("sub"), 200]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("let-mv"),
                                [[sym("cached"), sym("val")], [sym("hit"), sym("i64")]],
                                [sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                                [sym("if"), [sym("!="), sym("hit"), 0], [sym("ret"), sym("cached")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 104],
                                [sym("tailcall"), "rt_w2s_jev_vec", sym("v"), sym("lo"), sym("hi")]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 232],
                                [sym("tailcall"), "rt_w2s_jev_hnode", sym("v"), sym("lo"), sym("hi")]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 168],
                                [sym("tailcall"), "rt_w2s_jev_map", sym("v"), sym("lo"), sym("hi")]
                            ],
                            [sym("tailcall"), "rt_w2s_jev_tagbox1", sym("v"), sym("lo"), sym("hi")]
                        ]
                    ]
                ]
            ],
            [sym("ret"), sym("v")]
        ]
    ]], [
        sym("routine"),
        "rt_jit_evacuate_val",
        [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("if"),
            [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", [sym("val->i64"), sym("v")]], 0],
            [sym("ret"), [None]]
        ],
        [
            sym("let*"),
            [
                [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
                [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("w"), 7]],
                [sym("ret"), sym("v")]
            ],
            [
                sym("let"),
                [[sym("res"), sym("val"), [sym("call"), "rt_w2s_jev_rec", sym("v"), sym("lo"), sym("hi")]]],
                [sym("call-void"), "rt_w2s_jev_memo_end"],
                [sym("ret"), sym("res")]
            ]
        ]
    ], [
        sym("routine"),
        "rt_w2s_cleanup_jit_chain",
        [[sym("stop_node"), sym("i64")], [sym("kept_in"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]], [sym("kept"), sym("val"), sym("kept_in")]],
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
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("node"), 0], [sym("=="), sym("node"), sym("stop_node")]],
                        [sym("break")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0, 0],
                    [
                        sym("set!"),
                        sym("kept"),
                        [sym("call"), "rt_jit_evacuate_val", sym("kept"), sym("node"), [sym("+"), sym("node"), 33554432]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("nxt"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                        [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                    ]
                ]
            ],
            [sym("ret"), sym("kept")]
        ]
    ]]

# Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
# map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
def xa_air_rt_w2s_jev_routines():
    return xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_jev_part_01(),
            xa_air_rt_w2s_jev_part_02(),
            xa_air_rt_w2s_jev_part_03(),
            xa_air_rt_w2s_jev_part_04(),
            xa_air_rt_w2s_jev_part_05(),
            xa_air_rt_w2s_jev_part_06()
        ]
    )

# Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps.
# local
def xa_air_rt_w2s_sb_part_01():
    return [
        [
            sym("routine"),
            "rt_sb_parse_cap_tok",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("buf")]]],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 2],
                    [
                        sym("let"),
                        [
                            [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]]],
                            [sym("c1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]]]
                        ],
                        [sym("if"), [sym("and"), [sym("=="), sym("c0"), 105], [sym("=="), sym("c1"), 111]], [sym("ret"), 1]],
                        [sym("if"), [sym("and"), [sym("=="), sym("c0"), 102], [sym("=="), sym("c1"), 115]], [sym("ret"), 6]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 3],
                    [
                        sym("let"),
                        [
                            [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]]],
                            [sym("c1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]]],
                            [sym("c2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2]]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 110], [sym("=="), sym("c1"), 101], [sym("=="), sym("c2"), 116]],
                            [sym("ret"), 8]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 106], [sym("=="), sym("c1"), 105], [sym("=="), sym("c2"), 116]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 102], [sym("=="), sym("c1"), 102], [sym("=="), sym("c2"), 105]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 116], [sym("=="), sym("c1"), 114], [sym("=="), sym("c2"), 121]],
                            [sym("ret"), 128]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("c0"), 100], [sym("=="), sym("c1"), 121], [sym("=="), sym("c2"), 110]],
                            [sym("ret"), 256]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 4],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]], 101],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]], 120],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2]], 101],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3]], 99]
                        ],
                        [sym("ret"), 16],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 5],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]], 102],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]], 115],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2]], 45],
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3]], 114]
                            ],
                            [
                                sym("let"),
                                [[sym("c4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 4]]]],
                                [sym("if"), [sym("=="), sym("c4"), 111], [sym("ret"), 2]],
                                [sym("if"), [sym("=="), sym("c4"), 119], [sym("ret"), 6]]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("n"), 6],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]], 97],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]], 99],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 2]], 116],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 3]], 111],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 4]], 114],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 5]], 115]
                        ],
                        [sym("ret"), 32]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_sb_is_all_str",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("slen"), 1],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 16]], 42]
                    ],
                    [sym("ret"), 191]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("slen"), 3],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 16]], 97],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 17]], 108],
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), 18]], 108]
                    ],
                    [sym("ret"), 191]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w2s_sb_parse_str_csv",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                    [sym("base_p"), sym("i64"), [sym("+"), sym("obj"), 16]],
                    [sym("i"), sym("i64"), 0],
                    [sym("mask"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("start"), sym("i64"), sym("i")]],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("i"), sym("slen")],
                                [
                                    sym("!="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("base_p")], sym("i")]],
                                    44
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("set!"),
                            sym("mask"),
                            [
                                sym("or"),
                                sym("mask"),
                                [
                                    sym("call"),
                                    "rt_sb_parse_cap_tok",
                                    [sym("+"), sym("base_p"), sym("start")],
                                    [sym("-"), sym("i"), sym("start")]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), sym("mask")]
            ]
        ],
        [
            sym("routine"),
            "rt_sb_parse_caps",
            [[sym("caps"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("caps")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("w"), 7], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 2], [sym("=="), sym("tg"), 3]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("sv"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("tg"), 2],
                                    sym("caps"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 3]], 8]
                                ]
                            ],
                            [sym("allm"), sym("i64"), [sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
                        ],
                        [sym("if"), [sym("!="), sym("allm"), 0], [sym("ret"), sym("allm")]],
                        [sym("tailcall"), "rt_w2s_sb_parse_str_csv", sym("sv")]
                    ]
                ],
                [sym("if"), [sym("!="), sym("tg"), 1], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("hd"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 8]],
                        [sym("tl"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]], 16]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("val->i64"), sym("tl")], 7],
                        [
                            sym("let*"),
                            [
                                [sym("hw"), sym("i64"), [sym("val->i64"), sym("hd")]],
                                [sym("htg"), sym("i64"), [sym("and"), sym("hw"), 7]]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("htg"), 2], [sym("=="), sym("htg"), 3]],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("sv"),
                                            sym("val"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("htg"), 2],
                                                sym("hd"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("hw"), 3]], 8]
                                            ]
                                        ],
                                        [sym("allm"), sym("i64"), [sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
                                    ],
                                    [sym("if"), [sym("!="), sym("allm"), 0], [sym("ret"), sym("allm")]],
                                    [
                                        sym("ret"),
                                        [
                                            sym("call"),
                                            "rt_sb_parse_cap_tok",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("sv")], 2], 16],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sv")], 2]], 8]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("cur"), sym("val"), sym("caps")], [sym("mask"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                    ],
                                    [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
                                    [sym("etg"), sym("i64"), [sym("and"), sym("ew"), 7]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("etg"), 2], [sym("=="), sym("etg"), 3]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("sv"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("etg"), 2],
                                                    sym("el"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 3]], 8]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("mask"),
                                            [
                                                sym("or"),
                                                sym("mask"),
                                                [
                                                    sym("call"),
                                                    "rt_sb_parse_cap_tok",
                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("sv")], 2], 16],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sv")], 2]], 8]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("cur"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                            ]
                        ],
                        [sym("ret"), sym("mask")]
                    ]
                ]
            ]
        ]
    ]

# Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler.
# local
def xa_air_rt_w2s_unbacked_jit_routines():
    return [
        [
            sym("routine"),
            "rt_aot_jit_call",
            [[sym("forms"), sym("val")], [sym("fn_name"), sym("val")], [sym("args"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
                    [sym("ret"), [None]]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7], 2],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
            ],
            [sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_aot_jit_cli_exec",
            [[sym("forms"), sym("val")], [sym("fn_name"), sym("i64")], [sym("args"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_aot_jit_unwind",
            [[sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), sym("msg")]
        ],
        [
            sym("routine"),
            "rt_sb_unlock_locks_nopar",
            [[sym("msg"), sym("val")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("locks"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("locks"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 1], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 2], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 4], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 8], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l1_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 16], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ux_fd_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 32], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_fut_lock"]], 0, 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("locks"), 64], 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_lock"]], 0, 0]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 440]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 456]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 464]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 63400]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0, 0],
                [
                    sym("let"),
                    [
                        [
                            sym("jht"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0]
                        ],
                        [
                            sym("jhsz"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69728]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69736]], 0, 0],
                    [sym("store"), sym("val"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69744]], 0, [None]],
                    [sym("if"), [sym("!="), sym("jht"), 0], [sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]]
                ],
                [sym("tc-store"), sym("is-major"), 0],
                [sym("tc-store"), sym("mv-count"), 0],
                [
                    sym("let"),
                    [[sym("mv"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 232]]]],
                    [sym("store"), sym("val"), sym("mv"), 0, [None]],
                    [sym("store"), sym("val"), sym("mv"), 8, [None]],
                    [sym("store"), sym("val"), sym("mv"), 16, [None]],
                    [sym("store"), sym("val"), sym("mv"), 24, [None]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("maddr"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0]
                        ],
                        [
                            sym("msz"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("maddr"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                            [sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("ebuf"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0]
                        ],
                        [
                            sym("esz"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65504]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65512]], 0, 0],
                    [sym("if"), [sym("!="), sym("ebuf"), 0], [sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("fdp1"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("fdp1"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65520]], 0, 0],
                            [sym("sys-void"), sym("close"), [sym("-"), sym("fdp1"), 1]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call.
# local
def xa_air_rt_w2s_sb_part_02():
    return [[sym("routine"), "rt_b_xa_jit_call", [[sym("forms"), sym("val")], [sym("fn_name"), sym("val")], [sym("args"), sym("val")]], sym("->"), [sym("val")], [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
            [sym("ret"), [None]]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7], 2],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
    ], [sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")], [sym("let"), [
        [
            sym("comp_clo"),
            sym("val"),
            [
                sym("call"),
                "rt_w2s_host_export_cached",
                8,
                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_comp"]], 2], 16]
            ]
        ]
    ], [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("comp_clo")], 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
            [sym("ret"), [None]]
        ]
    ], [sym("let*"), [
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [sym("sb0"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
        [
            sym("saved_jrs"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0]
        ],
        [
            sym("saved_jre"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0]
        ],
        [
            sym("saved_exp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0]
        ],
        [
            sym("saved_ini"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0]
        ],
        [
            sym("saved_480"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0]
        ],
        [
            sym("saved_488"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0]
        ],
        [
            sym("saved_chain"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
        ],
        [sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_acquire"]]
    ], [
        sym("if"),
        [sym("<="), sym("jit_buf"), 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [None]]
        ]
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554352]],
        0,
        [sym("if"), [sym("=="), sym("sb0"), 3], 1, 0]
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554360]],
        0,
        sym("saved_jrs")
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554368]],
        0,
        sym("saved_jre")
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376]],
        0,
        sym("saved_exp")
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554384]],
        0,
        sym("saved_ini")
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554392]],
        0,
        sym("saved_480")
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554400]],
        0,
        sym("saved_488")
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408]], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416]], 0, 0], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424]],
        0,
        sym("saved_chain")
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("jit_buf")], [sym("let*"), [
        [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
        [
            sym("cargs"),
            sym("val"),
            [
                sym("call"),
                "rt_b_cons",
                sym("forms"),
                [
                    sym("call"),
                    "rt_b_cons",
                    sym("symalist"),
                    [sym("call"), "rt_b_cons", [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3]], [None]]
                ]
            ]
        ],
        [sym("pkg"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]
    ], [
        sym("let-mv"),
        [
            [sym("init_fn"), sym("i64")],
            [sym("jit_exp"), sym("i64")],
            [sym("r_start"), sym("i64")],
            [sym("r_end"), sym("i64")]
        ],
        [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
        [
            sym("if"),
            [sym("=="), sym("init_fn"), 0],
            [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("let"),
            [
                [sym("saved_ct"), sym("i64"), [sym("tc-load"), sym("catch-top")]],
                [
                    sym("saved_224"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224]], 0]
                ]
            ],
            [
                sym("if"),
                [sym("!="), sym("saved_ct"), 0],
                [
                    sym("let"),
                    [[sym("rec"), sym("i64"), [sym("+"), sym("saved_ct"), 32]]],
                    [
                        sym("if"),
                        [sym("=="), sym("rec"), [sym("+"), sym("tc"), 63392]],
                        [sym("set!"), sym("rec"), [sym("+"), sym("tc"), 66624]],
                        [
                            sym("if"),
                            [sym("u>="), sym("rec"), [sym("+"), sym("tc"), 69632]],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                                [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                                [sym("call-void"), "rt_err_catch_depth"],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("rec")]]],
                        [sym("store"), sym("i64"), sym("rp"), 0, sym("saved_ct")],
                        [sym("store"), sym("i64"), sym("rp"), 8, [sym("fp-get")]],
                        [sym("store"), sym("i64"), sym("rp"), 16, [sym("ptr->i64"), [sym("alloca"), 8]]],
                        [sym("store"), sym("i64"), sym("rp"), 24, [sym("sym-addr"), "rt_bad_ret"]],
                        [sym("tc-store"), sym("catch-top"), sym("rec")]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("saved_480"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, sym("saved_jrs")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, sym("saved_jre")]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("r_start")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("r_end")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("jit_exp")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("init_fn")],
            [
                sym("let"),
                [
                    [
                        sym("_init_ign"),
                        sym("val"),
                        [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("fn_clo"),
                            sym("val"),
                            [
                                sym("call"),
                                "rt_find_export",
                                sym("jit_exp"),
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("fn_name")], 2], 16]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("val->i64"), sym("fn_clo")], 0],
                        [
                            sym("progn"),
                            [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224]], 0, sym("saved_224")],
                            [sym("tc-store"), sym("mv-count"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("saved_jrs")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("saved_jre")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("saved_exp")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("saved_ini")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, sym("saved_480")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, sym("saved_488")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                            [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("args")]]],
                        [sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 224]], 0, sym("saved_224")],
                        [sym("tc-store"), sym("mv-count"), 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ev_res"),
                                    sym("val"),
                                    [
                                        sym("call"),
                                        "rt_jit_evacuate_val",
                                        sym("raw_res"),
                                        sym("jit_buf"),
                                        [sym("+"), sym("jit_buf"), 33554432]
                                    ]
                                ],
                                [sym("stash0"), sym("val"), [sym("tc-load"), sym("root-stash")]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("val->i64"), sym("stash0")], 7],
                                [
                                    sym("tc-store"),
                                    sym("root-stash"),
                                    [
                                        sym("call"),
                                        "rt_jit_evacuate_val",
                                        sym("stash0"),
                                        sym("jit_buf"),
                                        [sym("+"), sym("jit_buf"), 33554432]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("saved_jrs")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("saved_jre")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("saved_exp")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("saved_ini")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, sym("saved_480")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, sym("saved_488")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                            [sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                            [sym("ret"), sym("ev_res")]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]]

# Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec.
# local
def xa_air_rt_w2s_sb_part_03():
    return [[
        sym("routine"),
        "rt_w2s_jit_cli_cleanup",
        None,
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                    sym("node"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
                ]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("node"), 0],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554352]], 0], 2]
                ],
                [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 280]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554360]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 288]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554368]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 296]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554376]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 304]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554384]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 480]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554392]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 488]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554400]], 0]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("nxt"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("node"), 33554424]], 0]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                0
                            ],
                            [sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                        ]
                    ]
                ]
            ]
        ]
    ], [sym("routine"), "rt_w2s_jit_cli_exec", [[sym("forms"), sym("val")], [sym("call_name_cstr"), sym("i64")], [sym("call_args"), sym("val")]], sym("->"), [sym("val")], [
        sym("let"),
        [
            [
                sym("comp_clo"),
                sym("val"),
                [
                    sym("call"),
                    "rt_w2s_host_export_cached",
                    8,
                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_comp"]], 2], 16]
                ]
            ],
            [sym("dem_clo"), sym("val"), [sym("i64->val"), 0]]
        ],
        [
            sym("if"),
            [sym("=="), [sym("val->i64"), sym("comp_clo")], 0],
            [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("call_name_cstr"), 0],
            [
                sym("set!"),
                sym("dem_clo"),
                [
                    sym("call"),
                    "rt_find_export",
                    [sym("sym-addr"), "xa_exports_table"],
                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_dem"]], 2], 16]
                ]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                    sym("saved_jrs"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0]
                ],
                [
                    sym("saved_jre"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0]
                ],
                [
                    sym("saved_exp"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0]
                ],
                [
                    sym("saved_ini"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0]
                ],
                [
                    sym("saved_480"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0]
                ],
                [
                    sym("saved_488"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0]
                ],
                [
                    sym("saved_chain"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
                ],
                [sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_mmap"]]
            ],
            [
                sym("if"),
                [sym("<="), sym("jit_buf"), 0],
                [
                    sym("progn"),
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554352]], 0, 2],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554360]],
                0,
                sym("saved_jrs")
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554368]],
                0,
                sym("saved_jre")
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376]],
                0,
                sym("saved_exp")
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554384]],
                0,
                sym("saved_ini")
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554392]],
                0,
                sym("saved_480")
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554400]],
                0,
                sym("saved_488")
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408]], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416]], 0, 0],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424]],
                0,
                sym("saved_chain")
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("jit_buf")],
            [
                sym("let*"),
                [
                    [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
                    [sym("pkg"), sym("val"), [None]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("dem_clo")], 0],
                    [
                        sym("set!"),
                        sym("pkg"),
                        [
                            sym("call"),
                            "rt_apply_list",
                            sym("dem_clo"),
                            [
                                sym("call"),
                                "rt_b_cons",
                                sym("forms"),
                                [
                                    sym("call"),
                                    "rt_b_cons",
                                    sym("symalist"),
                                    [
                                        sym("call"),
                                        "rt_b_cons",
                                        [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3]],
                                        [sym("call"), "rt_b_cons", [sym("call"), "rt_w1s_str_from_cstr", sym("call_name_cstr")], [None]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("pkg"),
                        [
                            sym("call"),
                            "rt_apply_list",
                            sym("comp_clo"),
                            [
                                sym("call"),
                                "rt_b_cons",
                                sym("forms"),
                                [
                                    sym("call"),
                                    "rt_b_cons",
                                    sym("symalist"),
                                    [sym("call"), "rt_b_cons", [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3]], [None]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [
                        [sym("init_fn"), sym("i64")],
                        [sym("jit_exp"), sym("i64")],
                        [sym("r_start"), sym("i64")],
                        [sym("r_end"), sym("i64")]
                    ],
                    [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
                    [
                        sym("if"),
                        [sym("=="), sym("init_fn"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                            [sym("sys-void"), sym("munmap"), sym("jit_buf"), 33554432],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("saved_480"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, sym("saved_jrs")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, sym("saved_jre")]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("r_start")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("r_end")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("jit_exp")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("init_fn")],
                    [
                        sym("let"),
                        [
                            [
                                sym("_init_ign"),
                                sym("val"),
                                [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                            ]
                        ],
                        [sym("call-void"), "rt_w2s_cli_freeze", 1],
                        [
                            sym("if"),
                            [sym("=="), sym("call_name_cstr"), 0],
                            [sym("progn"), [sym("call-void"), "rt_w2s_jit_cli_cleanup"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("fn_clo"), sym("val"), [sym("call"), "rt_find_export", sym("jit_exp"), sym("call_name_cstr")]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("val->i64"), sym("fn_clo")], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2s_jit_cli_cleanup"],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("call_args")]]],
                                [sym("ret"), sym("raw_res")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]

# Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner.
# local
def xa_air_rt_w2s_sb_part_04():
    return [[
        sym("routine"),
        "rt_w2s_capture_sb_stats",
        [[sym("stats_ptr"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("stats_ptr")]],
                [sym("now"), sym("i64"), [sym("call"), "rt_w2s_now_ns"]],
                [sym("t0"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 0]],
                [sym("ns_el"), sym("i64"), [sym("-"), sym("now"), sym("t0")]]
            ],
            [sym("if"), [sym("<"), sym("ns_el"), 0], [sym("set!"), sym("ns_el"), 0]],
            [sym("store"), sym("i64"), sym("sp"), 40, sym("ns_el")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("sp"), 8], 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("sp"), 24, 0],
                    [sym("store"), sym("i64"), sym("sp"), 32, 0],
                    [sym("store"), sym("i64"), sym("sp"), 16, 1],
                    [sym("ret")]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("max_s"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56]],
                    [
                        sym("rem_s"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]
                    ],
                    [sym("st_used"), sym("i64"), [sym("-"), sym("max_s"), sym("rem_s")]]
                ],
                [sym("if"), [sym("<"), sym("st_used"), 0], [sym("set!"), sym("st_used"), 0]],
                [sym("if"), [sym(">"), sym("st_used"), sym("max_s")], [sym("set!"), sym("st_used"), sym("max_s")]],
                [sym("store"), sym("i64"), sym("sp"), 24, sym("st_used")],
                [
                    sym("let"),
                    [
                        [sym("mem_b"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 64]],
                        [
                            sym("oom_f"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("oom_f"), 0],
                        [sym("store"), sym("i64"), sym("sp"), 32, sym("mem_b")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("hwm"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416]], 0]
                                ],
                                [
                                    sym("sbhp"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0]
                                ],
                                [
                                    sym("rem_m"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0]
                                ],
                                [
                                    sym("cur_used"),
                                    sym("i64"),
                                    [sym("if"), [sym("u>"), sym("hwm"), sym("sbhp")], [sym("-"), sym("hwm"), sym("sbhp")], 0]
                                ],
                                [sym("m_used"), sym("i64"), [sym("-"), sym("mem_b"), [sym("-"), sym("rem_m"), sym("cur_used")]]]
                            ],
                            [sym("if"), [sym("<"), sym("m_used"), 0], [sym("set!"), sym("m_used"), 0]],
                            [sym("if"), [sym(">"), sym("m_used"), sym("mem_b")], [sym("set!"), sym("m_used"), sym("mem_b")]],
                            [sym("store"), sym("i64"), sym("sp"), 32, sym("m_used")]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), sym("sp"), 16, 1]
            ]
        ]
    ], [sym("routine"), "rt_w2s_sb_runner", [[sym("req"), sym("val")], [sym("stats_ptr"), sym("i64")]], sym("->"), [sym("val")], [sym("let*"), [
        [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("req")], 5]]],
        [sym("forms"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16]],
        [sym("fn_name"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24]],
        [sym("fn_args"), sym("val"), [sym("load"), sym("val"), sym("rp"), 32]],
        [sym("caps"), sym("val"), [sym("load"), sym("val"), sym("rp"), 40]],
        [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("stats_ptr")]],
        [sym("want_stats"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 48]],
        [sym("max_steps"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 56]],
        [sym("mem_bytes"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 64]],
        [sym("caps_mask"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 72]],
        [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
        [
            sym("saved_chain"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
        ]
    ], [
        sym("if"),
        [sym("!="), sym("want_stats"), 0],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 0, [sym("call"), "rt_w2s_now_ns"]]
    ], [sym("let"), [[sym("jit_buf"), sym("i64"), [sym("call"), "rt_w2s_jit_mmap"]]], [
        sym("if"),
        [sym("<="), sym("jit_buf"), 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
            [sym("ret"), [None]]
        ]
    ], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554376]],
        0,
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0]
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554408]], 0, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554416]], 0, 0], [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("jit_buf"), 33554424]],
        0,
        sym("saved_chain")
    ], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("jit_buf")], [
        sym("let*"),
        [
            [sym("symalist"), sym("val"), [sym("call"), "rt_build_jit_symalist"]],
            [
                sym("cargs"),
                sym("val"),
                [
                    sym("call"),
                    "rt_b_cons",
                    sym("forms"),
                    [
                        sym("call"),
                        "rt_b_cons",
                        sym("symalist"),
                        [
                            sym("call"),
                            "rt_b_cons",
                            [sym("i64->val"), [sym("shl"), sym("jit_buf"), 3]],
                            [sym("call"), "rt_b_cons", sym("caps"), [None]]
                        ]
                    ]
                ]
            ],
            [
                sym("comp_clo"),
                sym("val"),
                [
                    sym("call"),
                    "rt_w2s_host_export_cached",
                    16,
                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_jit_sb"]], 2], 16]
                ]
            ]
        ],
        [
            sym("if"),
            [sym("=="), [sym("val->i64"), sym("comp_clo")], 0],
            [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_nojit"]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("let"),
            [[sym("pkg"), sym("val"), [sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]],
            [
                sym("let-mv"),
                [
                    [sym("init_fn"), sym("i64")],
                    [sym("jit_exp"), sym("i64")],
                    [sym("r_start"), sym("i64")],
                    [sym("r_end"), sym("i64")]
                ],
                [sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
                [
                    sym("if"),
                    [sym("=="), sym("init_fn"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0], 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 480]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 488]],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("r_start")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("r_end")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("jit_exp")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("init_fn")],
                [
                    sym("let"),
                    [
                        [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
                        [sym("cur_hl"), sym("i64"), [sym("call"), "rt_w1s_nursery_unsoft"]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0, sym("max_steps")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336]], 0, sym("mem_bytes")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368]], 0, sym("cur_hl")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408]], 0, sym("cur_hp")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416]], 0, sym("cur_hp")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 496]], 0, sym("caps_mask")],
                    [
                        sym("if"),
                        [sym("u<"), sym("mem_bytes"), [sym("-"), sym("cur_hl"), sym("cur_hp")]],
                        [sym("hl-set"), [sym("+"), sym("cur_hp"), sym("mem_bytes")]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 8, 1],
                [
                    sym("if"),
                    [sym("!="), sym("want_stats"), 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 0, [sym("call"), "rt_w2s_now_ns"]]
                ],
                [sym("tc-store"), sym("sandbox"), 2],
                [
                    sym("let"),
                    [
                        [
                            sym("_init_ign"),
                            sym("val"),
                            [sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("fn_clo"),
                                sym("val"),
                                [
                                    sym("call"),
                                    "rt_find_export",
                                    sym("jit_exp"),
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("fn_name")], 2], 16]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("val->i64"), sym("fn_clo")], 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_notfound"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("raw_res"), sym("val"), [sym("call"), "rt_apply_list", sym("fn_clo"), sym("fn_args")]]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416]], 0, [sym("hp-get")]],
                            [sym("hl-set"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368]], 0]],
                            [sym("tc-store"), sym("caps-mask"), 0],
                            [sym("tc-store"), sym("sandbox"), 1],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_ptr")], 16, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 448]], 0, 0],
                            [
                                sym("let*"),
                                [
                                    [sym("bud0"), sym("i64"), [sym("shr"), sym("mem_bytes"), 3]],
                                    [sym("bud1"), sym("i64"), [sym("if"), [sym("u<"), sym("bud0"), 65536], 65536, sym("bud0")]],
                                    [sym("bud2"), sym("i64"), [sym("if"), [sym("u>"), sym("bud1"), 4194304], 4194304, sym("bud1")]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, sym("bud2")]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cap_b"),
                                        sym("i64"),
                                        [sym("if"), [sym("u<"), sym("mem_bytes"), 16777216], sym("mem_bytes"), 16777216]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]],
                                    0,
                                    [sym("+"), sym("cap_b"), 1]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ev_res"),
                                        sym("val"),
                                        [
                                            sym("call"),
                                            "rt_jit_evacuate_val",
                                            sym("raw_res"),
                                            sym("jit_buf"),
                                            [sym("+"), sym("jit_buf"), 33554432]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 472]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 65528]], 0, 0],
                                [
                                    sym("if"),
                                    [sym("!="), sym("want_stats"), 0],
                                    [sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_ptr")]
                                ],
                                [sym("ret"), sym("ev_res")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]

# Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats.
# local
def xa_air_rt_w2s_sb_part_05():
    return [[
        sym("routine"),
        "rt_w2s_sb_early_err",
        [[sym("msg"), sym("val")], [sym("want_stats"), sym("i64")], [sym("t0"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
            sym("let"),
            [
                [
                    sym("esym"),
                    sym("val"),
                    [
                        sym("call"),
                        "rt_intern_buf",
                        [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_w2s_err"]], 2], 16],
                        3
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("want_stats"), 0],
                [sym("tailcall"), "rt_w2s_iso_mk_pair", sym("esym"), sym("msg")]
            ],
            [
                sym("let*"),
                [
                    [sym("el0"), sym("i64"), [sym("-"), [sym("call"), "rt_w2s_now_ns"], sym("t0")]],
                    [sym("el"), sym("i64"), [sym("if"), [sym("<"), sym("el0"), 0], 0, sym("el0")]],
                    [sym("nv"), sym("val"), [sym("call-rt"), "rt_u64_to_val", sym("el")]],
                    [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 56]],
                    [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]]
                ],
                [sym("store"), sym("i64"), sym("vpp"), 0, 14440],
                [sym("store"), sym("i64"), sym("vpp"), 8, 5],
                [sym("storex"), sym("val"), sym("vpp"), 0, 8, 16, sym("esym")],
                [sym("storex"), sym("val"), sym("vpp"), 1, 8, 16, sym("msg")],
                [sym("storex"), sym("val"), sym("vpp"), 2, 8, 16, [sym("i64->val"), 0]],
                [sym("storex"), sym("val"), sym("vpp"), 3, 8, 16, [sym("i64->val"), 0]],
                [sym("storex"), sym("val"), sym("vpp"), 4, 8, 16, sym("nv")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("vp"), 5]]]
            ]
        ]
    ], [sym("routine"), "rt_w2s_sb_common", [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")], [sym("want_stats"), sym("i64")]], sym("->"), [sym("val")], [
        sym("if"),
        [sym("!="), sym("argc"), 6],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_arity"]],
            [sym("ret"), [None]]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("tc-load"), sym("sandbox")], 0],
        [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_sb_nested"]],
            [sym("ret"), [None]]
        ]
    ], [sym("let*"), [
        [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
        [
            sym("t0"),
            sym("i64"),
            [sym("if"), [sym("!="), sym("want_stats"), 0], [sym("call"), "rt_w2s_now_ns"], 0]
        ],
        [sym("forms"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 0, 8, 0]],
        [sym("fn_name"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 1, 8, 0]],
        [sym("fn_args"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 2, 8, 0]],
        [sym("caps"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 3, 8, 0]],
        [sym("mem_v"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 4, 8, 0]],
        [sym("steps_v"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], 5, 8, 0]],
        [sym("mw"), sym("i64"), [sym("val->i64"), sym("mem_v")]],
        [sym("sw"), sym("i64"), [sym("val->i64"), sym("steps_v")]]
    ], [
        sym("if"),
        [sym("!="), [sym("and"), sym("mw"), 7], 0],
        [
            sym("ret"),
            [
                sym("call"),
                "rt_w2s_sb_early_err",
                [sym("data"), "rt_d_msg_not_num"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], [
        sym("if"),
        [sym("<="), sym("mw"), 0],
        [
            sym("ret"),
            [
                sym("call"),
                "rt_w2s_sb_early_err",
                [sym("data"), "rt_d_w2s_msg_sb_lim"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("and"), sym("sw"), 7], 0],
        [
            sym("ret"),
            [
                sym("call"),
                "rt_w2s_sb_early_err",
                [sym("data"), "rt_d_msg_not_num"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], [
        sym("if"),
        [sym("<="), sym("sw"), 0],
        [
            sym("ret"),
            [
                sym("call"),
                "rt_w2s_sb_early_err",
                [sym("data"), "rt_d_w2s_msg_sb_lim"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn_name")], 7], 2],
        [
            sym("ret"),
            [
                sym("call"),
                "rt_w2s_sb_early_err",
                [sym("data"), "rt_d_msg_not_str"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w2s_str_has_nul", sym("fn_name")], 0],
        [
            sym("ret"),
            [sym("call"), "rt_w2s_sb_early_err", [sym("data"), "rt_d_w1s_io"], sym("want_stats"), sym("t0")]
        ]
    ], [sym("let"), [
        [sym("mem_b0"), sym("i64"), [sym("sar"), sym("mw"), 3]],
        [sym("steps0"), sym("i64"), [sym("sar"), sym("sw"), 3]]
    ], [
        sym("let*"),
        [
            [
                sym("mem_bytes"),
                sym("i64"),
                [sym("if"), [sym(">"), sym("mem_b0"), 67108864], 67108864, sym("mem_b0")]
            ],
            [
                sym("max_steps"),
                sym("i64"),
                [sym("if"), [sym(">"), sym("steps0"), 1000000000], 1000000000, sym("steps0")]
            ],
            [sym("caps_mask"), sym("i64"), [sym("call"), "rt_sb_parse_caps", sym("caps")]],
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
                sym("saved_jrs"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0]
            ],
            [
                sym("saved_jre"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0]
            ],
            [
                sym("saved_exp"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0]
            ],
            [
                sym("saved_ini"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0]
            ],
            [
                sym("saved_480"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0]
            ],
            [
                sym("saved_488"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0]
            ],
            [
                sym("saved_chain"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0]
            ],
            [sym("saved_stash"), sym("val"), [sym("tc-load"), sym("root-stash")]],
            [sym("stats_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 96]]],
            [sym("sb_stk"), sym("i64"), [sym("sys"), sym("mmap"), 0, 16777216, 3, 16418, -1, 0]]
        ],
        [
            sym("if"),
            [sym("or"), [sym("<="), sym("sb_stk"), 0], [sym("u>"), sym("sb_stk"), -4096]],
            [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("if"),
            [sym("<"), [sym("sys"), sym("mprotect"), sym("sb_stk"), 65536, 0], 0],
            [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2s_msg_jit_oom"]],
                [sym("ret"), [None]]
            ]
        ],
        [sym("tc-store"), sym("root-stash"), [None]],
        [sym("tc-store"), sym("sb-stack-limit"), [sym("+"), sym("sb_stk"), 131072]],
        [sym("memset"), [sym("i64->ptr"), sym("stats_i")], 0, 96],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 48, sym("want_stats")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 56, sym("max_steps")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 64, sym("mem_bytes")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 72, sym("caps_mask")],
        [
            sym("let*"),
            [
                [sym("req_p"), sym("i64"), [sym("call"), "rt_alloc", 48]],
                [sym("req_pp"), sym("ptr"), [sym("i64->ptr"), sym("req_p")]]
            ],
            [sym("store"), sym("i64"), sym("req_pp"), 0, 12392],
            [sym("store"), sym("i64"), sym("req_pp"), 8, 4],
            [sym("storex"), sym("val"), sym("req_pp"), 0, 8, 16, sym("forms")],
            [sym("storex"), sym("val"), sym("req_pp"), 1, 8, 16, sym("fn_name")],
            [sym("storex"), sym("val"), sym("req_pp"), 2, 8, 16, sym("fn_args")],
            [sym("storex"), sym("val"), sym("req_pp"), 3, 8, 16, sym("caps")],
            [
                sym("let*"),
                [
                    [sym("req"), sym("val"), [sym("i64->val"), [sym("or"), sym("req_p"), 5]]],
                    [sym("rav"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [sym("store"), sym("val"), sym("rav"), 0, sym("req")],
                [sym("store"), sym("i64"), sym("rav"), 8, sym("stats_i")],
                [
                    sym("let"),
                    [
                        [
                            sym("res_pair"),
                            sym("val"),
                            [
                                sym("call-rt"),
                                "rt_jit_invoke_tramp",
                                [sym("sym-addr"), "rt_w2s_sb_runner"],
                                2,
                                [sym("ptr->i64"), sym("rav")],
                                1,
                                sym("max_steps"),
                                sym("mem_bytes"),
                                sym("caps_mask")
                            ]
                        ]
                    ],
                    [sym("tc-store"), sym("sb-stack-limit"), 0],
                    [sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("want_stats"), 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 16], 0]
                        ],
                        [sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_i")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("rp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res_pair")], 5]]],
                            [sym("tag_s"), sym("val"), [sym("load"), sym("val"), sym("rp"), 16]],
                            [sym("payload"), sym("val"), [sym("load"), sym("val"), sym("rp"), 24]],
                            [
                                sym("ev_pl"),
                                sym("val"),
                                [sym("call"), "rt_w2s_cleanup_jit_chain", sym("saved_chain"), sym("payload")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 280]], 0, sym("saved_jrs")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 288]], 0, sym("saved_jre")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 296]], 0, sym("saved_exp")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 304]], 0, sym("saved_ini")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 480]], 0, sym("saved_480")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 488]], 0, sym("saved_488")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 400]], 0, sym("saved_chain")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 424]], 0, 0],
                        [sym("tc-store"), sym("root-stash"), sym("saved_stash")],
                        [
                            sym("if"),
                            [sym("=="), sym("want_stats"), 0],
                            [sym("tailcall"), "rt_w2s_iso_mk_pair", sym("tag_s"), sym("ev_pl")]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("sv"),
                                    sym("val"),
                                    [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 24]]
                                ],
                                [
                                    sym("mv"),
                                    sym("val"),
                                    [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 32]]
                                ],
                                [
                                    sym("nv"),
                                    sym("val"),
                                    [sym("call-rt"), "rt_u64_to_val", [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stats_i")], 40]]
                                ],
                                [sym("vp"), sym("i64"), [sym("call"), "rt_alloc", 56]],
                                [sym("vpp"), sym("ptr"), [sym("i64->ptr"), sym("vp")]]
                            ],
                            [sym("store"), sym("i64"), sym("vpp"), 0, 14440],
                            [sym("store"), sym("i64"), sym("vpp"), 8, 5],
                            [sym("storex"), sym("val"), sym("vpp"), 0, 8, 16, sym("tag_s")],
                            [sym("storex"), sym("val"), sym("vpp"), 1, 8, 16, sym("ev_pl")],
                            [sym("storex"), sym("val"), sym("vpp"), 2, 8, 16, sym("sv")],
                            [sym("storex"), sym("val"), sym("vpp"), 3, 8, 16, sym("mv")],
                            [sym("storex"), sym("val"), sym("vpp"), 4, 8, 16, sym("nv")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("vp"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]]]], [
        sym("routine"),
        "rt_b_xa_jit_sandbox",
        [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
        sym("->"),
        [sym("val")],
        [sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 0]
    ], [
        sym("routine"),
        "rt_b_xa_jit_sandbox_stats",
        [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
        sym("->"),
        [sym("val")],
        [sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 1]
    ]]

# Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
# xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
def xa_air_rt_w2s_sb_routines():
    return xa_air_rt_w2s_concat(
        [
            xa_air_rt_w2s_sb_part_01(),
            xa_air_rt_w2s_unbacked_jit_routines(),
            xa_air_rt_w2s_sb_part_02(),
            xa_air_rt_w2s_sb_part_03(),
            xa_air_rt_w2s_sb_part_04(),
            xa_air_rt_w2s_sb_part_05()
        ]
    )

