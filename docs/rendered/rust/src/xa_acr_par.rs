// [Alien pure view (rust) | 21 fns, 0 structs | 0 effectful]

/// Tail-recursively reverse-prepend elements of rxs onto acc.
// local
fn xa_acr_par_rev_prepend(rxs: Val, acc: Val) -> Val {
    if rxs.is_none() {
        acc
    } else {
        xa_acr_par_rev_prepend(tail(rxs), cons(head(rxs), acc))
    }
}

/// Tail-recursively fold a list of form groups into a single reversed accumulator.
// local
fn xa_acr_par_concat_rev(groups: Val, acc: Val) -> Val {
    if groups.is_none() {
        acc
    } else {
        xa_acr_par_concat_rev(tail(groups), xa_acr_par_rev_prepend(head(groups), acc))
    }
}

/// Flatten a list of Alien-S v2 form groups preserving declaration order.
// local
fn xa_acr_par_concat(groups: Val) -> Val {
    reverse(xa_acr_par_concat_rev(groups, None))
}

/// Emit forward normalized x86-64 .data IR for the 6 ACR parallel builtin closures.
pub fn xa_acr_par_data_ir() -> Val {
    reverse(
        {
            let __th_1 = xa_asm(None, align8());
            let __th_2 = xa_rt_data_bclo("rt_acr_clo_future", "rt_acr_future", 1, __th_1);
            let __th_3 = xa_rt_data_bclo("rt_acr_clo_force", "rt_acr_force", 1, __th_2);
            let __th_4 = xa_rt_data_bclo("rt_acr_clo_pmap", "rt_acr_pmap", 2, __th_3);
            let __th_5 = xa_rt_data_bclo("rt_acr_clo_pmap_vec", "rt_acr_pmap_vec", 2, __th_4);
            let __th_6 = xa_rt_data_bclo("rt_acr_clo_pfold", "rt_acr_pfold", 4, __th_5);
            xa_rt_data_bclo("rt_acr_clo_par_run", "rt_acr_par_run", 1, __th_6)
        }
    )
}

/// Return the exact list of static .data labels defined by xa-acr-par-data-ir.
pub fn xa_acr_par_data_labels() -> Val {
    vec![
        "rt_acr_clo_future",
        "rt_acr_clo_force",
        "rt_acr_clo_pmap",
        "rt_acr_clo_pmap_vec",
        "rt_acr_clo_pfold",
        "rt_acr_clo_par_run"
    ]
}

/// Return the exact quad-label relocation targets referenced by xa-acr-par-data-ir.
pub fn xa_acr_par_reloc_targets() -> Val {
    vec![
        "rt_acr_future",
        "rt_acr_force",
        "rt_acr_pmap",
        "rt_acr_pmap_vec",
        "rt_acr_pfold",
        "rt_acr_par_run"
    ]
}

/// Return Alien-S v2 static string data forms for ACR parallel error messages.
// local
fn xa_acr_par_data_forms() -> Val {
    vec![
        vec![sym("data"), "acr_d_par_msg_not_fut", "string", "Expected future\n"],
        vec![sym("data"), "acr_d_par_msg_sb_fut", "string", "Cannot force pending future inside sandbox"],
        vec![
            sym("data"),
            "acr_d_par_msg_xfer_cell",
            "string",
            "Task value holds a mutable cell and cannot be transferred between threads\n"
        ]
    ]
}

/// Provide green-worker startup without requiring the public actor capability.
// local
fn xa_acr_par_spawn_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_par_spawn_green",
            vec![vec![sym("fn"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fn_keep"), sym("val"), sym("fn")],
                    vec![sym("lid"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_local_id"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("lid"), 0], vec![sym("u>="), sym("lid"), 4294967295]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("max_l"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_max_live"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), vec![sym("call"), "rt_acr_live_take", 0, sym("max_l")], 0],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_desc_alloc"]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("act"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                                    0,
                                    -1
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nw"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                                ],
                                vec![
                                    sym("warr"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                                        0
                                    ]
                                ],
                                vec![sym("widx"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nw"), 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("s"),
                                            sym("i64"),
                                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_rr_seed"]], 0, 1]
                                        ],
                                        vec![sym("i1"), sym("i64"), vec![sym("urem"), sym("s"), sym("nw")]],
                                        vec![sym("h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("s"), 2654435761], 16]],
                                        vec![
                                            sym("i2"),
                                            sym("i64"),
                                            vec![
                                                sym("urem"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("+"), sym("i1"), 1],
                                                    vec![sym("urem"), sym("h"), vec![sym("-"), sym("nw"), 1]]
                                                ],
                                                sym("nw")
                                            ]
                                        ],
                                        vec![
                                            sym("l1"),
                                            sym("i64"),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i1"), 192]]],
                                                56
                                            ]
                                        ],
                                        vec![
                                            sym("l2"),
                                            sym("i64"),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("i2"), 192]]],
                                                56
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("widx"),
                                        vec![sym("if"), vec![sym("<="), sym("l1"), sym("l2")], sym("i1"), sym("i2")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("w"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]],
                                    vec![
                                        sym("stk_bytes"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stack_bytes"]],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("nur_bytes"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("slab"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]],
                                            0
                                        ]
                                    ],
                                    vec![sym("stk"), sym("i64"), 0],
                                    vec![sym("tc"), sym("i64"), 0],
                                    vec![sym("ns0"), sym("i64"), 0],
                                    vec![sym("rb0"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("slab"), 0],
                                        vec![
                                            sym(">"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0],
                                            0
                                        ],
                                        vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 136], 0]
                                    ],
                                    vec![
                                        sym("let-mv"),
                                        vec![
                                            vec![sym("ptc"), sym("i64")],
                                            vec![sym("psb"), sym("i64")],
                                            vec![sym("pns"), sym("i64")],
                                            vec![sym("prb"), sym("i64")]
                                        ],
                                        vec![sym("call"), "rt_acr_pool_pop", sym("w"), sym("stk_bytes")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("ptc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("tc"), sym("ptc")],
                                                vec![sym("set!"), sym("stk"), sym("psb")],
                                                vec![sym("set!"), sym("ns0"), sym("pns")],
                                                vec![sym("set!"), sym("rb0"), sym("prb")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tc"), 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![
                                            vec![sym("astk"), sym("i64")],
                                            vec![sym("atc"), sym("i64")],
                                            vec![sym("ans"), sym("i64")],
                                            vec![sym("arb"), sym("i64")]
                                        ],
                                        vec![sym("call"), "rt_acr_alloc_actor_region"],
                                        vec![sym("set!"), sym("stk"), sym("astk")],
                                        vec![sym("set!"), sym("tc"), sym("atc")],
                                        vec![sym("set!"), sym("ns0"), sym("ans")],
                                        vec![sym("set!"), sym("rb0"), sym("arb")],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("stk"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_acr_desc_release", sym("act")],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                                                    0,
                                                    -1
                                                ],
                                                vec![sym("ret"), 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("slab"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("ns0"), vec![sym("+"), sym("tc"), 123008]],
                                        vec![sym("set!"), sym("rb0"), vec![sym("+"), sym("ns0"), sym("nur_bytes")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("call"), "rt_acr_fn_needs_tc", sym("fn_keep")], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("tc"), vec![sym("call"), "rt_acr_tc_fresh"]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("tc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_acr_free_actor_region",
                                                        sym("stk"),
                                                        0,
                                                        sym("ns0"),
                                                        sym("rb0"),
                                                        sym("stk_bytes")
                                                    ],
                                                    vec![sym("call-void"), "rt_acr_desc_release", sym("act")],
                                                    vec![
                                                        sym("xadd"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                                                        0,
                                                        -1
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![
                                        vec![sym("c_fn"), sym("val")],
                                        vec![sym("cap_b"), sym("i64")],
                                        vec![sym("cap_bump"), sym("i64")],
                                        vec![sym("cap_e"), sym("i64")]
                                    ],
                                    vec![sym("call"), "rt_acr_copy_capture", sym("fn_keep"), sym("tc")],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("cap_b"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("tc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
                                                    vec![sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 0],
                                                    vec![sym("call-void"), "rt_w2p_fut_drain_dead", sym("tc")],
                                                    vec![sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("tc")],
                                                    vec![sym("if"), vec![sym("!="), sym("slab"), 0], vec![sym("call-void"), "rt_acr_tc_put", sym("tc")]]
                                                ]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_acr_free_actor_region",
                                                sym("stk"),
                                                sym("tc"),
                                                sym("ns0"),
                                                sym("rb0"),
                                                sym("stk_bytes")
                                            ],
                                            vec![sym("call-void"), "rt_acr_desc_release", sym("act")],
                                            vec![
                                                sym("xadd"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_live_actors"]],
                                                0,
                                                -1
                                            ],
                                            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("cap_b"), -3], 0, -2]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("cap_b"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]]],
                                            vec![sym("store"), sym("i64"), sym("tp"), 40, sym("cap_b")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 48, sym("cap_e")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 56, sym("cap_bump")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 64, 0],
                                            vec![sym("store"), sym("i64"), sym("tp"), 72, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]]],
                                        vec![sym("store"), sym("i64"), sym("ap"), 0, sym("lid")],
                                        vec![sym("store"), sym("i64"), sym("ap"), 8, sym("widx")],
                                        vec![sym("store"), sym("i64"), sym("ap"), 16, 0],
                                        vec![sym("store"), sym("i64"), sym("ap"), 32, sym("tc")],
                                        vec![sym("store"), sym("i64"), sym("ap"), 40, sym("stk")],
                                        vec![sym("store"), sym("i64"), sym("ap"), 48, sym("stk_bytes")],
                                        vec![sym("store-rel"), sym("i64"), sym("ap"), 88, 1],
                                        vec![sym("store"), sym("val"), sym("ap"), 104, sym("c_fn")],
                                        vec![sym("store"), sym("i64"), sym("ap"), 112, 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("slab"), 0],
                                            vec![sym("store"), sym("i64"), sym("ap"), 24, 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("srsp"),
                                                        sym("i64"),
                                                        vec![sym("call"), "rt_acr_init_tc", sym("act"), sym("w"), sym("ns0"), sym("rb0")]
                                                    ]
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24, sym("srsp")]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_acr_tbl_insert", sym("act")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("wake_peer"), sym("i64"), 0], vec![sym("need_wake"), sym("i64"), 0]],
                                            vec![sym("call-void"), "rt_spin_lock", sym("w")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("w")],
                                                56,
                                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 1]
                                            ],
                                            vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 8],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]
                                                ],
                                                vec![sym("set!"), sym("wake_peer"), 1]
                                            ],
                                            vec![sym("set!"), sym("need_wake"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("w")],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("need_wake"), 0],
                                                vec![sym("call-void"), "rt_acr_signal_worker", sym("w"), sym("need_wake")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("!="), sym("wake_peer"), 0], vec![sym("=="), sym("need_wake"), 0]],
                                                vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]
                                            ]
                                        ],
                                        vec![sym("ret"), 1]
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

/// Collect future completion, ownership and result-caching helpers.
// local
fn xa_acr_par_worker_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_par_fut_worker",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("self"), sym("val"), vec![sym("clo-self")]],
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("self")], 4]]
                    ],
                    vec![sym("thunk"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 40]],
                    vec![
                        sym("lo32"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 48]], 3]
                    ],
                    vec![
                        sym("hi32"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 56]], 3]
                    ],
                    vec![
                        sym("cell"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("and"), sym("lo32"), 4294967295], vec![sym("shl"), sym("hi32"), 32]]
                    ],
                    vec![sym("res"), sym("val"), vec![sym("call-rt"), "rt_b_xa_try", sym("thunk")]],
                    vec![
                        sym("rp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5]]
                    ],
                    vec![sym("tag"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 16]],
                    vec![sym("payload"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 24]],
                    vec![
                        sym("is_err"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0], 0, 1]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("enc"), sym("i64")], vec![sym("eok"), sym("i64")]],
                    vec![sym("call"), "rt_w2p_pool_try_enc", sym("payload"), sym("is_err")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("final_st"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("is_err"), 0], vec![sym("!="), sym("eok"), 0]],
                                    1,
                                    2
                                ]
                            ],
                            vec![sym("lk"), sym("i64"), vec![sym("+"), sym("cell"), 8]],
                            vec![sym("whead"), sym("i64"), 0]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 40, sym("enc")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 0, sym("final_st")],
                        vec![
                            sym("set!"),
                            sym("whead"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16, 0],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), sym("whead")]],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("wact"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16, 1],
                                    vec![sym("call-void"), "rt_acr_wake_from_io", sym("wact")],
                                    vec![sym("call-void"), "rt_acr_desc_release", sym("wact")],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_par_owner_key",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("act"), 0],
                        sym("tc"),
                        vec![
                            sym("or"),
                            vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0], 1],
                            1
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_par_can_cache",
            vec![vec![sym("fobj"), sym("i64")], vec![sym("cell"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("cell"), 0],
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 24],
                                vec![sym("call"), "rt_acr_par_owner_key"]
                            ],
                            vec![
                                sym("!="),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cell"), 64]], 0],
                                0
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("ns"), 0],
                                vec![sym("u>="), sym("fobj"), sym("ns")],
                                vec![sym("u<"), sym("fobj"), sym("ne")]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("os"), 0],
                                vec![sym("u>="), sym("fobj"), sym("os")],
                                vec![sym("u<"), sym("fobj"), sym("oe")]
                            ]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_par_cache_and_free",
            vec![
                vec![sym("fut"), sym("val")],
                vec![sym("res"), sym("val")],
                vec![sym("cell"), sym("i64")],
                vec![sym("is_err"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("fobj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fut")], 5]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_acr_par_can_cache", sym("fobj0"), sym("cell")], 0],
                    vec![sym("ret"), sym("res")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("flk"), sym("i64"), vec![sym("sym-addr"), "rt_pool_fut_lock"]],
                        vec![sym("freed"), sym("i64"), 0]
                    ],
                    vec![sym("call-void"), "rt_spin_lock", sym("flk")],
                    vec![sym("call-void"), "rt_w2p_tc_lock_set", 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("fobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fut")], 5]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fobj")], 16],
                                    sym("cell")
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cell"), 64]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), sym("fobj"), 8],
                                    vec![sym("val->i64"), sym("res")]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("fobj")],
                                    16,
                                    vec![sym("if"), vec![sym("=="), sym("is_err"), 0], 0, 2]
                                ],
                                vec![sym("set!"), sym("freed"), 1]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                    vec![sym("call-void"), "rt_spin_unlock", sym("flk")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("freed"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
                            vec![sym("call-void"), "rt_w2p_fut_release_blk", sym("cell")]
                        ]
                    ],
                    vec![sym("ret"), sym("res")]
                ]
            ]
        ]
    ]
}

/// Collect the chunk entry and vector slicing helpers for parallel thunk execution.
// local
fn xa_acr_par_chunk_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_par_run_chunk_entry",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("self"), sym("val"), vec![sym("clo-self")]],
                    vec![
                        sym("subv"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("self")], 4]],
                            40
                        ]
                    ],
                    vec![
                        sym("cnt"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subv")], 5]],
                            8
                        ]
                    ],
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("th"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subv")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("rv"), sym("val"), vec![sym("call-clo"), sym("th")]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                            ],
                            vec![sym("val->i64"), sym("rv")]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_par_slice_vec",
            vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cnt"), sym("i64"), vec![sym("-"), sym("hi"), sym("lo")]],
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    vec![sym("+"), sym("lo"), sym("i")],
                                    8,
                                    16
                                ]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                            ],
                            vec![sym("val->i64"), sym("el")]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Return the internal parallel worker and future support routines in manifest order.
// local
fn xa_acr_par_helper_routines() -> Val {
    xa_append_fast(
        xa_acr_par_spawn_routines(),
        xa_append_fast(xa_acr_par_worker_routines(), xa_acr_par_chunk_routines())
    )
}

/// Collect the public future creation and force routines.
// local
fn xa_acr_par_future_abi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_future",
            vec![vec![sym("thunk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("thunk")], 7], 4],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("thunk")]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let"),
                    vec![vec![sym("fp"), sym("i64"), vec![sym("call"), "rt_alloc", 24]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, 6320],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 16, 1],
                    vec![
                        sym("call-void"),
                        "rt_rem_slot",
                        vec![sym("+"), sym("fp"), 8],
                        vec![sym("val->i64"), sym("thunk")]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("fp"), 5]]]
                ]
            ],
            vec![sym("call-void"), "rt_acr_ensure_sched"],
            vec![sym("call-void"), "rt_w2p_fut_gc_pressure"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fp0"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                    vec![sym("fval"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("fp0"), 5]]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp0")], 0, 6320],
                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("fp0")], 8, vec![None]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp0")], 16, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("cell"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", 0]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cell"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("owner"), sym("i64"), vec![sym("call"), "rt_acr_par_owner_key"]],
                            vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cell")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("cp"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 8, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 24, sym("owner")],
                        vec![sym("store"), sym("i64"), sym("cp"), 32, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 40, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 48, 0],
                        vec![sym("store"), sym("i64"), sym("cp"), 56, 2],
                        vec![sym("store"), sym("i64"), sym("cp"), 64, 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("wreg"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1s_fut_weak_reg",
                                    vec![sym("-"), vec![sym("val->i64"), sym("fval")], 5],
                                    sym("cell"),
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("wreg"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("wclo"),
                                        sym("val"),
                                        vec![sym("call"), "rt_alloc_clo", vec![sym("sym-addr"), "rt_acr_par_fut_worker"], 0, 3, vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("wclo")], 4]],
                                    48,
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("and"), sym("cell"), 4294967295], 3]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("wclo")], 4]],
                                    56,
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("shr"), sym("cell"), 32], 3]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("wclo")], 4], 40],
                                    vec![sym("val->i64"), sym("thunk")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sp_rc"), sym("i64"), vec![sym("call"), "rt_acr_par_spawn_green", sym("wclo")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sp_rc"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("fval")], 5]],
                                                16,
                                                sym("cell")
                                            ],
                                            vec![sym("ret"), sym("fval")]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_fut_weak_unreg", sym("cell")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("cell")],
                                        8,
                                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16, 0],
                                    vec![sym("call-void"), "rt_w2p_msg_free", sym("cell")],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sp_rc"), -2],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_par_msg_xfer_cell"]],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cell")],
                                    8,
                                    vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16, 0],
                                vec![sym("call-void"), "rt_w2p_msg_free", sym("cell")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fp"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fval")], 5]]],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("fp"), 8],
                                vec![sym("val->i64"), sym("thunk")]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 16, 1],
                            vec![sym("ret"), sym("fval")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_force",
            vec![vec![sym("fut"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w2p_fut_drain_dead", vec![sym("tc-load"), sym("base")]],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("fut")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            176
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_par_msg_not_fut"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 16]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("st"), 0],
                        vec![
                            sym("ret"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("st"), 2],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("emsg"),
                                    sym("val"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                                ]
                            ],
                            vec![sym("call-void"), "rt_fatal_str", sym("emsg")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("st"), 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("th"),
                                    sym("val"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                                ],
                                vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task", sym("th"), 0, 0]],
                                vec![sym("fobj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fut")], 5]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("call"), "rt_acr_par_can_cache", sym("fobj0"), 0], 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("flk"), sym("i64"), vec![sym("sym-addr"), "rt_pool_fut_lock"]]],
                                    vec![sym("call-void"), "rt_spin_lock", sym("flk")],
                                    vec![sym("call-void"), "rt_w2p_tc_lock_set", 32],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fut")], 5]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fobj")], 16], 1],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    vec![sym("+"), sym("fobj"), 8],
                                                    vec![sym("val->i64"), sym("rv")]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("fobj")], 16, 0]
                                            ]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_w2p_tc_lock_clr", 32],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("flk")]
                                ]
                            ],
                            vec![sym("ret"), sym("rv")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cell"), sym("i64"), sym("st")],
                            vec![
                                sym("cst"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("cst"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_par_msg_sb_fut"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("act"), sym("i64"), vec![sym("call"), "rt_acr_current_actor"]],
                                        vec![sym("wnode"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]],
                                        vec![sym("lk"), sym("i64"), vec![sym("+"), sym("cell"), 8]],
                                        vec![sym("enqueued"), sym("i64"), 0]
                                    ],
                                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                                    vec![
                                        sym("set!"),
                                        sym("cst"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("cst"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 0],
                                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 208, 1],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wnode")], 0, sym("act")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("wnode")],
                                                8,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wnode")], 16, 0],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 16, sym("wnode")],
                                            vec![sym("set!"), sym("enqueued"), 1]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("enqueued"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("while"),
                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("wnode")], 16], 0],
                                                vec![sym("call-void"), "rt_acr_park_wait_io", sym("act")]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("cst"),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("enc"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cell")], 40]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cst"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("dv"), sym("val"), vec![sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1]]],
                                    vec![sym("tailcall"), "rt_acr_par_cache_and_free", sym("fut"), sym("dv"), sym("cell"), 0]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("err_msg"), sym("val"), vec![sym("call"), "rt_w2p_pool_dec_out", sym("enc"), 1]],
                                    vec![
                                        sym("emsg"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("err_msg")], 7], 2],
                                            sym("err_msg"),
                                            vec![sym("call"), "rt_b_format_sexp", sym("err_msg")]
                                        ]
                                    ]
                                ],
                                vec![sym("call"), "rt_acr_par_cache_and_free", sym("fut"), sym("emsg"), sym("cell"), 1],
                                vec![sym("call-void"), "rt_fatal_str", sym("emsg")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Collect the vector and list parallel mapping entry points.
// local
fn xa_acr_par_map_abi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_pmap_vec",
            vec![vec![sym("fn"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn")], 7], 4],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 0],
                                248
                            ],
                            104
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("fn")]],
                vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wv")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("<"), sym("n"), 4]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                vec![sym("av"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![sym("call-void"), "rt_w1s_sb_tick"],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("el"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                                sym("i"),
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av")], 5], 16],
                                        vec![sym("val->i64"), sym("el")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                                            ],
                                            vec![sym("val->i64"), sym("rv")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_ensure_sched"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("nw"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                            ],
                            vec![sym("nc0"), sym("i64"), vec![sym("shl"), sym("nw"), 2]],
                            vec![
                                sym("nc1"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("nc0"), 2],
                                    2,
                                    vec![sym("if"), vec![sym(">"), sym("nc0"), 256], 256, sym("nc0")]
                                ]
                            ],
                            vec![
                                sym("nchunks"),
                                sym("i64"),
                                vec![sym("if"), vec![sym(">"), sym("nc1"), sym("n")], sym("n"), sym("nc1")]
                            ],
                            vec![sym("cfuts"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                            vec![sym("c"), sym("i64"), 1]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("c"), sym("nchunks")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("lo"), sym("i64"), vec![sym("udiv"), vec![sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                                    vec![
                                        sym("hi"),
                                        sym("i64"),
                                        vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                    ],
                                    vec![
                                        sym("subv"),
                                        sym("val"),
                                        vec![sym("call"), "rt_acr_par_slice_vec", sym("v"), sym("lo"), sym("hi")]
                                    ],
                                    vec![
                                        sym("cclo"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_alloc_clo",
                                            vec![sym("sym-addr"), "rt_w2p_pmap_chunk_entry"],
                                            0,
                                            4,
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4]],
                                    56,
                                    vec![sym("fix-word"), 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4]],
                                    64,
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("-"), sym("hi"), sym("lo")], 3]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 40],
                                    vec![sym("val->i64"), sym("fn")]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 48],
                                    vec![sym("val->i64"), sym("subv")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("f"), sym("val"), vec![sym("call"), "rt_acr_future", sym("cclo")]]],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), sym("cfuts")], 5],
                                            vec![sym("+"), 16, vec![sym("*"), sym("c"), 8]]
                                        ],
                                        vec![sym("val->i64"), sym("f")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hi0"), sym("i64"), vec![sym("udiv"), sym("n"), sym("nchunks")]],
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                vec![sym("av"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("hi0")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("el"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                                sym("i"),
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av")], 5], 16],
                                        vec![sym("val->i64"), sym("el")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                                            ],
                                            vec![sym("val->i64"), sym("rv")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("wp"), sym("i64"), sym("hi0")], vec![sym("ci"), sym("i64"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("ci"), sym("nchunks")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("f"),
                                                sym("val"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cfuts")], 5]],
                                                    sym("ci"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            vec![sym("subres"), sym("val"), vec![sym("call"), "rt_acr_force", sym("f")]],
                                            vec![
                                                sym("sn"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subres")], 5]],
                                                    8
                                                ]
                                            ],
                                            vec![sym("si"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("si"), sym("sn")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("el"),
                                                        sym("val"),
                                                        vec![
                                                            sym("loadx"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subres")], 5]],
                                                            sym("si"),
                                                            8,
                                                            16
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                        vec![sym("+"), 16, vec![sym("*"), sym("wp"), 8]]
                                                    ],
                                                    vec![sym("val->i64"), sym("el")]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]],
                                            vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_pmap",
            vec![vec![sym("fn"), sym("val")], vec![sym("xs"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_sb_cap_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn")], 7], 4],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("fn")]],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("xs")]],
            vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("xs")], 7], vec![sym("ret"), vec![None]]],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("val"), sym("xs")], vec![sym("cnt"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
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
                    vec![sym("<"), sym("cnt"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("racc"), sym("val"), vec![None]],
                            vec![sym("c3"), sym("val"), sym("xs")],
                            vec![sym("av"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("c3")], 7], 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hd"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c3")], 1]],
                                            8
                                        ]
                                    ],
                                    vec![
                                        sym("tl"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c3")], 1]],
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("c3"), sym("tl")],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av")], 5], 16],
                                    vec![sym("val->i64"), sym("hd")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task_vec", sym("fn"), sym("av")]]],
                                    vec![sym("set!"), sym("racc"), vec![sym("call"), "rt_b_cons", sym("rv"), sym("racc")]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_b_reverse", sym("racc")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("v"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                        vec![sym("c2"), sym("val"), sym("xs")],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hd"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                        8
                                    ]
                                ],
                                vec![
                                    sym("tl"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![
                                    sym("+"),
                                    vec![sym("-"), vec![sym("val->i64"), sym("v")], 5],
                                    vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                                ],
                                vec![sym("val->i64"), sym("hd")]
                            ],
                            vec![sym("set!"), sym("c2"), sym("tl")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rv"), sym("val"), vec![sym("call"), "rt_acr_pmap_vec", sym("fn"), sym("v")]],
                            vec![sym("acc"), sym("val"), vec![None]],
                            vec![sym("k"), sym("i64"), vec![sym("-"), sym("cnt"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("k"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("el"),
                                        sym("val"),
                                        vec![
                                            sym("loadx"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rv")], 5]],
                                            sym("k"),
                                            8,
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("el"), sym("acc")]]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]
}

/// Provide the parallel map-reduce entry point.
// local
fn xa_acr_par_fold_abi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_pfold",
            vec![
                vec![sym("map_fn"), sym("val")],
                vec![sym("combine"), sym("val")],
                vec![sym("init"), sym("val")],
                vec![sym("xs"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("map_fn")], 7], 4],
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("combine")], 7], 4]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("map_fn")]],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("combine")]],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("init")]],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("xs")]],
            vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("xs")], 7], vec![sym("ret"), sym("init")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("is_list"), sym("i64"), 0],
                    vec![sym("sub"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0],
                    vec![sym("wx"), sym("i64"), vec![sym("val->i64"), sym("xs")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("wx"), 7], 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("val"), sym("xs")]],
                        vec![sym("set!"), sym("is_list"), 1],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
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
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("wx"), 7], 5],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("sub"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 0],
                                    248
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![sym("=="), sym("sub"), 136],
                                    vec![sym("=="), sym("sub"), 56],
                                    vec![sym("=="), sym("sub"), 88],
                                    vec![sym("=="), sym("sub"), 184],
                                    vec![sym("=="), sym("sub"), 248]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("n"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 8]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), sym("init")]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("<"), sym("n"), 64]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("k0"), sym("i64"), vec![sym("shr"), sym("n"), 5]],
                            vec![
                                sym("nchunks"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("k0"), 1],
                                    1,
                                    vec![sym("if"), vec![sym(">"), sym("k0"), 4096], 4096, sym("k0")]
                                ]
                            ],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("idx"), sym("i64"), 0],
                            vec![sym("cur"), sym("val"), sym("xs")],
                            vec![sym("total"), sym("val"), sym("init")],
                            vec![sym("av1"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                            vec![sym("av2"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 2]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("c"), sym("nchunks")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hi"),
                                        sym("i64"),
                                        vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                    ],
                                    vec![sym("cacc"), sym("val"), sym("init")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("idx"), sym("hi")],
                                    vec![sym("call-void"), "rt_w1s_sb_tick"],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("el"), sym("val"), vec![None]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("is_list"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("set!"),
                                                    sym("el"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                                        8
                                                    ]
                                                ],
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
                                            vec![sym("set!"), sym("el"), vec![sym("call"), "rt_w2p_coll_elem", sym("xs"), sym("idx")]]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av1")], 5], 16],
                                            vec![sym("val->i64"), sym("el")]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("mv"), sym("val"), vec![sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
                                            vec![
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 16],
                                                vec![sym("val->i64"), sym("cacc")]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 24],
                                                vec![sym("val->i64"), sym("mv")]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("cacc"),
                                                vec![sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("c"), 0],
                                    vec![sym("set!"), sym("total"), sym("cacc")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 16],
                                            vec![sym("val->i64"), sym("total")]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 24],
                                            vec![sym("val->i64"), sym("cacc")]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("total"),
                                            vec![sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                        ],
                        vec![sym("ret"), sym("total")]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_ensure_sched"],
                vec![
                    sym("let"),
                    vec![vec![sym("coll"), sym("val"), sym("xs")]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("is_list"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("v"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                vec![sym("c2"), sym("val"), sym("xs")],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                                8
                                            ]
                                        ],
                                        vec![
                                            sym("tl"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), sym("v")], 5],
                                            vec![sym("+"), 16, vec![sym("*"), sym("i"), 8]]
                                        ],
                                        vec![sym("val->i64"), sym("hd")]
                                    ],
                                    vec![sym("set!"), sym("c2"), sym("tl")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("set!"), sym("coll"), sym("v")],
                            vec![sym("set!"), sym("sub"), 104]
                        ]
                    ],
                    vec![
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
}

/// Provide the chunk-group distribution of a large pfold.
// local
fn xa_acr_par_fold_par() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_pfold_par",
            vec![
                vec![sym("map_fn"), sym("val")],
                vec![sym("combine"), sym("val")],
                vec![sym("init"), sym("val")],
                vec![sym("coll"), sym("val")],
                vec![sym("n"), sym("i64")],
                vec![sym("sub"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                    ],
                    vec![sym("max_g0"), sym("i64"), vec![sym("shl"), sym("nw"), 2]],
                    vec![
                        sym("max_g"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("max_g0"), 2],
                            2,
                            vec![sym("if"), vec![sym(">"), sym("max_g0"), 256], 256, sym("max_g0")]
                        ]
                    ],
                    vec![sym("k0"), sym("i64"), vec![sym("shr"), sym("n"), 5]],
                    vec![
                        sym("nchunks"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("k0"), 1],
                            1,
                            vec![sym("if"), vec![sym(">"), sym("k0"), 4096], 4096, sym("k0")]
                        ]
                    ],
                    vec![
                        sym("ngroups"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">"), sym("nchunks"), sym("max_g")], sym("max_g"), sym("nchunks")]
                    ],
                    vec![sym("gfuts"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("ngroups")]],
                    vec![sym("g"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("g"), sym("ngroups")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("c_lo"),
                                sym("i64"),
                                vec![sym("udiv"), vec![sym("*"), sym("g"), sym("nchunks")], sym("ngroups")]
                            ],
                            vec![
                                sym("c_hi"),
                                sym("i64"),
                                vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("g"), 1], sym("nchunks")], sym("ngroups")]
                            ],
                            vec![
                                sym("e_lo"),
                                sym("i64"),
                                vec![sym("udiv"), vec![sym("*"), sym("c_lo"), sym("n")], sym("nchunks")]
                            ],
                            vec![sym("g_coll"), sym("val"), sym("coll")],
                            vec![sym("base"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("g_coll"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_par_slice_vec",
                                        sym("coll"),
                                        sym("e_lo"),
                                        vec![sym("udiv"), vec![sym("*"), sym("c_hi"), sym("n")], sym("nchunks")]
                                    ]
                                ],
                                vec![sym("set!"), sym("base"), sym("e_lo")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("gclo"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_alloc_clo",
                                        vec![sym("sym-addr"), "rt_acr_pfold_group_entry"],
                                        0,
                                        9,
                                        vec![None]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4]],
                                72,
                                vec![sym("fix-word"), vec![sym("shl"), sym("c_lo"), 3]]
                            ],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4]],
                                80,
                                vec![sym("fix-word"), vec![sym("shl"), sym("c_hi"), 3]]
                            ],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4]],
                                88,
                                vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]
                            ],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4]],
                                96,
                                vec![sym("fix-word"), vec![sym("shl"), sym("nchunks"), 3]]
                            ],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4]],
                                104,
                                vec![sym("fix-word"), vec![sym("shl"), sym("base"), 3]]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4], 40],
                                vec![sym("val->i64"), sym("map_fn")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4], 48],
                                vec![sym("val->i64"), sym("combine")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4], 56],
                                vec![sym("val->i64"), sym("init")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("gclo")], 4], 64],
                                vec![sym("val->i64"), sym("g_coll")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("f"), sym("val"), vec![sym("call"), "rt_acr_future", sym("gclo")]]],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), sym("gfuts")], 5],
                                        vec![sym("+"), 16, vec![sym("*"), sym("g"), 8]]
                                    ],
                                    vec![sym("val->i64"), sym("f")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("g"), vec![sym("+"), sym("g"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("acc"), sym("val"), sym("init")],
                        vec![sym("av2"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 2]],
                        vec![sym("c"), sym("i64"), 0],
                        vec![sym("c0_hi"), sym("i64"), vec![sym("udiv"), sym("nchunks"), sym("ngroups")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("c"), sym("c0_hi")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_pfold_chunk_inline",
                                        sym("map_fn"),
                                        sym("combine"),
                                        sym("init"),
                                        sym("coll"),
                                        sym("sub"),
                                        vec![sym("udiv"), vec![sym("*"), sym("c"), sym("n")], sym("nchunks")],
                                        vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("c"), 0],
                                vec![sym("set!"), sym("acc"), sym("r")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 16],
                                        vec![sym("val->i64"), sym("acc")]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 24],
                                        vec![sym("val->i64"), sym("r")]
                                    ],
                                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("gi"), sym("i64"), 1]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("gi"), sym("ngroups")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("rv"),
                                        sym("val"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_force",
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("gfuts")], 5]],
                                                sym("gi"),
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![
                                            sym("sar"),
                                            vec![
                                                sym("val->i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rv")], 5]],
                                                    16
                                                ]
                                            ],
                                            3
                                        ]
                                    ],
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("gi"), 1], sym("nchunks")], sym("ngroups")],
                                            vec![sym("udiv"), vec![sym("*"), sym("gi"), sym("nchunks")], sym("ngroups")]
                                        ]
                                    ],
                                    vec![sym("j"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("k")],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 16],
                                        vec![sym("val->i64"), sym("acc")]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 24],
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rv")], 5]],
                                                vec![sym("+"), sym("j"), 2],
                                                8,
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("k"), sym("m")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("err"),
                                                sym("val"),
                                                vec![
                                                    sym("load"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rv")], 5]],
                                                    24
                                                ]
                                            ],
                                            vec![
                                                sym("emsg"),
                                                sym("val"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("err")], 7], 2],
                                                    sym("err"),
                                                    vec![sym("call"), "rt_b_format_sexp", sym("err")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_fatal_str", sym("emsg")],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("gi"), vec![sym("+"), sym("gi"), 1]]
                        ]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ]
    ]
}

/// Provide the per-chunk folds of a large pfold.
// local
fn xa_acr_par_fold_chunks() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_pfold_group_entry",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("self"), sym("val"), vec![sym("clo-self")]],
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("self")], 4]]
                    ],
                    vec![sym("map_fn"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 40]],
                    vec![sym("comb"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 48]],
                    vec![sym("init"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 56]],
                    vec![sym("coll"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 64]],
                    vec![
                        sym("c_lo"),
                        sym("i64"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 72]], 3]
                    ],
                    vec![
                        sym("c_hi"),
                        sym("i64"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 80]], 3]
                    ],
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 88]], 3]
                    ],
                    vec![
                        sym("nchunks"),
                        sym("i64"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 96]], 3]
                    ],
                    vec![
                        sym("base"),
                        sym("i64"),
                        vec![sym("sar"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("sp"), 104]], 3]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_w2p_alloc_vec_nil",
                            vec![sym("+"), vec![sym("-"), sym("c_hi"), sym("c_lo")], 2]
                        ]
                    ],
                    vec![sym("c"), sym("i64"), sym("c_lo")],
                    vec![sym("k"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("c"), sym("c_hi")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cclo"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_alloc_clo",
                                    vec![sym("sym-addr"), "rt_w2p_pfold_chunk_entry"],
                                    0,
                                    6,
                                    vec![None]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4]],
                            72,
                            vec![
                                sym("fix-word"),
                                vec![
                                    sym("shl"),
                                    vec![sym("-"), vec![sym("udiv"), vec![sym("*"), sym("c"), sym("n")], sym("nchunks")], sym("base")],
                                    3
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4]],
                            80,
                            vec![
                                sym("fix-word"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("-"),
                                        vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("c"), 1], sym("n")], sym("nchunks")],
                                        sym("base")
                                    ],
                                    3
                                ]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 40],
                            vec![sym("val->i64"), sym("map_fn")]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 48],
                            vec![sym("val->i64"), sym("comb")]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 56],
                            vec![sym("val->i64"), sym("init")]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 64],
                            vec![sym("val->i64"), sym("coll")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("res"), sym("val"), vec![sym("call-rt"), "rt_b_xa_try", sym("cclo")]],
                                vec![
                                    sym("tag"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5]],
                                        16
                                    ]
                                ],
                                vec![
                                    sym("payload"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 5]],
                                        24
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w2p_is_ok_sym", sym("tag")], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5], 24],
                                        vec![sym("val->i64"), sym("payload")]
                                    ],
                                    vec![sym("set!"), sym("c"), sym("c_hi")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                            vec![sym("+"), 32, vec![sym("*"), sym("k"), 8]]
                                        ],
                                        vec![sym("val->i64"), sym("payload")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                                    vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5]],
                    16,
                    vec![sym("fix-word"), vec![sym("shl"), sym("k"), 3]]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_pfold_chunk_inline",
            vec![
                vec![sym("map_fn"), sym("val")],
                vec![sym("combine"), sym("val")],
                vec![sym("init"), sym("val")],
                vec![sym("coll"), sym("val")],
                vec![sym("sub"), sym("i64")],
                vec![sym("lo"), sym("i64")],
                vec![sym("hi"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("val"), sym("init")],
                    vec![sym("av1"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 1]],
                    vec![sym("av2"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 2]],
                    vec![sym("i"), sym("i64"), sym("lo")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("hi")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("coll")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ],
                                    vec![sym("call"), "rt_w2p_coll_elem", sym("coll"), sym("i")]
                                ]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av1")], 5], 16],
                            vec![sym("val->i64"), sym("el")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("mv"), sym("val"), vec![sym("call"), "rt_call_clo_task_vec", sym("map_fn"), sym("av1")]]],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 16],
                                vec![sym("val->i64"), sym("acc")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("av2")], 5], 24],
                                vec![sym("val->i64"), sym("mv")]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_call_clo_task_vec", sym("combine"), sym("av2")]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ]
    ]
}

/// Provide the parallel thunk-vector entry point.
// local
fn xa_acr_par_run_abi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_par_run",
            vec![vec![sym("thunks"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wt"), sym("i64"), vec![sym("val->i64"), sym("thunks")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wt"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wt"), 5]], 0],
                                248
                            ],
                            104
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", sym("wt")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wt"), 5]], 8]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("th"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("thunks")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("th")], 7], 4],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 0],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_alloc_vec_nil", 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("=="), sym("n"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                vec![sym("k"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), sym("n")],
                                vec![sym("call-void"), "rt_w1s_sb_tick"],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("th"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("thunks")], 5]],
                                                sym("k"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task", sym("th"), 0, 0]]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                            vec![sym("+"), 16, vec![sym("*"), sym("k"), 8]]
                                        ],
                                        vec![sym("val->i64"), sym("rv")]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_ensure_sched"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("nw"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]
                            ],
                            vec![sym("max_dir0"), sym("i64"), vec![sym("shl"), sym("nw"), 2]],
                            vec![
                                sym("max_dir"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("max_dir0"), 16],
                                    16,
                                    vec![sym("if"), vec![sym(">"), sym("max_dir0"), 256], 256, sym("max_dir0")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("n"), sym("max_dir")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                    vec![sym("k"), sym("i64"), 1]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("n")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("th"),
                                                sym("val"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("thunks")], 5]],
                                                    sym("k"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            vec![sym("f"), sym("val"), vec![sym("call"), "rt_acr_future", sym("th")]]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                vec![sym("+"), 16, vec![sym("*"), sym("k"), 8]]
                                            ],
                                            vec![sym("val->i64"), sym("f")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("th0"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("thunks")], 5]],
                                                16
                                            ]
                                        ],
                                        vec![sym("r0"), sym("val"), vec![sym("call"), "rt_call_clo_task", sym("th0"), 0, 0]]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5], 16],
                                        vec![sym("val->i64"), sym("r0")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m"), sym("i64"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("m"), sym("n")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("f"),
                                                    sym("val"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5]],
                                                        sym("m"),
                                                        8,
                                                        16
                                                    ]
                                                ],
                                                vec![sym("rm"), sym("val"), vec![sym("call"), "rt_acr_force", sym("f")]]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                vec![
                                                    sym("+"),
                                                    vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                    vec![sym("+"), 16, vec![sym("*"), sym("m"), 8]]
                                                ],
                                                vec![sym("val->i64"), sym("rm")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("m"), vec![sym("+"), sym("m"), 1]]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nchunks"), sym("i64"), sym("max_dir")],
                                vec![sym("cfuts"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("nchunks")]],
                                vec![sym("c"), sym("i64"), 1]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("c"), sym("nchunks")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("lo"), sym("i64"), vec![sym("udiv"), vec![sym("*"), sym("c"), sym("n")], sym("nchunks")]],
                                        vec![
                                            sym("hi"),
                                            sym("i64"),
                                            vec![sym("udiv"), vec![sym("*"), vec![sym("+"), sym("c"), 1], sym("n")], sym("nchunks")]
                                        ],
                                        vec![
                                            sym("subv"),
                                            sym("val"),
                                            vec![sym("call"), "rt_acr_par_slice_vec", sym("thunks"), sym("lo"), sym("hi")]
                                        ],
                                        vec![
                                            sym("cclo"),
                                            sym("val"),
                                            vec![
                                                sym("call"),
                                                "rt_alloc_clo",
                                                vec![sym("sym-addr"), "rt_acr_par_run_chunk_entry"],
                                                0,
                                                1,
                                                vec![None]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cclo")], 4], 40],
                                        vec![sym("val->i64"), sym("subv")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("f"), sym("val"), vec![sym("call"), "rt_acr_future", sym("cclo")]]],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), sym("cfuts")], 5],
                                                vec![sym("+"), 16, vec![sym("*"), sym("c"), 8]]
                                            ],
                                            vec![sym("val->i64"), sym("f")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("hi0"), sym("i64"), vec![sym("udiv"), sym("n"), sym("nchunks")]],
                                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("n")]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("hi0")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("th"),
                                                sym("val"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("thunks")], 5]],
                                                    sym("k"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            vec![sym("rv"), sym("val"), vec![sym("call"), "rt_call_clo_task", sym("th"), 0, 0]]
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_rem_slot",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                vec![sym("+"), 16, vec![sym("*"), sym("k"), 8]]
                                            ],
                                            vec![sym("val->i64"), sym("rv")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("wp"), sym("i64"), sym("hi0")], vec![sym("ci"), sym("i64"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("ci"), sym("nchunks")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("f"),
                                                    sym("val"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cfuts")], 5]],
                                                        sym("ci"),
                                                        8,
                                                        16
                                                    ]
                                                ],
                                                vec![sym("subres"), sym("val"), vec![sym("call"), "rt_acr_force", sym("f")]],
                                                vec![
                                                    sym("sn"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subres")], 5]],
                                                        8
                                                    ]
                                                ],
                                                vec![sym("si"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("si"), sym("sn")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("el"),
                                                            sym("val"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("val"),
                                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("subres")], 5]],
                                                                sym("si"),
                                                                8,
                                                                16
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_rem_slot",
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("-"), vec![sym("val->i64"), sym("out")], 5],
                                                            vec![sym("+"), 16, vec![sym("*"), sym("wp"), 8]]
                                                        ],
                                                        vec![sym("val->i64"), sym("el")]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]],
                                                vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
                                    ]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Return the public structured-parallelism ABI routines in manifest order.
// local
fn xa_acr_par_abi_routines() -> Val {
    xa_append_fast(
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
}

/// Return the complete list of trusted Alien-S v2 forms for the ACR structured parallelism module.
pub fn xa_acr_par_forms() -> Val {
    xa_acr_par_concat(vec![xa_acr_par_data_forms(), xa_acr_par_helper_routines(), xa_acr_par_abi_routines()])
}

/// Return the exact signature allowlist matching every (routine ...) in xa-acr-par-forms.
pub fn xa_acr_par_expected_sigs() -> Val {
    vec![
        vec!["rt_acr_par_spawn_green", vec!["val"], vec!["i64"]],
        vec!["rt_acr_par_fut_worker", None, vec!["val"]],
        vec!["rt_acr_par_owner_key", None, vec!["i64"]],
        vec!["rt_acr_par_can_cache", vec!["i64", "i64"], vec!["i64"]],
        vec!["rt_acr_par_cache_and_free", vec!["val", "val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_par_run_chunk_entry", None, vec!["val"]],
        vec!["rt_acr_par_slice_vec", vec!["val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_future", vec!["val"], vec!["val"]],
        vec!["rt_acr_force", vec!["val"], vec!["val"]],
        vec!["rt_acr_pmap_vec", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_pmap", vec!["val", "val"], vec!["val"]],
        vec!["rt_acr_pfold", vec!["val", "val", "val", "val"], vec!["val"]],
        vec!["rt_acr_pfold_par", vec!["val", "val", "val", "val", "i64", "i64"], vec!["val"]],
        vec!["rt_acr_pfold_group_entry", None, vec!["val"]],
        vec![
            "rt_acr_pfold_chunk_inline",
            vec!["val", "val", "val", "val", "i64", "i64", "i64"],
            vec!["val"]
        ],
        vec!["rt_acr_par_run", vec!["val"], vec!["val"]]
    ]
}

/// Extend fn-lbl-map with first-class ACR parallel builtin closure mappings.
pub fn xa_acr_par_bclo_fn_lbls(fn_lbl_map: Val) -> Val {
    let __th_1 = fn_lbl_map;
    let __th_2 = xa_sb_put("__acr_b_future", vec!["rt_acr_future", "rt_acr_clo_future", 1], __th_1);
    let __th_3 = xa_sb_put("__acr_b_force", vec!["rt_acr_force", "rt_acr_clo_force", 1], __th_2);
    let __th_4 = xa_sb_put("__acr_b_pmap", vec!["rt_acr_pmap", "rt_acr_clo_pmap", 2], __th_3);
    let __th_5 = xa_sb_put("__acr_b_pmap_vec", vec!["rt_acr_pmap_vec", "rt_acr_clo_pmap_vec", 2], __th_4);
    let __th_6 = xa_sb_put("__acr_b_pfold", vec!["rt_acr_pfold", "rt_acr_clo_pfold", 4], __th_5);
    xa_sb_put("__acr_b_par_run", vec!["rt_acr_par_run", "rt_acr_clo_par_run", 1], __th_6)
}

