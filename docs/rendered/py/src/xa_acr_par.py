# [Alien pure view (python) | 21 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Tail-recursively reverse-prepend elements of rxs onto acc.
# local
def xa_acr_par_rev_prepend(rxs, acc):
    if (rxs is None):
        return acc
    else:
        return xa_acr_par_rev_prepend(tail(rxs), cons(head(rxs), acc))

# Tail-recursively fold a list of form groups into a single reversed accumulator.
# local
def xa_acr_par_concat_rev(groups, acc):
    if (groups is None):
        return acc
    else:
        return xa_acr_par_concat_rev(tail(groups), xa_acr_par_rev_prepend(head(groups), acc))

# Flatten a list of Alien-S v2 form groups preserving declaration order.
# local
def xa_acr_par_concat(groups):
    return reverse(xa_acr_par_concat_rev(groups, None))

# Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures.
def xa_acr_par_data_ir():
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
                                                        xa_rt_data_bclo("rt_acr_clo_par_run", "rt_acr_par_run", 1, __th_6)
                                                )(xa_rt_data_bclo("rt_acr_clo_pfold", "rt_acr_pfold", 4, __th_5))
                                        )(xa_rt_data_bclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", 2, __th_4))
                                )(xa_rt_data_bclo("rt_acr_clo_pmap", "rt_acr_pmap", 2, __th_3))
                        )(xa_rt_data_bclo("rt_acr_clo_force", "rt_acr_force", 1, __th_2))
                )(xa_rt_data_bclo("rt_acr_clo_future", "rt_acr_future", 1, __th_1))
        )(xa_asm(None, align8()))
    )

# Return the exact list of static .data labels defined by xa-acr-par-data-ir.
def xa_acr_par_data_labels():
    return [
        "rt_acr_clo_future",
        "rt_acr_clo_force",
        "rt_acr_clo_pmap",
        "rt_acr_clo_pmap_vec",
        "rt_acr_clo_pfold",
        "rt_acr_clo_par_run"
    ]

# Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir.
def xa_acr_par_reloc_targets():
    return [
        "rt_acr_future",
        "rt_acr_force",
        "rt_acr_pmap",
        "rt_acr_pmap_vec",
        "rt_acr_pfold",
        "rt_acr_par_run"
    ]

# Return Alien-S v2 static string data forms for ACR parallel error messages.
# local
def xa_acr_par_data_forms():
    return [
        [sym("data"), "acr_d_par_msg_not_fut", "string", "Expected future\n"],
        [sym("data"), "acr_d_par_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
        [
            sym("data"),
            "acr_d_par_msg_xfer_cell",
            "string",
            "Task value holds a mutable cell and cannot be transferred between threads\n"
        ]
    ]

# Provide green-worker startup without requiring the public actor capability.
# local
def xa_acr_par_spawn_routines():
    return [
        [
            sym("routine"),
            "rt_acr_par_spawn_green",
            [[sym("fn"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let*"),
                [
                    [sym("fn_keep"), sym("val"), sym("fn")],
                    [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("lid"), 0], [sym("u>="), sym("lid"), 4294967295]],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("max_l"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_max_live"]], 0]
                        ]
                    ],
                    [sym("if"), [sym("<"), [sym("call"), "rt_acr_live_take", 0, sym("max_l")], 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("act"), sym("i64"), [sym("call"), "rt_acr_desc_alloc"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("act"), 0],
                            [
                                sym("progn"),
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                                [sym("ret"), 0]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                                ],
                                [
                                    sym("warr"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                                ],
                                [sym("widx"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("nw"), 1],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("s"),
                                            sym("i64"),
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_rr_seed"]], 0, 1]
                                        ],
                                        [sym("i1"), sym("i64"), [sym("urem"), sym("s"), sym("nw")]],
                                        [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("s"), 2654435761], 16]],
                                        [
                                            sym("i2"),
                                            sym("i64"),
                                            [
                                                sym("urem"),
                                                [sym("+"), [sym("+"), sym("i1"), 1], [sym("urem"), sym("h"), [sym("-"), sym("nw"), 1]]],
                                                sym("nw")
                                            ]
                                        ],
                                        [
                                            sym("l1"),
                                            sym("i64"),
                                            [
                                                sym("load-acq"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i1"), 192]]],
                                                56
                                            ]
                                        ],
                                        [
                                            sym("l2"),
                                            sym("i64"),
                                            [
                                                sym("load-acq"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("warr"), [sym("*"), sym("i2"), 192]]],
                                                56
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("widx"), [sym("if"), [sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("w"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                                    [
                                        sym("stk_bytes"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0]
                                    ],
                                    [
                                        sym("nur_bytes"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                                    ],
                                    [
                                        sym("slab"),
                                        sym("i64"),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0]
                                    ],
                                    [sym("stk"), sym("i64"), 0],
                                    [sym("tc"), sym("i64"), 0],
                                    [sym("ns0"), sym("i64"), 0],
                                    [sym("rb0"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("slab"), 0],
                                        [
                                            sym(">"),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0],
                                            0
                                        ],
                                        [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 136], 0]
                                    ],
                                    [
                                        sym("let-mv"),
                                        [
                                            [sym("ptc"), sym("i64")],
                                            [sym("psb"), sym("i64")],
                                            [sym("pns"), sym("i64")],
                                            [sym("prb"), sym("i64")]
                                        ],
                                        [sym("call"), "rt_acr_pool_pop", sym("w"), sym("stk_bytes")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("ptc"), 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("tc"), sym("ptc")],
                                                [sym("set!"), sym("stk"), sym("psb")],
                                                [sym("set!"), sym("ns0"), sym("pns")],
                                                [sym("set!"), sym("rb0"), sym("prb")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("tc"), 0],
                                    [
                                        sym("let-mv"),
                                        [
                                            [sym("astk"), sym("i64")],
                                            [sym("atc"), sym("i64")],
                                            [sym("ans"), sym("i64")],
                                            [sym("arb"), sym("i64")]
                                        ],
                                        [sym("call"), "rt_acr_alloc_actor_region"],
                                        [sym("set!"), sym("stk"), sym("astk")],
                                        [sym("set!"), sym("tc"), sym("atc")],
                                        [sym("set!"), sym("ns0"), sym("ans")],
                                        [sym("set!"), sym("rb0"), sym("arb")],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("stk"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_acr_desc_release", sym("act")],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                                                [sym("ret"), 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("slab"), 0],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("ns0"), [sym("+"), sym("tc"), 123008]],
                                        [sym("set!"), sym("rb0"), [sym("+"), sym("ns0"), sym("nur_bytes")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("tc"), [sym("call"), "rt_acr_tc_fresh"]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("tc"), 0],
                                                [
                                                    sym("progn"),
                                                    [
                                                        sym("call-void"),
                                                        "rt_acr_free_actor_region",
                                                        sym("stk"),
                                                        0,
                                                        sym("ns0"),
                                                        sym("rb0"),
                                                        sym("stk_bytes")
                                                    ],
                                                    [sym("call-void"), "rt_acr_desc_release", sym("act")],
                                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                                                    [sym("ret"), 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let-mv"),
                                    [
                                        [sym("c_fn"), sym("val")],
                                        [sym("cap_b"), sym("i64")],
                                        [sym("cap_bump"), sym("i64")],
                                        [sym("cap_e"), sym("i64")]
                                    ],
                                    [sym("call"), "rt_acr_copy_capture", sym("fn_keep"), sym("tc")],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("cap_b"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("tc"), 0],
                                                [
                                                    sym("progn"),
                                                    [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                                                    [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                                                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                                                    [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                                                    [sym("if"), [sym("!="), sym("slab"), 0], [sym("call-void"), "rt_acr_tc_put", sym("tc")]]
                                                ]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_acr_free_actor_region",
                                                sym("stk"),
                                                sym("tc"),
                                                sym("ns0"),
                                                sym("rb0"),
                                                sym("stk_bytes")
                                            ],
                                            [sym("call-void"), "rt_acr_desc_release", sym("act")],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_live_actors"]], 0, -1],
                                            [sym("ret"), [sym("if"), [sym("=="), sym("cap_b"), -3], 0, -2]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("cap_b"), 0],
                                        [
                                            sym("let"),
                                            [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                                            [sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                                            [sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                                            [sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                                            [sym("store"), sym("i64"), sym("tp"), 64, 0],
                                            [sym("store"), sym("i64"), sym("tp"), 72, 0]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]],
                                        [sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                                        [sym("store"), sym("i64"), sym("ap"), 8, sym("widx")],
                                        [sym("store"), sym("i64"), sym("ap"), 16, 0],
                                        [sym("store"), sym("i64"), sym("ap"), 32, sym("tc")],
                                        [sym("store"), sym("i64"), sym("ap"), 40, sym("stk")],
                                        [sym("store"), sym("i64"), sym("ap"), 48, sym("stk_bytes")],
                                        [sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                                        [sym("store"), sym("val"), sym("ap"), 104, sym("c_fn")],
                                        [sym("store"), sym("i64"), sym("ap"), 112, 0],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("slab"), 0],
                                            [sym("store"), sym("i64"), sym("ap"), 24, 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("srsp"),
                                                        sym("i64"),
                                                        [sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
                                                    ]
                                                ],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24, sym("srsp")]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_acr_tbl_insert", sym("act")],
                                        [
                                            sym("let"),
                                            [[sym("wake_peer"), sym("i64"), 0], [sym("need_wake"), sym("i64"), 0]],
                                            [sym("call-void"), "rt_spin_lock", sym("w")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("w")],
                                                56,
                                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 1]
                                            ],
                                            [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 8],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]
                                                ],
                                                [sym("set!"), sym("wake_peer"), 1]
                                            ],
                                            [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]],
                                            [sym("call-void"), "rt_spin_unlock", sym("w")],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("need_wake"), 0],
                                                [sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("!="), sym("wake_peer"), 0], [sym("=="), sym("need_wake"), 0]],
                                                [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                                            ]
                                        ],
                                        [sym("ret"), 1]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Collect future completion, ownership and result-caching helpers.
# local
def xa_acr_par_worker_routines():
    return [
        [
            sym("routine"),
            "rt_acr_par_fut_worker",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]]],
                    [sym("thunk"), sym("val"), [sym("load"), sym("val"), sym("sp"), 40]],
                    [
                        sym("lo32"),
                        sym("i64"),
                        [sym("shr"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 48]], 3]
                    ],
                    [
                        sym("hi32"),
                        sym("i64"),
                        [sym("shr"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 56]], 3]
                    ],
                    [
                        sym("cell"),
                        sym("i64"),
                        [sym("or"), [sym("and"), sym("lo32"), 4294967295], [sym("shl"), sym("hi32"), 32]]
                    ],
                    [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("thunk")]],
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
                        sym("let"),
                        [
                            [
                                sym("final_st"),
                                sym("i64"),
                                [sym("if"), [sym("and"), [sym("=="), sym("is_err"), 0], [sym("!="), sym("eok"), 0]], 1, 2]
                            ],
                            [sym("lk"), sym("i64"), [sym("+"), sym("cell"), 8]],
                            [sym("whead"), sym("i64"), 0]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 40, sym("enc")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0, sym("final_st")],
                        [sym("set!"), sym("whead"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16, 0],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [
                            sym("let"),
                            [[sym("cur"), sym("i64"), sym("whead")]],
                            [
                                sym("while"),
                                [sym("!="), sym("cur"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("wact"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                        [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16, 1],
                                    [sym("call-void"), "rt_acr_wake_from_io", sym("wact")],
                                    [sym("call-void"), "rt_acr_desc_release", sym("wact")],
                                    [sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_par_owner_key",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("=="), sym("act"), 0],
                        sym("tc"),
                        [sym("or"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 1], 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_par_can_cache",
            [[sym("fobj"), sym("i64")], [sym("cell"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("progn"),
                [sym("if"), [sym("!="), [sym("tc-load"), sym("arena-depth")], 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("cell"), 0],
                        [
                            sym("or"),
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 24],
                                [sym("call"), "rt_acr_par_owner_key"]
                            ],
                            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cell"), 64]], 0], 0]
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
            "rt_acr_par_cache_and_free",
            [
                [sym("fut"), sym("val")],
                [sym("res"), sym("val")],
                [sym("cell"), sym("i64")],
                [sym("is_err"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("fobj0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fut")], 5]]],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_acr_par_can_cache", sym("fobj0"), sym("cell")], 0],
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
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fobj")], 16], sym("cell")],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cell"), 64]], 0], 0]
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
                            [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
                            [sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")]
                        ]
                    ],
                    [sym("ret"), sym("res")]
                ]
            ]
        ]
    ]

# Collect the chunk entry and vector slicing helpers for parallel thunk execution.
# local
def xa_acr_par_chunk_routines():
    return [
        [
            sym("routine"),
            "rt_acr_par_run_chunk_entry",
            None,
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("self"), sym("val"), [sym("clo-self")]],
                    [
                        sym("subv"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("self")], 4]], 40]
                    ],
                    [
                        sym("cnt"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5]], 8]
                    ],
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
                                sym("th"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subv")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("rv"), sym("val"), [sym("call-clo"), sym("th")]]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("i"), 8]]],
                            [sym("val->i64"), sym("rv")]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_par_slice_vec",
            [[sym("v"), sym("val")], [sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]],
                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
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
                                    [sym("+"), sym("lo"), sym("i")],
                                    8,
                                    16
                                ]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("i"), 8]]],
                            [sym("val->i64"), sym("el")]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("out")]
            ]
        ]
    ]

# Return the internal parallel worker and future support routines in manifest order.
# local
def xa_acr_par_helper_routines():
    return xa_append_fast(
        xa_acr_par_spawn_routines(),
        xa_append_fast(xa_acr_par_worker_routines(), xa_acr_par_chunk_routines())
    )

# Collect the public future creation and force routines.
# local
def xa_acr_par_future_abi():
    return [
        [
            sym("routine"),
            "rt_acr_future",
            [[sym("thunk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("thunk")], 7], 4],
                [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [None]]]
            ],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("thunk")]],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("let"),
                    [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, 6320],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16, 1],
                    [sym("call-void"), "rt_rem_slot", [sym("+"), sym("fp"), 8], [sym("val->i64"), sym("thunk")]],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5]]]
                ]
            ],
            [sym("call-void"), "rt_acr_ensure_sched"],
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
                    sym("let"),
                    [[sym("cell"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0]]],
                    [
                        sym("if"),
                        [sym("=="), sym("cell"), 0],
                        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("owner"), sym("i64"), [sym("call"), "rt_acr_par_owner_key"]],
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cell")]]
                        ],
                        [sym("store"), sym("i64"), sym("cp"), 0, 0],
                        [sym("store"), sym("i64"), sym("cp"), 8, 0],
                        [sym("store"), sym("i64"), sym("cp"), 16, 0],
                        [sym("store"), sym("i64"), sym("cp"), 24, sym("owner")],
                        [sym("store"), sym("i64"), sym("cp"), 32, 0],
                        [sym("store"), sym("i64"), sym("cp"), 40, 0],
                        [sym("store"), sym("i64"), sym("cp"), 48, 0],
                        [sym("store"), sym("i64"), sym("cp"), 56, 2],
                        [sym("store"), sym("i64"), sym("cp"), 64, 0]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("wreg"),
                                sym("i64"),
                                [sym("call"), "rt_w1s_fut_weak_reg", [sym("-"), [sym("val->i64"), sym("fval")], 5], sym("cell"), 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("wreg"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("wclo"),
                                        sym("val"),
                                        [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_par_fut_worker"], 0, 3, [None]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    48,
                                    [sym("fix-word"), [sym("shl"), [sym("and"), sym("cell"), 4294967295], 3]]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("wclo")], 4]],
                                    56,
                                    [sym("fix-word"), [sym("shl"), [sym("shr"), sym("cell"), 32], 3]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("wclo")], 4], 40],
                                    [sym("val->i64"), sym("thunk")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("sp_rc"), sym("i64"), [sym("call"), "rt_acr_par_spawn_green", sym("wclo")]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sp_rc"), 1],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("fval")], 5]],
                                                16,
                                                sym("cell")
                                            ],
                                            [sym("ret"), sym("fval")]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("cell")],
                                        8,
                                        [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]
                                    ],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16, 0],
                                    [sym("call-void"), "rt_w2p_msg_free", sym("cell")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sp_rc"), -2],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_xfer_cell"]],
                                            [sym("ret"), [None]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("cell")],
                                    8,
                                    [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16, 0],
                                [sym("call-void"), "rt_w2p_msg_free", sym("cell")]
                            ]
                        ],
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
        ],
        [
            sym("routine"),
            "rt_acr_force",
            [[sym("fut"), sym("val")]],
            sym("->"),
            [sym("val")],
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
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_not_fut"]],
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
                            [[sym("emsg"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]],
                            [sym("call-void"), "rt_fatal_str", sym("emsg")],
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
                                [sym("!="), [sym("call"), "rt_acr_par_can_cache", sym("fobj0"), 0], 0],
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
                            [sym("cell"), sym("i64"), sym("st")],
                            [sym("cst"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("cst"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [
                                        sym("progn"),
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_par_msg_sb_fut"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [sym("act"), sym("i64"), [sym("call"), "rt_acr_current_actor"]],
                                        [sym("wnode"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24]]],
                                        [sym("lk"), sym("i64"), [sym("+"), sym("cell"), 8]],
                                        [sym("enqueued"), sym("i64"), 0]
                                    ],
                                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                                    [sym("set!"), sym("cst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("cst"), 0],
                                        [
                                            sym("progn"),
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 0],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 0, sym("act")],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("wnode")],
                                                8,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 16, 0],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cell")], 16, sym("wnode")],
                                            [sym("set!"), sym("enqueued"), 1]
                                        ]
                                    ],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("enqueued"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("while"),
                                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("wnode")], 16], 0],
                                                [sym("call-void"), "rt_acr_park_wait_io", sym("act")]
                                            ],
                                            [sym("set!"), sym("cst"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 0]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("enc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cell")], 40]]],
                            [
                                sym("if"),
                                [sym("=="), sym("cst"), 1],
                                [
                                    sym("let"),
                                    [[sym("dv"), sym("val"), [sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1]]],
                                    [sym("tailcall"), "rt_acr_par_cache_and_free", sym("fut"), sym("dv"), sym("cell"), 0]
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
                                [sym("call"), "rt_acr_par_cache_and_free", sym("fut"), sym("emsg"), sym("cell"), 1],
                                [sym("call-void"), "rt_fatal_str", sym("emsg")],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Collect the vector and list parallel mapping entry points.
# local
def xa_acr_par_map_abi():
    return [
        [
            sym("routine"),
            "rt_acr_pmap_vec",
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
                [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
                [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wv")],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 8]]],
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("<"), sym("n"), 4]],
                        [
                            sym("let"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                                [sym("i"), sym("i64"), 0]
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
                    ],
                    [sym("call-void"), "rt_acr_ensure_sched"],
                    [
                        sym("let*"),
                        [
                            [
                                sym("nw"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                            ],
                            [sym("nc0"), sym("i64"), [sym("shl"), sym("nw"), 2]],
                            [
                                sym("nc1"),
                                sym("i64"),
                                [sym("if"), [sym("<"), sym("nc0"), 2], 2, [sym("if"), [sym(">"), sym("nc0"), 256], 256, sym("nc0")]]
                            ],
                            [sym("nchunks"), sym("i64"), [sym("if"), [sym(">"), sym("nc1"), sym("n")], sym("n"), sym("nc1")]],
                            [sym("cfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                            [sym("c"), sym("i64"), 1]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("c"), sym("nchunks")],
                            [
                                sym("let*"),
                                [
                                    [sym("lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                                    [
                                        sym("hi"),
                                        sym("i64"),
                                        [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                    ],
                                    [sym("subv"), sym("val"), [sym("call"), "rt_acr_par_slice_vec", sym("v"), sym("lo"), sym("hi")]],
                                    [
                                        sym("cclo"),
                                        sym("val"),
                                        [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pmap_chunk_entry"], 0, 4, [None]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4]],
                                    56,
                                    [sym("fix-word"), 0]
                                ],
                                [
                                    sym("store"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4]],
                                    64,
                                    [sym("fix-word"), [sym("shl"), [sym("-"), sym("hi"), sym("lo")], 3]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 40],
                                    [sym("val->i64"), sym("fn")]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 48],
                                    [sym("val->i64"), sym("subv")]
                                ],
                                [
                                    sym("let"),
                                    [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("cclo")]]],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5], [sym("+"), 16, [sym("*"), sym("c"), 8]]],
                                        [sym("val->i64"), sym("f")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("hi0"), sym("i64"), [sym("udiv"), sym("n"), sym("nchunks")]],
                                [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                [sym("av"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("hi0")],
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
                            [
                                sym("let"),
                                [[sym("wp"), sym("i64"), sym("hi0")], [sym("ci"), sym("i64"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("ci"), sym("nchunks")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("f"),
                                                sym("val"),
                                                [
                                                    sym("loadx"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5]],
                                                    sym("ci"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            [sym("subres"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]],
                                            [
                                                sym("sn"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5]], 8]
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
                                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5]],
                                                            sym("si"),
                                                            8,
                                                            16
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("wp"), 8]]],
                                                    [sym("val->i64"), sym("el")]
                                                ]
                                            ],
                                            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]],
                                            [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                                        ]
                                    ],
                                    [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_pmap",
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
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("fn")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]],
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
                    sym("if"),
                    [sym("<"), sym("cnt"), 4],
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
                ],
                [
                    sym("let"),
                    [
                        [sym("v"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                        [sym("c2"), sym("val"), sym("xs")],
                        [sym("i"), sym("i64"), 0]
                    ],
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
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5], [sym("+"), 16, [sym("*"), sym("i"), 8]]],
                                [sym("val->i64"), sym("hd")]
                            ],
                            [sym("set!"), sym("c2"), sym("tl")]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("rv"), sym("val"), [sym("call"), "rt_acr_pmap_vec", sym("fn"), sym("v")]],
                            [sym("acc"), sym("val"), [None]],
                            [sym("k"), sym("i64"), [sym("-"), sym("cnt"), 1]]
                        ],
                        [
                            sym("while"),
                            [sym(">="), sym("k"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("el"),
                                        sym("val"),
                                        [
                                            sym("loadx"),
                                            sym("val"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5]],
                                            sym("k"),
                                            8,
                                            16
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("el"), sym("acc")]]
                            ],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]

# Provide the parallel map-reduce entry point.
# local
def xa_acr_par_fold_abi():
    return [
        [
            sym("routine"),
            "rt_acr_pfold",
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
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("map_fn")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("combine")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("init")]],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("xs")]],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("xs")], 7], [sym("ret"), sym("init")]],
            [
                sym("let"),
                [
                    [sym("is_list"), sym("i64"), 0],
                    [sym("sub"), sym("i64"), 0],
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
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("sub"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 0], 248]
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
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), sym("init")]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("<"), sym("n"), 64]],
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
                ],
                [sym("call-void"), "rt_acr_ensure_sched"],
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
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5], [sym("+"), 16, [sym("*"), sym("i"), 8]]],
                                        [sym("val->i64"), sym("hd")]
                                    ],
                                    [sym("set!"), sym("c2"), sym("tl")]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("set!"), sym("coll"), sym("v")],
                            [sym("set!"), sym("sub"), 104]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_acr_pfold_par",
                        sym("map_fn"),
                        sym("combine"),
                        sym("init"),
                        sym("coll"),
                        sym("n"),
                        sym("sub")
                    ]
                ]
            ]
        ]
    ]

# Provide the chunk-group distribution of a large pfold.
# local
def xa_acr_par_fold_par():
    return [
        [
            sym("routine"),
            "rt_acr_pfold_par",
            [
                [sym("map_fn"), sym("val")],
                [sym("combine"), sym("val")],
                [sym("init"), sym("val")],
                [sym("coll"), sym("val")],
                [sym("n"), sym("i64")],
                [sym("sub"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("nw"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    [sym("max_g0"), sym("i64"), [sym("shl"), sym("nw"), 2]],
                    [
                        sym("max_g"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), sym("max_g0"), 2],
                            2,
                            [sym("if"), [sym(">"), sym("max_g0"), 256], 256, sym("max_g0")]
                        ]
                    ],
                    [sym("k0"), sym("i64"), [sym("shr"), sym("n"), 5]],
                    [
                        sym("nchunks"),
                        sym("i64"),
                        [sym("if"), [sym("<"), sym("k0"), 1], 1, [sym("if"), [sym(">"), sym("k0"), 4096], 4096, sym("k0")]]
                    ],
                    [
                        sym("ngroups"),
                        sym("i64"),
                        [sym("if"), [sym(">"), sym("nchunks"), sym("max_g")], sym("max_g"), sym("nchunks")]
                    ],
                    [sym("gfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("ngroups")]],
                    [sym("g"), sym("i64"), 1]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("g"), sym("ngroups")],
                    [
                        sym("let*"),
                        [
                            [sym("c_lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("g"), sym("nchunks")], sym("ngroups")]],
                            [
                                sym("c_hi"),
                                sym("i64"),
                                [sym("udiv"), [sym("*"), [sym("+"), sym("g"), 1], sym("nchunks")], sym("ngroups")]
                            ],
                            [sym("e_lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c_lo"), sym("n")], sym("nchunks")]],
                            [sym("g_coll"), sym("val"), sym("coll")],
                            [sym("base"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 104],
                            [
                                sym("progn"),
                                [
                                    sym("set!"),
                                    sym("g_coll"),
                                    [
                                        sym("call"),
                                        "rt_acr_par_slice_vec",
                                        sym("coll"),
                                        sym("e_lo"),
                                        [sym("udiv"), [sym("*"), sym("c_hi"), sym("n")], sym("nchunks")]
                                    ]
                                ],
                                [sym("set!"), sym("base"), sym("e_lo")]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("gclo"),
                                    sym("val"),
                                    [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_pfold_group_entry"], 0, 9, [None]]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4]],
                                72,
                                [sym("fix-word"), [sym("shl"), sym("c_lo"), 3]]
                            ],
                            [
                                sym("store"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4]],
                                80,
                                [sym("fix-word"), [sym("shl"), sym("c_hi"), 3]]
                            ],
                            [
                                sym("store"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4]],
                                88,
                                [sym("fix-word"), [sym("shl"), sym("n"), 3]]
                            ],
                            [
                                sym("store"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4]],
                                96,
                                [sym("fix-word"), [sym("shl"), sym("nchunks"), 3]]
                            ],
                            [
                                sym("store"),
                                sym("val"),
                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gclo")], 4]],
                                104,
                                [sym("fix-word"), [sym("shl"), sym("base"), 3]]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4], 40],
                                [sym("val->i64"), sym("map_fn")]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4], 48],
                                [sym("val->i64"), sym("combine")]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4], 56],
                                [sym("val->i64"), sym("init")]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("gclo")], 4], 64],
                                [sym("val->i64"), sym("g_coll")]
                            ],
                            [
                                sym("let"),
                                [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("gclo")]]],
                                [
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("gfuts")], 5], [sym("+"), 16, [sym("*"), sym("g"), 8]]],
                                    [sym("val->i64"), sym("f")]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("g"), [sym("+"), sym("g"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("acc"), sym("val"), sym("init")],
                        [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2]],
                        [sym("c"), sym("i64"), 0],
                        [sym("c0_hi"), sym("i64"), [sym("udiv"), sym("nchunks"), sym("ngroups")]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("c"), sym("c0_hi")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("r"),
                                    sym("val"),
                                    [
                                        sym("call"),
                                        "rt_acr_pfold_chunk_inline",
                                        sym("map_fn"),
                                        sym("combine"),
                                        sym("init"),
                                        sym("coll"),
                                        sym("sub"),
                                        [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")],
                                        [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("c"), 0],
                                [sym("set!"), sym("acc"), sym("r")],
                                [
                                    sym("progn"),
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
                                        [sym("val->i64"), sym("r")]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ],
                    [
                        sym("let"),
                        [[sym("gi"), sym("i64"), 1]],
                        [
                            sym("while"),
                            [sym("<"), sym("gi"), sym("ngroups")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("rv"),
                                        sym("val"),
                                        [
                                            sym("call"),
                                            "rt_acr_force",
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("gfuts")], 5]],
                                                sym("gi"),
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("k"),
                                        sym("i64"),
                                        [
                                            sym("sar"),
                                            [
                                                sym("val->i64"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5]], 16]
                                            ],
                                            3
                                        ]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("-"),
                                            [sym("udiv"), [sym("*"), [sym("+"), sym("gi"), 1], sym("nchunks")], sym("ngroups")],
                                            [sym("udiv"), [sym("*"), sym("gi"), sym("nchunks")], sym("ngroups")]
                                        ]
                                    ],
                                    [sym("j"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("k")],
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
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5]],
                                                [sym("+"), sym("j"), 2],
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("k"), sym("m")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("err"),
                                                sym("val"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rv")], 5]], 24]
                                            ],
                                            [
                                                sym("emsg"),
                                                sym("val"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), [sym("val->i64"), sym("err")], 7], 2],
                                                    sym("err"),
                                                    [sym("call"), "rt_b_format_sexp", sym("err")]
                                                ]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_fatal_str", sym("emsg")],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("gi"), [sym("+"), sym("gi"), 1]]
                        ]
                    ],
                    [sym("ret"), sym("acc")]
                ]
            ]
        ]
    ]

# Provide the per-chunk folds of a large pfold.
# local
def xa_acr_par_fold_chunks():
    return [
        [
            sym("routine"),
            "rt_acr_pfold_group_entry",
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
                    [sym("init"), sym("val"), [sym("load"), sym("val"), sym("sp"), 56]],
                    [sym("coll"), sym("val"), [sym("load"), sym("val"), sym("sp"), 64]],
                    [
                        sym("c_lo"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 72]], 3]
                    ],
                    [
                        sym("c_hi"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 80]], 3]
                    ],
                    [sym("n"), sym("i64"), [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 88]], 3]],
                    [
                        sym("nchunks"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 96]], 3]
                    ],
                    [
                        sym("base"),
                        sym("i64"),
                        [sym("sar"), [sym("val->i64"), [sym("load"), sym("val"), sym("sp"), 104]], 3]
                    ],
                    [
                        sym("out"),
                        sym("val"),
                        [sym("call"), "rt_w2p_alloc_vec_nil", [sym("+"), [sym("-"), sym("c_hi"), sym("c_lo")], 2]]
                    ],
                    [sym("c"), sym("i64"), sym("c_lo")],
                    [sym("k"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("c"), sym("c_hi")],
                    [
                        sym("let"),
                        [
                            [
                                sym("cclo"),
                                sym("val"),
                                [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_w2p_pfold_chunk_entry"], 0, 6, [None]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4]],
                            72,
                            [
                                sym("fix-word"),
                                [
                                    sym("shl"),
                                    [sym("-"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")], sym("base")],
                                    3
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cclo")], 4]],
                            80,
                            [
                                sym("fix-word"),
                                [
                                    sym("shl"),
                                    [
                                        sym("-"),
                                        [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")],
                                        sym("base")
                                    ],
                                    3
                                ]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 40],
                            [sym("val->i64"), sym("map_fn")]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 48],
                            [sym("val->i64"), sym("comb")]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 56],
                            [sym("val->i64"), sym("init")]
                        ],
                        [
                            sym("call-void"),
                            "rt_rem_slot",
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 64],
                            [sym("val->i64"), sym("coll")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("res"), sym("val"), [sym("call-rt"), "rt_b_xa_try", sym("cclo")]],
                                [
                                    sym("tag"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]], 16]
                                ],
                                [
                                    sym("payload"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("res")], 5]], 24]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], 24],
                                        [sym("val->i64"), sym("payload")]
                                    ],
                                    [sym("set!"), sym("c"), sym("c_hi")]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 32, [sym("*"), sym("k"), 8]]],
                                        [sym("val->i64"), sym("payload")]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5]],
                    16,
                    [sym("fix-word"), [sym("shl"), sym("k"), 3]]
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_pfold_chunk_inline",
            [
                [sym("map_fn"), sym("val")],
                [sym("combine"), sym("val")],
                [sym("init"), sym("val")],
                [sym("coll"), sym("val")],
                [sym("sub"), sym("i64")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("acc"), sym("val"), sym("init")],
                    [sym("av1"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                    [sym("av2"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", 2]],
                    [sym("i"), sym("i64"), sym("lo")]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("hi")],
                    [
                        sym("let"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 104],
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("coll")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ],
                                    [sym("call"), "rt_w2p_coll_elem", sym("coll"), sym("i")]
                                ]
                            ]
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
                                [sym("val->i64"), sym("acc")]
                            ],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("av2")], 5], 24],
                                [sym("val->i64"), sym("mv")]
                            ],
                            [sym("set!"), sym("acc"), [sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("acc")]
            ]
        ]
    ]

# Provide the parallel thunk-vector entry point.
# local
def xa_acr_par_run_abi():
    return [
        [
            sym("routine"),
            "rt_acr_par_run",
            [[sym("thunks"), sym("val")]],
            sym("->"),
            [sym("val")],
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
                [sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wt")],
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
                    [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), [sym("call"), "rt_w2p_alloc_vec_nil", 0]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2], [sym("=="), sym("n"), 1]],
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
                    ],
                    [sym("call-void"), "rt_acr_ensure_sched"],
                    [
                        sym("let*"),
                        [
                            [
                                sym("nw"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]
                            ],
                            [sym("max_dir0"), sym("i64"), [sym("shl"), sym("nw"), 2]],
                            [
                                sym("max_dir"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("max_dir0"), 16],
                                    16,
                                    [sym("if"), [sym(">"), sym("max_dir0"), 256], 256, sym("max_dir0")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("n"), sym("max_dir")],
                            [
                                sym("let"),
                                [
                                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                    [sym("k"), sym("i64"), 1]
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
                                            [sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("th")]]
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("k"), 8]]],
                                            [sym("val->i64"), sym("f")]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("th0"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("thunks")], 5]], 16]
                                        ],
                                        [sym("r0"), sym("val"), [sym("call"), "rt_call_clo_task", sym("th0"), 0, 0]]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], 16],
                                        [sym("val->i64"), sym("r0")]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("m"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("m"), sym("n")],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("f"),
                                                    sym("val"),
                                                    [
                                                        sym("loadx"),
                                                        sym("val"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5]],
                                                        sym("m"),
                                                        8,
                                                        16
                                                    ]
                                                ],
                                                [sym("rm"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("m"), 8]]],
                                                [sym("val->i64"), sym("rm")]
                                            ]
                                        ],
                                        [sym("set!"), sym("m"), [sym("+"), sym("m"), 1]]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("nchunks"), sym("i64"), sym("max_dir")],
                                [sym("cfuts"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                                [sym("c"), sym("i64"), 1]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("c"), sym("nchunks")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("lo"), sym("i64"), [sym("udiv"), [sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                                        [
                                            sym("hi"),
                                            sym("i64"),
                                            [sym("udiv"), [sym("*"), [sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                        ],
                                        [
                                            sym("subv"),
                                            sym("val"),
                                            [sym("call"), "rt_acr_par_slice_vec", sym("thunks"), sym("lo"), sym("hi")]
                                        ],
                                        [
                                            sym("cclo"),
                                            sym("val"),
                                            [sym("call"), "rt_alloc_clo", [sym("sym-addr"), "rt_acr_par_run_chunk_entry"], 0, 1, [None]]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("cclo")], 4], 40],
                                        [sym("val->i64"), sym("subv")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("f"), sym("val"), [sym("call"), "rt_acr_future", sym("cclo")]]],
                                        [
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5], [sym("+"), 16, [sym("*"), sym("c"), 8]]],
                                            [sym("val->i64"), sym("f")]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("hi0"), sym("i64"), [sym("udiv"), sym("n"), sym("nchunks")]],
                                    [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                    [sym("k"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("hi0")],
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
                                [
                                    sym("let"),
                                    [[sym("wp"), sym("i64"), sym("hi0")], [sym("ci"), sym("i64"), 1]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("ci"), sym("nchunks")],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("f"),
                                                    sym("val"),
                                                    [
                                                        sym("loadx"),
                                                        sym("val"),
                                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cfuts")], 5]],
                                                        sym("ci"),
                                                        8,
                                                        16
                                                    ]
                                                ],
                                                [sym("subres"), sym("val"), [sym("call"), "rt_acr_force", sym("f")]],
                                                [
                                                    sym("sn"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5]], 8]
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
                                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("subres")], 5]],
                                                                sym("si"),
                                                                8,
                                                                16
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("call-void"),
                                                        "rt_rem_slot",
                                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 5], [sym("+"), 16, [sym("*"), sym("wp"), 8]]],
                                                        [sym("val->i64"), sym("el")]
                                                    ]
                                                ],
                                                [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]],
                                                [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                                            ]
                                        ],
                                        [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1]]
                                    ]
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Return the public structured-parallelism ABI routines in manifest order.
# local
def xa_acr_par_abi_routines():
    return xa_append_fast(
        xa_acr_par_future_abi(),
        xa_append_fast(
            xa_acr_par_map_abi(),
            xa_append_fast(
                xa_acr_par_fold_abi(),
                xa_append_fast(
                    xa_acr_par_fold_par(),
                    xa_append_fast(xa_acr_par_fold_chunks(), xa_acr_par_run_abi())
                )
            )
        )
    )

# Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module.
def xa_acr_par_forms():
    return xa_acr_par_concat([xa_acr_par_data_forms(), xa_acr_par_helper_routines(), xa_acr_par_abi_routines()])

# Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms.
def xa_acr_par_expected_sigs():
    return [
        ["rt_acr_par_spawn_green", ["val"], ["i64"]],
        ["rt_acr_par_fut_worker", None, ["val"]],
        ["rt_acr_par_owner_key", None, ["i64"]],
        ["rt_acr_par_can_cache", ["i64", "i64"], ["i64"]],
        ["rt_acr_par_cache_and_free", ["val", "val", "i64", "i64"], ["val"]],
        ["rt_acr_par_run_chunk_entry", None, ["val"]],
        ["rt_acr_par_slice_vec", ["val", "i64", "i64"], ["val"]],
        ["rt_acr_future", ["val"], ["val"]],
        ["rt_acr_force", ["val"], ["val"]],
        ["rt_acr_pmap_vec", ["val", "val"], ["val"]],
        ["rt_acr_pmap", ["val", "val"], ["val"]],
        ["rt_acr_pfold", ["val", "val", "val", "val"], ["val"]],
        ["rt_acr_pfold_par", ["val", "val", "val", "val", "i64", "i64"], ["val"]],
        ["rt_acr_pfold_group_entry", None, ["val"]],
        ["rt_acr_pfold_chunk_inline", ["val", "val", "val", "val", "i64", "i64", "i64"], ["val"]],
        ["rt_acr_par_run", ["val"], ["val"]]
    ]

# Extend fn-lbl-map with first-class ACR parallel builtin closure mappings.
def xa_acr_par_bclo_fn_lbls(fn_lbl_map):
    __th_1 = fn_lbl_map
    __th_2 = xa_sb_put("__acr_b_future", ["rt_acr_future", "rt_acr_clo_future", 1], __th_1)
    __th_3 = xa_sb_put("__acr_b_force", ["rt_acr_force", "rt_acr_clo_force", 1], __th_2)
    __th_4 = xa_sb_put("__acr_b_pmap", ["rt_acr_pmap", "rt_acr_clo_pmap", 2], __th_3)
    __th_5 = xa_sb_put("__acr_b_pmap_vec", ["rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", 2], __th_4)
    __th_6 = xa_sb_put("__acr_b_pfold", ["rt_acr_pfold", "rt_acr_clo_pfold", 4], __th_5)
    return xa_sb_put("__acr_b_par_run", ["rt_acr_par_run", "rt_acr_clo_par_run", 1], __th_6)

