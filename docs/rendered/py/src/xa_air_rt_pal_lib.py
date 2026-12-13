# [Alien pure view (python) | 29 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup.
# local
def xa_air_rt_pal_lib_lifecycle_state():
    return [
        [
            sym("routine"),
            "rt_lib_abi_version",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 1]
        ],
        [
            sym("routine"),
            "rt_lib_lock_acquire",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_lifecycle_lock"]]]],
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
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_lock_release",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_lifecycle_lock"]], 0, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_set_init_err",
            [[sym("src_i"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("dst"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]], [sym("i"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("!="), sym("src_i"), 0],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), 255],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("b"),
                                            sym("i8"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("src_i"), sym("i")]], 0]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), [sym("zext"), sym("i64"), sym("b")], 0], [sym("break")]],
                                    [sym("store"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("dst"), sym("i")]], 0, sym("b")],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("dst"), sym("i")]],
                            0,
                            [sym("trunc"), sym("i8"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_free_perm_slabs",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("cur"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]], 0]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                    [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]], 0, 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_free_scratch",
            [[sym("sc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("sc"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 0]],
                    [sym("nsz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 16]],
                    [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 24]],
                    [sym("oe"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 32]],
                    [sym("rb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 48]],
                    [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 56]],
                    [
                        sym("nc"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ns"), 0], [sym(">"), sym("nsz"), 0]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("ns"), sym("nsz")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("os"), [sym("-"), sym("oe"), sym("os")]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb"), 0], [sym(">"), sym("rcap"), 0]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("rb"), [sym("shl"), sym("rcap"), 3]]
                ],
                [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), sym("sc"), 2672]],
                [sym("if"), [sym("u>"), sym("nc"), 64], [sym("set!"), sym("nc"), 64]],
                [
                    sym("let"),
                    [[sym("ci"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("ci"), sym("nc")],
                        [
                            sym("let*"),
                            [
                                [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("sc"), 2160], [sym("shl"), sym("ci"), 3]]],
                                [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ch"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, 0],
                                    [sym("call-void"), "rt_pal_munmap_raw", sym("ch"), 16384]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 8, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 24, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 32, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 48, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 56, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152]], 0, 0]
            ]
        ]
    ]

# Release orphan messages and detach actors during lifecycle transitions.
# local
def xa_air_rt_pal_lib_messages_and_actors():
    return [
        [
            sym("routine"),
            "rt_lib_release_msgs",
            [[sym("head"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [sym("cur"), sym("i64"), sym("head")],
                            [sym("oh"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]]]
                        ],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("cur"), 0], [sym("!="), sym("cur"), 1]],
                            [
                                sym("let"),
                                [
                                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                    [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]],
                                    [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("fl"), 3746994889972252672], 0],
                                    [
                                        sym("let"),
                                        [[sym("done"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("=="), sym("done"), 0],
                                            [
                                                sym("let"),
                                                [[sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("oh"), 0]]],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("old")],
                                                [
                                                    sym("let-mv"),
                                                    [[sym("o2"), sym("i64")], [sym("ok"), sym("b1")]],
                                                    [sym("cas"), sym("i64"), sym("oh"), 0, sym("old"), sym("cur")],
                                                    [sym("if"), sym("ok"), [sym("set!"), sym("done"), 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("ab"), 0],
                                        [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_drain_orphans",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("oh"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]]]],
                        [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), sym("oh"), 0], 0], [sym("ret")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("xchg"), sym("i64"), sym("oh"), 0, 0]]],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                    [sym("call-void"), "rt_w2p_msg_free", sym("cur")],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_free_orphans_raw",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("cur"),
                                sym("i64"),
                                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]], 0, 0]
                            ],
                            [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                    [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("ab"), sym("nsz")],
                                    [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                                ],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_actor_detach",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [sym("if"), [sym("=="), sym("act"), 0], [sym("ret")]],
                    [
                        sym("let*"),
                        [
                            [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
                            [sym("lid"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("ap"), 0], 4294967295]],
                            [sym("alp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_actor_lock"]]],
                            [
                                sym("slot"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), [sym("and"), sym("lid"), 1023], 3]]
                                ]
                            ],
                            [sym("mlp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("act"), 48]]]
                        ],
                        [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("alp"), 0, 1], 0], [sym("spin-hint")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("slot"), 0]], [sym("prev"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("cur"), sym("act")],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("prev"), 0],
                                                [sym("store-rel"), sym("i64"), sym("slot"), 0, sym("nxt")],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                            ],
                                            [sym("break")]
                                        ]
                                    ],
                                    [sym("set!"), sym("prev"), sym("cur")],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), sym("alp"), 0, 0],
                        [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("mlp"), 0, 1], 0], [sym("spin-hint")]],
                        [sym("store-rel"), sym("i64"), sym("ap"), 40, 0],
                        [sym("store-rel"), sym("i64"), sym("mlp"), 0, 0],
                        [
                            sym("let"),
                            [[sym("stash"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24]]],
                            [sym("store"), sym("i64"), sym("ap"), 24, 0],
                            [sym("call-void"), "rt_lib_release_msgs", sym("stash")]
                        ],
                        [sym("call-void"), "rt_lib_release_msgs", [sym("xchg"), sym("i64"), sym("ap"), 16, 1]]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_actor_detach_nopar",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret")]
        ]
    ]

# Allocate, initialize, and destroy library thread contexts.
# local
def xa_air_rt_pal_lib_thread_contexts():
    return [
        [
            sym("routine"),
            "rt_lib_tc_free",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret")]],
            [
                sym("let"),
                [
                    [
                        sym("eb_tab"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                    ],
                    [
                        sym("eb_cap"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("eb_tab"), 0], [sym(">"), sym("eb_cap"), 0]],
                    [
                        sym("let"),
                        [[sym("ei"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("ei"), sym("eb_cap")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("est"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("eb_tab"), [sym("shl"), sym("ei"), 6]]],
                                                0
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("est"), 1], [sym("=="), sym("est"), 3]],
                                    [
                                        sym("let"),
                                        [[sym("_rc"), sym("i64"), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("ei"), 1, 1]]],
                                        [sym("progn")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ei"), [sym("+"), sym("ei"), 1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("_mu"),
                                    sym("i64"),
                                    [sym("call"), "rt_pal_munmap_raw", sym("eb_tab"), [sym("shl"), sym("eb_cap"), 6]]
                                ]
                            ],
                            [sym("progn")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("eb_tab"), 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0], 0]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]], 0, 0]
                    ]
                ]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0], 0],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0], 0]
                ],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0, 0],
                    [
                        sym("let"),
                        [[sym("hi"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("hi"), 62],
                            [
                                sym("let"),
                                [[sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("hi"), 4]]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0, 7],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, 0]
                            ],
                            [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048]], 0], 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048]], 0, 0],
                    [sym("call-void"), "rt_lib_err_active_add", -1]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("act"), 0],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 40], 0]
                    ],
                    [sym("call-void"), "rt_lib_actor_detach", sym("act")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264]], 0, 0]
            ],
            [
                sym("let"),
                [
                    [
                        sym("cur"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064]], 0]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 74224]], 0, 0],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sz"), 1],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, 0]
                            ],
                            [
                                sym("if"),
                                [sym("u>="), sym("sz"), 4096],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")]
                            ]
                        ],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ],
            [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
            [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 1],
            [
                sym("call-void"),
                "rt_lib_free_scratch",
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640]], 0]
            ],
            [
                sym("let"),
                [
                    [sym("rb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 120]], 0]],
                    [
                        sym("rcap"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 136]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb"), 0], [sym(">"), sym("rcap"), 0]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("rb"), [sym("shl"), sym("rcap"), 3]]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 40]], 0]],
                    [sym("oe"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 48]], 0]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("os"), [sym("-"), sym("oe"), sym("os")]]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("as"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 64]], 0]],
                    [sym("ae"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 72]], 0]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("as"), 0], [sym("u>"), sym("ae"), sym("as")]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("as"), [sym("-"), sym("ae"), sym("as")]]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16]], 0]],
                    [sym("ne"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 24]], 0]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ns"), 0], [sym("u>"), sym("ne"), sym("ns")]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("ns"), [sym("-"), sym("ne"), sym("ns")]]
                ]
            ],
            [sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072]
        ],
        [
            sym("routine"),
            "rt_lib_tc_destroy",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret")]],
                    [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]],
                            [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("c"), 0],
                            [sym("store"), sym("i64"), sym("cp"), 0, [sym("-"), sym("c"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_lock_release"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_alloc_tc_raw",
            [[sym("non_main"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
                [sym("if"), [sym("=="), sym("slim"), -1], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 131072]]],
                    [sym("if"), [sym("or"), [sym("<="), sym("tc"), 0], [sym("u>"), sym("tc"), -4096]], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4194304]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nur"), 0], [sym("u>"), sym("nur"), -4096]],
                            [sym("progn"), [sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072], [sym("ret"), 0]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16]], 0, sym("nur")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 24]],
                            0,
                            [sym("+"), sym("nur"), 4194304]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 32]], 0, 4194304],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 80]], 0, 4194304],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272]], 0, sym("non_main")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0, 3],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504]], 0, sym("slim")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70016]], 0, sym("nur")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("tc"), 70024]],
                            0,
                            [sym("+"), sym("nur"), 4194304]
                        ],
                        [sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_init_main_tc",
            [[sym("argc"), sym("i64")], [sym("argv"), sym("i64")], [sym("nursery_bytes"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("nur"), 0], [sym("u>"), sym("nur"), -4096]],
                    [sym("call-void"), "rt_pal_exit", 1]
                ],
                [
                    sym("store-rel"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
                    0,
                    sym("nursery_bytes")
                ],
                [
                    sym("let"),
                    [[sym("end"), sym("i64"), [sym("+"), sym("nur"), sym("nursery_bytes")]]],
                    [sym("tc-store"), sym("nursery-start"), sym("nur")],
                    [sym("tc-store"), sym("nursery-end"), sym("end")],
                    [sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
                    [sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
                    [sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
                    [sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
                    [sym("hp-set"), sym("nur")],
                    [sym("hl-set"), sym("end")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0, sym("argc")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0, sym("argv")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
                    0,
                    -7046029254386353131
                ],
                [
                    sym("let"),
                    [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("tab"), 0], [sym("u>"), sym("tab"), -4096]],
                        [sym("call-void"), "rt_pal_exit", 1]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, sym("tab")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
                    0,
                    [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tv"),
                            sym("val"),
                            [
                                sym("call"),
                                "rt_intern_buf",
                                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_sym_t"]], 2], 16],
                                1
                            ]
                        ]
                    ],
                    [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0, sym("tv")]
                ],
                [sym("tc-store"), sym("ffi-saved-hp"), [sym("hp-get")]],
                [sym("tc-store"), sym("ffi-saved-hl"), [sym("hl-get")]],
                [sym("tc-store"), sym("ffi-tramp-prev"), 1]
            ]
        ]
    ]

# Initialize shared globals and roll back partial library initialization.
# local
def xa_air_rt_pal_lib_init_and_rollback():
    return [
        [
            sym("routine"),
            "rt_lib_init_globals_on_tc",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
                0,
                -7046029254386353131
            ],
            [
                sym("let"),
                [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("tab"), 0], [sym("u>"), sym("tab"), -4096]],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, sym("tab")]
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
                0,
                [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2]
            ],
            [
                sym("let"),
                [
                    [
                        sym("tv"),
                        sym("val"),
                        [
                            sym("call"),
                            "rt_intern_buf",
                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_sym_t"]], 2], 16],
                            1
                        ]
                    ]
                ],
                [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0, sym("tv")]
            ],
            [sym("call-void"), "xa_init_program"],
            [sym("call-void"), "rt_freeze_const_globals"]
        ],
        [
            sym("routine"),
            "rt_lib_release_globals",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [
                            [
                                sym("sb"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("sb"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_state_root"]], 0, 7],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0, 0],
                    [sym("call-void"), "rt_lib_free_orphans_raw"],
                    [sym("call-void"), "rt_lib_free_perm_slabs"],
                    [
                        sym("let"),
                        [[sym("_dr"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_op", 2, 0, 0]]],
                        [sym("call-void"), "rt_pal_futex_table_destroy"]
                    ],
                    [sym("ret")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_init_rollback",
            [[sym("itc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -1]],
                [sym("acr-lib"), [sym("tailcall"), "rt_acr_lib_init_rollback", sym("itc")]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("src"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
                        [sym("if"), [sym("!="), sym("itc"), 0], [sym("call-void"), "rt_lib_tc_free", sym("itc")]],
                        [sym("if"), [sym("!="), sym("src"), 0], [sym("ret"), -3]],
                        [sym("call-void"), "rt_lib_release_globals"],
                        [sym("ret"), -1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_do_init",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -1]],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_pal_init_fsgsbase"],
                    [
                        sym("let"),
                        [[sym("frc"), sym("i64"), [sym("call"), "rt_pal_futex_table_init"]]],
                        [
                            sym("if"),
                            [sym("!="), sym("frc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [sym("ret"), -1]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("itc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                        [
                            sym("if"),
                            [sym("=="), sym("itc"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_pal_futex_table_destroy"],
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [sym("ret"), -4]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("irc"), sym("i64"), [sym("call"), "rt_lib_run_init_on_tc", sym("itc")]]],
                            [
                                sym("if"),
                                [sym("!="), sym("irc"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("itc"), 65536]], 0]
                                            ],
                                            0
                                        ],
                                        [sym("call-void"), "rt_lib_set_init_err", [sym("+"), sym("itc"), 65536]],
                                        [
                                            sym("call-void"),
                                            "rt_lib_set_init_err",
                                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rb"), sym("i64"), [sym("call"), "rt_lib_init_rollback", sym("itc")]],
                                            [sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("rb"), -1],
                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eb")], 0], 8534075464491299923],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("eb")], 8]],
                                                    1818653285
                                                ]
                                            ],
                                            [sym("ret"), -4]
                                        ],
                                        [sym("ret"), sym("rb")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_tc_free", sym("itc")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("krc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [
                                            sym("call-ext-raw"),
                                            "pthread_key_create",
                                            0,
                                            [sym("sym-addr"), "rt_lib_tc_key"],
                                            [sym("sym-addr"), "rt_lib_tc_destroy"]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("krc"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2], 16]
                                ],
                                [sym("ret"), [sym("call"), "rt_lib_init_rollback", 0]]
                            ]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Serialize initialization and attach caller threads to the library runtime.
# local
def xa_air_rt_pal_lib_init_and_attach():
    return [
        [
            sym("routine"),
            "rt_lib_ensure_init",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -1]],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("spins"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [sym("call-void"), "rt_lib_lock_acquire"],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("st"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("st"), 1],
                                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("st"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]],
                                            0,
                                            [sym("call-ext-raw"), "pthread_self", 0]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 2],
                                        [sym("call-void"), "rt_lib_lock_release"],
                                        [
                                            sym("let"),
                                            [[sym("rc"), sym("i64"), [sym("call"), "rt_lib_do_init"]]],
                                            [sym("call-void"), "rt_lib_lock_acquire"],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]], 0, 0],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("rc"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0, 1],
                                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0, 1],
                                                    [
                                                        sym("store"),
                                                        sym("i8"),
                                                        [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_errbuf"]],
                                                        0,
                                                        [sym("trunc"), sym("i8"), 0]
                                                    ],
                                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 1]
                                                ],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]],
                                                    0,
                                                    [sym("if"), [sym("=="), sym("rc"), -4], 0, sym("rc")]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_lib_lock_release"],
                                            [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0], 0, -1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("st"), 2],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]], 0],
                                                [sym("call-ext-raw"), "pthread_self", 0]
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("call-void"),
                                                    "rt_lib_set_init_err",
                                                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_reent"]], 2], 16]
                                                ],
                                                [sym("call-void"), "rt_lib_lock_release"],
                                                [sym("ret"), -1]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_lib_lock_release"],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("spins"), 64],
                                            [sym("spin-hint")],
                                            [sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ],
                                        [sym("set!"), sym("spins"), [sym("+"), sym("spins"), 1]],
                                        [sym("continue")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("st"), -2], [sym("=="), sym("st"), 3]],
                                    [
                                        sym("call-void"),
                                        "rt_lib_set_init_err",
                                        [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_shutdown_msg"]], 2], 16]
                                    ]
                                ],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("ret"), -1]
                            ]
                        ],
                        [sym("ret"), -1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_init",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("tailcall"), "rt_lib_ensure_init"]
        ],
        [
            sym("routine"),
            "rt_lib_attach_tc_slow",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [sym("if"), [sym("!="), [sym("call"), "rt_lib_ensure_init"], 0], [sym("ret"), 0]],
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [
                            sym("progn"),
                            [
                                sym("call-void"),
                                "rt_lib_set_init_err",
                                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_stopping_msg"]], 2], 16]
                            ],
                            [sym("call-void"), "rt_lib_lock_release"],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("tc0"), 0],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), sym("tc0")]]
                        ],
                        [
                            sym("let"),
                            [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                            [
                                sym("if"),
                                [sym("=="), sym("tc"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_lib_set_init_err",
                                        [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2], 16]
                                    ],
                                    [sym("call-void"), "rt_lib_lock_release"],
                                    [sym("ret"), 0]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("src"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_setspecific", 0, sym("key"), sym("tc")]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("src"), 0],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                        [
                                            sym("call-void"),
                                            "rt_lib_set_init_err",
                                            [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2], 16]
                                        ],
                                        [sym("call-void"), "rt_lib_lock_release"],
                                        [sym("ret"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]]],
                                [sym("store"), sym("i64"), sym("cp"), 0, [sym("+"), [sym("load"), sym("i64"), sym("cp"), 0], 1]]
                            ],
                            [sym("call-void"), "rt_lib_lock_release"],
                            [sym("ret"), sym("tc")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_attach_tc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("key"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ],
                                [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                            ],
                            [sym("if"), [sym("!="), sym("tc"), 0], [sym("ret"), sym("tc")]]
                        ]
                    ],
                    [sym("tailcall"), "rt_lib_attach_tc_slow"]
                ]
            ]
        ]
    ]

# Detach thread contexts and maintain thread stop bookkeeping.
# local
def xa_air_rt_pal_lib_detach_and_stop_check():
    return [
        [
            sym("routine"),
            "rt_lib_thread_detach",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("tc"), 0],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]], 0], 0]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_setspecific", 0, sym("key"), 0]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc"), 0],
                                [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_lock_release"],
                        [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                        [sym("call-void"), "rt_lib_lock_acquire"],
                        [
                            sym("let*"),
                            [
                                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]],
                                [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("c"), 0],
                                [sym("store"), sym("i64"), sym("cp"), 0, [sym("-"), sym("c"), 1]]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_lock_release"],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_sched_yield_raw",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("apple"), [sym("call-ext-raw-void"), "sched_yield", 0]],
                [sym("portable"), [sym("sys-void"), sym("sched_yield")]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_thr_key_set",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0, 1],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [
                            sym("call-ext-raw-void"),
                            "pthread_setspecific",
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0],
                            sym("tc")
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_thr_key_clear",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("st"), 1], [sym("=="), sym("st"), 3]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("key"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")], sym("tc")],
                                    [sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_stop_check",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0],
                            0
                        ],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Wake actors and evict pending handshakes during shutdown.
# local
def xa_air_rt_pal_lib_wake_and_evict():
    return [
        [
            sym("routine"),
            "rt_lib_wake_actors",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("let"),
                        [
                            [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                            [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
                            [sym("b"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            [sym("spin-hint")]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("b"), 1024],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("cur"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, 2],
                                    [sym("sys-void"), sym("futex"), [sym("+"), sym("cur"), 32], 129, 2147483647, 0, 0, 0],
                                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [
                            [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                            [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
                            [sym("b"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            [sym("spin-hint")]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("b"), 1024],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("cur"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, 2],
                                    [sym("sys-void"), sym("futex"), [sym("+"), sym("cur"), 32], 129, 2147483647, 0, 0, 0],
                                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
                            [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
                            [sym("b"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            [sym("spin-hint")]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("b"), 1024],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("cur"), 0],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, 2],
                                    [sym("call-void"), "rt_pal_futex_wake", [sym("+"), sym("cur"), 32], 2147483647],
                                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ]
                            ],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_evict_handshakes",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("let"),
                        [
                            [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
                            [sym("e_bit"), sym("i64"), [sym("shl"), 1, 40]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let*"),
                                [
                                    [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]],
                                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("cur"), 0], [sym("u<"), sym("cur"), sym("e_bit")]],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [
                                            sym("cas"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            [sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1], 2],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    [sym("or"), sym("cur"), [sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [
                            [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
                            [sym("e_bit"), sym("i64"), [sym("shl"), 1, 40]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let*"),
                                [
                                    [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]],
                                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("cur"), 0], [sym("u<"), sym("cur"), sym("e_bit")]],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [
                                            sym("cas"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            [sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1], 2],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    [sym("or"), sym("cur"), [sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
                            [sym("e_bit"), sym("i64"), [sym("shl"), 1, 40]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let*"),
                                [
                                    [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3]]],
                                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("cur"), 0], [sym("u<"), sym("cur"), sym("e_bit")]],
                                    [
                                        sym("let-mv"),
                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                        [
                                            sym("cas"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            [sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        [
                                            sym("if"),
                                            sym("ok"),
                                            [
                                                sym("progn"),
                                                [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1], 2],
                                                [
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    [sym("or"), sym("cur"), [sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Reap actors and release message slab and transfer block storage.
# local
def xa_air_rt_pal_lib_reap_and_free():
    return [
        [
            sym("routine"),
            "rt_lib_reap_all",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
                            [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0], [sym("spin-hint")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0]]],
                            [sym("store"), sym("i64"), sym("hd"), 0, 0],
                            [sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32]],
                                        [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    [sym("if"), [sym("!="), sym("tc"), 0], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("sb"), 0], [sym(">"), sym("ssz"), 0]],
                                        [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
                            [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0], [sym("spin-hint")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0]]],
                            [sym("store"), sym("i64"), sym("hd"), 0, 0],
                            [sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32]],
                                        [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("h"), 0], [sym("!="), sym("tc"), 0]],
                                        [
                                            sym("while"),
                                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 192]], 0], 0],
                                            [sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("tc"), 0], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("sb"), 0], [sym(">"), sym("ssz"), 0]],
                                        [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("let"),
                        [
                            [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
                            [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0], [sym("spin-hint")]],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0]]],
                            [sym("store"), sym("i64"), sym("hd"), 0, 0],
                            [sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32]],
                                        [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                        [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym(">="), sym("h"), 0], [sym("!="), sym("tc"), 0]],
                                        [
                                            sym("while"),
                                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 192]], 0], 0],
                                            [sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("tc"), 0], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("sb"), 0], [sym(">"), sym("ssz"), 0]],
                                        [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_free_msg_slabs",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "rt_msg_slab_head"]],
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [sym("cur"), sym("i64"), 0]
                ],
                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_cnt"]], 0, 0],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("nsz")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_free_xf_blks",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("cls"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("cls"), 5],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hd"),
                                sym("i64"),
                                [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], [sym("shl"), sym("cls"), 3]]
                            ],
                            [sym("bytes"), sym("i64"), [sym("shl"), 65536, [sym("shl"), sym("cls"), 1]]],
                            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, 0],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], [sym("shl"), sym("cls"), 3]]],
                            0,
                            0
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("bytes")],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("cls"), [sym("+"), sym("cls"), 1]]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Stop and drain library pool workers before teardown.
# local
def xa_air_rt_pal_lib_stop_pool():
    return [
        [
            sym("routine"),
            "rt_lib_stop_pool",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret")]],
                [
                    sym("linux"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                ],
                                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 1],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 129, 2147483647, 0, 0, 0],
                            [sym("if"), [sym(">"), sym("nw"), 8], [sym("set!"), sym("nw"), 8]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("nw")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("h"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sc"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    [sym("call-void"), "rt_lib_free_msg_slabs"],
                    [sym("call-void"), "rt_lib_free_xf_blks"],
                    [sym("ret")]
                ],
                [
                    sym("apple"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                ],
                                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 1],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                            [sym("call-void"), "rt_pal_futex_wake", [sym("sym-addr"), "rt_pool_wake_seq"], 2147483647],
                            [sym("if"), [sym(">"), sym("nw"), 8], [sym("set!"), sym("nw"), 8]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("nw")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("h"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sc"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    [sym("call-void"), "rt_lib_free_msg_slabs"],
                    [sym("call-void"), "rt_lib_free_xf_blks"],
                    [sym("ret")]
                ],
                [
                    sym("android"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0]
                                ],
                                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 1],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0, 1],
                            [sym("sys-void"), sym("futex"), [sym("sym-addr"), "rt_pool_wake_seq"], 129, 2147483647, 0, 0, 0],
                            [sym("if"), [sym(">"), sym("nw"), 8], [sym("set!"), sym("nw"), 8]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("nw")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4]]],
                                        [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0]],
                                        [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("h"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0, 0],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0, 0],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0, 0]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("sc"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0, 0]
                    ],
                    [sym("call-void"), "rt_lib_free_msg_slabs"],
                    [sym("call-void"), "rt_lib_free_xf_blks"],
                    [sym("ret")]
                ],
                [sym("portable"), [sym("ret")]]
            ]
        ]
    ]

# Stop and join library actor threads before teardown.
# local
def xa_air_rt_pal_lib_stop_threads():
    return [
        [
            sym("routine"),
            "rt_lib_stop_threads",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("linux"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 1],
                    [sym("call-void"), "rt_lib_wake_actors"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [sym("if"), [sym(">="), sym("lfd"), 0], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2]]
                    ],
                    [sym("call-void"), "rt_lib_evict_handshakes"],
                    [
                        sym("let"),
                        [[sym("waited"), sym("i64"), 0], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                        [
                            sym("while"),
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0],
                                0
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("waited"), 5000],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                                    [sym("ret"), -1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("waited"), 63], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_lib_wake_actors"],
                                    [sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_reap_all"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd2"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("lfd2"), 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1],
                                [sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_stop_pool"],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("apple"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 1],
                    [sym("call-void"), "rt_lib_wake_actors"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [sym("if"), [sym(">="), sym("lfd"), 0], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2]]
                    ],
                    [sym("call-void"), "rt_lib_evict_handshakes"],
                    [
                        sym("let"),
                        [[sym("waited"), sym("i64"), 0], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                        [
                            sym("while"),
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0],
                                0
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("waited"), 5000],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                                    [sym("ret"), -1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("waited"), 63], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_lib_wake_actors"],
                                    [sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_reap_all"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd2"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("lfd2"), 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1],
                                [sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_stop_pool"],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("android"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 1],
                    [sym("call-void"), "rt_lib_wake_actors"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [sym("if"), [sym(">="), sym("lfd"), 0], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2]]
                    ],
                    [sym("call-void"), "rt_lib_evict_handshakes"],
                    [
                        sym("let"),
                        [[sym("waited"), sym("i64"), 0], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8, 1000000],
                        [
                            sym("while"),
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0],
                                0
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("waited"), 5000],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                                    [sym("ret"), -1]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("waited"), 63], 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_lib_wake_actors"],
                                    [sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            [sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_reap_all"],
                    [
                        sym("let"),
                        [
                            [
                                sym("lfd2"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("lfd2"), 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0, -1],
                                [sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_lib_stop_pool"],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0, 0],
                    [sym("ret"), 0]
                ],
                [sym("portable"), [sym("ret"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_stop_threads_nopar",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("ret"), 0]
        ]
    ]

# Finish library shutdown and retrieve the current error string.
# local
def xa_air_rt_pal_lib_shutdown_and_error():
    return [
        [
            sym("routine"),
            "rt_lib_shutdown",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), -2],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), 0],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), -1],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0],
                                            0
                                        ],
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0],
                                            0
                                        ]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), -3],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 4],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [
                                    sym("let"),
                                    [[sym("frc"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
                                    [sym("call-void"), "rt_lib_lock_acquire"],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("frc"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -3],
                                            [sym("call-void"), "rt_lib_lock_release"],
                                            [sym("ret"), -1]
                                        ]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                                    [sym("call-void"), "rt_lib_release_globals"],
                                    [sym("call-void"), "rt_lib_lock_release"],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("st"), 1],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                0
                            ],
                            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1]]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 3],
                        [sym("call-void"), "rt_lib_lock_release"]
                    ],
                    [
                        sym("let"),
                        [[sym("src"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
                        [sym("call-void"), "rt_lib_lock_acquire"],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("src"), 0],
                                [
                                    sym("!="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                    0
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, 1],
                                [sym("call-void"), "rt_lib_lock_release"],
                                [sym("ret"), -1]
                            ]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0, -2],
                    [
                        sym("let"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ]
                        ],
                        [sym("call-ext-raw-void"), "pthread_key_delete", 0, sym("key")]
                    ],
                    [sym("call-void"), "rt_lib_eb_reclaim_private"],
                    [sym("call-void"), "rt_lib_release_globals"],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_last_error",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [sym("call-void"), "rt_lib_lock_acquire"],
                    [
                        sym("let"),
                        [
                            [
                                sym("st"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0]
                            ],
                            [sym("res"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("st"), 0],
                            [
                                sym("let"),
                                [[sym("eb0"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb0")], 0]],
                                        0
                                    ],
                                    [sym("set!"), sym("res"), sym("eb0")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("st"), 1],
                                [
                                    sym("let"),
                                    [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0]], 0],
                                        [sym("set!"), sym("res"), sym("eb")]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("key"),
                                            sym("i64"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                        ],
                                        [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("tc"), 0],
                                        [
                                            sym("let"),
                                            [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                            [
                                                sym("if"),
                                                [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0]], 0],
                                                [sym("set!"), sym("res"), sym("eb")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048]], 0], 0],
                                            [sym("set!"), sym("res"), [sym("+"), sym("tc"), 65536]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_lib_lock_release"],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]

# Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
# 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
# Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
# local
def xa_air_rt_pal_ffi_handles_rw():
    return [
        [
            sym("routine"),
            "rt_ffi_handle_bad_thread",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_handle_thread"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_poison_busy",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("bm"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("bm"), 0], [sym("ret")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0, 0],
                [
                    sym("let"),
                    [
                        [
                            sym("lm"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0]
                        ],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 62],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("bm"), [sym("shl"), 1, sym("i")]], 0],
                            [
                                sym("let*"),
                                [
                                    [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("i"), 4]]],
                                    [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                                ],
                                [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, [None]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("sb")],
                                    8,
                                    [sym("or"), [sym("and"), sym("meta"), -5], 2]
                                ],
                                [sym("set!"), sym("lm"), [sym("and"), sym("lm"), [sym("xor"), [sym("shl"), 1, sym("i")], -1]]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0, sym("lm")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_new",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("+"), sym("tc"), 72704]], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 62],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("meta"), 1], 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("raw_g"),
                                            sym("i64"),
                                            [
                                                sym("+"),
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_handle_next_gen"]], 0, 1],
                                                1
                                            ]
                                        ],
                                        [sym("ng0"), sym("i64"), [sym("and"), sym("raw_g"), 281474976710655]],
                                        [sym("ng"), sym("i64"), [sym("if"), [sym("=="), sym("ng0"), 0], 1, sym("ng0")]],
                                        [sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("depth"), 0],
                                        [
                                            sym("let"),
                                            [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424]], [sym("ai"), sym("i64"), 0]],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("ai"), sym("depth")],
                                                [
                                                    sym("let"),
                                                    [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5]]]],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        [sym("i64->ptr"), sym("ent")],
                                                        16,
                                                        [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16], 1]
                                                    ]
                                                ],
                                                [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1]]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, sym("v")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("sb")],
                                        8,
                                        [sym("or"), [sym("shl"), sym("ng"), 8], 1]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]],
                                        0,
                                        [
                                            sym("or"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0],
                                            [sym("shl"), 1, sym("i")]
                                        ]
                                    ],
                                    [
                                        sym("ret"),
                                        [sym("fix-word"), [sym("shl"), [sym("or"), [sym("shl"), sym("ng"), 8], [sym("+"), sym("i"), 1]], 3]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), [sym("fix-word"), 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_get",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [None]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("meta"), 7], 1],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [None]]
                            ],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("sb")], 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_set",
            [[sym("h"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [sym("fix-word"), 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [sym("fix-word"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("meta"), 7], 1],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [
                                sym("let"),
                                [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("depth"), 0],
                                    [
                                        sym("let"),
                                        [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424]], [sym("ai"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("ai"), sym("depth")],
                                            [
                                                sym("let"),
                                                [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5]]]],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("ent")],
                                                    16,
                                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16], 1]
                                                ]
                                            ],
                                            [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, sym("v")],
                            [sym("ret"), [sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Per-thread R1 library handle busy-transition, poison, free, and status-query primitives.
# local
def xa_air_rt_pal_ffi_handles_ctl():
    return [
        [
            sym("routine"),
            "rt_ffi_handle_take",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [None]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("meta"), 7], 1],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [None]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, [sym("or"), sym("meta"), 4]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]],
                                0,
                                [
                                    sym("or"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0],
                                    [sym("shl"), 1, sym("slot")]
                                ]
                            ],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("sb")], 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_put",
            [[sym("h"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [sym("fix-word"), 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [sym("fix-word"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("meta"), 7], 5],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [
                                sym("let"),
                                [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("depth"), 0],
                                    [
                                        sym("let"),
                                        [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424]], [sym("ai"), sym("i64"), 0]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("ai"), sym("depth")],
                                            [
                                                sym("let"),
                                                [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5]]]],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("ent")],
                                                    16,
                                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16], 1]
                                                ]
                                            ],
                                            [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, sym("v")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, [sym("and"), sym("meta"), -5]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]],
                                0,
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0],
                                    [sym("xor"), [sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_poison",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [sym("fix-word"), 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [sym("fix-word"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("meta"), 1], 0],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, [None]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("sb")],
                                8,
                                [sym("or"), [sym("and"), sym("meta"), -5], 2]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]],
                                0,
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0],
                                    [sym("xor"), [sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]],
                                0,
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704]], 0],
                                    [sym("xor"), [sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_free",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [sym("fix-word"), 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [sym("fix-word"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("meta"), 1], 0],
                                    [sym("!="), [sym("and"), sym("meta"), 4], 0],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0, [None]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8, [sym("and"), sym("meta"), -8]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]],
                                0,
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696]], 0],
                                    [sym("xor"), [sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_handle_valid_p",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("non-main")], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0]
                    ],
                    [sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                [
                    sym("let"),
                    [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7], 0], [sym("ret"), [sym("fix-word"), 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3]],
                            [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255], 1]],
                            [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<="), sym("tok"), 0],
                                [sym("<"), sym("slot"), 0],
                                [sym(">="), sym("slot"), 62],
                                [sym("=="), sym("wgen"), 0]
                            ],
                            [sym("ret"), [sym("fix-word"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704], [sym("shl"), sym("slot"), 4]]],
                                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("meta"), 1], 0],
                                    [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                [sym("ret"), [sym("fix-word"), 0]]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("meta"), 2], 0], [sym("ret"), [sym("fix-word"), -8]]],
                            [sym("if"), [sym("!="), [sym("and"), sym("meta"), 4], 0], [sym("ret"), [sym("fix-word"), 16]]],
                            [sym("ret"), [sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth.
# local
def xa_air_rt_pal_ext_bytes_core():
    return [
        [
            sym("routine"),
            "rt_lib_eb_reg",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("p"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]], 0]
                    ]
                ],
                [sym("if"), [sym("!="), sym("p"), 0], [sym("ret"), sym("p")]],
                [sym("ret"), [sym("sym-addr"), "rt_ext_bytes_default_reg"]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_lock",
            [[sym("reg"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 16]], 0, 0, 1],
                    [sym("if"), sym("ok"), [sym("break")]]
                ],
                [sym("call-void"), "rt_pal_sched_yield_raw"]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_lib_eb_unlock",
            [[sym("reg"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 16]], 0, 0],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_lib_eb_pagesz",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 4096]],
                [
                    sym("apple"),
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lib_pagesz"]]]],
                            [sym("c"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        [sym("if"), [sym("!="), sym("c"), 0], [sym("ret"), sym("c")]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("pg0"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getpagesize", 0]]]
                                ],
                                [
                                    sym("pg"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("pg0"), 4096],
                                            [sym("=="), [sym("and"), sym("pg0"), [sym("-"), sym("pg0"), 1]], 0]
                                        ],
                                        sym("pg0"),
                                        4096
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            [sym("ret"), sym("pg")]
                        ]
                    ]
                ],
                [
                    sym("android"),
                    [
                        sym("let*"),
                        [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lib_pagesz"]]]],
                            [sym("c"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        [sym("if"), [sym("!="), sym("c"), 0], [sym("ret"), sym("c")]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("pg0"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getpagesize", 0]]]
                                ],
                                [
                                    sym("pg"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym(">="), sym("pg0"), 4096],
                                            [sym("=="), [sym("and"), sym("pg0"), [sym("-"), sym("pg0"), 1]], 0]
                                        ],
                                        sym("pg0"),
                                        4096
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            [sym("ret"), sym("pg")]
                        ]
                    ]
                ],
                [sym("windows"), [sym("ret"), 4096]],
                [sym("x86-64"), [sym("ret"), 4096]],
                [sym("portable"), [sym("tailcall"), "rt_pal_auxv_query", 0, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_peek_tc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), -1]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272]], 0], 2],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0]
                            ],
                            [sym("ret"), -1]
                        ],
                        [sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_get_tc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [sym("static"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0],
                            1
                        ],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("key"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]],
                            [
                                sym("tc"),
                                sym("i64"),
                                [sym("if"), [sym("!="), sym("tc0"), 0], sym("tc0"), [sym("call"), "rt_lib_attach_tc"]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272]], 0], 2],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0], 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072]], 0], 0]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_ensure_f_cap",
            [[sym("reg"), sym("i64")], [sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("fcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104]]],
                [sym("if"), [sym("u>="), sym("fcap"), sym("need")], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("fcap"), 0], 64, sym("fcap")]]],
                    [
                        sym("while"),
                        [sym("u<"), sym("ncap"), sym("need")],
                        [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nbytes"), sym("i64"), [sym("*"), sym("ncap"), 48]],
                            [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                            [sym("ret"), -3]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88]],
                                [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96]]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("fptr"), 0], [sym(">"), sym("flen"), 0]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("nbuf")],
                                    [sym("i64->ptr"), sym("fptr")],
                                    [sym("*"), sym("flen"), 48]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("fptr"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("_u"),
                                            sym("i64"),
                                            [sym("call"), "rt_pal_munmap_raw", sym("fptr"), [sym("*"), sym("fcap"), 48]]
                                        ]
                                    ],
                                    [sym("progn")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88, sym("nbuf")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104, sym("ncap")],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_ensure_r_cap",
            [[sym("reg"), sym("i64")], [sym("need"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72]]],
                [sym("if"), [sym("u>="), sym("rcap"), sym("need")], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("rcap"), 0], 64, sym("rcap")]]],
                    [
                        sym("while"),
                        [sym("u<"), sym("ncap"), sym("need")],
                        [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 4]],
                            [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nbuf"), 0], [sym("u>"), sym("nbuf"), -4096]],
                            [sym("ret"), -3]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56]],
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64]]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("rptr"), 0], [sym(">"), sym("rlen"), 0]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("nbuf")],
                                    [sym("i64->ptr"), sym("rptr")],
                                    [sym("shl"), sym("rlen"), 4]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rptr"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("_u"),
                                            sym("i64"),
                                            [sym("call"), "rt_pal_munmap_raw", sym("rptr"), [sym("shl"), sym("rcap"), 4]]
                                        ]
                                    ],
                                    [sym("progn")]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56, sym("nbuf")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72, sym("ncap")],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines.
# local
def xa_air_rt_pal_ext_bytes_va():
    return [
        [
            sym("routine"),
            "rt_lib_ext_bytes_registry_init",
            [[sym("reg"), sym("i64")], [sym("reg_size"), sym("i64")], [sym("abi_ver"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("av"), sym("i64"), [sym("and"), sym("abi_ver"), 4294967295]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("reg"), 0],
                        [sym("!="), sym("reg_size"), 128],
                        [sym("!="), sym("av"), 1]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                        [sym("magic"), sym("i64"), [sym("or"), [sym("shl"), 1379026264, 32], 1413634388]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 0], sym("magic")],
                        [sym("ret"), -2]
                    ],
                    [sym("memset"), sym("rp"), [sym("trunc"), sym("i8"), 0], 128],
                    [sym("store"), sym("i64"), sym("rp"), 8, 549755813889],
                    [sym("store"), sym("i64"), sym("rp"), 24, 1],
                    [sym("store"), sym("i64"), sym("rp"), 32, 1],
                    [sym("store"), sym("i64"), sym("rp"), 40, 536870912],
                    [sym("store"), sym("i64"), sym("rp"), 80, 1],
                    [sym("store-rel"), sym("i64"), sym("rp"), 0, sym("magic")],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_bind_registry",
            [[sym("reg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("reg"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                    [sym("magic"), sym("i64"), [sym("or"), [sym("shl"), 1379026264, 32], 1413634388]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load-acq"), sym("i64"), sym("rp"), 0], sym("magic")],
                        [sym("!="), [sym("load"), sym("i64"), sym("rp"), 8], 549755813889],
                        [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 24], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 32], 0],
                        [sym("!="), [sym("load"), sym("i64"), sym("rp"), 120], 0]
                    ],
                    [sym("ret"), -1]
                ]
            ],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [
                        [
                            sym("st"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("st"), 8], 0],
                        [sym("call-void"), "rt_pal_sched_yield_raw"],
                        [
                            sym("if"),
                            [sym("!="), sym("st"), 0],
                            [sym("ret"), -2],
                            [
                                sym("let-mv"),
                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0, 0, 8],
                                [
                                    sym("if"),
                                    sym("ok"),
                                    [
                                        sym("progn"),
                                        [
                                            sym("store-rel"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]],
                                            0,
                                            sym("reg")
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0, 1],
                                        [sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), -2]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_disable_host_reg",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [
                        [
                            sym("st"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("st"), 8], 0],
                        [sym("call-void"), "rt_pal_sched_yield_raw"],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("st"), 6], 0],
                            [sym("ret"), -2],
                            [
                                sym("let-mv"),
                                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                [
                                    sym("cas"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]],
                                    0,
                                    sym("st"),
                                    [sym("or"), sym("st"), 4]
                                ],
                                [sym("if"), sym("ok"), [sym("ret"), 0]]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), -2]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_set_va_cap",
            [[sym("cap_bytes"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 40, sym("cap_bytes")],
                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_va_reserve",
            [[sym("byte_len"), sym("i64")], [sym("out_res_id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), sym("out_res_id"), 0],
                    [sym("<="), sym("byte_len"), 0],
                    [sym("u>"), sym("byte_len"), 1073741824]
                ],
                [sym("ret"), -1]
            ],
            [sym("if"), [sym("!="), [sym("call"), "rt_lib_eb_mark_used"], 0], [sym("ret"), -1]],
            [
                sym("let*"),
                [
                    [sym("pg"), sym("i64"), [sym("call"), "rt_lib_eb_pagesz"]],
                    [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1]]
                ],
                [sym("if"), [sym("u>"), sym("byte_len"), [sym("-"), -1, sym("pm")]], [sym("ret"), -5]],
                [
                    sym("let*"),
                    [
                        [
                            sym("rounded"),
                            sym("i64"),
                            [sym("and"), [sym("+"), sym("byte_len"), sym("pm")], [sym("xor"), sym("pm"), -1]]
                        ],
                        [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]
                    ],
                    [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                    [
                        sym("let"),
                        [
                            [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 40]],
                            [sym("vres"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 48]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("vcap"), 0],
                                [sym("u>"), sym("rounded"), sym("vcap")],
                                [sym("u>"), sym("vres"), [sym("-"), sym("vcap"), sym("rounded")]]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -4]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96]],
                                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("call"),
                                        "rt_lib_eb_ensure_f_cap",
                                        sym("reg"),
                                        [sym("+"), [sym("+"), sym("flen"), sym("rlen")], 1]
                                    ],
                                    0
                                ],
                                [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_lib_eb_ensure_r_cap", sym("reg"), [sym("+"), sym("rlen"), 1]], 0],
                                [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3]]
                            ],
                            [
                                sym("let"),
                                [[sym("rid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 80]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("rid"), 0], [sym("=="), sym("rid"), -1]],
                                    [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -5]]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 80, [sym("+"), sym("rid"), 1]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("re"),
                                            sym("ptr"),
                                            [
                                                sym("i64->ptr"),
                                                [
                                                    sym("+"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56],
                                                    [sym("shl"), sym("rlen"), 4]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("re"), 0, sym("rid")],
                                    [sym("store"), sym("i64"), sym("re"), 8, sym("rounded")]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64, [sym("+"), sym("rlen"), 1]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("reg")],
                                    48,
                                    [sym("+"), sym("vres"), sym("rounded")]
                                ],
                                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_res_id")], 0, sym("rid")],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines.
# local
def xa_air_rt_pal_ext_bytes_va_rel():
    return [
        [
            sym("routine"),
            "rt_lib_eb_reclaim_private",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("!="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]], 0],
                    0
                ],
                [sym("ret")]
            ],
            [
                sym("let"),
                [[sym("reg"), sym("i64"), [sym("sym-addr"), "rt_ext_bytes_default_reg"]]],
                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64], 0],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96], 0]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56]],
                            [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72]],
                            [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88]],
                            [sym("fcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("rptr"), 0], [sym(">"), sym("rcap"), 0]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_ur"),
                                        sym("i64"),
                                        [sym("call"), "rt_pal_munmap_raw", sym("rptr"), [sym("shl"), sym("rcap"), 4]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72, 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("fptr"), 0], [sym(">"), sym("fcap"), 0]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("_uf"),
                                        sym("i64"),
                                        [sym("call"), "rt_pal_munmap_raw", sym("fptr"), [sym("*"), sym("fcap"), 48]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104, 0]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_mark_used",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("while"),
                [sym("=="), 1, 1],
                [
                    sym("let"),
                    [
                        [
                            sym("st"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("st"), 8], 0],
                        [sym("call-void"), "rt_pal_sched_yield_raw"],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("st"), 4], 0],
                            [sym("ret"), -1],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("st"), 2], 0],
                                [sym("ret"), 0],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [
                                        sym("cas"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]],
                                        0,
                                        sym("st"),
                                        [sym("or"), sym("st"), 2]
                                    ],
                                    [sym("if"), sym("ok"), [sym("ret"), 0]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_va_release",
            [[sym("res_id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("res_id"), 0], [sym("ret"), -1]],
            [
                sym("let"),
                [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                [
                    sym("let*"),
                    [
                        [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                        [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 56]],
                        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 64]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("rlen")],
                        [
                            sym("let"),
                            [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("i"), 4]]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                [
                                    sym("let"),
                                    [
                                        [sym("rounded"), sym("i64"), [sym("load"), sym("i64"), sym("re"), 8]],
                                        [sym("last"), sym("i64"), [sym("-"), sym("rlen"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("i"), sym("last")],
                                        [
                                            sym("let"),
                                            [[sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4]]]]],
                                            [sym("store"), sym("i64"), sym("re"), 0, [sym("load"), sym("i64"), sym("le"), 0]],
                                            [sym("store"), sym("i64"), sym("re"), 8, [sym("load"), sym("i64"), sym("le"), 8]]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("rp"), 64, sym("last")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("rp"),
                                        48,
                                        [sym("-"), [sym("load"), sym("i64"), sym("rp"), 48], sym("rounded")]
                                    ],
                                    [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                [sym("ret"), -1]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_va_quarantine_raw",
            [[sym("res_id"), sym("i64")], [sym("foot_lo"), sym("i64")], [sym("foot_hi"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("res_id"), 0], [sym("u>="), sym("foot_lo"), sym("foot_hi")]],
                [sym("ret"), -1]
            ],
            [
                sym("let"),
                [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                [
                    sym("let*"),
                    [
                        [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                        [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 56]],
                        [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 64]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("rlen")],
                        [
                            sym("let"),
                            [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("i"), 4]]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                [
                                    sym("let"),
                                    [
                                        [sym("rounded"), sym("i64"), [sym("load"), sym("i64"), sym("re"), 8]],
                                        [sym("last"), sym("i64"), [sym("-"), sym("rlen"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("-"), sym("foot_hi"), sym("foot_lo")], sym("rounded")],
                                        [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("i"), sym("last")],
                                        [
                                            sym("let"),
                                            [[sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4]]]]],
                                            [sym("store"), sym("i64"), sym("re"), 0, [sym("load"), sym("i64"), sym("le"), 0]],
                                            [sym("store"), sym("i64"), sym("re"), 8, [sym("load"), sym("i64"), sym("le"), 8]]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("rp"), 64, sym("last")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96]],
                                            [
                                                sym("fe"),
                                                sym("ptr"),
                                                [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), sym("rp"), 88], [sym("*"), sym("flen"), 48]]]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("fe"), 0, 0],
                                        [sym("store"), sym("i64"), sym("fe"), 8, 0],
                                        [sym("store"), sym("i64"), sym("fe"), 16, sym("foot_lo")],
                                        [sym("store"), sym("i64"), sym("fe"), 24, sym("foot_hi")],
                                        [sym("store"), sym("i64"), sym("fe"), 32, sym("rounded")],
                                        [sym("store"), sym("i64"), sym("fe"), 40, 13],
                                        [sym("store"), sym("i64"), sym("rp"), 96, [sym("+"), sym("flen"), 1]]
                                    ],
                                    [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    [sym("ret"), 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                [sym("ret"), -1]
            ]
        ]
    ]

# R2 ext-bytes per-TC slot preparation and C-ABI register routine.
# local
def xa_air_rt_pal_ext_bytes_reg():
    return [
        [
            sym("routine"),
            "rt_lib_eb_prep_slot",
            [[sym("tc"), sym("i64")], [sym("reg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [
                        sym("oid"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("oid"), 0],
                    [
                        sym("let"),
                        [[sym("got"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("=="), sym("got"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 24]], 0]
                                    ]
                                ],
                                [sym("if"), [sym("or"), [sym("=="), sym("cur"), 0], [sym("=="), sym("cur"), -1]], [sym("ret"), -8]],
                                [
                                    sym("let-mv"),
                                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                    [
                                        sym("cas"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("reg"), 24]],
                                        0,
                                        sym("cur"),
                                        [sym("+"), sym("cur"), 1]
                                    ],
                                    [sym("if"), sym("ok"), [sym("set!"), sym("got"), sym("cur")]]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0, sym("got")]
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("tptr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                    ],
                    [
                        sym("tcap"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tptr"), 0],
                    [
                        sym("let"),
                        [[sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4096]]],
                        [sym("if"), [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]], [sym("ret"), -3]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0, sym("nb")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0, 64],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("tcap")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [
                                    sym("and"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6]]], 0],
                                    255
                                ],
                                0
                            ],
                            [sym("ret"), sym("i")]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("if"), [sym(">="), sym("tcap"), 4096], [sym("ret"), -14]],
                [
                    sym("let*"),
                    [
                        [sym("ncap"), sym("i64"), [sym("shl"), sym("tcap"), 1]],
                        [sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", [sym("shl"), sym("ncap"), 6]]]
                    ],
                    [sym("if"), [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]], [sym("ret"), -3]],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("nb")],
                        [sym("i64->ptr"), sym("tptr")],
                        [sym("shl"), sym("tcap"), 6]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("_u"),
                                sym("i64"),
                                [sym("call"), "rt_pal_munmap_raw", sym("tptr"), [sym("shl"), sym("tcap"), 6]]
                            ]
                        ],
                        [sym("progn")]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0, sym("nb")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0, sym("ncap")],
                    [sym("ret"), sym("tcap")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_eb_check_overlap",
            [
                [sym("reg"), sym("i64")],
                [sym("tc_oid"), sym("i64")],
                [sym("foot_lo"), sym("i64")],
                [sym("foot_hi"), sym("i64")],
                [sym("umode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                    [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 88]],
                    [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("flen")],
                    [
                        sym("let*"),
                        [
                            [sym("fe"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("i"), 48]]]],
                            [sym("elo"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 16]],
                            [sym("ehi"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 24]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u<"), sym("foot_lo"), sym("ehi")], [sym("u<"), sym("elo"), sym("foot_hi")]],
                            [
                                sym("if"),
                                [sym("=="), sym("umode"), 1],
                                [sym("ret"), -7],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ms"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 40]],
                                        [sym("em"), sym("i64"), [sym("and"), sym("ms"), 3]],
                                        [sym("es"), sym("i64"), [sym("and"), [sym("shr"), sym("ms"), 2], 3]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("=="), sym("em"), 1],
                                            [sym("=="), sym("es"), 3],
                                            [sym("=="), [sym("load"), sym("i64"), sym("fe"), 0], sym("tc_oid")]
                                        ],
                                        [sym("ret"), -7]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_register",
            [
                [sym("base"), sym("i64")],
                [sym("blen"), sym("i64")],
                [sym("owner_tag"), sym("i64")],
                [sym("umode_raw"), sym("i64")],
                [sym("res_id"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("umode"), sym("i64"), [sym("and"), sym("umode_raw"), 4294967295]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("base"), 0],
                        [sym("<="), sym("blen"), 0],
                        [sym("u>"), sym("blen"), 1073741824],
                        [sym("and"), [sym("!="), sym("umode"), 0], [sym("!="), sym("umode"), 1]]
                    ],
                    [sym("ret"), -1]
                ],
                [sym("if"), [sym("!="), [sym("call"), "rt_lib_eb_mark_used"], 0], [sym("ret"), -1]],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_get_tc"]]],
                    [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), -1]],
                    [
                        sym("let*"),
                        [
                            [sym("pg"), sym("i64"), [sym("call"), "rt_lib_eb_pagesz"]],
                            [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1]],
                            [sym("va_chg"), sym("i64"), 0],
                            [sym("foot_hi"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("umode"), 1],
                            [
                                sym("progn"),
                                [sym("if"), [sym("=="), sym("res_id"), 0], [sym("ret"), -1]],
                                [sym("if"), [sym("!="), [sym("and"), sym("base"), sym("pm")], 0], [sym("ret"), -6]],
                                [sym("if"), [sym("u>"), sym("blen"), [sym("-"), -1, sym("pm")]], [sym("ret"), -5]],
                                [
                                    sym("set!"),
                                    sym("va_chg"),
                                    [sym("and"), [sym("+"), sym("blen"), sym("pm")], [sym("xor"), sym("pm"), -1]]
                                ],
                                [sym("if"), [sym("u>"), sym("va_chg"), [sym("-"), -1, sym("base")]], [sym("ret"), -5]],
                                [sym("set!"), sym("foot_hi"), [sym("+"), sym("base"), sym("va_chg")]]
                            ],
                            [
                                sym("progn"),
                                [sym("if"), [sym("!="), sym("res_id"), 0], [sym("ret"), -1]],
                                [sym("if"), [sym("u>"), sym("blen"), [sym("-"), -1, sym("base")]], [sym("ret"), -5]],
                                [sym("set!"), sym("foot_hi"), [sym("+"), sym("base"), sym("blen")]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]],
                                [sym("sidx"), sym("i64"), [sym("call"), "rt_lib_eb_prep_slot", sym("tc"), sym("reg")]]
                            ],
                            [sym("if"), [sym("<"), sym("sidx"), 0], [sym("ret"), sym("sidx")]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("tc_oid"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0]
                                    ],
                                    [sym("ridx"), sym("i64"), -1]
                                ],
                                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                                [
                                    sym("if"),
                                    [sym("=="), sym("umode"), 1],
                                    [
                                        sym("let"),
                                        [
                                            [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56]],
                                            [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64]],
                                            [sym("ri"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("ri"), sym("rlen")],
                                            [
                                                sym("let"),
                                                [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("ri"), 4]]]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("re"), 8], sym("va_chg")],
                                                            [sym("set!"), sym("ridx"), sym("ri")]
                                                        ],
                                                        [sym("break")]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("ridx"), 0],
                                            [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -1]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("!="),
                                        [
                                            sym("call"),
                                            "rt_lib_eb_check_overlap",
                                            sym("reg"),
                                            sym("tc_oid"),
                                            sym("base"),
                                            sym("foot_hi"),
                                            sym("umode")
                                        ],
                                        0
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -7]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("umode"), 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("call"),
                                                "rt_lib_eb_ensure_f_cap",
                                                sym("reg"),
                                                [
                                                    sym("+"),
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64]
                                                    ],
                                                    1
                                                ]
                                            ],
                                            0
                                        ],
                                        [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 32]]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("gen"), 0], [sym("u>="), sym("gen"), 281474976710655]],
                                        [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -9]]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 32, [sym("+"), sym("gen"), 1]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("umode"), 1],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56]],
                                                [
                                                    sym("last"),
                                                    sym("i64"),
                                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64], 1]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("ridx"), sym("last")],
                                                [
                                                    sym("let"),
                                                    [
                                                        [sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("ridx"), 4]]]],
                                                        [sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4]]]]
                                                    ],
                                                    [sym("store"), sym("i64"), sym("re"), 0, [sym("load"), sym("i64"), sym("le"), 0]],
                                                    [sym("store"), sym("i64"), sym("re"), 8, [sym("load"), sym("i64"), sym("le"), 8]]
                                                ]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64, sym("last")]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96]],
                                            [
                                                sym("fe"),
                                                sym("ptr"),
                                                [
                                                    sym("i64->ptr"),
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88],
                                                        [sym("*"), sym("flen"), 48]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("fe"), 0, sym("tc_oid")],
                                        [sym("store"), sym("i64"), sym("fe"), 8, sym("sidx")],
                                        [sym("store"), sym("i64"), sym("fe"), 16, sym("base")],
                                        [sym("store"), sym("i64"), sym("fe"), 24, sym("foot_hi")],
                                        [sym("store"), sym("i64"), sym("fe"), 32, sym("va_chg")],
                                        [sym("store"), sym("i64"), sym("fe"), 40, sym("umode")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96, [sym("+"), sym("flen"), 1]]
                                    ],
                                    [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("sl"),
                                                sym("ptr"),
                                                [
                                                    sym("i64->ptr"),
                                                    [
                                                        sym("+"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0],
                                                        [sym("shl"), sym("sidx"), 6]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("sl"), 8, sym("base")],
                                        [sym("store"), sym("i64"), sym("sl"), 16, sym("blen")],
                                        [sym("store"), sym("i64"), sym("sl"), 24, 1],
                                        [sym("store"), sym("i64"), sym("sl"), 32, sym("owner_tag")],
                                        [sym("store"), sym("i64"), sym("sl"), 40, sym("umode")],
                                        [sym("store"), sym("i64"), sym("sl"), 48, sym("va_chg")],
                                        [sym("store"), sym("i64"), sym("sl"), 56, 0],
                                        [sym("store"), sym("i64"), sym("sl"), 0, [sym("or"), [sym("shl"), sym("gen"), 8], 1]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]],
                                        0,
                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]], 0], 1]
                                    ],
                                    [sym("ret"), [sym("or"), [sym("shl"), sym("gen"), 12], sym("sidx")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines.
# local
def xa_air_rt_pal_ext_bytes_revoke():
    return [
        [
            sym("routine"),
            "rt_lib_eb_f_update",
            [
                [sym("reg"), sym("i64")],
                [sym("tc_oid"), sym("i64")],
                [sym("sidx"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("new_st"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
            [
                sym("let*"),
                [
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
                    [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 88]],
                    [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("flen")],
                    [
                        sym("let"),
                        [[sym("fe"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("i"), 48]]]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("load"), sym("i64"), sym("fe"), 0], sym("tc_oid")],
                                [sym("=="), [sym("load"), sym("i64"), sym("fe"), 8], sym("sidx")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("op"), 0],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("fe"),
                                        40,
                                        [
                                            sym("or"),
                                            [sym("and"), [sym("load"), sym("i64"), sym("fe"), 40], 3],
                                            [sym("shl"), sym("new_st"), 2]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("op"), 1],
                                        [
                                            sym("let"),
                                            [
                                                [sym("vc"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 32]],
                                                [sym("last"), sym("i64"), [sym("-"), sym("flen"), 1]]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("rp"),
                                                48,
                                                [sym("-"), [sym("load"), sym("i64"), sym("rp"), 48], sym("vc")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("<"), sym("i"), sym("last")],
                                                [
                                                    sym("memcpy"),
                                                    sym("fe"),
                                                    [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("last"), 48]]],
                                                    48
                                                ]
                                            ],
                                            [sym("store"), sym("i64"), sym("rp"), 96, sym("last")]
                                        ],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), sym("fe"), 0, 0],
                                            [sym("store"), sym("i64"), sym("fe"), 8, 0],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("fe"),
                                                40,
                                                [sym("or"), [sym("and"), [sym("load"), sym("i64"), sym("fe"), 40], 3], 12]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("break")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ],
            [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_lib_eb_revoke_slot",
            [
                [sym("tc"), sym("i64")],
                [sym("sidx"), sym("i64")],
                [sym("force_p"), sym("i64")],
                [sym("quar_p"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [
                        sym("tptr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                    ],
                    [sym("sl_a"), sym("i64"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]],
                    [sym("sg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 0]],
                    [sym("st"), sym("i64"), [sym("and"), sym("sg"), 255]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("sg"), 8]],
                    [
                        sym("tc_oid"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728]], 0]
                    ],
                    [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("st"), 1],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("force_p"), 0],
                                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 24], 0]
                            ],
                            [sym("ret"), -11]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("sl_a")],
                            0,
                            [sym("or"), [sym("shl"), sym("gen"), 8], 2]
                        ],
                        [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0, 1]
                    ],
                    [sym("if"), [sym("!="), sym("st"), 3], [sym("ret"), -12]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 8]],
                        [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 16]],
                        [sym("umode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 40]],
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("umode"), 1],
                                [sym("call"), "rt_pal_munmap_raw", sym("bptr"), sym("mlen")],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rc"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 1, 0],
                            [
                                sym("let"),
                                [[sym("sl"), sym("ptr"), [sym("i64->ptr"), sym("sl_a")]]],
                                [sym("store"), sym("i64"), sym("sl"), 0, [sym("shl"), sym("gen"), 8]],
                                [sym("store"), sym("i64"), sym("sl"), 8, 0],
                                [sym("store"), sym("i64"), sym("sl"), 16, 0],
                                [sym("store"), sym("i64"), sym("sl"), 24, 0],
                                [sym("store"), sym("i64"), sym("sl"), 32, 0],
                                [sym("store"), sym("i64"), sym("sl"), 40, 0],
                                [sym("store"), sym("i64"), sym("sl"), 48, 0]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]],
                                0,
                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]], 0], 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("quar_p"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 2, 3],
                            [
                                sym("let"),
                                [[sym("sl"), sym("ptr"), [sym("i64->ptr"), sym("sl_a")]]],
                                [sym("store"), sym("i64"), sym("sl"), 0, [sym("shl"), sym("gen"), 8]],
                                [sym("store"), sym("i64"), sym("sl"), 8, 0],
                                [sym("store"), sym("i64"), sym("sl"), 16, 0],
                                [sym("store"), sym("i64"), sym("sl"), 24, 0],
                                [sym("store"), sym("i64"), sym("sl"), 32, 0],
                                [sym("store"), sym("i64"), sym("sl"), 40, 0],
                                [sym("store"), sym("i64"), sym("sl"), 48, 0]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]],
                                0,
                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752]], 0], 1]
                            ],
                            [sym("ret"), -13]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("sl_a")],
                        0,
                        [sym("or"), [sym("shl"), sym("gen"), 8], 3]
                    ],
                    [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0, 2],
                    [sym("ret"), -13]
                ]
            ]
        ]
    ]

# R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints.
# local
def xa_air_rt_pal_ext_bytes_revoke_api():
    return [
        [
            sym("routine"),
            "rt_lib_ext_bytes_pin",
            [[sym("tok"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
                [sym("if"), [sym("or"), [sym("<="), sym("tc"), 0], [sym("<="), sym("tok"), 0]], [sym("ret"), -12]],
                [
                    sym("let*"),
                    [
                        [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095]],
                        [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12]],
                        [
                            sym("tptr"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                        ],
                        [
                            sym("tcap"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("tptr"), 0], [sym("u>="), sym("sidx"), sym("tcap")]],
                        [sym("ret"), -12]
                    ],
                    [
                        sym("let"),
                        [[sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sl"), 0], [sym("or"), [sym("shl"), sym("gen"), 8], 1]],
                            [sym("ret"), -12]
                        ],
                        [
                            sym("let"),
                            [[sym("pc"), sym("i64"), [sym("load"), sym("i64"), sym("sl"), 24]]],
                            [sym("if"), [sym("=="), sym("pc"), -1], [sym("ret"), -5]],
                            [sym("store"), sym("i64"), sym("sl"), 24, [sym("+"), sym("pc"), 1]],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_unpin",
            [[sym("tok"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
                [sym("if"), [sym("or"), [sym("<="), sym("tc"), 0], [sym("<="), sym("tok"), 0]], [sym("ret"), -12]],
                [
                    sym("let*"),
                    [
                        [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095]],
                        [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12]],
                        [
                            sym("tptr"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                        ],
                        [
                            sym("tcap"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("tptr"), 0], [sym("u>="), sym("sidx"), sym("tcap")]],
                        [sym("ret"), -12]
                    ],
                    [
                        sym("let"),
                        [[sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), sym("sl"), 0], [sym("or"), [sym("shl"), sym("gen"), 8], 1]],
                            [sym("ret"), -12]
                        ],
                        [
                            sym("let"),
                            [[sym("pc"), sym("i64"), [sym("load"), sym("i64"), sym("sl"), 24]]],
                            [sym("if"), [sym("=="), sym("pc"), 0], [sym("ret"), -5]],
                            [sym("store"), sym("i64"), sym("sl"), 24, [sym("-"), sym("pc"), 1]],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_revoke",
            [[sym("tok"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
                [sym("if"), [sym("<"), sym("tc"), 0], [sym("ret"), -1]],
                [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), -12]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                    [sym("ret"), -10]
                ],
                [sym("if"), [sym("<="), sym("tok"), 0], [sym("ret"), -12]],
                [
                    sym("let*"),
                    [
                        [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095]],
                        [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12]],
                        [
                            sym("tptr"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                        ],
                        [
                            sym("tcap"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("tptr"), 0], [sym("u>="), sym("sidx"), sym("tcap")]],
                        [sym("ret"), -12]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("sg"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6]]],
                                    0
                                ]
                            ],
                            [sym("st"), sym("i64"), [sym("and"), sym("sg"), 255]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("shr"), sym("sg"), 8], sym("gen")],
                                [sym("and"), [sym("!="), sym("st"), 1], [sym("!="), sym("st"), 3]]
                            ],
                            [sym("ret"), -12]
                        ],
                        [sym("tailcall"), "rt_lib_eb_revoke_slot", sym("tc"), sym("sidx"), 0, 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_force_revoke_tag",
            [[sym("owner_tag"), sym("i64")], [sym("flags_raw"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("flags"), sym("i64"), [sym("and"), sym("flags_raw"), 4294967295]]],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("flags"), 0], [sym("!="), sym("flags"), 1]],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
                    [sym("if"), [sym("<"), sym("tc"), 0], [sym("ret"), -1]],
                    [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                        [sym("ret"), -10]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("tptr"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                            ],
                            [
                                sym("tcap"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                            ],
                            [sym("i"), sym("i64"), 0],
                            [sym("res"), sym("i64"), 0]
                        ],
                        [sym("if"), [sym("=="), sym("tptr"), 0], [sym("ret"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("tcap")],
                            [
                                sym("let*"),
                                [
                                    [sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6]]]],
                                    [sym("st"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("sl"), 0], 255]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("or"), [sym("=="), sym("st"), 1], [sym("=="), sym("st"), 3]],
                                        [sym("=="), [sym("load"), sym("i64"), sym("sl"), 32], sym("owner_tag")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1, sym("flags")], 0],
                                        [sym("set!"), sym("res"), -13]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_ext_bytes_force_revoke_thread",
            [[sym("flags_raw"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("flags"), sym("i64"), [sym("and"), sym("flags_raw"), 4294967295]]],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("flags"), 0], [sym("!="), sym("flags"), 1]],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
                    [sym("if"), [sym("<"), sym("tc"), 0], [sym("ret"), -1]],
                    [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040]], 0], 0],
                        [sym("ret"), -10]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("tptr"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736]], 0]
                            ],
                            [
                                sym("tcap"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744]], 0]
                            ],
                            [sym("i"), sym("i64"), 0],
                            [sym("res"), sym("i64"), 0]
                        ],
                        [sym("if"), [sym("=="), sym("tptr"), 0], [sym("ret"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("tcap")],
                            [
                                sym("let*"),
                                [
                                    [sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6]]]],
                                    [sym("st"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("sl"), 0], 255]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("=="), sym("st"), 1], [sym("=="), sym("st"), 3]],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1, sym("flags")], 0],
                                        [sym("set!"), sym("res"), -13]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]

# No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves.
# local
def xa_air_rt_pal_lib_cstr_len_byte():
    return [
        [
            sym("routine"),
            "rt_lib_cstr_len",
            [[sym("p"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), sym("p"), 0], [sym("ret"), -1]],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("aligned"), sym("i64"), [sym("and"), sym("p"), -16]],
                            [sym("off"), sym("i64"), [sym("and"), sym("p"), 15]],
                            [sym("vz"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 0]],
                            [
                                sym("m0"),
                                sym("i64"),
                                [
                                    sym("shr"),
                                    [
                                        sym("vmask"),
                                        [
                                            sym("veq"),
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("aligned")], 0],
                                            sym("vz")
                                        ]
                                    ],
                                    sym("off")
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("m0"), 0], [sym("ret"), [sym("ctz"), sym("m0")]]],
                        [
                            sym("let"),
                            [
                                [sym("n"), sym("i64"), [sym("-"), 16, sym("off")]],
                                [
                                    sym("m1"),
                                    sym("i64"),
                                    [
                                        sym("vmask"),
                                        [
                                            sym("veq"),
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("aligned")], 16],
                                            sym("vz")
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("m1"), 0], [sym("ret"), [sym("+"), sym("n"), [sym("ctz"), sym("m1")]]]],
                            [
                                sym("let"),
                                [[sym("q"), sym("i64"), [sym("+"), sym("aligned"), 32]]],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 16]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("q"), 16], 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("m2"),
                                                    sym("i64"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("q")], 0], sym("vz")]
                                                    ]
                                                ]
                                            ],
                                            [sym("if"), [sym("!="), sym("m2"), 0], [sym("ret"), [sym("+"), sym("n"), [sym("ctz"), sym("m2")]]]]
                                        ],
                                        [sym("set!"), sym("q"), [sym("+"), sym("q"), 16]],
                                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 16]]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("n"), 16777216],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("v0"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("q")], 0], sym("vz")]
                                            ],
                                            [
                                                sym("v1"),
                                                [sym("vec"), sym("i8"), 16],
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], [sym("i64->ptr"), sym("q")], 16],
                                                    sym("vz")
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]],
                                                    [
                                                        sym("res"),
                                                        sym("i64"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("ma"), 0],
                                                            [sym("+"), sym("n"), [sym("ctz"), sym("ma")]],
                                                            [sym("+"), [sym("+"), sym("n"), 16], [sym("ctz"), [sym("vmask"), sym("v1")]]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("ret"), [sym("if"), [sym("<"), sym("res"), 16777216], sym("res"), -1]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("q"), [sym("+"), sym("q"), 32]],
                                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 32]]
                                ],
                                [sym("ret"), -1]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("n"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("n"), 16777216],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("n")]], 0]
                                    ],
                                    0
                                ],
                                [sym("ret"), sym("n")]
                            ],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ],
                        [sym("ret"), -1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_find_byte_raw",
            [
                [sym("sp"), sym("ptr")],
                [sym("pos"), sym("i64")],
                [sym("slen"), sym("i64")],
                [sym("target"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("vt"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                [
                                    sym("m0"),
                                    sym("i64"),
                                    [
                                        sym("vmask"),
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("m0"), 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]], 3]]]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("pos"), 32], sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("v0"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                        ],
                                        [
                                            sym("v1"),
                                            [sym("vec"), sym("i8"), 16],
                                            [
                                                sym("veq"),
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("pos"), 16]],
                                                sym("vt")
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0],
                                        [
                                            sym("let"),
                                            [[sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("ma"), 0],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("ma")]], 3]]],
                                                [
                                                    sym("ret"),
                                                    [
                                                        sym("fix-word"),
                                                        [sym("shl"), [sym("+"), [sym("+"), sym("pos"), 16], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("m1"),
                                            sym("i64"),
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")], sym("vt")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m1"), 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m1")]], 3]]]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("tpos"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                        [
                                            sym("mt"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("vmask"),
                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("tpos")], sym("vt")]
                                                ],
                                                [sym("-"), sym("pos"), sym("tpos")]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("mt"), 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("mt")]], 3]]]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 16],
                        [
                            sym("let*"),
                            [
                                [sym("tpos"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                [
                                    sym("vt"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                [
                                    sym("mt"),
                                    sym("i64"),
                                    [
                                        sym("shr"),
                                        [
                                            sym("vmask"),
                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("tpos")], sym("vt")]
                                        ],
                                        [sym("-"), sym("pos"), sym("tpos")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("mt"), 0],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("mt")]], 3]]]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("slen")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                    ],
                    [sym("ret"), [sym("i64->val"), -8]]
                ],
                [
                    sym("portable"),
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("slen")],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                    ],
                    [sym("ret"), [sym("i64->val"), -8]]
                ]
            ]
        ]
    ]

# No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings.
# local
def xa_air_rt_pal_lib_cstr_find():
    return [
        [
            sym("routine"),
            "rt_lib_cstr_find_multi",
            [
                [sym("hp"), sym("ptr")],
                [sym("hlen"), sym("i64")],
                [sym("np"), sym("ptr")],
                [sym("nlen"), sym("i64")],
                [sym("si"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]],
                [sym("if"), [sym(">"), sym("si"), sym("lim")], [sym("ret"), [sym("i64->val"), -8]]],
                [
                    sym("let"),
                    [
                        [sym("last"), sym("i64"), [sym("-"), sym("nlen"), 1]],
                        [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]],
                        [
                            sym("cl"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1]]]
                        ]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("x86-64"),
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("si"), 15], sym("lim")],
                                [
                                    sym("let"),
                                    [
                                        [sym("vc0"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("c0")]],
                                        [sym("vcl"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], sym("cl")]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<="), [sym("+"), sym("si"), 15], sym("lim")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("m"),
                                                    sym("i64"),
                                                    [
                                                        sym("and"),
                                                        [
                                                            sym("vmask"),
                                                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hp"), sym("si")], sym("vc0")]
                                                        ],
                                                        [
                                                            sym("vmask"),
                                                            [
                                                                sym("veq"),
                                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hp"), [sym("+"), sym("si"), sym("last")]],
                                                                sym("vcl")
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("!="), sym("m"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("cand"), sym("i64"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]]]],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("nlen"), 2],
                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3]]]
                                                    ],
                                                    [
                                                        sym("let"),
                                                        [[sym("ok"), sym("i64"), 1], [sym("k"), sym("i64"), 1]],
                                                        [
                                                            sym("while"),
                                                            [sym("<="), [sym("+"), sym("k"), 8], sym("last")],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("!="),
                                                                    [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("cand"), sym("k")]],
                                                                    [sym("load"), sym("i64"), sym("np"), sym("k")]
                                                                ],
                                                                [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                            ],
                                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("ok"), 0],
                                                            [
                                                                sym("while"),
                                                                [sym("<"), sym("k"), sym("last")],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("!="),
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("cand"), sym("k")]]],
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                                    ],
                                                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                                ],
                                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("ok"), 0],
                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3]]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                            ]
                                        ],
                                        [sym("set!"), sym("si"), [sym("+"), sym("si"), 16]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("portable"), [sym("progn")]]
                    ],
                    [
                        sym("while"),
                        [sym("<="), sym("si"), sym("lim")],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("si")]], sym("c0")],
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("si"), sym("last")]]],
                                    sym("cl")
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("nlen"), 2],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("ok"), sym("i64"), 1], [sym("k"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<="), [sym("+"), sym("k"), 8], sym("last")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("si"), sym("k")]],
                                                [sym("load"), sym("i64"), sym("np"), sym("k")]
                                            ],
                                            [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("ok"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("last")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("si"), sym("k")]]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                ],
                                                [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("ok"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3]]]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                    ],
                    [sym("ret"), [sym("i64->val"), -8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_find",
            [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hay")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("needle")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("or"), [sym("or"), [sym("xor"), sym("wh"), 2], [sym("xor"), sym("wn"), 2]], sym("ws")],
                            7
                        ],
                        0
                    ],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6]],
                        [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6]],
                        [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("si"), 0], [sym("set!"), sym("si"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("nlen"), 0],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym(">"), sym("si"), sym("hlen")],
                                [sym("i64->val"), -8],
                                [sym("fix-word"), [sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("hh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], -2]],
                            [sym("nh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], -2]],
                            [
                                sym("hp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("hh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 14],
                                        [sym("+"), sym("wh"), 14]
                                    ]
                                ]
                            ],
                            [
                                sym("np"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("nh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 14],
                                        [sym("+"), sym("wn"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("nlen"), 1],
                            [
                                sym("progn"),
                                [sym("if"), [sym(">="), sym("si"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8]]],
                                [
                                    sym("tailcall"),
                                    "rt_lib_cstr_find_byte_raw",
                                    sym("hp"),
                                    sym("si"),
                                    sym("hlen"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_lib_cstr_find_multi",
                            sym("hp"),
                            sym("hlen"),
                            sym("np"),
                            sym("nlen"),
                            sym("si")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_eq_at",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wsub"), sym("i64"), [sym("val->i64"), sym("sub")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("xor"), sym("wsub"), 2]], sym("wi")],
                            7
                        ],
                        0
                    ],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], 6]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("slen"), sym("n")],
                            [sym("u>"), sym("i"), [sym("-"), sym("slen"), sym("n")]]
                        ],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("tv"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0]
                            ],
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [sym("bh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], -2]],
                            [
                                sym("a"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("+"),
                                        [
                                            sym("if"),
                                            [sym("<"), sym("sh"), 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                            [sym("+"), sym("ws"), 14]
                                        ],
                                        sym("i")
                                    ]
                                ]
                            ],
                            [
                                sym("b"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("bh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], 14],
                                        [sym("+"), sym("wsub"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("n"), 16],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 8],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [
                                                sym("=="),
                                                [
                                                    sym("or"),
                                                    [sym("xor"), [sym("load"), sym("i64"), sym("a"), 0], [sym("load"), sym("i64"), sym("b"), 0]],
                                                    [
                                                        sym("xor"),
                                                        [sym("load"), sym("i64"), sym("a"), [sym("-"), sym("n"), 8]],
                                                        [sym("load"), sym("i64"), sym("b"), [sym("-"), sym("n"), 8]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            [None]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 4],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [
                                                sym("=="),
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("xor"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), 0]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), 0]]
                                                    ],
                                                    [
                                                        sym("xor"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), [sym("-"), sym("n"), 4]]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), [sym("-"), sym("n"), 4]]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            [None]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("n"), 2],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [
                                                sym("=="),
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("xor"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), 0]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), 0]]
                                                    ],
                                                    [
                                                        sym("xor"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), [sym("-"), sym("n"), 2]]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), [sym("-"), sym("n"), 2]]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            [None]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("n"), 1],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), 0]]
                                            ],
                                            sym("tv"),
                                            [None]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("tv")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), 0]],
                            [
                                sym("impl"),
                                [
                                    sym("x86-64"),
                                    [
                                        sym("while"),
                                        [sym("<="), [sym("+"), sym("k"), 16], sym("n")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [
                                                    sym("vmask"),
                                                    [
                                                        sym("veq"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), sym("k")],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), sym("k")]
                                                    ]
                                                ],
                                                65535
                                            ],
                                            [sym("ret"), [None]]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("!="),
                                            [
                                                sym("vmask"),
                                                [
                                                    sym("veq"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                                                ]
                                            ],
                                            65535
                                        ],
                                        [sym("ret"), [None]]
                                    ],
                                    [sym("ret"), sym("tv")]
                                ],
                                [
                                    sym("portable"),
                                    [
                                        sym("while"),
                                        [sym("<="), [sym("+"), sym("k"), 8], sym("n")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [sym("load"), sym("i64"), sym("a"), sym("k")],
                                                [sym("load"), sym("i64"), sym("b"), sym("k")]
                                            ],
                                            [sym("ret"), [None]]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), sym("n")],
                                        [
                                            sym("if"),
                                            [
                                                sym("!="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), sym("k")]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), sym("k")]]
                                            ],
                                            [sym("ret"), [None]]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ],
                                    [sym("ret"), sym("tv")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves.
# local
def xa_air_rt_pal_lib_cstr_scan():
    return [
        [
            sym("routine"),
            "rt_lib_cstr_find_byte",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("byte_v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("byte_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("or"), sym("wstart"), sym("wb")]], 7],
                        0
                    ],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("ret"), [sym("i64->val"), 15]]],
                    [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                        [sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_lib_cstr_find_byte_raw",
                            sym("sp"),
                            sym("pos"),
                            sym("slen"),
                            [sym("and"), [sym("sar"), sym("wb"), 3], 255]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_find_byte_in",
            [
                [sym("s"), sym("val")],
                [sym("start"), sym("val")],
                [sym("end"), sym("val")],
                [sym("ch"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]],
                    [sym("wch"), sym("i64"), [sym("val->i64"), sym("ch")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2], sym("a")], [sym("or"), sym("b"), sym("wch")]],
                            7
                        ],
                        0
                    ],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("hi"), 0], [sym("set!"), sym("hi"), 0]],
                    [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                    [sym("if"), [sym("<"), sym("lo"), 0], [sym("set!"), sym("lo"), 0]],
                    [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]],
                    [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), [sym("i64->val"), -8]]],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                        [sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_lib_cstr_find_byte_raw",
                            sym("sp"),
                            sym("lo"),
                            sym("hi"),
                            [sym("and"), [sym("sar"), sym("wch"), 3], 255]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_skip_ws",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], sym("wstart")], 7], 0],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("ret"), [sym("i64->val"), 15]]],
                    [
                        sym("if"),
                        [sym(">="), sym("pos"), sym("slen")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                        [sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("c"), 32],
                                        [
                                            sym("and"),
                                            [sym("!="), sym("c"), 9],
                                            [sym("and"), [sym("!="), sym("c"), 10], [sym("!="), sym("c"), 13]]
                                        ]
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_find_json_special",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("or"), sym("a"), sym("b")]], 7],
                        0
                    ],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                        [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3]],
                        [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3]]
                    ],
                    [sym("if"), [sym("<"), sym("hi"), 0], [sym("set!"), sym("hi"), 0]],
                    [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                    [sym("if"), [sym("<"), sym("lo"), 0], [sym("set!"), sym("lo"), 0]],
                    [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]],
                    [
                        sym("if"),
                        [sym("=="), sym("lo"), sym("hi")],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                        [sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                    [
                                        sym("let"),
                                        [
                                            [sym("v32"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 32]],
                                            [sym("vq"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("vs"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 92]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<="), [sym("+"), sym("lo"), 16], sym("hi")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("w"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    [
                                                        sym("m"),
                                                        sym("i64"),
                                                        [
                                                            sym("vmask"),
                                                            [
                                                                sym("vor"),
                                                                [sym("vgt"), sym("v32"), sym("w")],
                                                                [sym("vor"), [sym("veq"), sym("w"), sym("vq")], [sym("veq"), sym("w"), sym("vs")]]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("m"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("m")]], 3]]]
                                                ]
                                            ],
                                            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("portable"), [sym("progn")]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("lo"), sym("hi")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("lo")]]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("c"), 32],
                                        [sym(">="), sym("c"), 128],
                                        [sym("=="), sym("c"), 34],
                                        [sym("=="), sym("c"), 92]
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lo"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 1]]
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_lib_cstr_find_html_special",
            [[sym("s"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2], sym("wstart")], 7], 0],
                    [sym("ret"), [sym("i64->val"), 15]]
                ],
                [
                    sym("let"),
                    [
                        [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    [sym("if"), [sym("<"), sym("pos"), 0], [sym("set!"), sym("pos"), 0]],
                    [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                    [
                        sym("let*"),
                        [
                            [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2]],
                            [
                                sym("sp"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [
                                        sym("if"),
                                        [sym("<"), sym("sh"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14],
                                        [sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                    [
                                        sym("let"),
                                        [
                                            [sym("k34"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 34]],
                                            [sym("k1"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 1]],
                                            [sym("k39"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 39]],
                                            [sym("k2"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 2]],
                                            [sym("k62"), [sym("vec"), sym("i8"), 16], [sym("vbcast"), [sym("vec"), sym("i8"), 16], 62]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("v"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                                    ],
                                                    [
                                                        sym("m"),
                                                        sym("i64"),
                                                        [
                                                            sym("vmask"),
                                                            [
                                                                sym("vor"),
                                                                [sym("veq"), sym("v"), sym("k34")],
                                                                [
                                                                    sym("vor"),
                                                                    [sym("veq"), [sym("vor"), sym("v"), sym("k1")], sym("k39")],
                                                                    [sym("veq"), [sym("vor"), sym("v"), sym("k2")], sym("k62")]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("m"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                                ]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("portable"), [sym("progn")]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("c"), 34],
                                        [sym("=="), [sym("or"), sym("c"), 1], 39],
                                        [sym("=="), [sym("or"), sym("c"), 2], 62]
                                    ],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                        ],
                        [sym("ret"), [sym("i64->val"), -8]]
                    ]
                ]
            ]
        ]
    ]

# Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error).
def xa_air_rt_pal_lib_routines():
    __th_1 = xa_air_rt_pal_lib_shutdown_and_error()
    __th_2 = xa_append_fast(xa_air_rt_pal_lib_cstr_scan(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_lib_cstr_find(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_lib_cstr_len_byte(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke_api(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_pal_ext_bytes_reg(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_pal_ext_bytes_va_rel(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_pal_ext_bytes_va(), __th_8)
    __th_10 = xa_append_fast(xa_air_rt_pal_ext_bytes_core(), __th_9)
    __th_11 = xa_append_fast(xa_air_rt_pal_ffi_handles_ctl(), __th_10)
    __th_12 = xa_append_fast(xa_air_rt_pal_ffi_handles_rw(), __th_11)
    __th_13 = xa_append_fast(xa_air_rt_pal_lib_stop_threads(), __th_12)
    __th_14 = xa_append_fast(xa_air_rt_pal_lib_stop_pool(), __th_13)
    __th_15 = xa_append_fast(xa_air_rt_pal_lib_reap_and_free(), __th_14)
    __th_16 = xa_append_fast(xa_air_rt_pal_lib_wake_and_evict(), __th_15)
    __th_17 = xa_append_fast(xa_air_rt_pal_lib_detach_and_stop_check(), __th_16)
    __th_18 = xa_append_fast(xa_air_rt_pal_lib_init_and_attach(), __th_17)
    __th_19 = xa_append_fast(xa_air_rt_pal_lib_init_and_rollback(), __th_18)
    __th_20 = xa_append_fast(xa_air_rt_pal_lib_thread_contexts(), __th_19)
    __th_21 = xa_append_fast(xa_air_rt_pal_lib_messages_and_actors(), __th_20)
    return xa_append_fast(xa_air_rt_pal_lib_lifecycle_state(), __th_21)

# Provide fd I/O and normalize path and fd stat results.
# local
def xa_air_rt_pal_fs_file_io():
    return [
        [
            sym("routine"),
            "rt_pal_open",
            [[sym("path"), sym("i64")], [sym("pal_flags"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("os_fl"), sym("i64"), [sym("call"), "rt_pal_map_open_flags", sym("pal_flags")]]],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [
                            sym("let"),
                            [
                                [
                                    sym("fd"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "open", 2, sym("path"), sym("os_fl"), sym("mode")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("fd"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), sym("fd")]
                        ]
                    ],
                    [
                        sym("portable"),
                        [sym("ret"), [sym("sys"), sym("openat"), -100, sym("path"), sym("os_fl"), sym("mode")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_close",
            [[sym("fd"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "close", 0, sym("fd")]]]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("close"), sym("fd")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_read",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call-ext-raw"), "read", 0, sym("fd"), sym("buf"), sym("n")]]],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("read"), sym("fd"), sym("buf"), sym("n")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_write",
            [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("rc"), sym("i64"), [sym("call-ext-raw"), "write", 0, sym("fd"), sym("buf"), sym("n")]]],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("write"), sym("fd"), sym("buf"), sym("n")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_stat",
            [[sym("path"), sym("i64")], [sym("nofollow"), sym("i64")], [sym("out_i"), sym("i64")]],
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
                            [sym("sb_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160]]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("nofollow"), 0],
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "lstat", 0, sym("path"), sym("sb_i")]]
                                    ],
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "stat", 0, sym("path"), sym("sb_i")]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let*"),
                            [
                                [sym("sbp"), sym("ptr"), [sym("i64->ptr"), sym("sb_i")]],
                                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]],
                                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sbp"), 0]]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sbp"), 4]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 4, [sym("trunc"), sym("i32"), 0]],
                            [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("sbp"), 96]],
                            [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("sbp"), 48]],
                            [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("sbp"), 56]],
                            [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("sbp"), 8]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                40,
                                [
                                    sym("or"),
                                    [sym("shl"), [sym("and"), [sym("shr"), sym("sdev"), 24], 255], 32],
                                    [sym("and"), sym("sdev"), 16777215]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("tmp"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("path"), sym("nofollow"), sym("tmp")]]
                        ],
                        [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [
                            sym("let"),
                            [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("tmp"), 0]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 4, [sym("trunc"), sym("i32"), 0]],
                            [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("tmp"), 8]],
                            [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("tmp"), 16]],
                            [sym("store"), sym("i64"), sym("out"), 24, 0],
                            [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("tmp"), 24]],
                            [sym("store"), sym("i64"), sym("out"), 40, [sym("load"), sym("i64"), sym("tmp"), 32]],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_fstat",
            [[sym("fd"), sym("i64")], [sym("out_i"), sym("i64")]],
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
                            [sym("sb_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160]]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0, sym("fd"), sym("sb_i")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let*"),
                            [
                                [sym("sbp"), sym("ptr"), [sym("i64->ptr"), sym("sb_i")]],
                                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]],
                                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sbp"), 0]]]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sbp"), 4]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 4, [sym("trunc"), sym("i32"), 0]],
                            [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("sbp"), 96]],
                            [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("sbp"), 48]],
                            [sym("store"), sym("i64"), sym("out"), 24, [sym("load"), sym("i64"), sym("sbp"), 56]],
                            [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("sbp"), 8]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                40,
                                [
                                    sym("or"),
                                    [sym("shl"), [sym("and"), [sym("shr"), sym("sdev"), 24], 255], 32],
                                    [sym("and"), sym("sdev"), 16777215]
                                ]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("tmp"), sym("ptr"), [sym("alloca"), 48]],
                            [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("tmp")]]
                        ],
                        [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), sym("rc")]],
                        [
                            sym("let"),
                            [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("tmp"), 0]]
                            ],
                            [sym("store"), sym("i32"), sym("out"), 4, [sym("trunc"), sym("i32"), 0]],
                            [sym("store"), sym("i64"), sym("out"), 8, [sym("load"), sym("i64"), sym("tmp"), 8]],
                            [sym("store"), sym("i64"), sym("out"), 16, [sym("load"), sym("i64"), sym("tmp"), 16]],
                            [sym("store"), sym("i64"), sym("out"), 24, 0],
                            [sym("store"), sym("i64"), sym("out"), 32, [sym("load"), sym("i64"), sym("tmp"), 24]],
                            [sym("store"), sym("i64"), sym("out"), 40, [sym("load"), sym("i64"), sym("tmp"), 32]],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wrap path operations and descriptor flag changes in the PAL ABI.
# local
def xa_air_rt_pal_fs_paths_and_flags():
    return [
        [
            sym("routine"),
            "rt_pal_mkdir",
            [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "mkdir", 0, sym("path"), sym("mode")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("mkdirat"), -100, sym("path"), sym("mode")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_unlink",
            [[sym("path"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "unlink", 0, sym("path")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("unlinkat"), -100, sym("path"), 0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_rename",
            [[sym("src"), sym("i64")], [sym("dst"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "rename", 0, sym("src"), sym("dst")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("renameat"), -100, sym("src"), -100, sym("dst")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_readlink",
            [[sym("path"), sym("i64")], [sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [sym("call-ext-raw"), "readlink", 0, sym("path"), sym("buf"), sym("buflen")]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), sym("rc")]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("ret"), [sym("sys"), sym("readlinkat"), -100, sym("path"), sym("buf"), sym("buflen")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_getcwd",
            [[sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("p"), sym("i64"), [sym("call-ext-raw"), "getcwd", 0, sym("buf"), sym("buflen")]]],
                        [sym("if"), [sym("=="), sym("p"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("n"), sym("buflen")],
                                    [
                                        sym("!="),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]], 0]
                                        ],
                                        0
                                    ]
                                ],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                            ],
                            [sym("ret"), [sym("+"), sym("n"), 1]]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("getcwd"), sym("buf"), sym("buflen")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_chmod",
            [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "chmod", 0, sym("path"), sym("mode")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("fchmodat"), -100, sym("path"), sym("mode"), 0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_fcntl_nonblock",
            [[sym("fd"), sym("i64")], [sym("on"), sym("i64")]],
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
                            [
                                sym("fl"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 3]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("fl"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("nfl"),
                                    sym("i64"),
                                    [sym("if"), [sym("!="), sym("on"), 0], [sym("or"), sym("fl"), 4], [sym("and"), sym("fl"), -5]]
                                ],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 4, sym("nfl")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let"),
                        [[sym("fl"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 3, 0]]],
                        [sym("if"), [sym("<"), sym("fl"), 0], [sym("ret"), sym("fl")]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nfl"),
                                    sym("i64"),
                                    [sym("if"), [sym("!="), sym("on"), 0], [sym("or"), sym("fl"), 2048], [sym("and"), sym("fl"), -2049]]
                                ]
                            ],
                            [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), 4, sym("nfl")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_fcntl_cloexec",
            [[sym("fd"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2, sym("fd"), 2, 1]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), 2, 1]]]
            ]
        ]
    ]

# Provide clocks, RNG, exit, pipes, and executable path lookup.
# local
def xa_air_rt_pal_fs_process_basics():
    return [
        [
            sym("routine"),
            "rt_pal_clock_ns",
            None,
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
                            [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0, 6, sym("ts_i")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("ret"), 0]],
                        [
                            sym("let"),
                            [[sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
                            [
                                sym("ret"),
                                [
                                    sym("+"),
                                    [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                    [sym("load"), sym("i64"), sym("ts"), 8]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("ts"), sym("ptr"), [sym("alloca"), 16]],
                            [sym("_rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1, [sym("ptr->i64"), sym("ts")]]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("+"),
                                [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                [sym("load"), sym("i64"), sym("ts"), 8]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_nanosleep",
            [[sym("ns"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<="), sym("ns"), 0], [sym("ret"), 0]],
            [
                sym("let*"),
                [
                    [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16]]],
                    [sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
                ],
                [sym("store"), sym("i64"), sym("ts"), 0, [sym("sdiv"), sym("ns"), 1000000000]],
                [sym("store"), sym("i64"), sym("ts"), 8, [sym("srem"), sym("ns"), 1000000000]],
                [
                    sym("impl"),
                    [
                        sym("apple"),
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "nanosleep", 0, sym("ts_i"), 0]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("portable"), [sym("ret"), [sym("sys"), sym("nanosleep"), sym("ts_i"), 0]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_getrandom",
            [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [sym("call-ext-raw-void"), "arc4random_buf", 0, sym("buf"), sym("n")],
                    [sym("ret"), sym("n")]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("getrandom"), sym("buf"), sym("n"), 0]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_exit",
            [[sym("code"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("call-ext-raw-void"), "_exit", 0, sym("code")]],
                [sym("portable"), [sym("sys-void"), sym("exit_group"), sym("code")]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_pipe",
            [[sym("fds_ptr"), sym("i64")]],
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
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pipe", 0, sym("fds_ptr")]]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("rc"), 0], [sym("tailcall"), "rt_pal_neg_errno"]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rfd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds_ptr")], 0]]
                                ],
                                [
                                    sym("wfd"),
                                    sym("i64"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds_ptr")], 4]]
                                ]
                            ],
                            [sym("call-void"), "rt_pal_fcntl_cloexec", sym("rfd")],
                            [sym("call-void"), "rt_pal_fcntl_cloexec", sym("wfd")],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [sym("sys"), sym("pipe2"), sym("fds_ptr"), 524288]]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_self_exe",
            [[sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [[sym("sz_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("sz_i")],
                            0,
                            [sym("trunc"), sym("i32"), sym("buflen")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [sym("call-ext-raw"), "_NSGetExecutablePath", 0, sym("buf"), sym("sz_i")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("!="), sym("rc"), 0], [sym("ret"), -34]],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [
                                        sym("and"),
                                        [sym("<"), sym("n"), sym("buflen")],
                                        [
                                            sym("!="),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]], 0]
                                            ],
                                            0
                                        ]
                                    ],
                                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                                ],
                                [sym("ret"), sym("n")]
                            ]
                        ]
                    ]
                ],
                [sym("ios"), [sym("ret"), -38]],
                [sym("ios-sim"), [sym("ret"), -38]],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ]
    ]

# Enumerate directory entries through the native filesystem ABI.
# local
def xa_air_rt_pal_fs_directory_list():
    return [
        [
            sym("routine"),
            "rt_pal_dir_list",
            [[sym("path_cstr"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [[sym("dirp"), sym("i64"), [sym("call-ext-raw"), "opendir", 0, sym("path_cstr")]]],
                        [sym("if"), [sym("=="), sym("dirp"), 0], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [
                                [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]],
                                [sym("cap"), sym("i64"), 65536],
                                [sym("used"), sym("i64"), 0],
                                [sym("oom"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<="), sym("buf"), 0], [sym("u>"), sym("buf"), -4096]],
                                [
                                    sym("progn"),
                                    [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                                    [sym("call-void"), "rt_gc_oom"],
                                    [sym("ret"), [None]]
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
                                                sym("namlen"),
                                                sym("i64"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("ent")], 18]]
                                            ],
                                            [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 21]],
                                            [sym("skip"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("namlen"), 1],
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0]],
                                                    46
                                                ],
                                                [sym("set!"), sym("skip"), 1]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("namlen"), 2],
                                            [
                                                sym("if"),
                                                [
                                                    sym("and"),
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
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("skip"), 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("u>"), [sym("+"), [sym("+"), sym("used"), sym("namlen")], 2], sym("cap")],
                                                    [
                                                        sym("let"),
                                                        [[sym("nb"), sym("i64"), [sym("sys"), sym("mmap"), 0, [sym("shl"), sym("cap"), 1], 3, 34, -1, 0]]],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("<="), sym("nb"), 0], [sym("u>"), sym("nb"), -4096]],
                                                            [sym("progn"), [sym("set!"), sym("oom"), 1], [sym("break")]]
                                                        ],
                                                        [sym("memcpy"), [sym("i64->ptr"), sym("nb")], [sym("i64->ptr"), sym("buf")], sym("used")],
                                                        [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                        [sym("set!"), sym("buf"), sym("nb")],
                                                        [sym("set!"), sym("cap"), [sym("shl"), sym("cap"), 1]]
                                                    ]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i16"),
                                                    [sym("i64->ptr"), [sym("+"), sym("buf"), sym("used")]],
                                                    0,
                                                    [sym("trunc"), sym("i16"), sym("namlen")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">"), sym("namlen"), 0],
                                                    [
                                                        sym("memcpy"),
                                                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("buf"), sym("used")], 2]],
                                                        [sym("i64->ptr"), sym("name_p")],
                                                        sym("namlen")
                                                    ]
                                                ],
                                                [sym("set!"), sym("used"), [sym("+"), [sym("+"), sym("used"), sym("namlen")], 2]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                            [
                                sym("if"),
                                [sym("!="), sym("oom"), 0],
                                [
                                    sym("progn"),
                                    [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                    [sym("call-void"), "rt_gc_oom"],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                    [sym("acc"), sym("val"), [None]],
                                    [sym("off"), sym("i64"), 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, sym("buf")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, sym("cap")],
                                [
                                    sym("while"),
                                    [sym("<"), sym("off"), sym("used")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("nl"),
                                                sym("i64"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("off")]], 0]
                                                ]
                                            ],
                                            [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("nl")]],
                                            [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("nl"), 0],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), sym("dst")],
                                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("buf"), sym("off")], 2]],
                                                sym("nl")
                                            ]
                                        ],
                                        [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
                                        [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("nl")], 2]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88]], 0, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312]], 0, 0],
                                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                [sym("ret"), sym("acc")]
                            ]
                        ]
                    ]
                ],
                [sym("portable"), [sym("ret"), [None]]]
            ]
        ]
    ]

# Provide process spawning and PATH-based executable lookup.
# local
def xa_air_rt_pal_fs_spawn():
    return [
        [
            sym("routine"),
            "rt_pal_posix_spawn",
            [
                [sym("pid_out"), sym("i64")],
                [sym("path"), sym("i64")],
                [sym("file_actions"), sym("i64")],
                [sym("attrp"), sym("i64")],
                [sym("argv"), sym("i64")],
                [sym("envp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [
                            [
                                sym("rc"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [
                                            sym("call-ext-raw"),
                                            "posix_spawn",
                                            0,
                                            sym("pid_out"),
                                            sym("path"),
                                            sym("file_actions"),
                                            sym("attrp"),
                                            sym("argv"),
                                            sym("envp")
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rc"), 0],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ios"), [sym("ret"), -38]],
                [sym("ios-sim"), [sym("ret"), -38]],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_spawn_exec",
            [
                [sym("path"), sym("i64")],
                [sym("argv"), sym("i64")],
                [sym("envp"), sym("i64")],
                [sym("in_fd"), sym("i64")],
                [sym("out_fd"), sym("i64")],
                [sym("err_fd"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let*"),
                        [
                            [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("fa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("sigset_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("pid_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [
                                sym("rc1"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "posix_spawnattr_init", 0, sym("attr_i")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("rc1"), 0],
                            [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                        ],
                        [sym("call-ext-raw-void"), "posix_spawnattr_setflags", 0, sym("attr_i"), 16388],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("sigset_i")],
                            0,
                            [sym("trunc"), sym("i32"), 16781312]
                        ],
                        [sym("call-ext-raw-void"), "posix_spawnattr_setsigdefault", 0, sym("attr_i"), sym("sigset_i")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("rc2"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "posix_spawn_file_actions_init", 0, sym("fa_i")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rc2"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, sym("attr_i")],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("in_fd"), 0], [sym("!="), sym("in_fd"), 0]],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("in_fd"), 0],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("out_fd"), 0], [sym("!="), sym("out_fd"), 1]],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("out_fd"), 1],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("err_fd"), 0], [sym("!="), sym("err_fd"), 2]],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("err_fd"), 2],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 2]
                            ],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pid_i")], 0, [sym("trunc"), sym("i32"), 0]],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("rc3"),
                                        sym("i64"),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [
                                                sym("trunc"),
                                                sym("i32"),
                                                [
                                                    sym("call-ext-raw"),
                                                    "posix_spawn",
                                                    0,
                                                    sym("pid_i"),
                                                    sym("path"),
                                                    sym("fa_i"),
                                                    sym("attr_i"),
                                                    sym("argv"),
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("envp"), 0],
                                                        sym("envp"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call-ext-raw"), "_NSGetEnviron", 0]], 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("call-ext-raw-void"), "posix_spawn_file_actions_destroy", 0, sym("fa_i")],
                                [sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, sym("attr_i")],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc3"), 0],
                                    [sym("ret"), [sym("-"), 0, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                ],
                                [
                                    sym("ret"),
                                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pid_i")], 0]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ios"), [sym("ret"), -38]],
                [sym("ios-sim"), [sym("ret"), -38]],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ],
        [
            sym("routine"),
            "rt_pal_spawn_exec_search",
            [
                [sym("cmd"), sym("i64")],
                [sym("argv"), sym("i64")],
                [sym("envp"), sym("i64")],
                [sym("in_fd"), sym("i64")],
                [sym("out_fd"), sym("i64")],
                [sym("err_fd"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("darwin"),
                    [
                        sym("let"),
                        [
                            [sym("clen"), sym("i64"), 0],
                            [sym("has_slash"), sym("i64"), 0],
                            [sym("pid"), sym("i64"), -2],
                            [sym("k"), sym("i64"), 0],
                            [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512]]],
                            [sym("st_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160]]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("clen"), 4096],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("c"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd")], sym("clen")]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("c"), 0], [sym("break")]],
                                [sym("if"), [sym("=="), sym("c"), 47], [sym("set!"), sym("has_slash"), 1]]
                            ],
                            [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1]]
                        ],
                        [sym("if"), [sym("=="), sym("clen"), 0], [sym("ret"), -2]],
                        [
                            sym("if"),
                            [sym("!="), sym("has_slash"), 0],
                            [
                                sym("tailcall"),
                                "rt_pal_spawn_exec",
                                sym("cmd"),
                                sym("argv"),
                                sym("envp"),
                                sym("in_fd"),
                                sym("out_fd"),
                                sym("err_fd")
                            ]
                        ],
                        [sym("if"), [sym(">="), sym("clen"), 480], [sym("ret"), -36]],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), 3],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("pv"),
                                        sym("val"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("k"), 0],
                                            [sym("data"), "rt_d_w1s_usrbin"],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("k"), 1],
                                                [sym("data"), "rt_d_w1s_bin"],
                                                [sym("data"), "rt_d_w1s_usrlocbin"]
                                            ]
                                        ]
                                    ],
                                    [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pv")], 2]],
                                    [sym("pl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8]]
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("pbuf")],
                                    [sym("i64->ptr"), [sym("+"), sym("po"), 16]],
                                    sym("pl")
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("pbuf"), sym("pl")]],
                                    [sym("i64->ptr"), sym("cmd")],
                                    [sym("+"), sym("clen"), 1]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("sext"),
                                            sym("i64"),
                                            [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "stat", 0, sym("pbuf"), sym("st_buf")]]
                                        ],
                                        0
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("set!"),
                                            sym("pid"),
                                            [
                                                sym("call"),
                                                "rt_pal_spawn_exec",
                                                sym("pbuf"),
                                                sym("argv"),
                                                sym("envp"),
                                                sym("in_fd"),
                                                sym("out_fd"),
                                                sym("err_fd")
                                            ]
                                        ],
                                        [sym("break")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("pid")]
                    ]
                ],
                [sym("portable"), [sym("ret"), -38]]
            ]
        ]
    ]

# Return PAL file, filesystem, time, RNG, and process routines.
def xa_air_rt_pal_fs_routines():
    __th_1 = xa_air_rt_pal_fs_spawn()
    __th_2 = xa_append_fast(xa_air_rt_pal_fs_directory_list(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_pal_fs_process_basics(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_pal_fs_paths_and_flags(), __th_3)
    return xa_append_fast(xa_air_rt_pal_fs_file_io(), __th_4)

