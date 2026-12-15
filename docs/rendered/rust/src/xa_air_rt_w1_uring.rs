// [Alien pure view (rust) | 41 fns, 0 structs | 0 effectful]

/// Returns static data forms for uring/mmap error strings.
/// The 8208-byte (16B-aligned for .bss) spinlock-protected slot table (rt_mmap_tab) is emitted in xa_comp_mod/xa_be_a64_prog_a.
pub fn xa_air_rt_w1u_data() -> Val {
    vec![
        vec![sym("data"), "rt_d_w1u_bad_vec", "string", "uring: expected vec"],
        vec![sym("data"), "rt_d_w1u_bad_strv", "string", "uring: expected vec of strings"],
        vec![sym("data"), "rt_d_w1u_max_batch", "string", "uring: batch exceeds 1024 entries"]
    ]
}

/// Acquire the mmap slot-table spinlock (matches rt_w1s_ux_lock pattern).
pub fn xa_air_rt_w1u_lock_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_lock",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_mmap_tab"]]]],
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
            ]
        ]
    ]
}

/// Release the mmap slot-table spinlock.
pub fn xa_air_rt_w1u_unlock_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_unlock",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("store-rel"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_mmap_tab"]],
            0,
            0
        ]
    ]
}

/// Slot base address: rt_mmap_tab + 8 + slot_idx * 32.
pub fn xa_air_rt_w1u_slot_addr_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_slot_addr",
        vec![vec![sym("idx"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("+"),
                vec![sym("+"), vec![sym("sym-addr"), "rt_mmap_tab"], 8],
                vec![sym("shl"), sym("idx"), 5]
            ]
        ]
    ]
}

/// fd-mmap-ro: fstat-guarded read-only mmap into opaque handle (gen<<8|slot_idx).
pub fn xa_air_rt_w1u_fd_mmap_ro_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_ro",
        vec![vec![sym("fd_v"), sym("val")], vec![sym("len_v"), sym("val")], vec![sym("off_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fd_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("len_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("off_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("fd"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("fd_v")], 3]],
                vec![sym("mlen"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("len_v")], 3]],
                vec![sym("moff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("fd"), 2147483647],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -9, 3]]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("mlen"), 0],
                    vec![sym("<"), sym("moff"), 0],
                    vec![sym("!="), vec![sym("and"), sym("moff"), 4095], 0]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]]],
                vec![
                    sym("let"),
                    vec![vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("src"), 0],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st_mode"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                            vec![sym("st_size"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("st_mode"), 61440], 32768],
                                vec![sym("<="), sym("st_size"), 0],
                                vec![sym("u>"), sym("moff"), sym("st_size")],
                                vec![sym("u>"), sym("mlen"), vec![sym("-"), sym("st_size"), sym("moff")]]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                        ],
                        vec![sym("call-void"), "rt_w1u_lock"],
                        vec![
                            sym("let*"),
                            vec![vec![sym("slot_idx"), sym("i64"), -1], vec![sym("si"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("si"), 256],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("si")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0], 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("slot_idx"), sym("si")], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("slot_idx"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1u_unlock"],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -24, 3]]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0, 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("gen"), 1],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16, 1]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("gen2"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("gen"), 1], 1, sym("gen")]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24, 0],
                                        vec![sym("call-void"), "rt_w1u_unlock"],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("addr"),
                                                    sym("i64"),
                                                    vec![sym("sys"), sym("mmap"), 0, sym("mlen"), 1, 2, sym("fd"), sym("moff")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("addr"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_w1u_lock"],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("sa2"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa2")], 0, 0]
                                                    ],
                                                    vec![sym("call-void"), "rt_w1u_unlock"],
                                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("addr"), 3]]]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("sys-void"), sym("madvise"), sym("addr"), sym("mlen"), 3],
                                                    vec![sym("call-void"), "rt_w1u_lock"],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("sa3"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa3")], 0, sym("addr")],
                                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa3")], 8, sym("mlen")]
                                                    ],
                                                    vec![sym("call-void"), "rt_w1u_unlock"],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("fix-word"),
                                                            vec![sym("shl"), vec![sym("or"), vec![sym("shl"), sym("gen2"), 8], sym("slot_idx")], 3]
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

/// Decode and validate opaque mmap handle under lock. Returns base addr (0 if unmapped/reserved/stale).
pub fn xa_air_rt_w1u_handle_decode_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_handle_decode",
        vec![vec![sym("handle"), sym("i64")], vec![sym("out"), sym("ptr")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("handle"), 255]],
                vec![sym("handle_gen"), sym("i64"), vec![sym("shr"), sym("handle"), 8]]
            ],
            vec![sym("if"), vec![sym("u>="), sym("slot_idx"), 256], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0]],
                        vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8]],
                        vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("u<="), sym("base"), 1], vec![sym("!="), sym("gen"), sym("handle_gen")]],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("store"), sym("i64"), sym("out"), 0, sym("mlen")],
                    vec![sym("ret"), sym("base")]
                ]
            ]
        ]
    ]
}

/// fd-munmap: validate handle, require active_readers == 0, clear slot, bump gen, munmap.
pub fn xa_air_rt_w1u_fd_munmap_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_munmap",
        vec![vec![sym("handle_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("handle"), 0],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![sym("call-void"), "rt_w1u_lock"],
            vec![
                sym("let"),
                vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![
                    sym("let"),
                    vec![vec![sym("base"), sym("i64"), vec![sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("base"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1u_unlock"],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("handle"), 255]],
                            vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]],
                            vec![
                                sym("readers"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("readers"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1u_unlock"],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -16, 3]]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                                vec![
                                    sym("old_gen"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sa")],
                                16,
                                vec![sym("+"), sym("old_gen"), 1]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24, 0],
                            vec![sym("call-void"), "rt_w1u_unlock"],
                            vec![
                                sym("let"),
                                vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("munmap"), sym("base"), sym("mlen")]]],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// fd-mmap-len: returns mapped byte length of handle or -EINVAL.
pub fn xa_air_rt_w1u_fd_mmap_len_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_len",
        vec![vec![sym("handle_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("handle"), 0],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![sym("call-void"), "rt_w1u_lock"],
            vec![
                sym("let"),
                vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![
                    sym("let"),
                    vec![vec![sym("base"), sym("i64"), vec![sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("base"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1u_unlock"],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                        vec![sym("call-void"), "rt_w1u_unlock"],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("mlen"), 3]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Internal: peek handle validity and bounds without holding active_readers (prevents leak across GC alloc).
pub fn xa_air_rt_w1u_check_range_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_check_range",
        vec![vec![sym("handle"), sym("i64")], vec![sym("off"), sym("i64")], vec![sym("nbytes"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("call-void"), "rt_w1u_lock"],
        vec![
            sym("let"),
            vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
            vec![
                sym("let"),
                vec![vec![sym("base"), sym("i64"), vec![sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("info")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("base"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1u_unlock"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                    vec![sym("call-void"), "rt_w1u_unlock"],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("off"), sym("mlen")],
                                vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("mlen"), sym("off")]]
                            ],
                            0,
                            1
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Internal: acquire reader refcount under lock, returning base (0 on failure). Writes mlen to out[0].
pub fn xa_air_rt_w1u_acquire_reader_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_acquire_reader",
        vec![vec![sym("handle"), sym("i64")], vec![sym("out"), sym("ptr")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("call-void"), "rt_w1u_lock"],
        vec![
            sym("let"),
            vec![vec![sym("base"), sym("i64"), vec![sym("call"), "rt_w1u_handle_decode", sym("handle"), sym("out")]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("base"), 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1u_unlock"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("handle"), 255]],
                    vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]],
                    vec![
                        sym("readers"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    24,
                    vec![sym("+"), sym("readers"), 1]
                ],
                vec![sym("call-void"), "rt_w1u_unlock"],
                vec![sym("ret"), sym("base")]
            ]
        ]
    ]
}

/// Internal: release reader refcount under lock.
pub fn xa_air_rt_w1u_release_reader_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_release_reader",
        vec![vec![sym("handle"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("handle"), 255]],
                vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_slot_addr", sym("slot_idx")]]
            ],
            vec![sym("call-void"), "rt_w1u_lock"],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("readers"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    24,
                    vec![sym("-"), sym("readers"), 1]
                ]
            ],
            vec![sym("call-void"), "rt_w1u_unlock"]
        ]
    ]
}

/// fd-mmap-read-u8: bounds-checked copy from mapped region into fresh u8-vec (allocates before acquiring reader).
pub fn xa_air_rt_w1u_fd_mmap_read_u8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_u8",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("off_v"), sym("val")],
            vec![sym("rlen_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("off_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("rlen_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]],
                vec![sym("off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3]],
                vec![sym("rlen"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rlen_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("handle"), 0],
                    vec![sym("<"), sym("off"), 0],
                    vec![sym("<"), sym("rlen"), 0],
                    vec![sym("u>"), sym("rlen"), 67108864]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1u_check_range", sym("handle"), sym("off"), sym("rlen")], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("u8v"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_b_u8_vec_make",
                            vec![sym("fix-word"), vec![sym("shl"), sym("rlen"), 3]],
                            vec![sym("fix-word"), 0]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("rlen"), 0], vec![sym("ret"), sym("u8v")]],
                vec![
                    sym("let"),
                    vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("base"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("base"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("off"), sym("mlen")],
                                    vec![sym("u>"), sym("rlen"), vec![sym("-"), sym("mlen"), sym("off")]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("dst"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("u8v")], 5], 16]
                                    ]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]],
                                    sym("rlen")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("u8v")], 5]],
                                    8,
                                    sym("rlen")
                                ],
                                vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                vec![sym("ret"), sym("u8v")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// fd-mmap-read-i64: bounds-checked 8-byte LE i64 load returning full 64-bit value via rt_i64_to_val.
pub fn xa_air_rt_w1u_fd_mmap_read_i64_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_i64",
        vec![vec![sym("handle_v"), sym("val")], vec![sym("boff_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("boff_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]],
                vec![sym("boff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("boff_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<="), sym("handle"), 0], vec![sym("<"), sym("boff"), 0]],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("base"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("boff"), sym("mlen")],
                                vec![sym("u>"), 8, vec![sym("-"), sym("mlen"), sym("boff")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                vec![sym("call-void"), "rt_w1s_io_err"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("v"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("boff")]], 0]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                            vec![sym("ret"), vec![sym("call"), "rt_i64_to_val", sym("v")]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// fd-mmap-read-i64-vec: bulk copy count i64s from mapped region into fresh i64-vec.
pub fn xa_air_rt_w1u_fd_mmap_read_i64_vec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_i64_vec",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("boff_v"), sym("val")],
            vec![sym("count_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("boff_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("count_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]],
                vec![sym("boff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("boff_v")], 3]],
                vec![sym("count"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("count_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("handle"), 0],
                    vec![sym("<"), sym("boff"), 0],
                    vec![sym("<"), sym("count"), 0],
                    vec![sym("u>"), sym("count"), 8388608]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("count"), 3]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("iv"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_b_i64_vec_make",
                                vec![sym("fix-word"), vec![sym("shl"), sym("count"), 3]],
                                vec![sym("fix-word"), 0]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("nbytes"), 0], vec![sym("ret"), sym("iv")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("base"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("base"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("boff"), sym("mlen")],
                                        vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("mlen"), sym("boff")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                        vec![sym("call-void"), "rt_w1s_io_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("iv")], 5], 16]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("boff")]],
                                    sym("nbytes")
                                ],
                                vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                vec![sym("ret"), sym("iv")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// fd-mmap-read-f64-vec: bulk copy count IEEE-754 f64s from mapped region into fresh f64-vec (subtag 56).
pub fn xa_air_rt_w1u_fd_mmap_read_f64_vec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_f64_vec",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("boff_v"), sym("val")],
            vec![sym("count_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("boff_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("count_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]],
                vec![sym("boff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("boff_v")], 3]],
                vec![sym("count"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("count_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("handle"), 0],
                    vec![sym("<"), sym("boff"), 0],
                    vec![sym("<"), sym("count"), 0],
                    vec![sym("u>"), sym("count"), 8388608]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("count"), 3]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, sym("nbytes")]],
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("count")],
                    vec![
                        sym("let"),
                        vec![vec![sym("fv"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]],
                        vec![sym("if"), vec![sym("=="), sym("nbytes"), 0], vec![sym("ret"), sym("fv")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("base"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("base"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("u>"), sym("boff"), sym("mlen")],
                                            vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("mlen"), sym("boff")]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                            vec![sym("call-void"), "rt_w1s_io_err"],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("fv")], 5], 16]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("boff")]],
                                        sym("nbytes")
                                    ],
                                    vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                    vec![sym("ret"), sym("fv")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Shared 4-byte-element bulk mmap reader into fresh i32-vec (subtag 184) or f32-vec (subtag 88).
pub fn xa_air_rt_w1u_mmap_read_vec4_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_mmap_read_vec4",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("boff_v"), sym("val")],
            vec![sym("count_v"), sym("val")],
            vec![sym("subtag"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("boff_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("count_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]],
                vec![sym("boff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("boff_v")], 3]],
                vec![sym("count"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("count_v")], 3]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("handle"), 0],
                    vec![sym("<"), sym("boff"), 0],
                    vec![sym("<"), sym("count"), 0],
                    vec![sym("u>"), sym("count"), 16777216]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("count"), 2]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("call"), "rt_w1u_check_range", sym("handle"), sym("boff"), sym("nbytes")],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("totb"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("nbytes")], 7], -8]
                        ],
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("pp"),
                        0,
                        vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("subtag")]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("count")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nbytes"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("totb"), 8]]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("vv"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]],
                        vec![sym("if"), vec![sym("=="), sym("nbytes"), 0], vec![sym("ret"), sym("vv")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("base"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1u_acquire_reader", sym("handle"), sym("info")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("base"), 0],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("u>"), sym("boff"), sym("mlen")],
                                            vec![sym("u>"), sym("nbytes"), vec![sym("-"), sym("mlen"), sym("boff")]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                            vec![sym("call-void"), "rt_w1s_io_err"],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("vv")], 5], 16]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("boff")]],
                                        sym("nbytes")
                                    ],
                                    vec![sym("call-void"), "rt_w1u_release_reader", sym("handle")],
                                    vec![sym("ret"), sym("vv")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// fd-mmap-read-i32-vec: bulk copy count little-endian i32s from mapped region into fresh i32-vec (subtag 184).
pub fn xa_air_rt_w1u_fd_mmap_read_i32_vec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_i32_vec",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("boff_v"), sym("val")],
            vec![sym("count_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_w1u_mmap_read_vec4", sym("handle_v"), sym("boff_v"), sym("count_v"), 184]
    ]
}

/// fd-mmap-read-f32-vec: bulk copy count IEEE-754 f32s from mapped region into fresh f32-vec (subtag 88).
pub fn xa_air_rt_w1u_fd_mmap_read_f32_vec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_fd_mmap_read_f32_vec",
        vec![
            vec![sym("handle_v"), sym("val")],
            vec![sym("boff_v"), sym("val")],
            vec![sym("count_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_w1u_mmap_read_vec4", sym("handle_v"), sym("boff_v"), sym("count_v"), 88]
    ]
}

/// uring-probe: test Linux io_uring availability by attempting io_uring_setup and closing.
pub fn xa_air_rt_w1u_uring_probe_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_probe",
        None,
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("let"),
            vec![vec![sym("params"), sym("ptr"), vec![sym("alloca"), 120]]],
            vec![sym("memset"), sym("params"), vec![sym("trunc"), sym("i8"), 0], 120],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fd"),
                        sym("i64"),
                        vec![sym("sys"), sym("io_uring_setup"), 8, vec![sym("ptr->i64"), sym("params")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("fd"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("close"), sym("fd")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), 1, 3]]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), 0]]
                ]
            ]
        ]
    ]
}

/// Internal: perform pwrite64 batch with EINTR/short-write loops and optional fdatasync.
pub fn xa_air_rt_w1u_pwrite_fallback_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_pwrite_fallback",
        vec![
            vec![sym("fd"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("bufs_arr"), sym("i64")],
            vec![sym("offs_arr"), sym("i64")],
            vec![sym("lens_arr"), sym("i64")],
            vec![sym("do_sync"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![vec![sym("total"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("n")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("buf"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bufs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![
                            sym("foff"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("offs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![sym("done"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("done"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("pwrite64"),
                                        sym("fd"),
                                        vec![sym("+"), sym("buf"), sym("done")],
                                        vec![sym("-"), sym("slen"), sym("done")],
                                        vec![sym("+"), sym("foff"), sym("done")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("rc"), 0],
                                vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("rc"), 0], sym("rc"), -5]]
                            ],
                            vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), sym("rc")]]
                        ]
                    ],
                    vec![sym("set!"), sym("total"), vec![sym("+"), sym("total"), sym("done")]]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("do_sync"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("rc"), sym("i64"), -4]],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("rc"), -4],
                        vec![sym("set!"), sym("rc"), vec![sym("sys"), sym("fdatasync"), sym("fd")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]]
                ]
            ],
            vec![sym("ret"), sym("total")]
        ]
    ]
}

/// Internal: perform pread64 batch with EINTR/short-read loops.
pub fn xa_air_rt_w1u_pread_fallback_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_pread_fallback",
        vec![
            vec![sym("fd"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("bufs_arr"), sym("i64")],
            vec![sym("lens_arr"), sym("i64")],
            vec![sym("offs_arr"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("n")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("buf"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bufs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![
                            sym("foff"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("offs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0
                            ]
                        ],
                        vec![sym("done"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("done"), sym("rlen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("pread64"),
                                        sym("fd"),
                                        vec![sym("+"), sym("buf"), sym("done")],
                                        vec![sym("-"), sym("rlen"), sym("done")],
                                        vec![sym("+"), sym("foff"), sym("done")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                            vec![sym("if"), vec![sym("=="), sym("rc"), 0], vec![sym("break")]],
                            vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), sym("rc")]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("i"), 8]]],
                        0,
                        sym("done")
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Internal: io_uring_setup(entries) plus its SQ ring, CQ ring and SQE array mappings. Returns the ring fd and fills the
/// 12-word info block at info, or a negative errno with nothing left open or mapped. info: [0]sqes [8]sq_entries
/// [16]sq_ring [24]sq tail|mask<<32 [32]sq array|cq head<<32 [40]cq_ring [48]cq tail|mask<<32 [56]cqes|sq head<<32
/// (ring offsets) [64]sq_ring size [72]cq_ring size [80]sqes size [88]single-mmap flag.
pub fn xa_air_rt_w1u_ring_setup_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_ring_setup",
        vec![vec![sym("entries"), sym("i64")], vec![sym("info"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("params"), sym("ptr"), vec![sym("alloca"), 120]]],
            vec![sym("memset"), sym("params"), vec![sym("trunc"), sym("i8"), 0], 120],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ring_fd"),
                        sym("i64"),
                        vec![sym("sys"), sym("io_uring_setup"), sym("entries"), vec![sym("ptr->i64"), sym("params")]]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("ring_fd"), 0], vec![sym("ret"), sym("ring_fd")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("sq_ent"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 0]]
                        ],
                        vec![
                            sym("cq_ent"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 4]]
                        ],
                        vec![
                            sym("smm"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 20]], 1]
                        ],
                        vec![
                            sym("sq_arr"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 64]]
                        ],
                        vec![
                            sym("cq_cqes"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 100]]
                        ],
                        vec![sym("ssz0"), sym("i64"), vec![sym("+"), sym("sq_arr"), vec![sym("shl"), sym("sq_ent"), 2]]],
                        vec![sym("csz"), sym("i64"), vec![sym("+"), sym("cq_cqes"), vec![sym("shl"), sym("cq_ent"), 4]]],
                        vec![
                            sym("ssz"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("smm"), 0], vec![sym(">"), sym("csz"), sym("ssz0")]],
                                sym("csz"),
                                sym("ssz0")
                            ]
                        ],
                        vec![sym("esz"), sym("i64"), vec![sym("shl"), sym("sq_ent"), 6]],
                        vec![
                            sym("sp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("sq_ent"), 0], vec![sym("u<"), sym("cq_ent"), sym("sq_ent")]],
                                -22,
                                vec![sym("sys"), sym("mmap"), 0, sym("ssz"), 3, 32769, sym("ring_fd"), 0]
                            ]
                        ],
                        vec![
                            sym("cp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("sp"), 0],
                                sym("sp"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("smm"), 0],
                                    sym("sp"),
                                    vec![sym("sys"), sym("mmap"), 0, sym("csz"), 3, 32769, sym("ring_fd"), 134217728]
                                ]
                            ]
                        ],
                        vec![
                            sym("ep"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("cp"), 0],
                                sym("cp"),
                                vec![sym("sys"), sym("mmap"), 0, sym("esz"), 3, 32769, sym("ring_fd"), 268435456]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("ep"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("cp"), 0], vec![sym("=="), sym("smm"), 0]],
                                vec![sym("sys-void"), sym("munmap"), sym("cp"), sym("csz")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("sp"), 0],
                                vec![sym("sys-void"), sym("munmap"), sym("sp"), sym("ssz")]
                            ],
                            vec![sym("sys-void"), sym("close"), sym("ring_fd")],
                            vec![sym("ret"), sym("ep")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("info")]]],
                        vec![sym("store"), sym("i64"), sym("o"), 0, sym("ep")],
                        vec![sym("store"), sym("i64"), sym("o"), 8, sym("sq_ent")],
                        vec![sym("store"), sym("i64"), sym("o"), 16, sym("sp")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            24,
                            vec![
                                sym("or"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 44]],
                                vec![
                                    sym("shl"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 48]],
                                    32
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            32,
                            vec![
                                sym("or"),
                                sym("sq_arr"),
                                vec![
                                    sym("shl"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 80]],
                                    32
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("o"), 40, sym("cp")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            48,
                            vec![
                                sym("or"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 84]],
                                vec![
                                    sym("shl"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 88]],
                                    32
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            56,
                            vec![
                                sym("or"),
                                sym("cq_cqes"),
                                vec![
                                    sym("shl"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("params"), 40]],
                                    32
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("o"), 64, sym("ssz")],
                        vec![sym("store"), sym("i64"), sym("o"), 72, sym("csz")],
                        vec![sym("store"), sym("i64"), sym("o"), 80, sym("esz")],
                        vec![sym("store"), sym("i64"), sym("o"), 88, sym("smm")],
                        vec![sym("ret"), sym("ring_fd")]
                    ]
                ]
            ]
        ]
    ]
}

/// Internal: unmap a ring that rt_w1u_ring_setup mapped (info as it filled it) and close its fd.
pub fn xa_air_rt_w1u_ring_unmap_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_ring_unmap",
        vec![vec![sym("ring_fd"), sym("i64")], vec![sym("info"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("info")]],
                vec![sym("ep"), sym("i64"), vec![sym("load"), sym("i64"), sym("o"), 0]],
                vec![sym("sp"), sym("i64"), vec![sym("load"), sym("i64"), sym("o"), 16]],
                vec![sym("cp"), sym("i64"), vec![sym("load"), sym("i64"), sym("o"), 40]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("ep"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("ep"), vec![sym("load"), sym("i64"), sym("o"), 80]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("o"), 88], 0],
                    vec![sym(">"), sym("cp"), 0]
                ],
                vec![sym("sys-void"), sym("munmap"), sym("cp"), vec![sym("load"), sym("i64"), sym("o"), 72]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("sp"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("sp"), vec![sym("load"), sym("i64"), sym("o"), 64]]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("ring_fd"), 0],
                vec![sym("sys-void"), sym("close"), sym("ring_fd")]
            ]
        ]
    ]
}

/// Internal: one-shot io_uring batch (IORING_OP_WRITE=23 / IORING_OP_READ=22, then fdatasync when asked) on a ring set
/// up for this call alone, falling back to pwrite64/pread64 when io_uring is unavailable. rt_w1u_ring_exec_mapped
/// reaps every SQE the kernel consumed before the ring is unmapped, so no I/O on the caller's buffers outlives the call.
pub fn xa_air_rt_w1u_uring_submit_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_uring_submit",
        vec![
            vec![sym("fd"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("bufs_arr"), sym("i64")],
            vec![sym("offs_arr"), sym("i64")],
            vec![sym("lens_arr"), sym("i64")],
            vec![sym("do_sync"), sym("i64")],
            vec![sym("is_write"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("u>"), sym("fd"), 2147483647], vec![sym("ret"), -9]],
        vec![
            sym("let*"),
            vec![
                vec![sym("info"), sym("ptr"), vec![sym("alloca"), 96]],
                vec![
                    sym("ring_fd"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w1u_ring_setup",
                        vec![sym("if"), vec![sym("<"), sym("n"), 8], 8, sym("n")],
                        vec![sym("ptr->i64"), sym("info")]
                    ]
                ],
                vec![
                    sym("rc"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w1u_ring_exec_mapped",
                        sym("ring_fd"),
                        sym("fd"),
                        sym("n"),
                        sym("bufs_arr"),
                        sym("offs_arr"),
                        sym("lens_arr"),
                        sym("do_sync"),
                        sym("is_write"),
                        vec![sym("ptr->i64"), sym("info")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("ring_fd"), 0],
                vec![sym("call-void"), "rt_w1u_ring_unmap", sym("ring_fd"), vec![sym("ptr->i64"), sym("info")]]
            ],
            vec![sym("ret"), sym("rc")]
        ]
    ]
}

/// Check vec tag (5) and header kind (104), returning payload pointer or 0 on mismatch.
pub fn xa_air_rt_w1u_check_vec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_check_vec",
        vec![vec![sym("v"), sym("val")], vec![sym("out"), sym("ptr")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("v")], 7], 5],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]],
                vec![sym("kind"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
            ],
            vec![sym("if"), vec![sym("!="), sym("kind"), 104], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8]]],
                vec![sym("store"), sym("i64"), sym("out"), 0, sym("n")],
                vec![sym("ret"), vec![sym("+"), sym("p"), 16]]
            ]
        ]
    ]
}

/// Internal shared pwrite implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
/// Validates all inputs and prepares stack/mmap scratch BEFORE acquiring persistent ring busy flag.
pub fn xa_air_rt_w1u_pwrite_impl_routine() -> Val {
    vec![sym("routine"), "rt_w1u_pwrite_impl", vec![
        vec![sym("rh"), sym("i64")],
        vec![sym("fd_v"), sym("val")],
        vec![sym("bufs_v"), sym("val")],
        vec![sym("offs_v"), sym("val")],
        vec![sym("sync_v"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("let*"), vec![
        vec![sym("fd"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("fd_v")], 3]],
        vec![sym("do_sync"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("sync_v")], 3]],
        vec![sym("binfo"), sym("ptr"), vec![sym("alloca"), 8]],
        vec![sym("oinfo"), sym("ptr"), vec![sym("alloca"), 8]],
        vec![
            sym("bufs_data"),
            sym("i64"),
            vec![sym("call"), "rt_w1u_check_vec", sym("bufs_v"), sym("binfo")]
        ],
        vec![
            sym("offs_data"),
            sym("i64"),
            vec![sym("call"), "rt_w1u_check_vec", sym("offs_v"), sym("oinfo")]
        ]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("=="), sym("bufs_data"), 0], vec![sym("=="), sym("offs_data"), 0]],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_bad_vec"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("bn"), sym("i64"), vec![sym("load"), sym("i64"), sym("binfo"), 0]],
            vec![sym("on"), sym("i64"), vec![sym("load"), sym("i64"), sym("oinfo"), 0]]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("bn"), sym("on")],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_bad_vec"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("u>"), sym("bn"), 1024],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_max_batch"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("and"), vec![sym("=="), sym("bn"), 0], vec![sym("=="), sym("rh"), 0]],
            vec![sym("ret"), vec![sym("fix-word"), 0]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("small_scr"), sym("ptr"), vec![sym("alloca"), 768]],
                vec![sym("use_mm"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("bn"), 32], 1, 0]],
                vec![
                    sym("mm_ptr"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("use_mm"), 0],
                        vec![sym("call"), "rt_w1s_mmap_anon", 24576, 0],
                        0
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("use_mm"), 0], vec![sym("<"), sym("mm_ptr"), 0]],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("base_s"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("use_mm"), 0],
                            sym("mm_ptr"),
                            vec![sym("ptr->i64"), sym("small_scr")]
                        ]
                    ],
                    vec![sym("stride"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("use_mm"), 0], 8192, 256]],
                    vec![sym("bufs_arr"), sym("i64"), sym("base_s")],
                    vec![sym("offs_arr"), sym("i64"), vec![sym("+"), sym("base_s"), sym("stride")]],
                    vec![sym("lens_arr"), sym("i64"), vec![sym("+"), sym("base_s"), vec![sym("*"), sym("stride"), 2]]],
                    vec![
                        sym("bp"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bufs_v")], 5], 16]
                    ],
                    vec![
                        sym("op"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("offs_v")], 5], 16]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("bn")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("bv"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("bp")], vec![sym("*"), sym("i"), 8]]
                            ],
                            vec![
                                sym("ov"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("op")], vec![sym("*"), sym("i"), 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("bv")], 7], 2],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("use_mm"), 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
                                ],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_bad_strv"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("ov")], 7], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("use_mm"), 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
                                ],
                                vec![sym("call-void"), "rt_err_not_num"],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("off_i"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("ov")], 3]],
                                vec![sym("s_obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bv")], 2]],
                                vec![
                                    sym("s_len"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("s_obj")], 8]
                                ],
                                vec![sym("s_buf"), sym("i64"), vec![sym("+"), sym("s_obj"), 16]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("off_i"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("use_mm"), 0],
                                        vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
                                    ],
                                    vec![sym("call-void"), "rt_w1s_io_err"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bufs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0,
                                sym("s_buf")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("offs_arr"), vec![sym("*"), sym("i"), 8]]],
                                0,
                                sym("off_i")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("i"), 8]]],
                                0,
                                sym("s_len")
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rh"), 0],
                                vec![
                                    sym("call"),
                                    "rt_w1u_uring_submit",
                                    sym("fd"),
                                    sym("bn"),
                                    sym("bufs_arr"),
                                    sym("offs_arr"),
                                    sym("lens_arr"),
                                    sym("do_sync"),
                                    1
                                ],
                                vec![
                                    sym("call"),
                                    "rt_w1u_ring_acquire_exec",
                                    sym("rh"),
                                    sym("fd"),
                                    sym("bn"),
                                    sym("bufs_arr"),
                                    sym("offs_arr"),
                                    sym("lens_arr"),
                                    sym("do_sync"),
                                    1
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("use_mm"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]]]
}

/// uring-batch-pwrite-sync: validates vec inputs, submits via real io_uring (with pwrite64 fallback).
pub fn xa_air_rt_w1u_uring_batch_pwrite_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_batch_pwrite_sync",
        vec![
            vec![sym("fd_v"), sym("val")],
            vec![sym("bufs_v"), sym("val")],
            vec![sym("offs_v"), sym("val")],
            vec![sym("sync_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 4],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fd_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("sync_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("ret"),
            vec![sym("call"), "rt_w1u_pwrite_impl", 0, sym("fd_v"), sym("bufs_v"), sym("offs_v"), sym("sync_v")]
        ]
    ]
}

/// Internal shared pread implementation: rh==0 uses ephemeral ring, rh!=0 uses persistent mapped ring.
/// Pre-allocates all GC output u8-vec buffers BEFORE acquiring persistent ring busy flag (zero GC while busy=1).
pub fn xa_air_rt_w1u_pread_impl_routine() -> Val {
    vec![sym("routine"), "rt_w1u_pread_impl", vec![
        vec![sym("rh"), sym("i64")],
        vec![sym("fd_v"), sym("val")],
        vec![sym("lens_v"), sym("val")],
        vec![sym("offs_v"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("let*"), vec![
        vec![sym("linfo"), sym("ptr"), vec![sym("alloca"), 8]],
        vec![sym("oinfo"), sym("ptr"), vec![sym("alloca"), 8]],
        vec![
            sym("lens_data"),
            sym("i64"),
            vec![sym("call"), "rt_w1u_check_vec", sym("lens_v"), sym("linfo")]
        ],
        vec![
            sym("offs_data"),
            sym("i64"),
            vec![sym("call"), "rt_w1u_check_vec", sym("offs_v"), sym("oinfo")]
        ]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("=="), sym("lens_data"), 0], vec![sym("=="), sym("offs_data"), 0]],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_bad_vec"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("fd"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("fd_v")], 3]],
        vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), sym("linfo"), 0]],
        vec![sym("on"), sym("i64"), vec![sym("load"), sym("i64"), sym("oinfo"), 0]]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("ln"), sym("on")],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_bad_vec"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), sym("ln"), 1024],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w1u_max_batch"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![sym("and"), vec![sym("=="), sym("ln"), 0], vec![sym("=="), sym("rh"), 0]],
        vec![sym("ret"), vec![sym("call"), "rt_b_vec", 0, vec![sym("i64->ptr"), 0]]]
    ], vec![sym("let*"), vec![vec![sym("total"), sym("i64"), 0], vec![sym("vi"), sym("i64"), 0]], vec![
        sym("while"),
        vec![sym("<"), sym("vi"), sym("ln")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("lp"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("lens_v")], 5], 16]
                ],
                vec![
                    sym("op"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("offs_v")], 5], 16]
                ],
                vec![
                    sym("lv"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lp")], vec![sym("*"), sym("vi"), 8]]
                ],
                vec![
                    sym("ov"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("op")], vec![sym("*"), sym("vi"), 8]]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("lv")], 7], 0],
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("ov")], 7], 0]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rlen"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("lv")], 3]],
                    vec![sym("roff"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("ov")], 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("rlen"), 0], vec![sym("<"), sym("roff"), 0]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("set!"), sym("total"), vec![sym("+"), sym("total"), sym("rlen")]],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("total"), 67108864],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
                ]
            ]
        ],
        vec![sym("set!"), sym("vi"), vec![sym("+"), sym("vi"), 1]]
    ], vec![sym("let*"), vec![
        vec![sym("vtot"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("ln"), 3]]],
        vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("vtot")]],
        vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]]
    ], vec![
        sym("store"),
        sym("i64"),
        sym("vpp"),
        0,
        vec![sym("or"), vec![sym("shl"), sym("vtot"), 8], 104]
    ], vec![sym("store"), sym("i64"), sym("vpp"), 8, sym("ln")], vec![
        sym("let"),
        vec![vec![sym("ni"), sym("i64"), 0]],
        vec![
            sym("while"),
            vec![sym("<"), sym("ni"), sym("ln")],
            vec![
                sym("store"),
                sym("val"),
                sym("vpp"),
                vec![sym("+"), 16, vec![sym("*"), sym("ni"), 8]],
                vec![None]
            ],
            vec![sym("set!"), sym("ni"), vec![sym("+"), sym("ni"), 1]]
        ]
    ], vec![sym("let"), vec![vec![sym("out_v"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]], vec![
        sym("let"),
        vec![vec![sym("ai"), sym("i64"), 0]],
        vec![
            sym("while"),
            vec![sym("<"), sym("ai"), sym("ln")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("lp2"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("lens_v")], 5], 16]
                    ],
                    vec![
                        sym("lv2"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lp2")], vec![sym("*"), sym("ai"), 8]]
                    ],
                    vec![sym("rlen2"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("lv2")], 3]],
                    vec![
                        sym("u8v"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_b_u8_vec_make",
                            vec![sym("fix-word"), vec![sym("shl"), sym("rlen2"), 3]],
                            vec![sym("fix-word"), 0]
                        ]
                    ],
                    vec![
                        sym("out_p"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out_v")], 5], 16]
                    ],
                    vec![sym("slot_addr"), sym("i64"), vec![sym("+"), sym("out_p"), vec![sym("*"), sym("ai"), 8]]]
                ],
                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("slot_addr")], 0, sym("u8v")],
                vec![sym("call-void"), "rt_rem_slot", sym("slot_addr"), vec![sym("val->i64"), sym("u8v")]]
            ],
            vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("small_scr"), sym("ptr"), vec![sym("alloca"), 768]],
        vec![sym("use_mm"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("ln"), 32], 1, 0]],
        vec![
            sym("mm_ptr"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("!="), sym("use_mm"), 0],
                vec![sym("call"), "rt_w1s_mmap_anon", 24576, 0],
                0
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("and"), vec![sym("!="), sym("use_mm"), 0], vec![sym("<"), sym("mm_ptr"), 0]],
        vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
    ], vec![
        sym("let*"),
        vec![
            vec![
                sym("base_s"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("use_mm"), 0],
                    sym("mm_ptr"),
                    vec![sym("ptr->i64"), sym("small_scr")]
                ]
            ],
            vec![sym("stride"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("use_mm"), 0], 8192, 256]],
            vec![sym("bufs_arr"), sym("i64"), sym("base_s")],
            vec![sym("lens_arr"), sym("i64"), vec![sym("+"), sym("base_s"), sym("stride")]],
            vec![sym("offs_arr"), sym("i64"), vec![sym("+"), sym("base_s"), vec![sym("*"), sym("stride"), 2]]],
            vec![sym("bi"), sym("i64"), 0]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("bi"), sym("ln")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("out_p"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out_v")], 5], 16]
                    ],
                    vec![
                        sym("u8v"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("out_p")], vec![sym("*"), sym("bi"), 8]]
                    ],
                    vec![
                        sym("dst"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("u8v")], 5], 16]
                    ],
                    vec![
                        sym("lp3"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("lens_v")], 5], 16]
                    ],
                    vec![
                        sym("op3"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("offs_v")], 5], 16]
                    ],
                    vec![
                        sym("lv3"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lp3")], vec![sym("*"), sym("bi"), 8]]
                    ],
                    vec![
                        sym("ov3"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("op3")], vec![sym("*"), sym("bi"), 8]]
                    ],
                    vec![sym("rlen3"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("lv3")], 3]],
                    vec![sym("roff3"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("ov3")], 3]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("bufs_arr"), vec![sym("*"), sym("bi"), 8]]],
                    0,
                    sym("dst")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("bi"), 8]]],
                    0,
                    sym("rlen3")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("offs_arr"), vec![sym("*"), sym("bi"), 8]]],
                    0,
                    sym("roff3")
                ]
            ],
            vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("rc"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rh"), 0],
                        vec![
                            sym("call"),
                            "rt_w1u_uring_submit",
                            sym("fd"),
                            sym("ln"),
                            sym("bufs_arr"),
                            sym("offs_arr"),
                            sym("lens_arr"),
                            0,
                            0
                        ],
                        vec![
                            sym("call"),
                            "rt_w1u_ring_acquire_exec",
                            sym("rh"),
                            sym("fd"),
                            sym("ln"),
                            sym("bufs_arr"),
                            sym("offs_arr"),
                            sym("lens_arr"),
                            0,
                            0
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("rc"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("use_mm"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
                    ],
                    vec![sym("call-void"), "rt_w1s_io_err"],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("ui"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("ui"), sym("ln")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("out_p2"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out_v")], 5], 16]
                            ],
                            vec![
                                sym("u8v2"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("out_p2")], vec![sym("*"), sym("ui"), 8]]
                            ],
                            vec![
                                sym("actual"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("lens_arr"), vec![sym("*"), sym("ui"), 8]]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("u8v2")], 5]],
                            8,
                            sym("actual")
                        ]
                    ],
                    vec![sym("set!"), sym("ui"), vec![sym("+"), sym("ui"), 1]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("use_mm"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("mm_ptr"), 24576]
            ],
            vec![
                sym("let"),
                vec![vec![sym("si"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("si"), sym("ln")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("out_p3"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out_v")], 5], 16]
                            ],
                            vec![
                                sym("u8v3"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("out_p3")], vec![sym("*"), sym("si"), 8]]
                            ],
                            vec![sym("obj3"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("u8v3")], 5]],
                            vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj3")], 8]],
                            vec![
                                sym("totb"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("act")], 7], -8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                sym("totb"),
                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj3")], 0], 8]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                                ],
                                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("act")],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("act"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                                        vec![sym("memcpy"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]], vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("u8v3")], 5], 16]], sym("act")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("nv"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]],
                                        vec![sym("slot_addr"), sym("i64"), vec![sym("+"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out_v")], 5], 16], vec![sym("*"), sym("si"), 8]]]
                                    ],
                                    vec![sym("call-void"), "rt_rem_slot", sym("slot_addr"), vec![sym("val->i64"), sym("nv")]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                ]
            ],
            vec![sym("ret"), sym("out_v")]
        ]
    ]]]]]]]]
}

/// uring-batch-pread-u8: GC-safe batch pread via real io_uring (with pread64 fallback).
pub fn xa_air_rt_w1u_uring_batch_pread_u8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_batch_pread_u8",
        vec![
            vec![sym("fd_v"), sym("val")],
            vec![sym("lens_v"), sym("val")],
            vec![sym("offs_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fd_v")], 7], 0],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("ret"),
            vec![sym("call"), "rt_w1u_pread_impl", 0, sym("fd_v"), sym("lens_v"), sym("offs_v")]
        ]
    ]
}

/// Acquire the uring slot-table spinlock.
pub fn xa_air_rt_w1u_uring_lock_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_uring_lock",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_uring_tab"]]]],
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
            ]
        ]
    ]
}

/// Release the uring slot-table spinlock.
pub fn xa_air_rt_w1u_uring_unlock_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_uring_unlock",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("store-rel"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_uring_tab"]],
            0,
            0
        ]
    ]
}

/// Uring slot base address: rt_uring_tab + 8 + slot * 128.
pub fn xa_air_rt_w1u_uring_slot_addr_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_uring_slot_addr",
        vec![vec![sym("idx"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("ret"),
            vec![
                sym("+"),
                vec![sym("+"), vec![sym("sym-addr"), "rt_uring_tab"], 8],
                vec![sym("shl"), sym("idx"), 7]
            ]
        ]
    ]
}

/// uring-open: set up and mmap a persistent io_uring ring once (with transparent fallback on ENOSYS/EPERM).
/// Slot layout (128B): [0]state [8]gen [16]busy [24]ring_fd (-1: pwrite64/pread64 fallback) [32..120] the
/// rt_w1u_ring_setup info block (all zero for a fallback slot).
pub fn xa_air_rt_w1u_uring_open_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_open",
        vec![vec![sym("entries_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("entries_v")], 7], 0],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("entries"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("entries_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("entries"), 1], vec![sym(">"), sym("entries"), 1024]],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![sym("call-void"), "rt_w1u_uring_lock"],
            vec![
                sym("let*"),
                vec![vec![sym("slot_idx"), sym("i64"), -1], vec![sym("si"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("si"), 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_uring_slot_addr", sym("si")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0], 0],
                            vec![sym("progn"), vec![sym("set!"), sym("slot_idx"), sym("si")], vec![sym("break")]]
                        ]
                    ],
                    vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("slot_idx"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w1u_uring_unlock"],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -24, 3]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
                        vec![
                            sym("new_gen"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8], 1]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0, 1],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8, sym("new_gen")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16, 0],
                    vec![sym("call-void"), "rt_w1u_uring_unlock"],
                    vec![
                        sym("let"),
                        vec![vec![sym("info"), sym("ptr"), vec![sym("alloca"), 96]]],
                        vec![sym("memset"), sym("info"), vec![sym("trunc"), sym("i8"), 0], 96],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ring_fd"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1u_ring_setup", sym("entries"), vec![sym("ptr->i64"), sym("info")]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1u_uring_lock"],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("sa2"), sym("i64"), vec![sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("sa2")],
                                    24,
                                    vec![sym("if"), vec![sym("<"), sym("ring_fd"), 0], -1, sym("ring_fd")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), 96],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("sa2"), 32]],
                                        sym("k"),
                                        vec![sym("load"), sym("i64"), sym("info"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa2")], 0, 2],
                                vec![sym("call-void"), "rt_w1u_uring_unlock"],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("fix-word"),
                                        vec![sym("shl"), vec![sym("or"), vec![sym("shl"), sym("new_gen"), 8], sym("slot_idx")], 3]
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

/// uring-close: transition state=3 (closing), wait for busy==0, preserve gen, unmap/close outside lock.
pub fn xa_air_rt_w1u_uring_close_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_close",
        vec![vec![sym("handle_v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("handle_v")], 7], 0],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("handle"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("handle_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("handle"), 0],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("handle"), 255]],
                    vec![sym("handle_gen"), sym("i64"), vec![sym("shr"), sym("handle"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("slot_idx"), 64],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                ],
                vec![sym("call-void"), "rt_w1u_uring_lock"],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
                        vec![sym("state"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0]],
                        vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("!="), sym("state"), 2], vec![sym("!="), sym("gen"), sym("handle_gen")]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1u_uring_unlock"],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0, 3],
                    vec![sym("call-void"), "rt_w1u_uring_unlock"],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![sym("call-void"), "rt_w1u_uring_lock"],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16], 0],
                            vec![sym("break")]
                        ],
                        vec![sym("call-void"), "rt_w1u_uring_unlock"],
                        vec![sym("spin-hint")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ring_fd"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24]
                            ],
                            vec![sym("info"), sym("ptr"), vec![sym("alloca"), 96]],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 96],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("info"),
                                sym("k"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sa"), 32]], sym("k")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sa"), 32]], sym("k"), 0],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24, 0],
                        vec![sym("call-void"), "rt_w1u_uring_unlock"],
                        vec![sym("call-void"), "rt_w1u_ring_unmap", sym("ring_fd"), vec![sym("ptr->i64"), sym("info")]],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ]
                ]
            ]
        ]
    ]
}

/// Internal: drain every posted CQE into the chunk described by cx (layout at rt_w1u_ring_chunk). A CQE whose user_data
/// is not an unreaped ring position of this chunk is consumed but never credited and fails the batch with -EIO. A
/// credited write finishes a short completion with pwrite64; a read finishes a short read before EOF with pread64 and
/// stores its final length. Ring counters are u32, so the head wraps modulo 2^32.
pub fn xa_air_rt_w1u_ring_reap_routine() -> Val {
    vec![sym("routine"), "rt_w1u_ring_reap", vec![vec![sym("rp"), sym("i64")], vec![sym("cxp"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("r"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
        vec![sym("cx"), sym("ptr"), vec![sym("i64->ptr"), sym("cxp")]],
        vec![sym("cq_ptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("r"), 40]],
        vec![sym("pcq1"), sym("i64"), vec![sym("load"), sym("i64"), sym("r"), 48]],
        vec![
            sym("head_p"),
            sym("ptr"),
            vec![
                sym("i64->ptr"),
                vec![sym("+"), sym("cq_ptr"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("r"), 32], 32]]
            ]
        ],
        vec![
            sym("cqes"),
            sym("i64"),
            vec![
                sym("+"),
                sym("cq_ptr"),
                vec![sym("and"), vec![sym("load"), sym("i64"), sym("r"), 56], 4294967295]
            ]
        ],
        vec![
            sym("cq_msk"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![
                    sym("load"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("cq_ptr"), vec![sym("shr"), sym("pcq1"), 32]]],
                    0
                ]
            ]
        ],
        vec![
            sym("cq_tl"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![
                    sym("load-acq"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("cq_ptr"), vec![sym("and"), sym("pcq1"), 4294967295]]],
                    0
                ]
            ]
        ],
        vec![
            sym("cq_hd"),
            sym("i64"),
            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("head_p"), 0]]
        ],
        vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 0]],
        vec![sym("is_write"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 8]],
        vec![sym("pos0"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 40]],
        vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 48]]
    ], vec![sym("while"), vec![sym("!="), sym("cq_hd"), sym("cq_tl")], vec![sym("let*"), vec![
        vec![
            sym("cqe"),
            sym("ptr"),
            vec![
                sym("i64->ptr"),
                vec![sym("+"), sym("cqes"), vec![sym("shl"), vec![sym("and"), sym("cq_hd"), sym("cq_msk")], 4]]
            ]
        ],
        vec![sym("ud"), sym("i64"), vec![sym("load"), sym("i64"), sym("cqe"), 0]],
        vec![
            sym("res"),
            sym("i64"),
            vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), sym("cqe"), 8]]
        ],
        vec![sym("rel"), sym("i64"), vec![sym("and"), vec![sym("-"), sym("ud"), sym("pos0")], 4294967295]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("u>"), sym("ud"), 4294967295], vec![sym("u>="), sym("rel"), sym("cnt")]],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0],
            vec![sym("store"), sym("i64"), sym("cx"), 72, -5]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("bit_p"),
                    sym("ptr"),
                    vec![
                        sym("i64->ptr"),
                        vec![sym("+"), vec![sym("+"), sym("cxp"), 80], vec![sym("shl"), vec![sym("shr"), sym("rel"), 6], 3]]
                    ]
                ],
                vec![sym("bit"), sym("i64"), vec![sym("shl"), 1, vec![sym("and"), sym("rel"), 63]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("bit_p"), 0], sym("bit")], 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0],
                    vec![sym("store"), sym("i64"), sym("cx"), 72, -5]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("slot"), sym("i64"), vec![sym("shl"), sym("rel"), 3]],
                        vec![
                            sym("want"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 32], sym("slot")]],
                                0
                            ]
                        ],
                        vec![
                            sym("buf"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 16], sym("slot")]],
                                0
                            ]
                        ],
                        vec![
                            sym("foff"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 24], sym("slot")]],
                                0
                            ]
                        ],
                        vec![sym("done"), sym("i64"), sym("res")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("bit_p"),
                        0,
                        vec![sym("or"), vec![sym("load"), sym("i64"), sym("bit_p"), 0], sym("bit")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        56,
                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 56], 1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("res"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0],
                            vec![sym("store"), sym("i64"), sym("cx"), 72, sym("res")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("is_write"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("done"), sym("want")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("wrc"),
                                                sym("i64"),
                                                vec![
                                                    sym("sys"),
                                                    sym("pwrite64"),
                                                    sym("fd"),
                                                    vec![sym("+"), sym("buf"), sym("done")],
                                                    vec![sym("-"), sym("want"), sym("done")],
                                                    vec![sym("+"), sym("foff"), sym("done")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("wrc"), -4], vec![sym("continue")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<="), sym("wrc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0],
                                                    vec![sym("store"), sym("i64"), sym("cx"), 72, vec![sym("if"), vec![sym("<"), sym("wrc"), 0], sym("wrc"), -5]]
                                                ],
                                                vec![sym("break")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), sym("wrc")]]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("cx"),
                                    64,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 64], sym("done")]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("res"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("done"), sym("want")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("rrc"),
                                                    sym("i64"),
                                                    vec![sym("sys"), sym("pread64"), sym("fd"), vec![sym("+"), sym("buf"), sym("done")], vec![sym("-"), sym("want"), sym("done")], vec![sym("+"), sym("foff"), sym("done")]]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("rrc"), -4], vec![sym("continue")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("rrc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("if"), vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0], vec![sym("store"), sym("i64"), sym("cx"), 72, sym("rrc")]],
                                                    vec![sym("break")]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("rrc"), 0], vec![sym("break")]],
                                            vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), sym("rrc")]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("cx"), 32], sym("slot")]],
                                    0,
                                    sym("done")
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]], vec![sym("set!"), sym("cq_hd"), vec![sym("and"), vec![sym("+"), sym("cq_hd"), 1], 4294967295]]], vec![sym("store-rel"), sym("i32"), sym("head_p"), 0, vec![sym("trunc"), sym("i32"), sym("cq_hd")]]]]
}

/// Internal: publish one chunk at the kernel's SQ head and settle it, so it never leaves a published SQE or I/O in
/// flight. user_data is the SQE's ring position, so only this chunk's CQEs are credited. Consumption is read from the
/// kernel SQ head, not trusted from the io_uring_enter count: a short submission is resubmitted, EINTR/EAGAIN/ENOMEM/
/// EBUSY or no progress is retried up to 16 times, and any other submit error (or an exhausted budget) stops submission
/// and withdraws the unconsumed SQEs (tail = head). A failed wait backs off 1 ms and waits again, since the buffers stay
/// the kernel's until every consumed SQE is reaped. Returns bytes written (writes), 0 (reads) or the first error.
/// cx: [0]fd [8]is_write [16]bufs [24]offs [32]lens (this chunk's slices) [40]first ring position [48]count [56]reaped
/// [64]bytes written [72]first error [80..208) reaped bitmap (count <= 1024).
pub fn xa_air_rt_w1u_ring_chunk_routine() -> Val {
    vec![sym("routine"), "rt_w1u_ring_chunk", vec![vec![sym("ring_fd"), sym("i64")], vec![sym("rp"), sym("i64")], vec![sym("cxp"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("r"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
            vec![sym("cx"), sym("ptr"), vec![sym("i64->ptr"), sym("cxp")]],
            vec![sym("sqes_ptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("r"), 0]],
            vec![sym("sq_ptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("r"), 16]],
            vec![
                sym("tail_p"),
                sym("ptr"),
                vec![
                    sym("i64->ptr"),
                    vec![
                        sym("+"),
                        sym("sq_ptr"),
                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("r"), 24], 4294967295]
                    ]
                ]
            ],
            vec![
                sym("head_p"),
                sym("ptr"),
                vec![
                    sym("i64->ptr"),
                    vec![sym("+"), sym("sq_ptr"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("r"), 56], 32]]
                ]
            ],
            vec![
                sym("sq_mask"),
                sym("i64"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i32"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), sym("sq_ptr"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("r"), 24], 32]]
                        ],
                        0
                    ]
                ]
            ],
            vec![
                sym("sq_arr"),
                sym("i64"),
                vec![
                    sym("+"),
                    sym("sq_ptr"),
                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("r"), 32], 4294967295]
                ]
            ],
            vec![sym("fd"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 0]],
            vec![
                sym("op_code"),
                sym("i64"),
                vec![sym("if"), vec![sym("!="), vec![sym("load"), sym("i64"), sym("cx"), 8], 0], 23, 22]
            ],
            vec![sym("bufs"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 16]],
            vec![sym("offs"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 24]],
            vec![sym("lens"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 32]],
            vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 48]],
            vec![
                sym("pos0"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("head_p"), 0]]
            ],
            vec![sym("ci"), sym("i64"), 0],
            vec![sym("tries"), sym("i64"), 0],
            vec![sym("stop"), sym("i64"), 0],
            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]
        ],
        vec![sym("store"), sym("i64"), sym("cx"), 40, sym("pos0")],
        vec![sym("store"), sym("i64"), sym("cx"), 56, 0],
        vec![sym("store"), sym("i64"), sym("cx"), 64, 0],
        vec![sym("store"), sym("i64"), sym("cx"), 72, 0],
        vec![
            sym("memset"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("cxp"), 80]],
            vec![sym("trunc"), sym("i8"), 0],
            128
        ],
        vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
        vec![sym("store"), sym("i64"), sym("ts"), 8, 1000000],
        vec![
            sym("while"),
            vec![sym("<"), sym("ci"), sym("cnt")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pos"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("pos0"), sym("ci")], 4294967295]],
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("pos"), sym("sq_mask")]],
                    vec![
                        sym("sqe"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sqes_ptr"), vec![sym("shl"), sym("idx"), 6]]]
                    ]
                ],
                vec![sym("memset"), sym("sqe"), vec![sym("trunc"), sym("i8"), 0], 64],
                vec![sym("store"), sym("i8"), sym("sqe"), 0, vec![sym("trunc"), sym("i8"), sym("op_code")]],
                vec![sym("store"), sym("i32"), sym("sqe"), 4, vec![sym("trunc"), sym("i32"), sym("fd")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("sqe"),
                    8,
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("offs"), vec![sym("shl"), sym("ci"), 3]]],
                        0
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("sqe"),
                    16,
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("bufs"), vec![sym("shl"), sym("ci"), 3]]],
                        0
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("sqe"),
                    24,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("lens"), vec![sym("shl"), sym("ci"), 3]]],
                            0
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("sqe"), 32, sym("pos")],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("sq_arr"), vec![sym("shl"), sym("idx"), 2]]],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("idx")]
                ]
            ],
            vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
        ],
        vec![
            sym("store-rel"),
            sym("i32"),
            sym("tail_p"),
            0,
            vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("pos0"), sym("cnt")]]
        ],
        vec![
            sym("while"),
            vec![sym("=="), 1, 1],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("done0"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("head_p"), 0]],
                                sym("pos0")
                            ],
                            4294967295
                        ]
                    ],
                    vec![sym("reaped0"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 56]],
                    vec![sym("inflight"), sym("i64"), vec![sym("-"), sym("done0"), sym("reaped0")]],
                    vec![
                        sym("to_sub"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("stop"), 0], vec![sym("-"), sym("cnt"), sym("done0")], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("<="), sym("inflight"), 0], vec![sym("=="), sym("to_sub"), 0]],
                    vec![sym("break")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("erc"),
                            sym("i64"),
                            vec![
                                sym("sys"),
                                sym("io_uring_enter"),
                                sym("ring_fd"),
                                sym("to_sub"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("to_sub"), 0],
                                    vec![sym("-"), sym("cnt"), sym("reaped0")],
                                    sym("inflight")
                                ],
                                1,
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1u_ring_reap", sym("rp"), sym("cxp")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("to_sub"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("-"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("head_p"), 0]],
                                            sym("pos0")
                                        ],
                                        4294967295
                                    ],
                                    sym("done0")
                                ],
                                vec![sym("!="), vec![sym("load"), sym("i64"), sym("cx"), 56], sym("reaped0")]
                            ],
                            vec![sym("set!"), sym("tries"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("tries"), 16],
                                    vec![
                                        sym("or"),
                                        vec![sym(">="), sym("erc"), 0],
                                        vec![sym("=="), sym("erc"), -4],
                                        vec![sym("=="), sym("erc"), -11],
                                        vec![sym("=="), sym("erc"), -12],
                                        vec![sym("=="), sym("erc"), -16]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("tries"), vec![sym("+"), sym("tries"), 1]],
                                    vec![sym("sys-void"), sym("sched_yield")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("stop"), 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("cx"), 72], 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("cx"),
                                            72,
                                            vec![sym("if"), vec![sym("<"), sym("erc"), 0], sym("erc"), -11]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("<"), sym("erc"), 0], vec![sym("!="), sym("erc"), -4]],
                            vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("khead"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load-acq"), sym("i32"), sym("head_p"), 0]]
                ],
                vec![sym("err"), sym("i64"), vec![sym("load"), sym("i64"), sym("cx"), 72]]
            ],
            vec![sym("store-rel"), sym("i32"), sym("tail_p"), 0, vec![sym("trunc"), sym("i32"), sym("khead")]],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("<"), sym("err"), 0],
                    sym("err"),
                    vec![sym("load"), sym("i64"), sym("cx"), 64]
                ]
            ]
        ]
    ]]
}

/// Internal: run a batch on a mapped ring (rp: rt_w1u_ring_setup info block) in chunks of at most min(sq_entries, 1024)
/// SQEs, each settled by rt_w1u_ring_chunk, so a failed io_uring_enter leaves neither a stale SQE for the next batch
/// nor I/O in flight on the caller's buffers. ring_fd<0 falls back to pwrite64/pread64. Returns bytes written (writes),
/// 0 (reads) or a negative errno.
pub fn xa_air_rt_w1u_ring_exec_mapped_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_ring_exec_mapped",
        vec![
            vec![sym("ring_fd"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("bufs_arr"), sym("i64")],
            vec![sym("offs_arr"), sym("i64")],
            vec![sym("lens_arr"), sym("i64")],
            vec![sym("do_sync"), sym("i64")],
            vec![sym("is_write"), sym("i64")],
            vec![sym("rp"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("u>"), sym("fd"), 2147483647], vec![sym("ret"), -9]],
        vec![
            sym("if"),
            vec![sym("<"), sym("ring_fd"), 0],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_write"), 0],
                    vec![
                        sym("call"),
                        "rt_w1u_pwrite_fallback",
                        sym("fd"),
                        sym("n"),
                        sym("bufs_arr"),
                        sym("offs_arr"),
                        sym("lens_arr"),
                        sym("do_sync")
                    ],
                    vec![
                        sym("call"),
                        "rt_w1u_pread_fallback",
                        sym("fd"),
                        sym("n"),
                        sym("bufs_arr"),
                        sym("lens_arr"),
                        sym("offs_arr")
                    ]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("sq_entries"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], 8]
                ],
                vec![
                    sym("max_chunk"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("u>"), sym("sq_entries"), 1024], 1024, sym("sq_entries")]
                ],
                vec![sym("cx"), sym("ptr"), vec![sym("alloca"), 208]],
                vec![sym("total"), sym("i64"), 0],
                vec![sym("err_rc"), sym("i64"), 0],
                vec![sym("base_i"), sym("i64"), 0]
            ],
            vec![sym("if"), vec![sym("<="), sym("max_chunk"), 0], vec![sym("ret"), -22]],
            vec![sym("store"), sym("i64"), sym("cx"), 0, sym("fd")],
            vec![sym("store"), sym("i64"), sym("cx"), 8, sym("is_write")],
            vec![
                sym("while"),
                vec![sym("and"), vec![sym("<"), sym("base_i"), sym("n")], vec![sym("=="), sym("err_rc"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("chunk"), sym("i64"), vec![sym("-"), sym("n"), sym("base_i")]],
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("chunk"), sym("max_chunk")], sym("max_chunk"), sym("chunk")]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        16,
                        vec![sym("+"), sym("bufs_arr"), vec![sym("shl"), sym("base_i"), 3]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        24,
                        vec![sym("+"), sym("offs_arr"), vec![sym("shl"), sym("base_i"), 3]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("cx"),
                        32,
                        vec![sym("+"), sym("lens_arr"), vec![sym("shl"), sym("base_i"), 3]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cx"), 48, sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1u_ring_chunk", sym("ring_fd"), sym("rp"), vec![sym("ptr->i64"), sym("cx")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("rc"), 0],
                            vec![sym("set!"), sym("err_rc"), sym("rc")],
                            vec![sym("set!"), sym("total"), vec![sym("+"), sym("total"), sym("rc")]]
                        ]
                    ],
                    vec![sym("set!"), sym("base_i"), vec![sym("+"), sym("base_i"), sym("cnt")]]
                ]
            ],
            vec![sym("if"), vec![sym("<"), sym("err_rc"), 0], vec![sym("ret"), sym("err_rc")]],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("is_write"), 0], vec![sym("!="), sym("do_sync"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("frc"), sym("i64"), -4]],
                    vec![
                        sym("while"),
                        vec![sym("=="), sym("frc"), -4],
                        vec![sym("set!"), sym("frc"), vec![sym("sys"), sym("fdatasync"), sym("fd")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("frc"), 0], vec![sym("ret"), sym("frc")]]
                ]
            ],
            vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("is_write"), 0], sym("total"), 0]]
        ]
    ]
}

/// Internal: validate handle & gen, acquire busy=1 (rejecting -EBUSY if busy), execute mapped ring, release busy=0.
/// noguard: zero GC allocations and zero traps can ever occur while busy==1!
pub fn xa_air_rt_w1u_ring_acquire_exec_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1u_ring_acquire_exec",
        vec![
            vec![sym("rh"), sym("i64")],
            vec![sym("fd"), sym("i64")],
            vec![sym("n"), sym("i64")],
            vec![sym("bufs_arr"), sym("i64")],
            vec![sym("offs_arr"), sym("i64")],
            vec![sym("lens_arr"), sym("i64")],
            vec![sym("do_sync"), sym("i64")],
            vec![sym("is_write"), sym("i64")]
        ],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("rh"), 255]],
                vec![sym("handle_gen"), sym("i64"), vec![sym("shr"), sym("rh"), 8]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<="), sym("rh"), 0], vec![sym("u>="), sym("slot_idx"), 64]],
                vec![sym("ret"), -22]
            ],
            vec![sym("call-void"), "rt_w1u_uring_lock"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sa"), sym("i64"), vec![sym("call"), "rt_w1u_uring_slot_addr", sym("slot_idx")]],
                    vec![sym("state"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 0]],
                    vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("!="), sym("state"), 2], vec![sym("!="), sym("gen"), sym("handle_gen")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1u_uring_unlock"], vec![sym("ret"), -22]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1u_uring_unlock"], vec![sym("ret"), -16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1u_uring_unlock"], vec![sym("ret"), 0]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ring_fd"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 24]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1u_uring_unlock"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1u_ring_exec_mapped",
                                    sym("ring_fd"),
                                    sym("fd"),
                                    sym("n"),
                                    sym("bufs_arr"),
                                    sym("offs_arr"),
                                    sym("lens_arr"),
                                    sym("do_sync"),
                                    sym("is_write"),
                                    vec![sym("+"), sym("sa"), 32]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1u_uring_lock"],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sa")], 16, 0],
                        vec![sym("call-void"), "rt_w1u_uring_unlock"],
                        vec![sym("ret"), sym("rc")]
                    ]
                ]
            ]
        ]
    ]
}

/// uring-ring-pwrite-sync: submit batch writes directly on a persistent mapped io_uring ring handle.
pub fn xa_air_rt_w1u_uring_ring_pwrite_sync_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_ring_pwrite_sync",
        vec![
            vec![sym("rh_v"), sym("val")],
            vec![sym("fd_v"), sym("val")],
            vec![sym("bufs_v"), sym("val")],
            vec![sym("offs_v"), sym("val")],
            vec![sym("sync_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 4],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("rh_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fd_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("sync_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("rh"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rh_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("rh"), 0],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), -22, 3]]]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_w1u_pwrite_impl",
                    sym("rh"),
                    sym("fd_v"),
                    sym("bufs_v"),
                    sym("offs_v"),
                    sym("sync_v")
                ]
            ]
        ]
    ]
}

/// uring-ring-pread-u8: submit batch reads directly on a persistent mapped io_uring ring handle.
pub fn xa_air_rt_w1u_uring_ring_pread_u8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_b_uring_ring_pread_u8",
        vec![
            vec![sym("rh_v"), sym("val")],
            vec![sym("fd_v"), sym("val")],
            vec![sym("lens_v"), sym("val")],
            vec![sym("offs_v"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w1s_chk_cap", 2],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("rh_v")], 7], 0],
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fd_v")], 7], 0]
            ],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("rh"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rh_v")], 3]]],
            vec![
                sym("if"),
                vec![sym("<="), sym("rh"), 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1s_io_err"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("ret"),
                vec![sym("call"), "rt_w1u_pread_impl", sym("rh"), sym("fd_v"), sym("lens_v"), sym("offs_v")]
            ]
        ]
    ]
}

/// Assembles all uring/mmap routines for the runtime linker.
pub fn xa_air_rt_w1u_routines() -> Val {
    vec![
        xa_air_rt_w1u_lock_routine(),
        xa_air_rt_w1u_unlock_routine(),
        xa_air_rt_w1u_slot_addr_routine(),
        xa_air_rt_w1u_fd_mmap_ro_routine(),
        xa_air_rt_w1u_handle_decode_routine(),
        xa_air_rt_w1u_fd_munmap_routine(),
        xa_air_rt_w1u_fd_mmap_len_routine(),
        xa_air_rt_w1u_check_range_routine(),
        xa_air_rt_w1u_acquire_reader_routine(),
        xa_air_rt_w1u_release_reader_routine(),
        xa_air_rt_w1u_fd_mmap_read_u8_routine(),
        xa_air_rt_w1u_fd_mmap_read_i64_routine(),
        xa_air_rt_w1u_fd_mmap_read_i64_vec_routine(),
        xa_air_rt_w1u_fd_mmap_read_f64_vec_routine(),
        xa_air_rt_w1u_mmap_read_vec4_routine(),
        xa_air_rt_w1u_fd_mmap_read_i32_vec_routine(),
        xa_air_rt_w1u_fd_mmap_read_f32_vec_routine(),
        xa_air_rt_w1u_uring_probe_routine(),
        xa_air_rt_w1u_pwrite_fallback_routine(),
        xa_air_rt_w1u_pread_fallback_routine(),
        xa_air_rt_w1u_ring_setup_routine(),
        xa_air_rt_w1u_ring_unmap_routine(),
        xa_air_rt_w1u_uring_submit_routine(),
        xa_air_rt_w1u_check_vec_routine(),
        xa_air_rt_w1u_pwrite_impl_routine(),
        xa_air_rt_w1u_uring_batch_pwrite_routine(),
        xa_air_rt_w1u_pread_impl_routine(),
        xa_air_rt_w1u_uring_batch_pread_u8_routine(),
        xa_air_rt_w1u_uring_lock_routine(),
        xa_air_rt_w1u_uring_unlock_routine(),
        xa_air_rt_w1u_uring_slot_addr_routine(),
        xa_air_rt_w1u_uring_open_routine(),
        xa_air_rt_w1u_uring_close_routine(),
        xa_air_rt_w1u_ring_reap_routine(),
        xa_air_rt_w1u_ring_chunk_routine(),
        xa_air_rt_w1u_ring_exec_mapped_routine(),
        xa_air_rt_w1u_ring_acquire_exec_routine(),
        xa_air_rt_w1u_uring_ring_pwrite_sync_routine(),
        xa_air_rt_w1u_uring_ring_pread_u8_routine()
    ]
}

